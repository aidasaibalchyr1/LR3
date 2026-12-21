use crate::serialization::{TextReader, TextWriter};
use std::io::Result;
use std::mem::swap;
#[derive(Clone)]
struct CuckooCell {
    key: String,
    value: String,
}

pub struct CuckooTable {
    first: Box<[Option<CuckooCell>]>,
    second: Box<[Option<CuckooCell>]>,
    capacity: usize,
    size: usize,
    seed: u32,
}

impl CuckooTable {
    pub fn new(capacity: usize) -> Self {
        let capacity = capacity.max(1);

        Self {
            first: empty_slots(capacity),
            second: empty_slots(capacity),
            capacity,
            size: 0,
            seed: 1,
        }
    }

    fn hash_first(&self, key: &str) -> usize {
        let mut hash = self.seed;

        for byte in key.bytes() {
            hash = hash.wrapping_mul(31).wrapping_add(u32::from(byte));
        }
        hash ^= hash >> 16;

        hash as usize % self.capacity
    }

    fn hash_second(&self, key: &str) -> usize {
        let mut hash = self.seed.wrapping_add(17);

        for byte in key.bytes() {
            hash = hash.wrapping_mul(37).wrapping_add(u32::from(byte));
        }
        hash ^= hash >> 13;

        hash as usize % self.capacity
    }

    pub fn len(&self) -> usize {
        self.size
    }

    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    pub fn capacity(&self) -> usize {
        self.capacity
    }

    pub fn get(&self, key: &str) -> Option<&str> {
        let first_index = self.hash_first(key);
        let second_index = self.hash_second(key);

        if let Some(cell) = &self.first[first_index] {
            if cell.key == key {
                return Some(cell.value.as_str());
            }
        }

        if let Some(cell) = &self.second[second_index] {
            if cell.key == key {
                return Some(cell.value.as_str());
            }
        }

        None
    }

    pub fn contains(&self, key: &str) -> bool {
        self.get(key).is_some()
    }

    fn update_value(&mut self, key: &str, value: &str) -> bool {
        let first_index = self.hash_first(key);
        let second_index = self.hash_second(key);

        if let Some(cell) = &mut self.first[first_index] {
            if cell.key == key {
                cell.value = value.to_string();
                return true;
            }
        }

        if let Some(cell) = &mut self.second[second_index] {
            if cell.key == key {
                cell.value = value.to_string();
                return true;
            }
        }

        false
    }

    fn place_value(&mut self, entry: CuckooCell) -> bool {
        let mut entry = Some(entry);
        let mut visited = [(false, 0); 100];
        for (attempt, position) in visited.iter_mut().enumerate() {
            let key = &entry.as_ref().unwrap().key;
            let use_first = attempt % 2 == 0;
            let index = if use_first {
                self.hash_first(key)
            } else {
                self.hash_second(key)
            };
            let cell = if use_first {
                &mut self.first[index]
            } else {
                &mut self.second[index]
            };
            *position = (use_first, index);
            swap(cell, &mut entry);
            if entry.is_none() {
                return true;
            }
        }
        for (use_first, index) in visited.into_iter().rev() {
            let cell = if use_first {
                &mut self.first[index]
            } else {
                &mut self.second[index]
            };
            swap(cell, &mut entry);
        }
        false
    }

    fn transfer_entries(&self, target: &mut Self) -> bool {
        for cell in self.first.iter().chain(self.second.iter()).flatten() {
            if !target.place_value(cell.clone()) {
                return false;
            }
        }
        true
    }

    fn rehash(&mut self, entry: CuckooCell) {
        let mut capacity = self.capacity * 2;
        let mut seed = self.seed.wrapping_add(1);
        loop {
            let mut replacement = Self::new(capacity);
            replacement.seed = seed;
            if self.transfer_entries(&mut replacement) && replacement.place_value(entry.clone()) {
                replacement.size = self.size;
                *self = replacement;
                return;
            }
            capacity *= 2;
            seed = seed.wrapping_add(1);
        }
    }

    pub fn add(&mut self, key: &str, value: &str) {
        if self.update_value(key, value) {
            return;
        }
        let entry = CuckooCell {
            key: key.to_string(),
            value: value.to_string(),
        };
        if self.size == self.capacity || !self.place_value(entry.clone()) {
            self.rehash(entry);
        }
        self.size += 1;
    }

    pub fn remove(&mut self, key: &str) -> bool {
        let first_index = self.hash_first(key);
        let second_index = self.hash_second(key);

        if let Some(cell) = &self.first[first_index] {
            if cell.key == key {
                self.first[first_index] = None;
                self.size -= 1;
                return true;
            }
        }

        if let Some(cell) = &self.second[second_index] {
            if cell.key == key {
                self.second[second_index] = None;
                self.size -= 1;
                return true;
            }
        }

        false
    }
}
impl CuckooTable {
    pub fn save_to_text(&self, path: &str) -> Result<()> {
        let mut file = TextWriter::new(path, "CuckooTable", self.size)?;
        for cell in self.first.iter().chain(self.second.iter()).flatten() {
            file.write(&cell.key)?;
            file.write(&cell.value)?;
        }
        file.finish()
    }

    pub fn load_from_text(&mut self, path: &str) -> Result<()> {
        let mut file = TextReader::new(path, "CuckooTable")?;
        let mut replacement = Self::new(self.capacity());
        for _ in 0..file.size() {
            let key = file.read()?;
            let value = file.read()?;
            replacement.add(&key, &value);
        }
        file.finish()?;
        *self = replacement;
        Ok(())
    }
}

fn empty_slots(size: usize) -> Box<[Option<CuckooCell>]> {
    let mut slots = Box::<[Option<CuckooCell>]>::new_uninit_slice(size);
    for slot in &mut slots {
        slot.write(None);
    }
    unsafe { slots.assume_init() }
}
