use std::fmt;
use std::str::FromStr;

use crate::serializable::{Deserializer, Error as SError, Serializable, Serializer};
use crate::types::error::{Error as TError, Result};
use crate::types::types::{NSType, Type};
use common_rs::stdtypes::t_size;

/// Primitive element types. The number in each name is its size in bits.
///
/// The discriminant is the wire code. It matches `enum prim_t` in the C code.
#[repr(u8)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum Prim {
    I8 = 4,
    I16 = 5,
    I32 = 6,
    I64 = 7,
    U8 = 0,
    U16 = 1,
    U32 = 2,
    U64 = 3,
    F16 = 8,
    F32 = 9,
    F64 = 10,
    F128 = 11,
    CI16 = 16,
    CI32 = 17,
    CI64 = 18,
    CI128 = 19,
    CU16 = 20,
    CU32 = 21,
    CU64 = 22,
    CU128 = 23,
    CF32 = 12,
    CF64 = 13,
    CF128 = 14,
    CF256 = 15,
}

impl Prim {
    pub const ALL: &'static [Prim] = &[
        Prim::I8,
        Prim::I16,
        Prim::I32,
        Prim::I64,
        Prim::U8,
        Prim::U16,
        Prim::U32,
        Prim::U64,
        Prim::F16,
        Prim::F32,
        Prim::F64,
        Prim::F128,
        Prim::CI16,
        Prim::CI32,
        Prim::CI64,
        Prim::CI128,
        Prim::CU16,
        Prim::CU32,
        Prim::CU64,
        Prim::CU128,
        Prim::CF32,
        Prim::CF64,
        Prim::CF128,
        Prim::CF256,
    ];

    pub const fn as_str(self) -> &'static str {
        match self {
            Prim::I8 => "i8",
            Prim::I16 => "i16",
            Prim::I32 => "i32",
            Prim::I64 => "i64",
            Prim::U8 => "u8",
            Prim::U16 => "u16",
            Prim::U32 => "u32",
            Prim::U64 => "u64",
            Prim::F16 => "f16",
            Prim::F32 => "f32",
            Prim::F64 => "f64",
            Prim::F128 => "f128",
            Prim::CI16 => "ci16",
            Prim::CI32 => "ci32",
            Prim::CI64 => "ci64",
            Prim::CI128 => "ci128",
            Prim::CU16 => "cu16",
            Prim::CU32 => "cu32",
            Prim::CU64 => "cu64",
            Prim::CU128 => "cu128",
            Prim::CF32 => "cf32",
            Prim::CF64 => "cf64",
            Prim::CF128 => "cf128",
            Prim::CF256 => "cf256",
        }
    }
}

impl fmt::Display for Prim {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(self.as_str())
    }
}

impl FromStr for Prim {
    type Err = ();

    fn from_str(s: &str) -> std::result::Result<Self, ()> {
        match s {
            "i8" => Ok(Prim::I8),
            "i16" => Ok(Prim::I16),
            "i32" => Ok(Prim::I32),
            "i64" => Ok(Prim::I64),
            "u8" => Ok(Prim::U8),
            "u16" => Ok(Prim::U16),
            "u32" => Ok(Prim::U32),
            "u64" => Ok(Prim::U64),
            "f16" => Ok(Prim::F16),
            "f32" => Ok(Prim::F32),
            "f64" => Ok(Prim::F64),
            "f128" => Ok(Prim::F128),
            "ci16" => Ok(Prim::CI16),
            "ci32" => Ok(Prim::CI32),
            "ci64" => Ok(Prim::CI64),
            "ci128" => Ok(Prim::CI128),
            "cu16" => Ok(Prim::CU16),
            "cu32" => Ok(Prim::CU32),
            "cu64" => Ok(Prim::CU64),
            "cu128" => Ok(Prim::CU128),
            "cf32" => Ok(Prim::CF32),
            "cf64" => Ok(Prim::CF64),
            "cf128" => Ok(Prim::CF128),
            "cf256" => Ok(Prim::CF256),
            _ => Err(()),
        }
    }
}

impl Prim {
    /// The wire code
    pub const fn code(self) -> u8 {
        self as u8
    }

    pub fn from_code(code: u8) -> Option<Prim> {
        Prim::ALL.iter().copied().find(|p| p.code() == code)
    }
}

impl NSType for Prim {
    /// The enum holds only valid prims, so this always passes
    fn validate(&self) -> Result<()> {
        Ok(())
    }

    fn byte_size(&self) -> t_size {
        let bits: t_size = self
            .as_str()
            .trim_start_matches(|c: char| c.is_ascii_alphabetic())
            .parse()
            .expect("prim names end in their bit width");
        bits / 8
    }
}

impl<'a> Serializable<'a> for Prim {
    fn write_to(&self, s: &mut Serializer) {
        s.put(&self.code());
    }

    fn read_from(d: &mut Deserializer<'a>) -> std::result::Result<Self, SError> {
        let code: u8 = d.get()?;
        Prim::from_code(code)
            .ok_or_else(|| TError::invalid(format!("Unknown prim code: {code}")).into())
    }
}

///// Easy constructors (C: TU8, TU16, ...)
pub const U8: Type<'static> = Type::Prim(Prim::U8);
pub const U16: Type<'static> = Type::Prim(Prim::U16);
pub const U32: Type<'static> = Type::Prim(Prim::U32);
pub const U64: Type<'static> = Type::Prim(Prim::U64);
pub const I8: Type<'static> = Type::Prim(Prim::I8);
pub const I16: Type<'static> = Type::Prim(Prim::I16);
pub const I32: Type<'static> = Type::Prim(Prim::I32);
pub const I64: Type<'static> = Type::Prim(Prim::I64);
pub const F16: Type<'static> = Type::Prim(Prim::F16);
pub const F32: Type<'static> = Type::Prim(Prim::F32);
pub const F64: Type<'static> = Type::Prim(Prim::F64);
pub const F128: Type<'static> = Type::Prim(Prim::F128);
pub const CF32: Type<'static> = Type::Prim(Prim::CF32);
pub const CF64: Type<'static> = Type::Prim(Prim::CF64);
pub const CF128: Type<'static> = Type::Prim(Prim::CF128);
pub const CF256: Type<'static> = Type::Prim(Prim::CF256);
pub const CI16: Type<'static> = Type::Prim(Prim::CI16);
pub const CI32: Type<'static> = Type::Prim(Prim::CI32);
pub const CI64: Type<'static> = Type::Prim(Prim::CI64);
pub const CI128: Type<'static> = Type::Prim(Prim::CI128);
pub const CU16: Type<'static> = Type::Prim(Prim::CU16);
pub const CU32: Type<'static> = Type::Prim(Prim::CU32);
pub const CU64: Type<'static> = Type::Prim(Prim::CU64);
pub const CU128: Type<'static> = Type::Prim(Prim::CU128);

#[cfg(test)]
mod tests {
    use super::*;
    use common_rs::error::ErrorCode;

    #[test]
    fn codes_match_c() {
        let expected = [
            (Prim::U8, 0),
            (Prim::U16, 1),
            (Prim::U32, 2),
            (Prim::U64, 3),
            (Prim::I8, 4),
            (Prim::I16, 5),
            (Prim::I32, 6),
            (Prim::I64, 7),
            (Prim::F16, 8),
            (Prim::F32, 9),
            (Prim::F64, 10),
            (Prim::F128, 11),
            (Prim::CF32, 12),
            (Prim::CF64, 13),
            (Prim::CF128, 14),
            (Prim::CF256, 15),
            (Prim::CI16, 16),
            (Prim::CI32, 17),
            (Prim::CI64, 18),
            (Prim::CI128, 19),
            (Prim::CU16, 20),
            (Prim::CU32, 21),
            (Prim::CU64, 22),
            (Prim::CU128, 23),
        ];
        assert_eq!(expected.len(), Prim::ALL.len());
        for (p, code) in expected {
            assert_eq!(p.code(), code);
            assert_eq!(Prim::from_code(code), Some(p));
        }
    }

    #[test]
    fn from_str() {
        for p in Prim::ALL {
            assert_eq!(p.as_str().parse::<Prim>(), Ok(*p));
        }
        assert_eq!("i9".parse::<Prim>(), Err(()));
    }

    // C: prim_t_validate
    //
    // A Prim value is always in range, so the C out of range cases move to
    // from_code: that is the one place a bad code can come in.
    #[test]
    fn prim_t_validate() {
        // 1.1 happy path - legal value
        assert_eq!(Prim::U32.validate(), Ok(()));

        // 1.2 too-small (U8 - 1 wraps to 255)
        assert_eq!(Prim::from_code(Prim::U8.code().wrapping_sub(1)), None);

        // 1.3 too-large
        assert_eq!(Prim::from_code(Prim::CU128.code() + 1), None);
    }

    // C: prim_t_snprintf
    #[test]
    fn prim_t_snprintf() {
        let cases = [
            (Prim::U8, "u8"),
            (Prim::U16, "u16"),
            (Prim::U32, "u32"),
            (Prim::U64, "u64"),
            (Prim::I8, "i8"),
            (Prim::I16, "i16"),
            (Prim::I32, "i32"),
            (Prim::I64, "i64"),
            (Prim::F16, "f16"),
            (Prim::F32, "f32"),
            (Prim::F64, "f64"),
            (Prim::F128, "f128"),
            (Prim::CF32, "cf32"),
            (Prim::CF64, "cf64"),
            (Prim::CF128, "cf128"),
            (Prim::CF256, "cf256"),
            (Prim::CI16, "ci16"),
            (Prim::CI32, "ci32"),
            (Prim::CI64, "ci64"),
            (Prim::CI128, "ci128"),
            (Prim::CU16, "cu16"),
            (Prim::CU32, "cu32"),
            (Prim::CU64, "cu64"),
            (Prim::CU128, "cu128"),
        ];
        assert_eq!(cases.len(), Prim::ALL.len());
        for (p, exp) in cases {
            assert_eq!(
                Type::Prim(p).to_string(),
                exp,
                "prim_t_snprintf({p:?}) == {exp}"
            );
        }
    }

    // C: prim_t_byte_size
    #[test]
    fn prim_t_byte_size() {
        assert_eq!(Prim::U8.byte_size(), 1);
        assert_eq!(Prim::CF128.byte_size(), 16);
        assert_eq!(Prim::CF256.byte_size(), 32);
    }

    // C: prim_t_serialize
    #[test]
    fn prim_t_serialize() {
        let out = Prim::I16.serialize();
        let exp = [Prim::I16.code()];
        assert_eq!(out.len(), exp.len());
        assert_eq!(&*out, &exp);
    }

    // C: prim_t_deserialize
    #[test]
    fn prim_t_deserialize() {
        // 5.1 green path
        let data = [Prim::CI32.code()];
        assert_eq!(Deserializer::new(&data).get::<Prim>(), Ok(Prim::CI32));

        // 5.2 red path - invalid enum value (CU128+1)
        let bad = [Prim::CU128.code() + 1];
        let err = Deserializer::new(&bad).get::<Prim>().unwrap_err();
        assert_eq!(err.code(), ErrorCode::Interp);

        // Missing prim code
        let err = Deserializer::new(&[]).get::<Prim>().unwrap_err();
        assert_eq!(err.code(), ErrorCode::Corrupt);
    }
}
