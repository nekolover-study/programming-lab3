// Десятичные ключи разбиваются слева направо на группы по три цифры.
pub fn fold(k: &str) -> usize {
    if !k.is_empty() && k.bytes().all(|c| c.is_ascii_digit()) {
        k.as_bytes()
            .chunks(3)
            .map(|p| p.iter().fold(0, |v, b| 10 * v + (b - b'0') as usize))
            .sum()
    } else {
        k.bytes()
            .fold(0usize, |x, b| x.wrapping_mul(131).wrapping_add(b as usize))
    }
}
pub struct Chain {
    bins: Vec<Vec<(String, i64)>>,
    n: usize,
}
impl Default for Chain {
    fn default() -> Self {
        Self {
            bins: vec![vec![]; 16],
            n: 0,
        }
    }
}
impl Chain {
    pub fn get(&self, k: &str) -> Option<i64> {
        self.bins[fold(k) % self.bins.len()]
            .iter()
            .find(|e| e.0 == k)
            .map(|e| e.1)
    }
    pub fn put(&mut self, k: String, v: i64) {
        let i = fold(&k) % self.bins.len();
        if let Some(e) = self.bins[i].iter_mut().find(|e| e.0 == k) {
            e.1 = v;
            return;
        }
        self.bins[i].push((k, v));
        self.n += 1;
        if self.n > self.bins.len() {
            let size = self.bins.len() * 2;
            let old = std::mem::replace(&mut self.bins, vec![vec![]; size]);
            self.n = 0;
            for (k, v) in old.into_iter().flatten() {
                self.put(k, v)
            }
        }
    }
    pub fn del(&mut self, k: &str) -> bool {
        let i = fold(k) % self.bins.len();
        if let Some(j) = self.bins[i].iter().position(|e| e.0 == k) {
            self.bins[i].swap_remove(j);
            self.n -= 1;
            true
        } else {
            false
        }
    }
    pub fn keys(&self) -> impl Iterator<Item = &str> {
        self.bins.iter().flatten().map(|e| e.0.as_str())
    }
}
type Cell = Option<(String, i64)>;
pub struct Cuckoo {
    cells: Vec<Cell>,
    n: usize,
    seed: u64,
}
impl Default for Cuckoo {
    fn default() -> Self {
        Self {
            cells: vec![None; 32],
            n: 0,
            seed: 1,
        }
    }
}
impl Cuckoo {
    fn pos(&self, k: &str, side: usize) -> usize {
        use std::hash::{Hash, Hasher};
        let mut h = std::collections::hash_map::DefaultHasher::new();
        (self.seed, side, k).hash(&mut h);
        let m = self.cells.len() / 2;
        side * m + h.finish() as usize % m
    }
    fn locate(&self, k: &str) -> Option<usize> {
        (0..2)
            .map(|s| self.pos(k, s))
            .find(|&i| self.cells[i].as_ref().is_some_and(|e| e.0 == k))
    }
    pub fn get(&self, k: &str) -> Option<i64> {
        Some(self.cells[self.locate(k)?].as_ref()?.1)
    }
    pub fn del(&mut self, k: &str) -> bool {
        if let Some(i) = self.locate(k) {
            self.cells[i] = None;
            self.n -= 1;
            true
        } else {
            false
        }
    }
    pub fn put(&mut self, k: String, v: i64) {
        if let Some(i) = self.locate(&k) {
            self.cells[i] = Some((k, v));
            return;
        }
        let mut item = (k, v);
        if self.n * 5 < self.cells.len() * 2 {
            for j in 0..64 {
                let i = self.pos(&item.0, j % 2);
                match self.cells[i].replace(item) {
                    Some(old) => item = old,
                    None => {
                        self.n += 1;
                        return;
                    }
                }
            }
        }
        // При цикле возвращаем в новую таблицу и последний вытесненный ключ.
        let size = self.cells.len() * 2;
        let old = std::mem::replace(&mut self.cells, vec![None; size]);
        self.n = 0;
        self.seed += 1;
        for (key, value) in old.into_iter().flatten() {
            self.put(key, value)
        }
        self.put(item.0, item.1)
    }
}
