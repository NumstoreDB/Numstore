use core::fmt;

use common_rs::stdtypes::t_size;

use crate::serializable::Deserializer;
use crate::serializable::Serializable;
use crate::serializable::Serializer;
use crate::types::types::NSType;
use crate::types::types::Type;

use crate::serializable::Error as SError;
use crate::types::error::Error as TError;

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct SArray<'a> {
    pub dims: Box<[u32]>,
    pub t: Box<Type<'a>>,
}

impl<'a> SArray<'a> {
    pub fn new(dims: &[u32], t: Type<'a>) -> Self {
        SArray {
            dims: dims.into(),
            t: Box::new(t),
        }
    }

    pub fn rank(&self) -> u16 {
        self.dims.len() as u16
    }

    fn validate_shallow(&self) -> Result<(), TError> {
        if self.dims.is_empty() {
            return Err(TError::invalid("Strict Array: Rank must be > 0"));
        }

        // RANK goes on the wire as u16
        if u16::try_from(self.dims.len()).is_err() {
            return Err(TError::invalid("Strict Array: Rank is too large"));
        }

        if self.dims.contains(&0) {
            return Err(TError::invalid("Strict Array: dimensions cannot be 0"));
        }

        Ok(())
    }
}

/// Easy constructor
pub fn sarray<'a>(dims: &[u32], t: Type<'a>) -> Type<'a> {
    Type::SArray(SArray::new(dims, t))
}

impl<'a> NSType for SArray<'a> {
    fn validate(&self) -> Result<(), TError> {
        self.validate_shallow()?;
        self.t.validate()
    }

    /// Multiply up all dims and multiply by the size of the element
    fn byte_size(&self) -> t_size {
        self.dims.iter().product::<t_size>() * self.t.byte_size()
    }
}

impl<'a> Serializable<'a> for SArray<'a> {
    fn write_to(&self, s: &mut Serializer) {
        // RANK DIM0 DIM1 DIM2 ... TYPE
        s.put(&self.rank());
        self.dims.iter().for_each(|dim| s.put(dim));
        s.put(&*self.t);
    }

    fn read_from(d: &mut Deserializer<'a>) -> Result<Self, SError> {
        // RANK
        let rank: u16 = d.get()?;

        // DIMi
        let dims = (0..rank)
            .map(|_| d.get())
            .collect::<Result<Box<[u32]>, _>>()?;

        // (TYPE)
        let t: Type = d.get()?;

        let ret = SArray {
            dims,
            t: Box::new(t),
        };
        ret.validate_shallow()?;
        Ok(ret)
    }
}

impl fmt::Display for SArray<'_> {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        for dim in self.dims.iter() {
            write!(f, "[{dim}]")?;
        }
        write!(f, "{}", self.t)
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::types::prim::{Prim, I8, U32, U8};
    use crate::types::types::strct;
    use common_rs::error::ErrorCode;

    /// rank = 3, dims = 10 11 12, T_PRIM U32
    fn bytes(rank: u16, dims: &[u32], tail: &[u8]) -> Vec<u8> {
        let mut v = rank.to_le_bytes().to_vec();
        dims.iter().for_each(|d| v.extend(d.to_le_bytes()));
        v.extend(tail);
        v
    }

    fn deser(b: &[u8]) -> Result<SArray<'_>, SError> {
        Deserializer::new(b).get()
    }

    #[test]
    fn rank() {
        assert_eq!(SArray::new(&[1, 2, 3], I8).rank(), 3);
    }

    // C: sarray_t_validate_shallow
    #[test]
    fn sarray_t_validate_shallow() {
        // rank == 0
        let s = SArray::new(&[], U8);
        assert_eq!(s.validate_shallow().unwrap_err().code(), ErrorCode::Interp);

        // Null dimension
        let s = SArray::new(&[10, 0, 11], U8);
        assert_eq!(s.validate_shallow().unwrap_err().code(), ErrorCode::Interp);
    }

    #[test]
    fn validate() {
        SArray::new(&[10, 11, 12], U32).validate().unwrap();

        // Errors in the element surface
        assert!(SArray::new(&[1], strct(vec![])).validate().is_err());

        // Rank does not fit in u16
        let dims = vec![1; u16::MAX as usize + 1];
        let err = SArray::new(&dims, U32).validate().unwrap_err();
        assert_eq!(err.code(), ErrorCode::Interp);
    }

    // C: sarray_t_snprintf
    #[test]
    fn sarray_t_snprintf() {
        let s = sarray(&[10, 11, 12], U32);
        assert_eq!(s.to_string(), "[10][11][12]u32");
    }

    // C: sarray_t_byte_size
    #[test]
    fn sarray_t_byte_size() {
        let t = sarray(&[10, 11, 12], U32);
        assert_eq!(t.byte_size(), 10 * 11 * 12 * 4);
    }

    // C: sarray_t_serialize
    #[test]
    fn sarray_t_serialize() {
        let s = SArray::new(&[10, 11, 12], U32);
        let exp = bytes(3, &[10, 11, 12], &[Type::T_PRIM, Prim::U32.code()]);
        let act = s.serialize();
        assert_eq!(act.len(), exp.len());
        assert_eq!(&*act, &exp[..]);
    }

    // C: sarray_t_get_serial_size
    #[test]
    fn sarray_t_get_serial_size() {
        let s = SArray::new(&[10, 11, 12], U32);
        assert_eq!(s.serial_size(), (3 * 4) + 2 + 2);
    }

    // C: sarray_t_deserialize_green_path
    #[test]
    fn sarray_t_deserialize_green_path() {
        let data = bytes(3, &[10, 11, 12], &[Type::T_PRIM, Prim::U32.code()]);
        let sret = deser(&data).unwrap();
        assert_eq!(sret.rank(), 3);
        assert_eq!(sret.dims[0], 10);
        assert_eq!(sret.dims[1], 11);
        assert_eq!(sret.dims[2], 12);
    }

    // C: sarray_t_deserialize_red_path
    #[test]
    fn sarray_t_deserialize_red_path() {
        // 0 value
        let data = bytes(3, &[10, 0, 12], &[Type::T_PRIM, Prim::U32.code()]);
        assert_eq!(deser(&data).unwrap_err().code(), ErrorCode::Interp);
    }

    // C: sarray_t_deserialize_early_termination
    #[test]
    fn sarray_t_deserialize_early_termination() {
        // Truncated rank: one byte of a two byte rank
        assert_eq!(deser(&[0]).unwrap_err().code(), ErrorCode::Corrupt);

        // Truncated dimension: rank = 2, then three of the eight dimension bytes
        let data = bytes(2, &[], &[0, 0, 0]);
        assert_eq!(deser(&data).unwrap_err().code(), ErrorCode::Corrupt);

        // Dimensions complete, type missing: rank = 1, dim0 = 10
        let data = bytes(1, &[10], &[]);
        assert!(deser(&data).is_err());
    }

    // C: sarray_t_equal
    #[test]
    fn sarray_t_equal() {
        let base = SArray::new(&[3, 4], U8);
        let same = SArray::new(&[3, 4], U8);
        let rank = SArray::new(&[3], U8);
        let dims = SArray::new(&[3, 5], U8);
        let elem = SArray::new(&[3, 4], I8);

        assert_eq!(base, same);
        assert_ne!(base, rank);
        assert_ne!(base, dims);
        assert_ne!(base, elem);
    }
}
