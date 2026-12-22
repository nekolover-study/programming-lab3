use lab3::{adt::*, Snapshot};
use std::time::Instant;
fn main() -> std::io::Result<()> {
    for n in [1000i64, 10000, 50000] {
        let t = Instant::now();
        let mut a = Array::default();
        for i in 0..n {
            a.push(i)
        }
        let arr = t.elapsed();
        let t = Instant::now();
        let mut s = Stack::default();
        for i in 0..n {
            s.push(i)
        }
        let stack = t.elapsed();
        let t = Instant::now();
        let mut sum = 0;
        while let Some(x) = s.pop() {
            sum += x
        }
        println!(
            "{n} {} {} {} us {}",
            arr.as_micros(),
            stack.as_micros(),
            t.elapsed().as_micros(),
            sum + a.slice().last().unwrap()
        );
    }
    let mut db = Snapshot::default();
    db.a.push("Пример".into());
    db.put("key", 10);
    for (path, bin) in [("rust.bin", true), ("rust.txt", false)] {
        db.save(std::fs::File::create(path)?, bin)?;
        let copy = Snapshot::load(std::fs::File::open(path)?, bin)?;
        assert_eq!(copy.lookup("key"), Some(10));
    }
    Ok(())
}
