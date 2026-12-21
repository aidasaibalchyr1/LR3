use crate::serialization::{TextReader, TextWriter};
use std::cell::RefCell;
use std::io::Result;
use std::rc::{Rc, Weak};
type DLink = Option<Rc<RefCell<DNode>>>;
struct DNode {
    data: String,
    next: DLink,
    prev: Weak<RefCell<DNode>>,
}
pub struct DoubleList {
    head: DLink,
    tail: DLink,
    len: usize,
}
impl DoubleList {
    pub fn new() -> Self {
        DoubleList {
            head: None,
            tail: None,
            len: 0,
        }
    }
    pub fn push_front(&mut self, val: String) {
        let new_node = Rc::new(RefCell::new(DNode {
            data: val,
            next: self.head.clone(),
            prev: Weak::new(),
        }));
        match &self.head {
            Some(old) => old.borrow_mut().prev = Rc::downgrade(&new_node),
            None => self.tail = Some(new_node.clone()),
        }
        self.head = Some(new_node);
        self.len += 1;
    }
    pub fn push_back(&mut self, val: String) {
        let new_node = Rc::new(RefCell::new(DNode {
            data: val,
            next: None,
            prev: self.tail.as_ref().map(Rc::downgrade).unwrap_or_default(),
        }));
        match &self.tail {
            Some(old) => old.borrow_mut().next = Some(new_node.clone()),
            None => self.head = Some(new_node.clone()),
        }
        self.tail = Some(new_node);
        self.len += 1;
    }
    pub fn pop_front(&mut self) -> Option<String> {
        self.head.take().map(|old_head| {
            let next = old_head.borrow_mut().next.take();
            match &next {
                Some(n) => n.borrow_mut().prev = Weak::new(),
                None => self.tail = None,
            }
            self.head = next;
            self.len -= 1;
            Rc::try_unwrap(old_head).ok().unwrap().into_inner().data
        })
    }
    pub fn pop_back(&mut self) -> Option<String> {
        self.tail.take().map(|old_tail| {
            let prev = old_tail.borrow().prev.upgrade();
            match &prev {
                Some(p) => p.borrow_mut().next = None,
                None => self.head = None,
            }
            self.tail = prev;
            self.len -= 1;
            Rc::try_unwrap(old_tail).ok().unwrap().into_inner().data
        })
    }
    pub fn len(&self) -> usize {
        self.len
    }
    pub fn is_empty(&self) -> bool {
        self.len == 0
    }
    pub fn print(&self) {
        print!("[");
        let mut cur = self.head.clone();
        while let Some(node) = cur {
            print!("{} <-> ", node.borrow().data);
            cur = node.borrow().next.clone();
        }

        println!("NULL]");
    }
    fn find_node(&self, target: &str) -> DLink {
        let mut cur = self.head.clone();
        while let Some(node) = cur {
            if node.borrow().data == *target {
                return Some(node);
            }
            cur = node.borrow().next.clone();
        }
        None
    }
    pub fn search(&self, target: &str) -> bool {
        self.find_node(target).is_some()
    }
    pub fn insert_before(&mut self, target: &str, val: String) {
        if let Some(node) = self.find_node(target) {
            let prev = node.borrow().prev.upgrade();
            let new_node = Rc::new(RefCell::new(DNode {
                data: val,
                next: Some(node.clone()),
                prev: prev.as_ref().map(Rc::downgrade).unwrap_or_default(),
            }));
            node.borrow_mut().prev = Rc::downgrade(&new_node);
            match prev {
                Some(p) => p.borrow_mut().next = Some(new_node),
                None => self.head = Some(new_node),
            }
            self.len += 1;
        }
    }
    pub fn insert_after(&mut self, target: &str, val: String) {
        if let Some(node) = self.find_node(target) {
            let next = node.borrow().next.clone();
            let new_node = Rc::new(RefCell::new(DNode {
                data: val,
                next: next.clone(),
                prev: Rc::downgrade(&node),
            }));
            node.borrow_mut().next = Some(new_node.clone());
            match next {
                Some(n) => n.borrow_mut().prev = Rc::downgrade(&new_node),
                None => self.tail = Some(new_node),
            }
            self.len += 1;
        }
    }
    fn remove_node(&mut self, node: Rc<RefCell<DNode>>) {
        let prev = node.borrow().prev.upgrade();
        let next = node.borrow_mut().next.take();
        match &prev {
            Some(p) => p.borrow_mut().next = next.clone(),
            None => self.head = next.clone(),
        }
        match &next {
            Some(n) => n.borrow_mut().prev = prev.as_ref().map(Rc::downgrade).unwrap_or_default(),
            None => self.tail = prev,
        }
        self.len -= 1;
    }
    pub fn remove_by_value(&mut self, val: &str) -> bool {
        if let Some(node) = self.find_node(val) {
            self.remove_node(node);
            return true;
        }
        false
    }
    pub fn remove_before(&mut self, target: &str) -> bool {
        if let Some(node) = self.find_node(target) {
            let prev = node.borrow().prev.upgrade();
            if let Some(p) = prev {
                self.remove_node(p);
                return true;
            }
        }
        false
    }
    pub fn remove_after(&mut self, target: &str) -> bool {
        if let Some(node) = self.find_node(target) {
            let next = node.borrow().next.clone();
            if let Some(n) = next {
                self.remove_node(n);
                return true;
            }
        }
        false
    }
    pub fn print_reverse(&self) {
        print!("[");
        let mut cur = self.tail.clone();
        while let Some(node) = cur {
            print!("{} <-> ", node.borrow().data);
            cur = node.borrow().prev.upgrade();
        }
        println!("NULL]");
    }
}

impl Default for DoubleList {
    fn default() -> Self {
        Self::new()
    }
}

impl DoubleList {
    pub fn clear(&mut self) {
        while self.pop_front().is_some() {}
    }
}

impl Drop for DoubleList {
    fn drop(&mut self) {
        self.clear();
    }
}

impl DoubleList {
    pub fn save_to_text(&self, path: &str) -> Result<()> {
        let mut file = TextWriter::new(path, "DoubleList", self.len)?;
        let mut current = self.head.clone();
        while let Some(node) = current {
            let node = node.borrow();
            file.write(&node.data)?;
            current = node.next.clone();
        }
        file.finish()
    }

    pub fn load_from_text(&mut self, path: &str) -> Result<()> {
        let mut file = TextReader::new(path, "DoubleList")?;
        let mut replacement = Self::new();
        for _ in 0..file.size() {
            replacement.push_back(file.read()?);
        }
        file.finish()?;
        *self = replacement;
        Ok(())
    }
}
