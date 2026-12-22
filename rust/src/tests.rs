use super::*;
#[test]
fn array() {
    let mut a = Array::default();
    a.push(3);
    a.insert(0, 5).unwrap();
    a.sort();
    assert_eq!(a.erase(1), Some(5));
    assert_eq!(a.erase(2), None);
    assert_eq!(a.insert(9, 1), None);
    assert_eq!(a.at(0), Some(&mut 3));
}
fn links<const D: bool>() {
    let mut a = List::<i32, D>::default();
    a.push(2);
    a.relative(&2, false, 1).unwrap();
    a.relative(&2, true, 4).unwrap();
    a.insert(2, 3).unwrap();
    assert_eq!(a.at(3), Some(&mut 4));
    assert_eq!(a.at(1), Some(&mut 2));
    assert_eq!(a.remove(&2, 1), Some(3));
    assert_eq!(a.remove(&2, -1), Some(1));
    assert_eq!(a.remove(&4, 0), Some(4));
    assert_eq!(a.erase(0), Some(2));
    assert_eq!(a.erase(0), None);
    assert_eq!(a.insert(2, 0), None);
    a.push(1);
    assert_eq!(a.find(&1), Some(0));
}
#[test]
fn single() {
    links::<false>()
}
#[test]
fn double() {
    links::<true>()
}
#[test]
fn buffers() {
    let mut s = Stack::default();
    let mut q = Queue::default();
    for i in 0..4 {
        s.push(i);
        q.push(i)
    }
    assert_eq!(s.front(), Some(&3));
    assert_eq!(q.front(), Some(&0));
    assert_eq!(s.pop(), Some(3));
    assert_eq!(q.pop(), Some(0));
}
#[test]
fn tree() {
    let mut t = CompleteTree::default();
    assert!(t.complete());
    for i in 0..33 {
        t.insert(i);
        assert!(t.complete())
    }
    assert!(t.contains(&17));
    assert!(!t.contains(&-1))
}
macro_rules! table {
    ($ty:ty) => {{
        let mut h = <$ty>::default();
        for i in 0..1000 {
            h.put(i.to_string(), i)
        }
        for i in 0..1000 {
            assert_eq!(h.get(&i.to_string()), Some(i))
        }
        h.put("abc".into(), 1);
        h.put("abc".into(), 2);
        assert_eq!(h.get("abc"), Some(2));
        assert!(h.del("abc"));
        assert!(!h.del("abc"));
        assert_eq!(h.get("abc"), None);
    }};
}
#[test]
fn chains() {
    table!(Chain);
    assert_eq!(fold("523456795"), 1774)
}
#[test]
fn cuckoo() {
    table!(Cuckoo)
}
#[test]
fn roundtrip() {
    let mut db = Snapshot::default();
    for x in ["a b", "c\"d", "line\n2", "%0A", ""] {
        db.a.push(x.into());
        db.f.push(x.into());
        db.l.push(x.into());
        db.s.push(x.into());
        db.q.push(x.into());
        db.t.insert(x.into());
        db.put(x, -1);
    }
    for bin in [false, true] {
        let mut buf = vec![];
        db.save(&mut buf, bin).unwrap();
        let copy = Snapshot::load(&buf[..], bin).unwrap();
        assert_eq!(copy.fields(), db.fields());
        assert_eq!(copy.lookup("a b"), Some(-1));
    }
}
#[test]
fn errors() {
    for bin in [false, true] {
        assert!(Snapshot::load(&b"bad\nx\n"[..], bin).is_err())
    }
    assert!(Snapshot::load(&9u64.to_le_bytes()[..], true).is_err())
}
