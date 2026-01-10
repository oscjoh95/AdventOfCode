use std::collections::HashMap;

use utils;

fn get_token(wire_values: &HashMap<String, u16>, token: &str) -> (u16, bool) {
    if !token.parse::<u16>().is_err() {
        return (token.parse::<u16>().unwrap(), true);
    } else if wire_values.contains_key(token) {
        return (wire_values[token], true);
    }
    return (0, false);
}

fn run_operation(op: &str, wire_values: &mut HashMap<String, u16>) -> bool {
    let tokens: Vec<&str> = op.split_ascii_whitespace().collect();
    if op.contains("AND") {
        let t1 = get_token(wire_values, tokens[0]);
        let t2 = get_token(wire_values, tokens[2]);
        if t1.1 && t2.1 {
            wire_values.insert(tokens[4].to_string(), t1.0 & t2.0);
            return true;
        }
    } else if op.contains("OR") {
        let t1 = get_token(wire_values, tokens[0]);
        let t2 = get_token(wire_values, tokens[2]);
        if t1.1 && t2.1 {
            wire_values.insert(tokens[4].to_string(), t1.0 | t2.0);
            return true;
        }
    } else if op.contains("LSHIFT") {
        let t1 = get_token(wire_values, tokens[0]);
        let t2 = get_token(wire_values, tokens[2]);
        if t1.1 && t2.1 {
            wire_values.insert(tokens[4].to_string(), t1.0 << t2.0);
            return true;
        }
    } else if op.contains("RSHIFT") {
        let t1 = get_token(wire_values, tokens[0]);
        let t2 = get_token(wire_values, tokens[2]);
        if t1.1 && t2.1 {
            wire_values.insert(tokens[4].to_string(), t1.0 >> t2.0);
            return true;
        }
    } else if op.contains("NOT") {
        let t1 = get_token(wire_values, tokens[1]);
        if t1.1 {
            wire_values.insert(tokens[3].to_string(), !t1.0);
            return true;
        }
    } else {
        let t1 = get_token(wire_values, tokens[0]);
        if t1.1 {
            wire_values.insert(tokens[2].to_string(), t1.0);
            return true;
        }
    }
    return false;
}

fn run_operations(operations: &mut Vec<String>, wire_values: &mut HashMap<String, u16>) {
    let mut i = 0;
    while operations.len() > 0 {
        if i >= operations.len() {
            i = 0;
        }
        if run_operation(&mut operations[i], wire_values) {
            operations.remove(i);
        } else {
            i += 1;
        }
    }
}

static mut ANSWER_PART1: u16 = 0;

pub fn run_part1() {
    let mut wire_values: HashMap<String, u16> = HashMap::new();
    let mut operations = utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 7);

    run_operations(&mut operations, &mut wire_values);

    // Store the answer to be reused in part 2
    unsafe {
        ANSWER_PART1 = wire_values["a"];
    }
    println!("{}", wire_values["a"]);
}

pub fn run_part2() {
    let mut wire_values: HashMap<String, u16> = HashMap::new();
    let mut operations = utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 7);

    // Parse operations and replace the initial value for "b" with the answer from part 1
    *operations
        .iter_mut()
        .find(|el| el.ends_with(" -> b"))
        .unwrap() = format!("{} -> b", unsafe { ANSWER_PART1 });

    // Run it with the new initial value for "b"
    run_operations(&mut operations, &mut wire_values);

    println!("{}", wire_values["a"]);
}
