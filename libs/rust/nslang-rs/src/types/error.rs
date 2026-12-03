use std::fmt;

use common_rs::error::ErrorCode;

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum Error {
    /// The type breaks a rule (C: `ERR_INTERP`)
    InvalidType(String),
    /// A size does not fit its integer (C: `ERR_ARITH`)
    Overflow(String),
}

impl Error {
    pub(crate) fn invalid(msg: impl Into<String>) -> Self {
        Error::InvalidType(msg.into())
    }

    pub(crate) fn overflow(msg: impl Into<String>) -> Self {
        Error::Overflow(msg.into())
    }

    /// The matching C error code
    pub fn code(&self) -> ErrorCode {
        match self {
            Error::InvalidType(_) => ErrorCode::Interp,
            Error::Overflow(_) => ErrorCode::Arith,
        }
    }
}

impl fmt::Display for Error {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Error::InvalidType(msg) => write!(f, "Invalid Type: {msg}"),
            Error::Overflow(msg) => write!(f, "Overflow: {msg}"),
        }
    }
}

impl std::error::Error for Error {}

pub type Result<T> = std::result::Result<T, Error>;

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn code() {
        assert_eq!(Error::invalid("x").code(), ErrorCode::Interp);
        assert_eq!(Error::overflow("x").code(), ErrorCode::Arith);
    }

    #[test]
    fn display() {
        assert_eq!(Error::invalid("x").to_string(), "Invalid Type: x");
        assert_eq!(Error::overflow("x").to_string(), "Overflow: x");
    }
}
