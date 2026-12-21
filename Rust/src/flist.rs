use crate::serialization::{TextReader, TextWriter};
use std::io::Result;
struct SNode {
    data: String,
    next: Option<Box<SNode>>,
}
pub struct SingleList {
    head: Option<Box<SNode>>,
    len: usize,
}
impl SingleList {
    pub fn new() -> Self {
        SingleList { head: None, len: 0 }
    }
    pub fn push_front(&mut self, val: String) {
        self.head = Some(Box::new(SNode {
            data: val,
            next: self.head.take(),
        }));
        self.len += 1;
    }
    pub fn push_back(&mut self, val: String) {
        let mut cur = &mut self.head;
        while let Some(node) = cur {
            cur = &mut node.next;
        }
        *cur = Some(Box::new(SNode {
            data: val,
            next: None,
        }));
        self.len += 1;
    }
    pub fn pop_front(&mut self) -> Option<String> {
        self.head.take().map(|node| {
            self.head = node.next;

            self.len -= 1;
            node.data
        })
    }
    pub fn pop_back(&mut self) -> Option<String> {
        if self.head.as_ref()?.next.is_none() {
            return self.pop_front();
        }
        let mut cur = self.head.as_mut().unwrap();
        while cur.next.as_ref().unwrap().next.is_some() {
            cur = cur.next.as_mut().unwrap();
        }
        self.len -= 1;
        cur.next.take().map(|n| n.data)
    }
    pub fn insert_after(&mut self, target: &str, val: String) {
        let mut cur = &mut self.head;
        while let Some(node) = cur {
            if node.data == *target {
                let new_node = Box::new(SNode {
                    data: val,
                    next: node.next.take(),
                });
                node.next = Some(new_node);
                self.len += 1;
                return;
            }
            cur = &mut node.next;
        }
    }
    pub fn insert_before(&mut self, target: &str, val: String) {
        if let Some(ref head) = self.head {
            if head.data == *target {
                self.push_front(val);
                return;
            }
        }
        let mut cur = &mut self.head;
        while let Some(node) = cur {
            let is_target = node
                .next
                .as_ref()
                .map(|n| n.data == *target)
                .unwrap_or(false);
            if is_target {
                let new_node = Box::new(SNode {
                    data: val,
                    next: node.next.take(),
                });
                node.next = Some(new_node);
                self.len += 1;
                return;
            }
            cur = &mut node.next;
        }
    }
    pub fn remove_by_value(&mut self, val: &str) -> bool {
        if self.head.as_ref().map(|h| h.data == *val).unwrap_or(false) {
            self.pop_front();
            return true;
        }
        let mut cur = &mut self.head;
        while let Some(node) = cur {
            let is_target = node.next.as_ref().map(|n| n.data == *val).unwrap_or(false);
            if is_target {
                let mut to_delete = node.next.take().unwrap();

                node.next = to_delete.next.take();
                self.len -= 1;
                return true;
            }
            cur = &mut node.next;
        }
        false
    }
    pub fn search(&self, val: &str) -> bool {
        let mut cur = &self.head;
        while let Some(node) = cur {
            if node.data == *val {
                return true;
            }
            cur = &node.next;
        }
        false
    }
    pub fn len(&self) -> usize {
        self.len
    }
    pub fn is_empty(&self) -> bool {
        self.len == 0
    }
    pub fn print(&self) {
        print!("[");
        let mut cur = &self.head;
        while let Some(node) = cur {
            print!("{} -> ", node.data);
            cur = &node.next;
        }
        println!("NULL]");
    }
    pub fn remove_after(&mut self, target: &str) -> bool {
        let mut cur = &mut self.head;
        while let Some(node) = cur {
            if node.data == *target {
                if let Some(mut temp) = node.next.take() {
                    node.next = temp.next.take();
                    self.len -= 1;
                    return true;
                }
                return false;
            }
            cur = &mut node.next;
        }
        false
    }
    pub fn remove_before(&mut self, target: &str) -> bool {
        let mut cur = &mut self.head;
        while cur.is_some() {
            let node = cur.as_ref().unwrap();
            if node.data == *target {
                return false;
            }
            if node
                .next
                .as_ref()
                .map(|n| n.data == *target)
                .unwrap_or(false)
            {
                let mut temp = cur.take().unwrap();
                *cur = temp.next.take();
                self.len -= 1;
                return true;
            }
            cur = &mut cur.as_mut().unwrap().next;
        }
        false
    }

    pub fn print_reverse(&self) {
        fn reverse(cur: &Option<Box<SNode>>) {
            if let Some(node) = cur {
                reverse(&node.next);
                print!("{} ", node.data);
            }
        }
        print!("[ ");
        reverse(&self.head);
        println!("]");
    }
}

impl Default for SingleList {
    fn default() -> Self {
        Self::new()
    }
}

impl SingleList {
    pub fn clear(&mut self) {
        while self.pop_front().is_some() {}
    }
}

impl Drop for SingleList {
    fn drop(&mut self) {
        self.clear();
    }
}

impl SingleList {
    pub fn save_to_text(&self, path: &str) -> Result<()> {
        let mut file = TextWriter::new(path, "SingleList", self.len)?;
        let mut current = self.head.as_deref();
        while let Some(node) = current {
            file.write(&node.data)?;
            current = node.next.as_deref();
        }
        file.finish()
    }

    pub fn load_from_text(&mut self, path: &str) -> Result<()> {
        let mut file = TextReader::new(path, "SingleList")?;
        let mut replacement = Self::new();
        let mut next = &mut replacement.head;
        for _ in 0..file.size() {
            let node = next.insert(Box::new(SNode {
                data: file.read()?,
                next: None,
            }));
            next = &mut node.next;
            replacement.len += 1;
        }
        file.finish()?;
        *self = replacement;
        Ok(())
    }
}
