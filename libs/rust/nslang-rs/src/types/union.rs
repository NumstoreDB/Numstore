use core::fmt;

use common_rs::stdtypes::t_size;

use crate::serializable::Deserializer;
use crate::serializable::Error as SError;
use crate::serializable::Serializable;
use crate::serializable::Serializer;
use crate::types::error::Result;
use crate::types::fields;
use crate::types::types::NSType;
use crate::types::types::Type;

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Union<'a> {
    pub fields: Box<[(&'a str, Type<'a>)]>,
}

impl<'a> Union<'a> {
    /// No checks. Use [`Union::create`] to reject an empty field list.
    pub fn from_fields(fields: Vec<(&'a str, Type<'a>)>) -> Self {
        Union {
            fields: fields.into(),
        }
    }

    /// C: union_t_create
    pub fn create(fields: Vec<(&'a str, Type<'a>)>) -> Result<Self> {
        Ok(Union {
            fields: fields::create("Union", fields)?,
        })
    }

    pub fn len(&self) -> u16 {
        self.fields.len() as u16
    }

    pub fn is_empty(&self) -> bool {
        self.fields.is_empty()
    }

    /// C: union_t_resolve_key. The member named `key`. Every member starts
    /// at offset 0.
    pub fn resolve_key(&self, key: &str) -> Option<&Type<'a>> {
        self.fields.iter().find(|(k, _)| *k == key).map(|(_, t)| t)
    }
}

/// Easy constructor
pub fn union<'a>(fields: Vec<(&'a str, Type<'a>)>) -> Type<'a> {
    Type::Union(Union::from_fields(fields))
}

impl NSType for Union<'_> {
    fn validate(&self) -> Result<()> {
        fields::validate("Union", &self.fields)
    }

    /// As wide as the widest member
    fn byte_size(&self) -> t_size {
        self.fields
            .iter()
            .map(|(_, t)| t.byte_size())
            .max()
            .unwrap_or(0)
    }
}

impl<'a> Serializable<'a> for Union<'a> {
    fn write_to(&self, s: &mut Serializer) {
        // LEN (KLEN KEY) (TYPE) (KLEN KEY) (TYPE) ....
        fields::write_to(s, &self.fields);
    }

    fn read_from(d: &mut Deserializer<'a>) -> std::result::Result<Self, SError> {
        Ok(Union {
            fields: fields::read_from("Union", d)?,
        })
    }
}

impl fmt::Display for Union<'_> {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        fields::display(f, "union", &self.fields)
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::parser::compile_type;
    use crate::types::prim::{Prim, CF128, I8, U16, U32, U8};
    use crate::types::types::sarray;
    use common_rs::error::ErrorCode;

    fn mk<'a>(fields: Vec<(&'a str, Type<'a>)>) -> Union<'a> {
        Union::from_fields(fields)
    }

    /// The C fixture: { foo u32, fo u8, baro u16, bazbi cf128 }
    fn fixture() -> Union<'static> {
        mk(vec![
            ("foo", U32),
            ("fo", U8),
            ("baro", U16),
            ("bazbi", CF128),
        ])
    }

    /// LEN, then (KLEN KEY T_PRIM PRIM) for each (key, prim)
    fn bytes(fields: &[(&str, Prim)]) -> Vec<u8> {
        let mut v = (fields.len() as u16).to_le_bytes().to_vec();
        for (k, p) in fields {
            v.extend((k.len() as u16).to_le_bytes());
            v.extend(k.as_bytes());
            v.extend([Type::T_PRIM, p.code()]);
        }
        v
    }

    fn fixture_bytes() -> Vec<u8> {
        bytes(&[
            ("foo", Prim::U32),
            ("fo", Prim::U8),
            ("baro", Prim::U16),
            ("bazbi", Prim::CF128),
        ])
    }

    fn deser(b: &[u8]) -> std::result::Result<Union<'_>, SError> {
        Deserializer::new(b).get()
    }

    #[test]
    fn len() {
        assert_eq!(fixture().len(), 4);
        assert!(!fixture().is_empty());
        assert!(mk(vec![]).is_empty());
    }

    // C: union_t_validate_shallow
    #[test]
    fn union_t_validate_shallow() {
        // Len == 0
        let err = fields::validate_shallow("Union", &[]).unwrap_err();
        assert_eq!(err.code(), ErrorCode::Interp);

        // One Invalid label
        let s = mk(vec![("foo", U8), ("", U16), ("biz", U32)]);
        let err = fields::validate_shallow("Union", &s.fields).unwrap_err();
        assert_eq!(err.code(), ErrorCode::Interp);

        // Non Unique labels
        let s = mk(vec![("foo", U8), ("biz", U16), ("biz", U32)]);
        let err = fields::validate_shallow("Union", &s.fields).unwrap_err();
        assert_eq!(err.code(), ErrorCode::Interp);

        // Valid
        let s = mk(vec![("foo", U8), ("bar", U16), ("biz", U32)]);
        assert_eq!(fields::validate_shallow("Union", &s.fields), Ok(()));
    }

    #[test]
    fn validate() {
        fixture().validate().unwrap();

        // Errors in a field surface
        let err = mk(vec![("a", sarray(&[0], U8))]).validate().unwrap_err();
        assert_eq!(err.code(), ErrorCode::Interp);

        // Key too long for its u16 KLEN
        let key = "k".repeat(u16::MAX as usize + 1);
        let err = mk(vec![(key.as_str(), U8)]).validate().unwrap_err();
        assert_eq!(err.code(), ErrorCode::Interp);

        // Too many fields for the u16 LEN
        let keys: Vec<String> = (0..=u16::MAX as usize).map(|i| format!("k{i}")).collect();
        let s = mk(keys.iter().map(|k| (k.as_str(), U8)).collect());
        assert_eq!(s.validate().unwrap_err().code(), ErrorCode::Interp);
    }

    // C: union_t_resolve_key
    #[test]
    fn union_t_resolve_key() {
        let t = compile_type("union { a struct { a u32, b [10]f32 }, b f32 }");
        let Type::Union(un) = &t else {
            panic!("not a union")
        };

        assert_eq!(
            un.resolve_key("a"),
            Some(&compile_type("struct { a u32, b [10]f32}"))
        );
        assert_eq!(un.resolve_key("b"), Some(&compile_type("f32")));
        assert_eq!(un.resolve_key("c"), None);
    }

    // C: union_t_snprintf
    #[test]
    fn union_t_snprintf() {
        assert_eq!(
            Type::Union(fixture()).to_string(),
            "union { foo u32, fo u8, baro u16, bazbi cf128 }"
        );
    }

    // C: union_t_byte_size
    #[test]
    fn union_t_byte_size() {
        let t = Type::Union(fixture());
        assert_eq!(t.byte_size(), 16);
    }

    // C: union_t_get_serial_size
    #[test]
    fn union_t_get_serial_size() {
        assert_eq!(
            fixture().serial_size(),
            2 + (4 * 2) + (3 + 2 + 4 + 5) + (4 * 2)
        );
    }

    // C: union_t_serialize
    #[test]
    fn union_t_serialize() {
        let exp = fixture_bytes();
        let act = fixture().serialize();
        assert_eq!(act.len(), exp.len());
        assert_eq!(&*act, &exp[..]);
    }

    // C: union_t_deserialize_green_path
    #[test]
    fn union_t_deserialize_green_path() {
        let data = fixture_bytes();
        let eret = deser(&data).unwrap();
        assert_eq!(eret.len(), 4);
        assert_eq!(eret.fields[0], ("foo", U32));
        assert_eq!(eret.fields[1], ("fo", U8));
        assert_eq!(eret.fields[2], ("baro", U16));
        assert_eq!(eret.fields[3], ("bazbi", CF128));
    }

    // C: union_t_deserialize_red_path
    #[test]
    fn union_t_deserialize_red_path() {
        // Duplicate
        let data = bytes(&[
            ("foo", Prim::U32),
            ("foo", Prim::U8),
            ("baro", Prim::U16),
            ("bazbi", Prim::CF128),
        ]);
        assert_eq!(deser(&data).unwrap_err().code(), ErrorCode::Interp);
    }

    // C: union_t_deserialize_early_termination
    #[test]
    fn union_t_deserialize_early_termination() {
        // Truncated length: one byte of a two byte length
        assert_eq!(deser(&[0]).unwrap_err().code(), ErrorCode::Corrupt);

        // Truncated key length: len = 1, then one byte of the key length
        assert_eq!(deser(&[1, 0, 0]).unwrap_err().code(), ErrorCode::Corrupt);

        // Truncated key data: len = 1, klen = 3, only two bytes of the key
        let data = [1, 0, 3, 0, b'f', b'o'];
        assert_eq!(deser(&data).unwrap_err().code(), ErrorCode::Corrupt);

        // Key complete, sub type missing
        let data = [1, 0, 3, 0, b'f', b'o', b'o'];
        assert!(deser(&data).is_err());
    }

    #[test]
    fn deserialize_bad_utf8_key() {
        let data = [1, 0, 1, 0, 0xff, Type::T_PRIM, Prim::U8.code()];
        assert_eq!(deser(&data).unwrap_err().code(), ErrorCode::Corrupt);
    }

    // C: union_t_create
    //
    // The C "shared" / "copied" / out of memory cases test arena pointers.
    // In Rust the Vec moves in, so only the behavior cases apply.
    #[test]
    fn union_t_create() {
        // no keys
        let err = Union::create(vec![]).unwrap_err();
        assert_eq!(err.code(), ErrorCode::Interp);

        // the fields come through as given
        let dest = Union::create(vec![("a", U8), ("b", I8)]).unwrap();
        assert_eq!(dest.len(), 2);
        assert_eq!(dest.fields[1], ("b", I8));
    }

    // C: union_t_equal
    #[test]
    fn union_t_equal() {
        let base = mk(vec![("a", U8), ("b", U8)]);
        let same = mk(vec![("a", U8), ("b", U8)]);
        let fewer = mk(vec![("a", U8)]);
        let keys = mk(vec![("a", U8), ("c", U8)]);
        let types = mk(vec![("a", U8), ("b", I8)]);

        assert_eq!(base, same);
        assert_ne!(base, fewer);
        assert_ne!(base, keys);
        assert_ne!(base, types);
    }
}
