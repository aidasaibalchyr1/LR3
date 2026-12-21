use crate::serialization::{TextReader, TextWriter};
use crate::stack::Stack;
use std::io::Result;
pub struct Queue {
    front: Stack,
    back: Stack,
    len: usize,
}
impl Queue {
    pub fn new() -> Self {
        Queue {
            front: Stack::new(),
            back: Stack::new(),
            len: 0,
        }
    }
    pub fn push_back(&mut self, val: String) {
        self.back.push(val);
        self.len += 1;
    }
    pub fn pop_front(&mut self) -> Option<String> {
        if self.front.is_empty() {
            while let Some(v) = self.back.pop() {
                self.front.push(v);
            }
        }

        let r = self.front.pop();
        if r.is_some() {
            self.len -= 1;
        }
        r
    }
    pub fn front(&self) -> Option<&String> {
        self.front.peek().or_else(|| {
            let mut last = None;
            for value in self.back.iter() {
                last = Some(value);
            }
            last
        })
    }
    pub fn len(&self) -> usize {
        self.len
    }
    pub fn is_empty(&self) -> bool {
        self.len == 0
    }
}

impl Default for Queue {
    fn default() -> Self {
        Self::new()
    }
}

impl Queue {
    pub fn clear(&mut self) {
        self.front.clear();
        self.back.clear();
        self.len = 0;
    }
}

impl Queue {
    pub fn save_to_text(&self, path: &str) -> Result<()> {
        let mut file = TextWriter::new(path, "Queue", self.len)?;
        for value in self.front.iter() {
            file.write(value)?;
        }
        self.back.try_reverse_each(&mut |value| file.write(value))?;
        file.finish()
    }

    pub fn load_from_text(&mut self, path: &str) -> Result<()> {
        let mut file = TextReader::new(path, "Queue")?;
        let mut replacement = Self::new();
        for _ in 0..file.size() {
            replacement.push_back(file.read()?);
        }
        file.finish()?;
        *self = replacement;
        Ok(())
    }
}
