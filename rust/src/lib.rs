pub mod adt;
pub mod hash;
use adt::*;
use hash::*;
use std::io::{self, Error, ErrorKind, Read, Write};
fn invalid() -> Error {
    Error::new(ErrorKind::InvalidData, "bad record")
}
#[derive(Default)]
pub struct Snapshot {
    pub a: Array<String>,
    pub f: List<String, false>,
    pub l: List<String, true>,
    pub s: Stack<String>,
    pub q: Queue<String>,
    pub t: CompleteTree<String>,
    h: Chain,
    c: Cuckoo,
}
impl Snapshot {
    pub fn put(&mut self, k: &str, v: i64) {
        self.h.put(k.into(), v);
        self.c.put(k.into(), v)
    }
    pub fn lookup(&self, k: &str) -> Option<i64> {
        self.c.get(k)
    }
    fn fields(&self) -> Vec<String> {
        let mut out = vec![];
        let mut append = |tag: &str, x: &String| {
            out.push(tag.into());
            out.push(x.clone());
        };
        for x in self.a.slice() {
            append("M", x)
        }
        for x in self.f.iter() {
            append("F", x)
        }
        for x in self.l.iter() {
            append("L", x)
        }
        for x in self.s.iter().collect::<Vec<_>>().into_iter().rev() {
            append("S", x)
        }
        for x in self.q.iter() {
            append("Q", x)
        }
        for x in self.t.iter() {
            append("T", x)
        }
        let mut keys: Vec<_> = self.h.keys().collect();
        keys.sort();
        for k in keys {
            out.extend(["H".into(), k.into(), self.h.get(k).unwrap().to_string()])
        }
        out
    }
    pub fn save(&self, mut writer: impl Write, binary: bool) -> io::Result<()> {
        for field in self.fields() {
            if binary {
                writer.write_all(&(field.len() as u64).to_le_bytes())?;
                writer.write_all(field.as_bytes())?
            } else {
                writeln!(
                    writer,
                    "{}",
                    field
                        .replace('%', "%25")
                        .replace('\r', "%0D")
                        .replace('\n', "%0A")
                )?
            }
        }
        writer.flush()
    }
    pub fn load(mut reader: impl Read, binary: bool) -> io::Result<Self> {
        let mut data = vec![];
        reader.read_to_end(&mut data)?;
        let mut fields = Vec::<String>::new();
        if binary {
            let mut buf = &data[..];
            while !buf.is_empty() {
                let mut size = [0; 8];
                buf.read_exact(&mut size)?;
                let n = u64::from_le_bytes(size) as usize;
                if n > buf.len() {
                    return Err(invalid());
                }
                fields.push(
                    std::str::from_utf8(&buf[..n])
                        .map_err(|_| invalid())?
                        .to_string(),
                );
                buf = &buf[n..];
            }
        } else {
            for line in std::str::from_utf8(&data).map_err(|_| invalid())?.lines() {
                fields.push(
                    line.replace("%0A", "\n")
                        .replace("%0D", "\r")
                        .replace("%25", "%"),
                )
            }
        }
        let mut db = Self::default();
        let mut it = fields.into_iter();
        while let Some(tag) = it.next() {
            let x = it.next().ok_or_else(invalid)?;
            match tag.as_str() {
                "M" => db.a.push(x),
                "F" => db.f.push(x),
                "L" => db.l.push(x),
                "S" => db.s.push(x),
                "Q" => db.q.push(x),
                "T" => db.t.insert(x),
                "H" => db.put(
                    &x,
                    it.next()
                        .ok_or_else(invalid)?
                        .parse()
                        .map_err(|_| invalid())?,
                ),
                _ => return Err(invalid()),
            }
        }
        Ok(db)
    }
}
#[cfg(test)]
mod tests;
