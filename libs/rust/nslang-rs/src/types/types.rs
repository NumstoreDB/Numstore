use core::fmt;

use common_rs::stdtypes::t_size;

use crate::serializable::Deserializer;
use crate::serializable::Error as SError;
use crate::serializable::Serializable;
use crate::serializable::Serializer;
use crate::types::error::{Error, Result};

pub use crate::types::prim::Prim;
pub use crate::types::prim::{
    CF128, CF256, CF32, CF64, CI128, CI16, CI32, CI64, CU128, CU16, CU32, CU64, F128, F16, F32,
    F64, I16, I32, I64, I8, U16, U32, U64, U8,
};
pub use crate::types::sarray::{sarray, SArray};
pub use crate::types::strct::{strct, Struct};
pub use crate::types::union::{union, Union};

pub trait NSType {
    /// Check the type and everything inside it
    fn validate(&self) -> Result<()>;

    /// Bytes one value of this type takes. Only call on a valid type.
    fn byte_size(&self) -> t_size;
}

#[repr(u8)]
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum Type<'a> {
    Prim(Prim) = 0,
    Struct(Struct<'a>) = 1,
    Union(Union<'a>) = 2,
    SArray(SArray<'a>) = 3,
}

impl Type<'_> {
    /// Wire tags. They match `enum type_t` in the C code.
    pub const T_PRIM: u8 = 0;
    pub const T_STRUCT: u8 = 1;
    pub const T_UNION: u8 = 2;
    pub const T_SARRAY: u8 = 3;

    /// The wire tag. Matches the explicit discriminants above.
    pub fn tag(&self) -> u8 {
        match self {
            Type::Prim(_) => Self::T_PRIM,
            Type::Struct(_) => Self::T_STRUCT,
            Type::Union(_) => Self::T_UNION,
            Type::SArray(_) => Self::T_SARRAY,
        }
    }

    /// C: type_checked_byte_size. [`NSType::byte_size`] that returns `None`
    /// instead of going past `t_size::MAX`. Only call on a type whose shape
    /// is already valid.
    fn checked_byte_size(&self) -> Option<t_size> {
        match self {
            Type::Prim(p) => Some(p.byte_size()),
            // Fields are laid out back to back
            Type::Struct(s) => s.fields.iter().try_fold(0 as t_size, |acc, (_, t)| {
                acc.checked_add(t.checked_byte_size()?)
            }),
            // As wide as the widest member
            Type::Union(u) => u.fields.iter().try_fold(0 as t_size, |acc, (_, t)| {
                Some(acc.max(t.checked_byte_size()?))
            }),
            Type::SArray(sa) => sa
                .dims
                .iter()
                .try_fold(sa.t.checked_byte_size()?, |acc, &d| acc.checked_mul(d)),
        }
    }
}

impl fmt::Display for Type<'_> {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Type::Prim(p) => fmt::Display::fmt(p, f),
            Type::Struct(s) => fmt::Display::fmt(s, f),
            Type::Union(u) => fmt::Display::fmt(u, f),
            Type::SArray(s) => fmt::Display::fmt(s, f),
        }
    }
}

impl NSType for Type<'_> {
    fn validate(&self) -> Result<()> {
        match self {
            Type::Prim(p) => p.validate(),
            Type::Struct(s) => s.validate(),
            Type::Union(u) => u.validate(),
            Type::SArray(s) => s.validate(),
        }?;

        if self.checked_byte_size().is_none() {
            return Err(Error::overflow(format!(
                "type is wider than {} bytes",
                t_size::MAX
            )));
        }

        // C: type_get_serial_size. The serialized type must fit in a u16.
        if u16::try_from(self.serial_size()).is_err() {
            return Err(Error::overflow(format!(
                "serialized type is longer than {} bytes",
                u16::MAX
            )));
        }

        Ok(())
    }

    fn byte_size(&self) -> t_size {
        match self {
            Type::Prim(p) => p.byte_size(),
            Type::Struct(s) => s.byte_size(),
            Type::Union(u) => u.byte_size(),
            Type::SArray(s) => s.byte_size(),
        }
    }
}

impl<'a> Serializable<'a> for Type<'a> {
    fn write_to(&self, s: &mut Serializer) {
        // LABEL TYPE
        s.put(&self.tag());
        match self {
            Type::Prim(p) => s.put(p),
            Type::Struct(st) => s.put(st),
            Type::Union(u) => s.put(u),
            Type::SArray(sa) => s.put(sa),
        }
    }

    fn read_from(d: &mut Deserializer<'a>) -> std::result::Result<Self, SError> {
        let tag: u8 = d.get()?;
        match tag {
            Self::T_PRIM => Ok(Type::Prim(d.get()?)),
            Self::T_STRUCT => Ok(Type::Struct(d.get()?)),
            Self::T_UNION => Ok(Type::Union(d.get()?)),
            Self::T_SARRAY => Ok(Type::SArray(d.get()?)),
            _ => Err(Error::invalid(format!("Unknown type code: {tag}")).into()),
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use common_rs::error::ErrorCode;

    fn deser(bytes: &[u8]) -> std::result::Result<Type<'_>, SError> {
        Deserializer::new(bytes).get()
    }

    fn roundtrip(t: &Type) {
        let bytes = t.serialize();
        assert_eq!(bytes.len(), t.serial_size());
        let mut d = Deserializer::new(&bytes);
        assert_eq!(&d.get::<Type>().unwrap(), t);
        assert!(d.read(1).is_err(), "trailing bytes");
    }

    #[test]
    fn tag() {
        assert_eq!(I32.tag(), Type::T_PRIM);
        assert_eq!(strct(vec![("a", I32)]).tag(), Type::T_STRUCT);
        assert_eq!(union(vec![("a", I32)]).tag(), Type::T_UNION);
        assert_eq!(sarray(&[1], I32).tag(), Type::T_SARRAY);
    }

    // C: type_validate_rejects
    //
    // "unknown type code" and "bad prim" can't be built in Rust: the enums
    // hold only valid values. The wire side of both is in
    // type_deserialize_rejects and prim::tests::prim_t_deserialize.
    #[test]
    fn type_validate_rejects() {
        // bad struct - duplicate keys
        let t = strct(vec![("a", U8), ("a", U16)]);
        assert_eq!(t.validate().unwrap_err().code(), ErrorCode::Interp);

        // bad union - zero length
        let t = union(vec![]);
        assert_eq!(t.validate().unwrap_err().code(), ErrorCode::Interp);

        // bad sarray - zero rank
        let t = sarray(&[], U8);
        assert_eq!(t.validate().unwrap_err().code(), ErrorCode::Interp);
    }

    #[test]
    fn validate_green() {
        I32.validate().unwrap();
        strct(vec![("a", I32), ("b", sarray(&[10, 20], F32))])
            .validate()
            .unwrap();
        union(vec![("a", I32), ("b", strct(vec![("c", F64)]))])
            .validate()
            .unwrap();
    }

    // C: regression 0014_type_size_overflow. Sizes that pass u32 are ERR_ARITH.
    #[test]
    fn validate_too_wide() {
        // 2^16 * 2^16 * 1 overflows t_size
        let t = sarray(&[1 << 16, 1 << 16], U8);
        assert_eq!(t.validate().unwrap_err().code(), ErrorCode::Arith);

        // Struct sums overflow
        let half = sarray(&[1 << 31], U8);
        let t = strct(vec![("a", half.clone()), ("b", half.clone())]);
        assert_eq!(t.validate().unwrap_err().code(), ErrorCode::Arith);

        // A union of the same members is only as wide as one
        union(vec![("a", half.clone()), ("b", half)])
            .validate()
            .unwrap();
    }

    #[test]
    fn validate_serial_too_long() {
        // 1 + 2 + 2 + 65535 + 2 bytes > u16::MAX
        let key = "k".repeat(u16::MAX as usize);
        let t = strct(vec![(key.as_str(), I32)]);
        assert_eq!(t.validate().unwrap_err().code(), ErrorCode::Arith);
    }

    #[test]
    fn byte_size() {
        assert_eq!(I32.byte_size(), 4);
        assert_eq!(strct(vec![("a", I32), ("b", F64)]).byte_size(), 12);
        assert_eq!(union(vec![("a", I32), ("b", F64)]).byte_size(), 8);
        assert_eq!(sarray(&[10, 11, 12], U32).byte_size(), 10 * 11 * 12 * 4);
    }

    // C: type_generate_string
    //
    // type_generate_string has no callers, so it is not ported. Its cases
    // run against Display. Display prints sarrays with no space before the
    // element ("[5]i32"), like type_snprintf; generate_string printed "[5] i32".
    #[test]
    fn type_generate_string() {
        // primitive
        assert_eq!(CF128.to_string(), "cf128");

        // sarray
        assert_eq!(sarray(&[5, 20, 100], I32).to_string(), "[5][20][100]i32");

        // struct
        assert_eq!(
            strct(vec![("x", F32), ("y", F32)]).to_string(),
            "struct { x f32, y f32 }"
        );

        // union
        assert_eq!(
            union(vec![("as_int", I64), ("as_ptr", U64)]).to_string(),
            "union { as_int i64, as_ptr u64 }"
        );

        // complex_nested
        let inner_union = union(vec![("raw", U8), ("state", I32)]);
        let inner_array = sarray(&[5], CF32);
        let parent_struct = strct(vec![("payload", inner_union), ("tags", inner_array)]);
        let root_type = sarray(&[2], parent_struct);
        assert_eq!(
            root_type.to_string(),
            "[2]struct { payload union { raw u8, state i32 }, tags [5]cf32 }"
        );
    }

    #[test]
    fn serialize_prim() {
        // LABEL PRIM, with the C prim codes
        assert_eq!(&*U32.serialize(), &[Type::T_PRIM, 2]);
        assert_eq!(&*I32.serialize(), &[Type::T_PRIM, 6]);
    }

    #[test]
    fn serialize_roundtrip() {
        roundtrip(&I32);
        roundtrip(&strct(vec![("a", I32), ("bb", sarray(&[3, 4], F64))]));
        roundtrip(&union(vec![("x", strct(vec![("y", F32)])), ("z", I32)]));
        roundtrip(&sarray(&[2], union(vec![("u", CF256)])));
        for p in Prim::ALL {
            roundtrip(&Type::Prim(*p));
        }
    }

    // C: type_deserialize_rejects
    //
    // "out of memory for the node itself" tests the C arena. Rust aborts on
    // out of memory, so it has no case here.
    #[test]
    fn type_deserialize_rejects() {
        // exhausted stream - no type code
        let buf = [Type::T_PRIM];
        let mut d = Deserializer::new(&buf);
        d.read(1).unwrap();
        assert_eq!(d.get::<Type>().unwrap_err().code(), ErrorCode::Corrupt);

        // unknown type code
        assert_eq!(deser(&[99]).unwrap_err().code(), ErrorCode::Interp);

        // truncated prim
        assert!(deser(&[Type::T_PRIM]).is_err());

        // truncated struct
        assert!(deser(&[Type::T_STRUCT]).is_err());

        // truncated union
        assert!(deser(&[Type::T_UNION]).is_err());

        // truncated sarray
        assert!(deser(&[Type::T_SARRAY]).is_err());
    }

    #[test]
    fn equal() {
        assert_eq!(I32, I32);
        assert_ne!(I32, F32);
        assert_ne!(I32, sarray(&[1], I32));
        // Struct and union with the same fields differ
        assert_ne!(strct(vec![("a", I32)]), union(vec![("a", I32)]));
    }
}
