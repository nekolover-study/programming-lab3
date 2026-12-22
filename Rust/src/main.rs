use lab3::{adt::*, Snapshot};
use std::hint::black_box;
use std::time::{Duration, Instant};

fn median(mut run: impl FnMut() -> Duration) -> f64 {
    let mut measurements = [run(), run(), run()];
    measurements.sort_unstable();
    measurements[1].as_secs_f64() * 1_000_000.0
}

fn fill_stack(n: i64) -> Stack<i64> {
    let mut stack = Stack::default();
    for i in 0..n {
        stack.push(i);
    }
    stack
}

fn main() -> std::io::Result<()> {
    for n in [1000i64, 10000, 50000] {
        let arr = median(|| {
            let start = Instant::now();
            let mut a = Array::default();
            for i in 0..n {
                a.push(i);
            }
            black_box(a.slice().last());
            drop(a);
            start.elapsed()
        });
        let push = median(|| {
            let start = Instant::now();
            let s = fill_stack(n);
            black_box(s.front());
            drop(s);
            start.elapsed()
        });
        let pop = median(|| {
            let mut s = fill_stack(n);
            let start = Instant::now();
            let mut sum = 0;
            while let Some(x) = s.pop() {
                sum += x;
            }
            assert_eq!(black_box(sum), n * (n - 1) / 2);
            start.elapsed()
        });
        println!("{n} {arr:.3} {push:.3} {pop:.3} us");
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
