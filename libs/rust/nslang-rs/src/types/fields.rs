//! Field lists shared by [`Struct`](super::strct::Struct) and
//! [`Union`](super::union::Union). Both use the same checks and the same
//! wire layout: `LEN (KLEN KEY) (TYPE) (KLEN KEY) (TYPE) ...`

use core::fmt;
use std::collections::HashSet;

use crate::serializable::{Deserializer, Error as SError, Serializer};
use crate::types::error::{Error, Result};
use crate::types::types::{NSType, Type};

pub(crate) type Fields<'a> = Box<[(&'a str, Type<'a>)]>;

/// C: struct_t_create / union_t_create. Rejects an empty field list.
pub(crate) fn create<'a>(what: &str, fields: Vec<(&'a str, Type<'a>)>) -> Result<Fields<'a>> {
    if fields.is_empty() {
        return Err(Error::invalid(format!(
            "{what}: must have greater than 0 keys"
        )));
    }
    Ok(fields.into_boxed_slice())
}

/// Checks this level only. `what` is "Struct" or "Union" for the message.
pub(crate) fn validate_shallow(what: &str, fields: &[(&str, Type)]) -> Result<()> {
    let err = |msg: &str| Err(Error::invalid(format!("{what}: {msg}")));

    if fields.is_empty() {
        return err("Keys length must be > 0");
    }
    // LEN and KLEN go on the wire as u16
    if u16::try_from(fields.len()).is_err() {
        return err("Too many keys");
    }

    let mut seen = HashSet::with_capacity(fields.len());
    for (key, _) in fields {
        if key.is_empty() {
            return err("Key length must be > 0");
        }
        if u16::try_from(key.len()).is_err() {
            return err("Key is too long");
        }
        if !seen.insert(*key) {
            return err("Duplicate keys");
        }
    }

    Ok(())
}

pub(crate) fn validate(what: &str, fields: &[(&str, Type)]) -> Result<()> {
    validate_shallow(what, fields)?;
    fields.iter().try_for_each(|(_, t)| t.validate())
}

pub(crate) fn write_to(s: &mut Serializer, fields: &[(&str, Type)]) {
    // LEN
    let len = u16::try_from(fields.len()).expect("more than u16::MAX fields");
    s.put(&len);

    // (KLEN KEY) (TYPE) ...
    for (key, t) in fields {
        s.put(key);
        s.put(t);
    }
}

pub(crate) fn read_from<'a>(
    what: &str,
    d: &mut Deserializer<'a>,
) -> std::result::Result<Fields<'a>, SError> {
    // LEN
    let len: u16 = d.get()?;

    // (KLEN KEY) (TYPE) ...
    let fields = (0..len)
        .map(|_| Ok((d.get()?, d.get()?)))
        .collect::<std::result::Result<Fields<'a>, SError>>()?;

    validate_shallow(what, &fields)?;
    Ok(fields)
}

/// `<keyword> { k0 T0, k1 T1 }`
pub(crate) fn display(
    f: &mut fmt::Formatter<'_>,
    keyword: &str,
    fields: &[(&str, Type)],
) -> fmt::Result {
    write!(f, "{keyword} {{ ")?;
    for (i, (key, t)) in fields.iter().enumerate() {
        if i > 0 {
            f.write_str(", ")?;
        }
        write!(f, "{key} {t}")?;
    }
    f.write_str(" }")
}
