use crate::serialization::{TextReader, TextWriter};
use std::io::Result;

pub struct Array {
    data: Box<[Option<String>]>,
    size: usize,
}

impl Array {
    pub fn new() -> Self {
        Self::with_capacity(2)
    }

    pub fn with_capacity(capacity: usize) -> Self {
        Self {
            data: empty_slots(capacity),
            size: 0,
        }
    }

    fn grow(&mut self) {
        let mut new_data = empty_slots((self.capacity() * 2).max(2));
        for (index, slot) in new_data.iter_mut().take(self.size).enumerate() {
            *slot = self.data[index].take();
        }
        self.data = new_data;
    }

    pub fn push(&mut self, val: String) {
        self.insert(self.size, val);
    }

    pub fn insert(&mut self, index: usize, val: String) {
        if index > self.size {
            return;
        }
        if self.size == self.capacity() {
            self.grow();
        }
        for i in (index..self.size).rev() {
            self.data[i + 1] = self.data[i].take();
        }
        self.data[index] = Some(val);
        self.size += 1;
    }

    pub fn get(&self, index: usize) -> Option<&String> {
        self.data.get(index)?.as_ref()
    }

    pub fn get_mut(&mut self, index: usize) -> Option<&mut String> {
        self.data.get_mut(index)?.as_mut()
    }

    pub fn remove(&mut self, index: usize) -> Option<String> {
        if index >= self.size {
            return None;
        }
        let removed = self.data[index].take();
        self.size -= 1;
        for i in index..self.size {
            self.data[i] = self.data[i + 1].take();
        }
        removed
    }

    pub fn pop(&mut self) -> Option<String> {
        self.remove(self.size.checked_sub(1)?)
    }

    pub fn len(&self) -> usize {
        self.size
    }

    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    pub fn capacity(&self) -> usize {
        self.data.len()
    }

    pub fn clear(&mut self) {
        while self.pop().is_some() {}
    }

    pub fn print(&self) {
        print!("[ ");
        for value in self.data[..self.size].iter().flatten() {
            print!("{value} ");
        }
        println!("]");
    }
}

impl Default for Array {
    fn default() -> Self {
        Self::new()
    }
}

impl Array {
    pub fn save_to_text(&self, path: &str) -> Result<()> {
        let mut file = TextWriter::new(path, "Array", self.size)?;
        for value in self.data[..self.size].iter().flatten() {
            file.write(value)?;
        }
        file.finish()
    }

    pub fn load_from_text(&mut self, path: &str) -> Result<()> {
        let mut file = TextReader::new(path, "Array")?;
        let mut replacement = Self::new();
        for _ in 0..file.size() {
            replacement.push(file.read()?);
        }
        file.finish()?;
        *self = replacement;
        Ok(())
    }
}

fn empty_slots(size: usize) -> Box<[Option<String>]> {
    let mut slots = Box::<[Option<String>]>::new_uninit_slice(size);
    for slot in &mut slots {
        slot.write(None);
    }
    unsafe { slots.assume_init() }
}
