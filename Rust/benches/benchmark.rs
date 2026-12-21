use lr3::array::Array;
use lr3::complete_tree::CompleteTree;
use lr3::cuckoo::CuckooTable;
use lr3::dlist::DoubleList;
use lr3::flist::SingleList;
use lr3::hash_table::HashTable;
use lr3::queue::Queue;
use lr3::stack::Stack;
use std::array::from_fn;
use std::time::Instant;

fn measure_array(
    name: &str,
    operation: &str,
    data: &mut Array,
    count: usize,
    add: &dyn Fn(&mut Array, usize),
    read: &dyn Fn(&mut Array, usize) -> bool,
) {
    let start = Instant::now();
    for index in 0..count {
        add(data, index);
    }
    let insertion = start.elapsed().as_secs_f64() * 1000.0;
    let start = Instant::now();
    let mut matches = 0;
    for index in 0..count {
        matches += usize::from(read(data, index));
    }
    let reading = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16}{operation:<16}{insertion:>12.3}{reading:>12.3}{matches:>12}");
}

fn measure_singlelist(
    name: &str,
    operation: &str,
    data: &mut SingleList,
    count: usize,
    add: &dyn Fn(&mut SingleList, usize),
    read: &dyn Fn(&mut SingleList, usize) -> bool,
) {
    let start = Instant::now();
    for index in 0..count {
        add(data, index);
    }
    let insertion = start.elapsed().as_secs_f64() * 1000.0;
    let start = Instant::now();
    let mut matches = 0;
    for index in 0..count {
        matches += usize::from(read(data, index));
    }
    let reading = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16}{operation:<16}{insertion:>12.3}{reading:>12.3}{matches:>12}");
}

fn measure_doublelist(
    name: &str,
    operation: &str,
    data: &mut DoubleList,
    count: usize,
    add: &dyn Fn(&mut DoubleList, usize),
    read: &dyn Fn(&mut DoubleList, usize) -> bool,
) {
    let start = Instant::now();
    for index in 0..count {
        add(data, index);
    }
    let insertion = start.elapsed().as_secs_f64() * 1000.0;
    let start = Instant::now();
    let mut matches = 0;
    for index in 0..count {
        matches += usize::from(read(data, index));
    }
    let reading = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16}{operation:<16}{insertion:>12.3}{reading:>12.3}{matches:>12}");
}

fn measure_stack(
    name: &str,
    operation: &str,
    data: &mut Stack,
    count: usize,
    add: &dyn Fn(&mut Stack, usize),
    read: &dyn Fn(&mut Stack, usize) -> bool,
) {
    let start = Instant::now();
    for index in 0..count {
        add(data, index);
    }
    let insertion = start.elapsed().as_secs_f64() * 1000.0;
    let start = Instant::now();
    let mut matches = 0;
    for index in 0..count {
        matches += usize::from(read(data, index));
    }
    let reading = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16}{operation:<16}{insertion:>12.3}{reading:>12.3}{matches:>12}");
}

fn measure_queue(
    name: &str,
    operation: &str,
    data: &mut Queue,
    count: usize,
    add: &dyn Fn(&mut Queue, usize),
    read: &dyn Fn(&mut Queue, usize) -> bool,
) {
    let start = Instant::now();
    for index in 0..count {
        add(data, index);
    }
    let insertion = start.elapsed().as_secs_f64() * 1000.0;
    let start = Instant::now();
    let mut matches = 0;
    for index in 0..count {
        matches += usize::from(read(data, index));
    }
    let reading = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16}{operation:<16}{insertion:>12.3}{reading:>12.3}{matches:>12}");
}

fn measure_hashtable(
    name: &str,
    operation: &str,
    data: &mut HashTable,
    count: usize,
    add: &dyn Fn(&mut HashTable, usize),
    read: &dyn Fn(&mut HashTable, usize) -> bool,
) {
    let start = Instant::now();
    for index in 0..count {
        add(data, index);
    }
    let insertion = start.elapsed().as_secs_f64() * 1000.0;
    let start = Instant::now();
    let mut matches = 0;
    for index in 0..count {
        matches += usize::from(read(data, index));
    }
    let reading = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16}{operation:<16}{insertion:>12.3}{reading:>12.3}{matches:>12}");
}

fn measure_cuckootable(
    name: &str,
    operation: &str,
    data: &mut CuckooTable,
    count: usize,
    add: &dyn Fn(&mut CuckooTable, usize),
    read: &dyn Fn(&mut CuckooTable, usize) -> bool,
) {
    let start = Instant::now();
    for index in 0..count {
        add(data, index);
    }
    let insertion = start.elapsed().as_secs_f64() * 1000.0;
    let start = Instant::now();
    let mut matches = 0;
    for index in 0..count {
        matches += usize::from(read(data, index));
    }
    let reading = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16}{operation:<16}{insertion:>12.3}{reading:>12.3}{matches:>12}");
}

fn measure_completetree(
    name: &str,
    operation: &str,
    data: &mut CompleteTree,
    count: usize,
    add: &dyn Fn(&mut CompleteTree, usize),
    read: &dyn Fn(&mut CompleteTree, usize) -> bool,
) {
    let start = Instant::now();
    for index in 0..count {
        add(data, index);
    }
    let insertion = start.elapsed().as_secs_f64() * 1000.0;
    let start = Instant::now();
    let mut matches = 0;
    for index in 0..count {
        matches += usize::from(read(data, index));
    }
    let reading = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16}{operation:<16}{insertion:>12.3}{reading:>12.3}{matches:>12}");
}

fn main() {
    const COUNT: usize = 10_000;
    let keys: [String; COUNT] = from_fn(|index| index.to_string());
    println!(
        "{:<16}{:<16}{:>12}{:>12}{:>12}",
        "Structure", "Read operation", "Insert, ms", "Read, ms", "Matches"
    );

    let mut array = Array::new();
    measure_array(
        "Array",
        "get",
        &mut array,
        COUNT,
        &|data, i| data.push(keys[i].clone()),
        &|data, i| data.get(i) == Some(&keys[i]),
    );

    let mut single = SingleList::new();
    measure_singlelist(
        "SingleList",
        "find",
        &mut single,
        COUNT,
        &|data, i| data.push_front(keys[i].clone()),
        &|data, i| data.search(&keys[i]),
    );

    let mut double = DoubleList::new();
    measure_doublelist(
        "DoubleList",
        "find",
        &mut double,
        COUNT,
        &|data, i| data.push_front(keys[i].clone()),
        &|data, i| data.search(&keys[i]),
    );

    let mut stack = Stack::new();
    measure_stack(
        "Stack",
        "pop",
        &mut stack,
        COUNT,
        &|data, i| data.push(keys[i].clone()),
        &|data, i| data.pop().as_ref() == Some(&keys[COUNT - i - 1]),
    );

    let mut queue = Queue::new();
    measure_queue(
        "Queue",
        "pop",
        &mut queue,
        COUNT,
        &|data, i| data.push_back(keys[i].clone()),
        &|data, i| data.pop_front().as_ref() == Some(&keys[i]),
    );

    let mut hash = HashTable::new(100);
    measure_hashtable(
        "HashTable",
        "find",
        &mut hash,
        COUNT,
        &|data, i| data.add(&keys[i], "value"),
        &|data, i| data.contains(&keys[i]),
    );

    let mut cuckoo = CuckooTable::new(100);
    measure_cuckootable(
        "CuckooTable",
        "find",
        &mut cuckoo,
        COUNT,
        &|data, i| data.add(&keys[i], "value"),
        &|data, i| data.contains(&keys[i]),
    );

    let mut tree = CompleteTree::new();
    measure_completetree(
        "CompleteTree",
        "find",
        &mut tree,
        COUNT,
        &|data, i| data.insert(keys[i].clone()),
        &|data, i| data.find(&keys[i]),
    );
}
