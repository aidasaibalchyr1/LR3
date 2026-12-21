use crate::array::Array;
use crate::complete_tree::CompleteTree;
use crate::cuckoo::CuckooTable;
use crate::dlist::DoubleList;
use crate::flist::SingleList;
use crate::hash_table::HashTable;
use crate::queue::Queue;
use crate::stack::Stack;
use std::env::temp_dir;
use std::fs::{remove_file, write};
use std::path::PathBuf;
use std::process::id;

struct TempFile(PathBuf);

impl TempFile {
    fn new(name: &str) -> Self {
        Self(temp_dir().join(format!("lr3-{}-{name}.txt", id())))
    }

    fn path(&self) -> &str {
        self.0.to_str().unwrap()
    }
}

impl Drop for TempFile {
    fn drop(&mut self) {
        let _ = remove_file(&self.0);
    }
}

#[test]
fn array_operations_and_text() {
    let mut array = Array::with_capacity(0);
    assert!(array.is_empty());
    assert_eq!(array.pop(), None);
    assert_eq!(array.remove(8), None);
    array.insert(1, "ignored".to_owned());
    array.push("A".to_owned());
    array.push("C".to_owned());
    array.insert(1, "B".to_owned());
    *array.get_mut(0).unwrap() = "AA".to_owned();
    assert_eq!(array.get(1).map(String::as_str), Some("B"));
    assert_eq!(array.remove(1).as_deref(), Some("B"));
    assert!(array.capacity() >= 3);
    array.push("три слова\n\\\r\0 и пробел ".to_owned());
    array.push(String::new());
    let file = TempFile::new("array");
    array.print();
    array.save_to_text(file.path()).unwrap();
    let mut restored = Array::default();
    restored.push("old".to_owned());
    restored.load_from_text(file.path()).unwrap();
    assert_eq!(restored.len(), 4);
    for index in 0..array.len() {
        assert_eq!(array.get(index), restored.get(index));
    }
    assert_eq!(restored.pop().as_deref(), Some(""));
    restored.clear();
    assert!(restored.is_empty());
    assert_eq!(restored.get(0), None);
}

#[test]
fn complete_tree_order_and_text() {
    let mut tree = CompleteTree::new();
    tree.print();
    assert!(tree.is_empty());
    assert!(tree.is_complete());
    for value in ["8", "6", "5", "4", "3", "2"] {
        tree.insert(value.to_owned());
        assert!(tree.is_complete());
    }
    tree.print();
    assert_eq!(tree.len(), 6);
    assert!(tree.find("2"));
    assert!(!tree.find("0"));
    let file = TempFile::new("tree");
    tree.save_to_text(file.path()).unwrap();
    let data = std::fs::read_to_string(file.path()).unwrap();
    assert_eq!(data, "LR3:CompleteTree\n6\n8\n6\n5\n4\n3\n2\n");
    tree.clear();
    assert!(tree.is_empty());
    tree.load_from_text(file.path()).unwrap();
    assert!(tree.is_complete());
    assert!(tree.find("3"));
    assert_eq!(tree.len(), 6);
}

#[test]
fn cuckoo_operations_and_text() {
    let mut table = CuckooTable::new(0);
    assert!(table.is_empty());
    assert_eq!(table.capacity(), 1);
    for index in 0..250 {
        let key = index.to_string();
        table.add(&key, &format!("value {key}"));
    }
    assert!(table.capacity() > 1);
    assert_eq!(table.len(), 250);
    table.add("10", "new");
    table.add("", "");
    table.add("Aa", "collision");
    table.add("BB", "collision 2");
    assert_eq!(table.get("10"), Some("new"));
    assert_eq!(table.get(""), Some(""));
    assert!(table.contains("BB"));
    assert!(!table.contains("missing"));
    assert!(table.remove("Aa"));
    assert!(!table.remove("Aa"));
    let file = TempFile::new(stringify!(cuckoo_operations_and_text));
    table.save_to_text(file.path()).unwrap();
    let mut restored = CuckooTable::new(1);
    restored.add("old", "old");
    restored.load_from_text(file.path()).unwrap();
    assert_eq!(restored.len(), table.len());
    assert!(!restored.contains("old"));
    for index in 0..250 {
        let key = index.to_string();
        assert_eq!(restored.get(&key), table.get(&key));
    }
    assert!(restored.remove("BB"));
    assert!(!restored.contains("BB"));
}

#[test]
fn dlist_operations_and_text() {
    let mut list = DoubleList::default();
    let missing = String::from("missing");
    assert!(list.is_empty());
    assert_eq!(list.pop_front(), None);
    assert_eq!(list.pop_back(), None);
    assert!(!list.search(&missing));
    assert!(!list.remove_before(&missing));
    assert!(!list.remove_after(&missing));
    assert!(!list.remove_by_value(&missing));
    list.insert_before(&missing, "ignored".to_owned());
    list.insert_after(&missing, "ignored".to_owned());
    let a = "A".to_owned();
    let b = "B".to_owned();
    let d = "D".to_owned();
    let e = "E".to_owned();
    list.push_back(d.clone());
    list.push_front(b.clone());
    list.insert_before(&b, a.clone());
    list.insert_before(&d, "C".to_owned());
    list.insert_after(&b, "b".to_owned());
    list.insert_after(&d, e.clone());
    list.insert_after(&missing, "ignored".to_owned());
    list.insert_before(&missing, "ignored".to_owned());
    assert_eq!(list.len(), 6);
    assert!(list.search(&d));
    assert!(!list.remove_before(&a));
    assert!(!list.remove_after(&e));
    assert!(list.remove_before(&b));
    assert!(list.remove_after(&d));
    assert!(list.remove_before(&d));
    assert!(list.remove_after(&b));
    list.insert_after(&b, "X".to_owned());
    assert!(list.remove_by_value("X"));
    assert!(!list.remove_by_value(&missing));
    list.print();
    list.print_reverse();
    let file = TempFile::new(stringify!(dlist_operations_and_text));
    list.save_to_text(file.path()).unwrap();
    let mut restored = DoubleList::new();
    restored.push_back("old".to_owned());
    restored.load_from_text(file.path()).unwrap();
    assert_eq!(restored.pop_back(), Some(d));
    assert_eq!(restored.pop_front(), Some(b));
    restored.push_back("only".to_owned());
    assert_eq!(restored.pop_back().as_deref(), Some("only"));
    restored.push_front("only".to_owned());
    assert!(restored.remove_by_value("only"));
    restored.save_to_text(file.path()).unwrap();
    list.load_from_text(file.path()).unwrap();
    assert!(list.is_empty());
}

#[test]
fn invalid_files_keep_original_data() {
    let file = TempFile::new("invalid");
    let mut stack = Stack::new();
    stack.push("existing".to_owned());
    for data in [
        "LR3:Queue\n0\n",
        "LR3:Stack\nno\n",
        "LR3:Stack\n1\n",
        "LR3:Stack\n1\n\\a\n",
        "LR3:Stack\n1\nmissing line end",
        "LR3:Stack\n0\ntrailing\n",
    ] {
        write(file.path(), data).unwrap();
        assert!(stack.load_from_text(file.path()).is_err());
        assert_eq!(stack.peek().map(String::as_str), Some("existing"));
    }
    write(file.path(), "LR3:Stack\r\n1\r\nWindows\r\n").unwrap();
    stack.load_from_text(file.path()).unwrap();
    assert_eq!(stack.pop().as_deref(), Some("Windows"));
}

#[test]
fn hash_table_operations_and_text() {
    let mut table = HashTable::new(0);
    assert!(table.is_empty());
    assert_eq!(table.capacity(), 1);
    for index in 0..250 {
        let key = index.to_string();
        table.add(&key, &format!("value {key}"));
    }
    assert!(table.capacity() > 1);
    assert_eq!(table.len(), 250);
    table.add("10", "new");
    table.add("", "");
    table.add("Aa", "collision");
    table.add("BB", "collision 2");
    assert_eq!(table.get("10"), Some("new"));
    assert_eq!(table.get(""), Some(""));
    assert!(table.contains("BB"));
    assert!(!table.contains("missing"));
    assert!(table.remove("Aa"));
    assert!(!table.remove("Aa"));
    let file = TempFile::new(stringify!(hash_table_operations_and_text));
    table.save_to_text(file.path()).unwrap();
    let mut restored = HashTable::new(1);
    restored.add("old", "old");
    restored.load_from_text(file.path()).unwrap();
    assert_eq!(restored.len(), table.len());
    assert!(!restored.contains("old"));
    for index in 0..250 {
        let key = index.to_string();
        assert_eq!(restored.get(&key), table.get(&key));
    }
    assert!(restored.remove("BB"));
    assert!(!restored.contains("BB"));
}

#[test]
fn collision_chain_keeps_remaining_key() {
    let mut table = HashTable::new(16);
    table.add("Aa", "first");
    table.add("BB", "second");
    assert_eq!(table.keys().count(), 2);
    assert!(table.remove("Aa"));
    table.rehash();
    table.print();
    assert!(table.contains("BB"));
}

#[test]
fn queue_order_and_text() {
    let mut queue = Queue::default();
    assert!(queue.is_empty());
    assert_eq!(queue.front(), None);
    assert_eq!(queue.pop_front(), None);
    queue.push_back("first".to_owned());
    queue.push_back("second".to_owned());
    assert_eq!(queue.front().map(String::as_str), Some("first"));
    assert_eq!(queue.pop_front().as_deref(), Some("first"));
    queue.push_back("third".to_owned());
    assert_eq!(queue.front().map(String::as_str), Some("second"));
    assert_eq!(queue.len(), 2);
    let file = TempFile::new("queue");
    queue.save_to_text(file.path()).unwrap();
    let mut restored = Queue::new();
    restored.push_back("old".to_owned());
    restored.load_from_text(file.path()).unwrap();
    assert_eq!(restored.pop_front().as_deref(), Some("second"));
    assert_eq!(restored.pop_front().as_deref(), Some("third"));
    assert!(restored.is_empty());
    queue.clear();
    assert!(queue.is_empty());
}

#[test]
fn flist_operations_and_text() {
    let mut list = SingleList::default();
    let missing = String::from("missing");
    assert!(list.is_empty());
    assert_eq!(list.pop_front(), None);
    assert_eq!(list.pop_back(), None);
    assert!(!list.search(&missing));
    assert!(!list.remove_before(&missing));
    assert!(!list.remove_after(&missing));
    assert!(!list.remove_by_value(&missing));
    list.insert_before(&missing, "ignored".to_owned());
    list.insert_after(&missing, "ignored".to_owned());
    let a = "A".to_owned();
    let b = "B".to_owned();
    let d = "D".to_owned();
    let e = "E".to_owned();
    list.push_back(d.clone());
    list.push_front(b.clone());
    list.insert_before(&b, a.clone());
    list.insert_before(&d, "C".to_owned());
    list.insert_after(&b, "b".to_owned());
    list.insert_after(&d, e.clone());
    list.insert_after(&missing, "ignored".to_owned());
    list.insert_before(&missing, "ignored".to_owned());
    assert_eq!(list.len(), 6);
    assert!(list.search(&d));
    assert!(!list.remove_before(&a));
    assert!(!list.remove_after(&e));
    assert!(list.remove_before(&b));
    assert!(list.remove_after(&d));
    assert!(list.remove_before(&d));
    assert!(list.remove_after(&b));
    list.insert_after(&b, "X".to_owned());
    assert!(list.remove_by_value("X"));
    assert!(!list.remove_by_value(&missing));
    list.print();
    list.print_reverse();
    let file = TempFile::new(stringify!(flist_operations_and_text));
    list.save_to_text(file.path()).unwrap();
    let mut restored = SingleList::new();
    restored.push_back("old".to_owned());
    restored.load_from_text(file.path()).unwrap();
    assert_eq!(restored.pop_back(), Some(d));
    assert_eq!(restored.pop_front(), Some(b));
    restored.push_back("only".to_owned());
    assert_eq!(restored.pop_back().as_deref(), Some("only"));
    restored.push_front("only".to_owned());
    assert!(restored.remove_by_value("only"));
    restored.save_to_text(file.path()).unwrap();
    list.load_from_text(file.path()).unwrap();
    assert!(list.is_empty());
}

#[test]
fn stack_order_and_text() {
    let mut stack = Stack::default();
    assert!(stack.is_empty());
    assert_eq!(stack.pop(), None);
    assert_eq!(stack.peek(), None);
    stack.push("first".to_owned());
    stack.push("second".to_owned());
    assert_eq!(stack.len(), 2);
    stack.print();
    let file = TempFile::new("stack");
    stack.save_to_text(file.path()).unwrap();
    let mut restored = Stack::new();
    restored.push("old".to_owned());
    restored.load_from_text(file.path()).unwrap();
    assert_eq!(restored.peek().map(String::as_str), Some("second"));
    assert_eq!(restored.pop().as_deref(), Some("second"));
    assert_eq!(restored.pop().as_deref(), Some("first"));
    assert!(restored.is_empty());
    assert!(!stack.is_empty());
    stack.clear();
}
