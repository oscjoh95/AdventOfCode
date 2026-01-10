use std::collections::HashSet;

use utils;

fn is_abba_at(s: &[u8], i: usize) -> bool {
    s.get(i) == s.get(i + 3) && s.get(i + 1) == s.get(i + 2) && s.get(i) != s.get(i + 1)
}

fn is_aba_at(s: &[u8], i: usize) -> bool {
    s.get(i) == s.get(i + 2) && s.get(i) != s.get(i + 1)
}

// Naive O(n) algorithm checking if the ip has support for TLS in one scan
fn has_tls_support(ip: &str) -> bool {
    let mut has_support = false;
    // ==0 means we're outside of brackets >0 means we're inside
    // Assumes that brackets are always well formed. A opening bracket always comes first and always has
    // a closing bracket at some point after. This apporach handles nested brackets.
    let mut inside_brackets = 0;
    let bytes = ip.as_bytes();

    for idx in 0..ip.len() - 3 {
        match bytes[idx] {
            b'[' => inside_brackets += 1,
            b']' => inside_brackets -= 1,
            _ => {}
        }

        if is_abba_at(bytes, idx) {
            if inside_brackets == 0 {
                has_support = true;
            } else {
                return false;
            }
        }
    }
    has_support
}

fn aba_to_bab(bab: &[u8]) -> [u8; 3] {
    [bab[1], bab[0], bab[1]]
}

// No use in trying to reuse anything from part 1, they are just too different
fn has_ssl_support(ip: &str) -> bool {
    let mut outside_set: HashSet<[u8; 3]> = HashSet::new();
    let mut inside_set: HashSet<[u8; 3]> = HashSet::new();

    // ==0 means we're outside of brackets >0 means we're inside
    // Assumes that brackets are always well formed. A opening bracket always comes first and always has
    // a closing bracket at some point after. This apporach handles nested brackets.
    let mut inside_brackets = 0;
    let bytes = ip.as_bytes();

    for idx in 0..ip.len() - 2 {
        match bytes[idx] {
            b'[' => inside_brackets += 1,
            b']' => inside_brackets -= 1,
            _ => {}
        }

        if is_aba_at(bytes, idx) {
            let aba: [u8; 3] = bytes[idx..(idx + 3)].try_into().unwrap();
            let bab: [u8; 3] = aba_to_bab(&aba);
            if inside_brackets == 0 {
                if inside_set.contains(&bab) {
                    return true;
                }
                outside_set.insert(aba);
            } else {
                if outside_set.contains(&bab) {
                    return true;
                }
                inside_set.insert(aba);
            }
        }
    }
    false
}

pub fn run_part1() {
    let mut count = 0;
    for line in &utils::read_day_lines(&env!("CARGO_MANIFEST_DIR"), 7) {
        if has_tls_support(line) {
            count += 1;
        }
    }
    println!("{}", count);
}

pub fn run_part2() {
    let mut count = 0;
    for line in &utils::read_day_lines(&env!("CARGO_MANIFEST_DIR"), 7) {
        if has_ssl_support(line) {
            count += 1;
        }
    }
    println!("{}", count);
}
