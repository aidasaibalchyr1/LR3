use crate::serialization::{TextReader, TextWriter};
use std::io::Result;

struct TreeNode {
    value: String,
    left: Option<Box<TreeNode>>,
    right: Option<Box<TreeNode>>,
}

#[derive(Default)]
pub struct CompleteTree {
    root: Option<Box<TreeNode>>,
    size: usize,
}

impl CompleteTree {
    pub fn new() -> Self {
        Self::default()
    }

    fn highest_bit(index: usize) -> usize {
        let mut bit = 1;
        while bit <= index / 2 {
            bit *= 2;
        }
        bit
    }

    fn node_at(&self, index: usize) -> Option<&TreeNode> {
        let mut link = &self.root;
        let mut bit = Self::highest_bit(index) / 2;
        while bit > 0 {
            let node = link.as_ref()?;
            if index & bit == 0 {
                link = &node.left;
            } else {
                link = &node.right;
            }
            bit /= 2;
        }
        link.as_deref()
    }

    pub fn insert(&mut self, value: String) {
        let index = self.size + 1;
        let mut link = &mut self.root;
        let mut bit = Self::highest_bit(index) / 2;
        while bit > 0 {
            let node = link.as_mut().expect("Родитель существует");
            if index & bit == 0 {
                link = &mut node.left;
            } else {
                link = &mut node.right;
            }
            bit /= 2;
        }
        *link = Some(Box::new(TreeNode {
            value,
            left: None,
            right: None,
        }));
        self.size += 1;
    }

    fn find_node(link: &Option<Box<TreeNode>>, value: &str) -> bool {
        if let Some(node) = link {
            return node.value == value
                || Self::find_node(&node.left, value)
                || Self::find_node(&node.right, value);
        }
        false
    }

    pub fn find(&self, value: &str) -> bool {
        Self::find_node(&self.root, value)
    }

    fn check_node(&self, link: &Option<Box<TreeNode>>, index: usize) -> bool {
        if let Some(node) = link {
            return index <= self.size
                && self.check_node(&node.left, index * 2)
                && self.check_node(&node.right, index * 2 + 1);
        }
        index > self.size
    }

    pub fn is_complete(&self) -> bool {
        self.check_node(&self.root, 1)
    }

    pub fn len(&self) -> usize {
        self.size
    }

    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    pub fn clear(&mut self) {
        self.root = None;
        self.size = 0;
    }

    pub fn print(&self) {
        if self.is_empty() {
            println!("[]");
            return;
        }
        for index in 1..=self.size {
            let node = self.node_at(index).expect("Узел существует");
            print!("{} ", node.value);
            if (index + 1).is_power_of_two() || index == self.size {
                println!();
            }
        }
    }

    pub fn save_to_text(&self, path: &str) -> Result<()> {
        let mut file = TextWriter::new(path, "CompleteTree", self.size)?;
        for index in 1..=self.size {
            let node = self.node_at(index).expect("Узел существует");
            file.write(&node.value)?;
        }
        file.finish()
    }

    pub fn load_from_text(&mut self, path: &str) -> Result<()> {
        let mut file = TextReader::new(path, "CompleteTree")?;
        let mut replacement = Self::new();
        for _ in 0..file.size() {
            replacement.insert(file.read()?);
        }
        file.finish()?;
        *self = replacement;
        Ok(())
    }
}
