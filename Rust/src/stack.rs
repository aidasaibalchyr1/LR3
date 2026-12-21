use crate::serialization::{TextReader, TextWriter};
use std::io::Result;
use std::iter::from_fn;
struct StackNode {
    data: String,
    next: Option<Box<StackNode>>,
}

pub struct Stack {
    top: Option<Box<StackNode>>,
    len: usize,
}

impl Stack {
    pub fn new() -> Self {
        Stack { top: None, len: 0 }
    }
    pub fn push(&mut self, val: String) {
        self.top = Some(Box::new(StackNode {
            data: val,
            next: self.top.take(),
        }));
        self.len += 1;
    }
    pub fn pop(&mut self) -> Option<String> {
        self.top.take().map(|node| {
            self.top = node.next;
            self.len -= 1;

            node.data
        })
    }
    pub fn peek(&self) -> Option<&String> {
        self.top.as_ref().map(|n| &n.data)
    }
    pub fn len(&self) -> usize {
        self.len
    }
    pub fn is_empty(&self) -> bool {
        self.len == 0
    }
    pub fn print(&self) {
        print!("[");
        let mut cur = &self.top;
        while let Some(node) = cur {
            print!("{} ", node.data);
            cur = &node.next;
        }
        println!("]");
    }
}

impl Default for Stack {
    fn default() -> Self {
        Self::new()
    }
}

impl Stack {
    pub fn clear(&mut self) {
        while self.pop().is_some() {}
    }
}

impl Drop for Stack {
    fn drop(&mut self) {
        self.clear();
    }
}

impl Stack {
    pub(crate) fn iter(&self) -> impl Iterator<Item = &String> {
        let mut current = self.top.as_deref();
        from_fn(move || {
            let node = current?;
            current = node.next.as_deref();
            Some(&node.data)
        })
    }

    pub(crate) fn try_reverse_each(
        &self,
        write: &mut dyn FnMut(&String) -> Result<()>,
    ) -> Result<()> {
        let mut reversed = Stack::new();
        for value in self.iter() {
            reversed.push(value.clone());
        }
        for value in reversed.iter() {
            write(value)?;
        }
        Ok(())
    }
}

impl Stack {
    pub fn save_to_text(&self, path: &str) -> Result<()> {
        let mut file = TextWriter::new(path, "Stack", self.len)?;
        self.try_reverse_each(&mut |value| file.write(value))?;
        file.finish()
    }

    pub fn load_from_text(&mut self, path: &str) -> Result<()> {
        let mut file = TextReader::new(path, "Stack")?;
        let mut replacement = Self::new();
        for _ in 0..file.size() {
            replacement.push(file.read()?);
        }
        file.finish()?;
        *self = replacement;
        Ok(())
    }
}
