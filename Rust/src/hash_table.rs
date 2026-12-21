use crate::serialization::{TextReader, TextWriter};
use std::io::Result;
use std::iter::from_fn;
struct HashNode {
    key: String,
    value: String,
    next: Option<Box<HashNode>>,
}

pub struct HashTable {
    buckets: Box<[Option<Box<HashNode>>]>,
    size: usize,
}

impl HashTable {
    pub fn new(capacity: usize) -> Self {
        let capacity = capacity.max(1);

        Self {
            buckets: empty_slots(capacity),
            size: 0,
        }
    }

    fn hash(key: &str, capacity: usize) -> usize {
        let mut hash = 0u32;

        for byte in key.bytes() {
            hash = hash.wrapping_mul(31).wrapping_add(u32::from(byte));
        }

        hash as usize % capacity
    }

    pub fn len(&self) -> usize {
        self.size
    }

    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    pub fn capacity(&self) -> usize {
        self.buckets.len()
    }

    pub fn contains(&self, key: &str) -> bool {
        self.get(key).is_some()
    }

    pub fn get(&self, key: &str) -> Option<&str> {
        let index = Self::hash(key, self.capacity());
        let mut current = self.buckets[index].as_deref();

        while let Some(node) = current {
            if node.key == key {
                return Some(node.value.as_str());
            }

            current = node.next.as_deref();
        }

        None
    }

    pub fn add(&mut self, key: &str, value: &str) {
        let index = Self::hash(key, self.capacity());
        let mut current = self.buckets[index].as_deref_mut();

        while let Some(node) = current {
            if node.key == key {
                node.value = value.to_string();
                return;
            }

            current = node.next.as_deref_mut();
        }

        let new_node = HashNode {
            key: key.to_string(),
            value: value.to_string(),
            next: self.buckets[index].take(),
        };

        self.buckets[index] = Some(Box::new(new_node));
        self.size += 1;

        let load_factor = self.size as f64 / self.capacity() as f64;

        if load_factor >= 0.9 {
            self.rehash();
        }
    }

    pub fn remove(&mut self, key: &str) -> bool {
        let index = Self::hash(key, self.capacity());
        let mut current = &mut self.buckets[index];

        while current.is_some() {
            if current.as_ref().unwrap().key == key {
                let mut removed = current.take().unwrap();
                *current = removed.next.take();
                self.size -= 1;
                return true;
            }
            current = &mut current.as_mut().unwrap().next;
        }
        false
    }

    pub fn rehash(&mut self) {
        let new_capacity = self.capacity() * 2;

        let mut new_buckets: Box<[Option<Box<HashNode>>]> = empty_slots(new_capacity);

        for bucket in &mut self.buckets {
            let mut current = bucket.take();

            while let Some(mut node) = current {
                current = node.next.take();

                let index = Self::hash(&node.key, new_capacity);

                node.next = new_buckets[index].take();
                new_buckets[index] = Some(node);
            }
        }

        self.buckets = new_buckets;
    }

    pub fn keys(&self) -> impl Iterator<Item = &str> {
        self.buckets.iter().flat_map(|bucket| {
            let mut current = bucket.as_deref();

            from_fn(move || {
                let node = current?;
                current = node.next.as_deref();

                Some(node.key.as_str())
            })
        })
    }

    pub fn print(&self) {
        for (i, bucket) in self.buckets.iter().enumerate() {
            print!("{}: ", i);

            let mut current = bucket.as_deref();

            while let Some(node) = current {
                print!("[{}: {}] -> ", node.key, node.value);

                current = node.next.as_deref();
            }

            println!("NULL");
        }
    }
}

impl Drop for HashTable {
    fn drop(&mut self) {
        for bucket in &mut self.buckets {
            while let Some(mut node) = bucket.take() {
                *bucket = node.next.take();
            }
        }
    }
}
impl HashTable {
    pub fn save_to_text(&self, path: &str) -> Result<()> {
        let mut file = TextWriter::new(path, "HashTable", self.size)?;
        for bucket in &self.buckets {
            let mut current = bucket.as_deref();
            while let Some(node) = current {
                file.write(&node.key)?;
                file.write(&node.value)?;
                current = node.next.as_deref();
            }
        }
        file.finish()
    }

    pub fn load_from_text(&mut self, path: &str) -> Result<()> {
        let mut file = TextReader::new(path, "HashTable")?;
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

fn empty_slots(size: usize) -> Box<[Option<Box<HashNode>>]> {
    let mut slots = Box::<[Option<Box<HashNode>>]>::new_uninit_slice(size);
    for slot in &mut slots {
        slot.write(None);
    }
    unsafe { slots.assume_init() }
}
