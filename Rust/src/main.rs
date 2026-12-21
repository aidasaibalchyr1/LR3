use lr3::array::Array;
use lr3::complete_tree::CompleteTree;
use lr3::cuckoo::CuckooTable;
use lr3::dlist::DoubleList;
use lr3::flist::SingleList;
use lr3::hash_table::HashTable;
use lr3::queue::Queue;
use lr3::stack::Stack;
use std::env;
use std::error::Error;
use std::path::Path;

fn argument(input: &mut dyn Iterator<Item = String>) -> Result<String, Box<dyn Error>> {
    Ok(input.next().ok_or("Missing argument")?)
}

fn check_end(input: &mut dyn Iterator<Item = String>) -> Result<(), Box<dyn Error>> {
    if input.next().is_some() {
        return Err("Extra argument".into());
    }
    Ok(())
}

fn queue_print(obj: &mut Queue) {
    print!("[ ");
    for _ in 0..obj.len() {
        if let Some(value) = obj.pop_front() {
            print!("{} ", value);
            obj.push_back(value);
        }
    }
    println!("]");
}

fn run_array(
    path: &str,
    command: &str,
    input: &mut dyn Iterator<Item = String>,
) -> Result<(), Box<dyn Error>> {
    let mut obj = Array::new();
    if Path::new(path).exists() {
        obj.load_from_text(path)?;
    }
    match command {
        "MPUSH" => {
            let v = argument(input)?;
            check_end(input)?;
            obj.push(v);
        }
        "MINSERT" => {
            let i: usize = argument(input)?.parse()?;
            let v = argument(input)?;
            check_end(input)?;
            if i > obj.len() {
                return Err("Invalid index".into());
            }
            obj.insert(i, v);
        }
        "MGET" => {
            let i: usize = argument(input)?.parse()?;
            check_end(input)?;
            println!("{}", obj.get(i).ok_or("Invalid index")?);
        }
        "MDEL" => {
            let i: usize = argument(input)?.parse()?;
            check_end(input)?;
            obj.remove(i).ok_or("Invalid index")?;
        }
        "MSET" => {
            let i: usize = argument(input)?.parse()?;
            let v = argument(input)?;
            check_end(input)?;
            *obj.get_mut(i).ok_or("Invalid index")? = v;
        }
        "MLEN" => {
            check_end(input)?;
            println!("{}", obj.len());
        }
        "MPRINT" => {
            check_end(input)?;
            obj.print();
        }
        _ => return Err("Unknown command".into()),
    }
    obj.save_to_text(path)?;
    Ok(())
}

fn run_flist(
    path: &str,
    command: &str,
    input: &mut dyn Iterator<Item = String>,
) -> Result<(), Box<dyn Error>> {
    let mut obj = SingleList::new();
    if Path::new(path).exists() {
        obj.load_from_text(path)?;
    }
    match command {
        "FPUSH" => {
            let v = argument(input)?;
            check_end(input)?;
            obj.push_front(v);
        }
        "FADDTAIL" => {
            let v = argument(input)?;
            check_end(input)?;
            obj.push_back(v);
        }
        "FADDBEFORE" => {
            let t = argument(input)?;
            let v = argument(input)?;
            check_end(input)?;
            obj.insert_before(&t, v);
        }
        "FADDAFTER" => {
            let t = argument(input)?;
            let v = argument(input)?;
            check_end(input)?;
            obj.insert_after(&t, v);
        }
        "FDELHEAD" => {
            check_end(input)?;
            obj.pop_front();
        }
        "FDELTAIL" => {
            check_end(input)?;
            obj.pop_back();
        }
        "FDELVALUE" => {
            let t = argument(input)?;
            check_end(input)?;
            obj.remove_by_value(&t);
        }
        "FDELBEFORE" => {
            let t = argument(input)?;
            check_end(input)?;
            obj.remove_before(&t);
        }
        "FDELAFTER" => {
            let t = argument(input)?;
            check_end(input)?;
            obj.remove_after(&t);
        }
        "FSEARCH" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.search(&t));
        }
        "FGET" => {
            check_end(input)?;
            obj.print();
        }
        "FGETREV" => {
            check_end(input)?;
            obj.print_reverse();
        }
        "FPRINT" => {
            check_end(input)?;
            obj.print();
        }
        _ => return Err("Unknown command".into()),
    }
    obj.save_to_text(path)?;
    Ok(())
}

fn run_dlist(
    path: &str,
    command: &str,
    input: &mut dyn Iterator<Item = String>,
) -> Result<(), Box<dyn Error>> {
    let mut obj = DoubleList::new();
    if Path::new(path).exists() {
        obj.load_from_text(path)?;
    }
    match command {
        "LPUSH" => {
            let v = argument(input)?;
            check_end(input)?;
            obj.push_front(v);
        }
        "LADDTAIL" => {
            let v = argument(input)?;
            check_end(input)?;
            obj.push_back(v);
        }
        "LADDBEFORE" => {
            let t = argument(input)?;
            let v = argument(input)?;
            check_end(input)?;
            obj.insert_before(&t, v);
        }
        "LADDAFTER" => {
            let t = argument(input)?;
            let v = argument(input)?;
            check_end(input)?;
            obj.insert_after(&t, v);
        }
        "LDELHEAD" => {
            check_end(input)?;
            obj.pop_front();
        }
        "LDELTAIL" => {
            check_end(input)?;
            obj.pop_back();
        }
        "LDELVALUE" => {
            let t = argument(input)?;
            check_end(input)?;
            obj.remove_by_value(&t);
        }
        "LDELBEFORE" => {
            let t = argument(input)?;
            check_end(input)?;
            obj.remove_before(&t);
        }
        "LDELAFTER" => {
            let t = argument(input)?;
            check_end(input)?;
            obj.remove_after(&t);
        }
        "LSEARCH" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.search(&t));
        }
        "LGET" => {
            check_end(input)?;
            obj.print();
        }
        "LGETREV" => {
            check_end(input)?;
            obj.print_reverse();
        }
        "LPRINT" => {
            check_end(input)?;
            obj.print();
        }
        _ => return Err("Unknown command".into()),
    }
    obj.save_to_text(path)?;
    Ok(())
}

fn run_stack(
    path: &str,
    command: &str,
    input: &mut dyn Iterator<Item = String>,
) -> Result<(), Box<dyn Error>> {
    let mut obj = Stack::new();
    if Path::new(path).exists() {
        obj.load_from_text(path)?;
    }
    match command {
        "SPUSH" => {
            let v = argument(input)?;
            check_end(input)?;
            obj.push(v);
        }
        "SPOP" => {
            check_end(input)?;
            println!("{}", obj.pop().unwrap_or_default());
        }
        "SGET" => {
            check_end(input)?;
            println!("{}", obj.peek().map(String::as_str).unwrap_or(""));
        }
        "SPRINT" => {
            check_end(input)?;
            obj.print();
        }
        _ => return Err("Unknown command".into()),
    }
    obj.save_to_text(path)?;
    Ok(())
}

fn run_queue(
    path: &str,
    command: &str,
    input: &mut dyn Iterator<Item = String>,
) -> Result<(), Box<dyn Error>> {
    let mut obj = Queue::new();
    if Path::new(path).exists() {
        obj.load_from_text(path)?;
    }
    match command {
        "QPUSH" => {
            let v = argument(input)?;
            check_end(input)?;
            obj.push_back(v);
        }
        "QPOP" => {
            check_end(input)?;
            println!("{}", obj.pop_front().unwrap_or_default());
        }
        "QGET" => {
            check_end(input)?;
            println!("{}", obj.front().map(String::as_str).unwrap_or(""));
        }
        "QPRINT" => {
            check_end(input)?;
            queue_print(&mut obj);
        }
        _ => return Err("Unknown command".into()),
    }
    obj.save_to_text(path)?;
    Ok(())
}

fn run_complete_tree(
    path: &str,
    command: &str,
    input: &mut dyn Iterator<Item = String>,
) -> Result<(), Box<dyn Error>> {
    let mut obj = CompleteTree::new();
    if Path::new(path).exists() {
        obj.load_from_text(path)?;
    }
    match command {
        "TINSERT" => {
            let v = argument(input)?;
            check_end(input)?;
            obj.insert(v);
        }
        "TGET" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.find(&t));
        }
        "TCHECK" => {
            check_end(input)?;
            println!("{}", obj.is_complete());
        }
        "TPRINT" => {
            check_end(input)?;
            obj.print();
        }
        _ => return Err("Unknown command".into()),
    }
    obj.save_to_text(path)?;
    Ok(())
}

fn run_hash_table(
    path: &str,
    command: &str,
    input: &mut dyn Iterator<Item = String>,
) -> Result<(), Box<dyn Error>> {
    let mut obj = HashTable::new(100);
    if Path::new(path).exists() {
        obj.load_from_text(path)?;
    }
    match command {
        "HADD" => {
            let t = argument(input)?;
            let v = argument(input)?;
            check_end(input)?;
            obj.add(&t, &v);
        }
        "HGET" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.get(&t).unwrap_or("Not found"));
        }
        "HDEL" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.remove(&t));
        }
        "HSEARCH" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.contains(&t));
        }
        "HLEN" => {
            check_end(input)?;
            println!("{}", obj.len());
        }
        _ => return Err("Unknown command".into()),
    }
    obj.save_to_text(path)?;
    Ok(())
}

fn run_cuckoo(
    path: &str,
    command: &str,
    input: &mut dyn Iterator<Item = String>,
) -> Result<(), Box<dyn Error>> {
    let mut obj = CuckooTable::new(100);
    if Path::new(path).exists() {
        obj.load_from_text(path)?;
    }
    match command {
        "CADD" => {
            let t = argument(input)?;
            let v = argument(input)?;
            check_end(input)?;
            obj.add(&t, &v);
        }
        "CGET" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.get(&t).unwrap_or("Not found"));
        }
        "CDEL" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.remove(&t));
        }
        "CSEARCH" => {
            let t = argument(input)?;
            check_end(input)?;
            println!("{}", obj.contains(&t));
        }
        "CLEN" => {
            check_end(input)?;
            println!("{}", obj.len());
        }
        _ => return Err("Unknown command".into()),
    }
    obj.save_to_text(path)?;
    Ok(())
}

fn run() -> Result<(), Box<dyn Error>> {
    let mut args = env::args().skip(1);
    if argument(&mut args)? != "--file" {
        return Err("Expected --file".into());
    }
    let file = argument(&mut args)?;
    if argument(&mut args)? != "--query" {
        return Err("Expected --query".into());
    }
    let query = argument(&mut args)?;
    check_end(&mut args)?;
    let mut input = query.split_whitespace().map(str::to_string);
    let mut command = argument(&mut input)?;
    let name = argument(&mut input)?;
    if !name
        .chars()
        .all(|c| c.is_ascii_alphanumeric() || c == '_' || c == '-')
    {
        return Err("Invalid name".into());
    }
    if command == "PRINT" {
        command = argument(&mut input)? + "PRINT";
    }
    let kind = command.chars().next().ok_or("Empty command")?;
    let path = format!("{file}.{kind}.{name}");
    match kind {
        'M' => run_array(&path, &command, &mut input)?,
        'F' => run_flist(&path, &command, &mut input)?,
        'L' => run_dlist(&path, &command, &mut input)?,
        'S' => run_stack(&path, &command, &mut input)?,
        'Q' => run_queue(&path, &command, &mut input)?,
        'T' => run_complete_tree(&path, &command, &mut input)?,
        'H' => run_hash_table(&path, &command, &mut input)?,
        'C' => run_cuckoo(&path, &command, &mut input)?,
        _ => return Err("Unknown structure".into()),
    }
    Ok(())
}

fn main() {
    if let Err(error) = run() {
        eprintln!("{}", error);
        std::process::exit(1);
    }
}
