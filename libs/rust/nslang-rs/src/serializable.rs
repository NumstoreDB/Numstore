use crate::serializable::Error::UnexpectedEnd;
use crate::types::error::Error as TError;
use common_rs::error::ErrorCode;
use core::fmt;

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum Error {
    /// The buffer ended before the value did
    UnexpectedEnd,
    /// The bytes were read but do not hold a valid value
    Corrupt(String),
    /// The bytes decode, but the value they hold breaks a type rule
    Invalid(TError),
}

impl Error {
    /// The matching C error code
    pub fn code(&self) -> ErrorCode {
        match self {
            Error::UnexpectedEnd | Error::Corrupt(_) => ErrorCode::Corrupt,
            Error::Invalid(e) => e.code(),
        }
    }
}

impl From<TError> for Error {
    fn from(e: TError) -> Self {
        Error::Invalid(e)
    }
}

impl fmt::Display for Error {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Error::UnexpectedEnd => write!(f, "Unexpected end"),
            Error::Corrupt(msg) => write!(f, "Corrupt: {msg}"),
            Error::Invalid(e) => write!(f, "{e}"),
        }
    }
}

impl std::error::Error for Error {}

pub struct Serializer {
    data: Option<Box<[u8]>>, // None = plan mode
    idx: usize,
}

impl Serializer {
    fn plan() -> Self {
        Serializer { data: None, idx: 0 }
    }

    fn with_len(len: usize) -> Self {
        Serializer {
            data: Some(vec![0; len].into_boxed_slice()),
            idx: 0,
        }
    }

    pub fn write(&mut self, bytes: &[u8]) {
        let end = self.idx + bytes.len();
        if let Some(data) = &mut self.data {
            data[self.idx..end].copy_from_slice(bytes);
        }
        self.idx = end;
    }

    pub fn put<'b, T: Serializable<'b>>(&mut self, value: &T) {
        value.write_to(self)
    }
}

pub struct Deserializer<'a> {
    data: &'a [u8],
}

impl<'a> Deserializer<'a> {
    pub fn new(data: &'a [u8]) -> Self {
        Deserializer { data }
    }

    pub fn read(&mut self, n: usize) -> Result<&'a [u8], Error> {
        let (head, tail) = self.data.split_at_checked(n).ok_or(UnexpectedEnd)?;
        self.data = tail;
        Ok(head)
    }

    pub fn get<T: Serializable<'a>>(&mut self) -> Result<T, Error> {
        T::read_from(self)
    }
}

pub trait Serializable<'buffer>: Sized {
    fn write_to(&self, s: &mut Serializer);
    fn read_from(d: &mut Deserializer<'buffer>) -> Result<Self, Error>;

    /// Number of bytes [`Serializable::serialize`] produces
    fn serial_size(&self) -> usize {
        let mut plan = Serializer::plan();
        self.write_to(&mut plan);
        plan.idx
    }

    fn serialize(&self) -> Box<[u8]> {
        // pass 1: count
        let len = self.serial_size();

        // pass 2: one allocation, then fill it
        let mut s = Serializer::with_len(len);
        self.write_to(&mut s);
        assert_eq!(s.idx, len, "passes disagree");
        s.data.unwrap()
    }
}

macro_rules! impl_num {
    ($($t:ty),*) => {$(
        impl<'a> Serializable<'a> for $t {
            fn write_to(&self, s: &mut Serializer) {
                s.write(&self.to_le_bytes());
            }
            fn read_from(d: &mut Deserializer) -> Result<Self, Error> {
                let bytes = d.read(std::mem::size_of::<$t>())?;
                Ok(<$t>::from_le_bytes(bytes.try_into().unwrap()))
            }
        }
    )*};
}
impl_num!(usize, u8, u16, u32, u64, u128, i8, i16, i32, i64, i128, f32, f64);

/// KLEN KEY: a u16 byte length, then the UTF-8 bytes. Borrows from the buffer.
impl<'a> Serializable<'a> for &'a str {
    fn write_to(&self, s: &mut Serializer) {
        let len = u16::try_from(self.len()).expect("string longer than u16::MAX bytes");
        s.put(&len);
        s.write(self.as_bytes());
    }

    fn read_from(d: &mut Deserializer<'a>) -> Result<Self, Error> {
        let len: u16 = d.get()?;
        let bytes = d.read(len as usize)?;
        std::str::from_utf8(bytes).map_err(|_| Error::Corrupt("String is not valid UTF-8".into()))
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn num_roundtrip() {
        let bytes = 0x1234u16.serialize();
        assert_eq!(&*bytes, &[0x34, 0x12]);
        assert_eq!(Deserializer::new(&bytes).get::<u16>().unwrap(), 0x1234);
        assert_eq!(0x1234u16.serial_size(), 2);
    }

    #[test]
    fn str_roundtrip() {
        let bytes = "abc".serialize();
        assert_eq!(&*bytes, &[3, 0, b'a', b'b', b'c']);
        assert_eq!(Deserializer::new(&bytes).get::<&str>().unwrap(), "abc");
    }

    #[test]
    fn str_red_paths() {
        // Truncated length, truncated data, bad UTF-8
        assert_eq!(
            Deserializer::new(&[3]).get::<&str>(),
            Err(Error::UnexpectedEnd)
        );
        assert_eq!(
            Deserializer::new(&[3, 0, b'a']).get::<&str>(),
            Err(Error::UnexpectedEnd)
        );
        assert!(matches!(
            Deserializer::new(&[1, 0, 0xff]).get::<&str>(),
            Err(Error::Corrupt(_))
        ));
    }

    #[test]
    fn error_display() {
        assert_eq!(Error::UnexpectedEnd.to_string(), "Unexpected end");
        assert_eq!(Error::Corrupt("x".into()).to_string(), "Corrupt: x");
        assert_eq!(
            Error::from(TError::invalid("x")).to_string(),
            "Invalid Type: x"
        );
    }

    #[test]
    fn error_code() {
        assert_eq!(Error::UnexpectedEnd.code(), ErrorCode::Corrupt);
        assert_eq!(Error::Corrupt("x".into()).code(), ErrorCode::Corrupt);
        assert_eq!(Error::from(TError::invalid("x")).code(), ErrorCode::Interp);
        assert_eq!(Error::from(TError::overflow("x")).code(), ErrorCode::Arith);
    }
}
