use utils;

fn read_input() -> Vec<u8> {
    utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 11)
        .into_iter()
        .next()
        .unwrap()
        .into_bytes()
}

fn check_pass(pass: &[u8]) -> bool {
    // Criteria 1 and 2
    let mut straight = false;
    for i in 0..pass.len() {
        if i <= pass.len() - 3 && pass[i + 1] == pass[i] + 1 && pass[i + 2] == pass[i + 1] + 1 {
            straight = true;
        }
        if pass[i] == b'i' || pass[i] == b'o' || pass[i] == b'l' {
            return false;
        }
    }
    // criteria 3
    let mut i = 0;
    let mut overlapping_pairs = 0;
    while i < pass.len() - 1 {
        if pass[i] == pass[i + 1] {
            overlapping_pairs += 1;
            i += 1;
        }
        i += 1;
    }
    return straight && overlapping_pairs >= 2;
}

fn increment_pass(pass: &mut [u8]) -> () {
    // lowercase letters 97 <= c <= 122
    for i in (0..pass.len()).rev() {
        pass[i] += 1;
        if pass[i] > b'z' {
            pass[i] = b'a';
        } else {
            break;
        }
    }
}

pub fn run_part1() {
    let mut pass: Vec<u8> = read_input();

    while !check_pass(&pass) {
        increment_pass(&mut pass);
    }
    println!("{}", str::from_utf8(&pass).unwrap());
}

// Same as part 1 but do it twice
pub fn run_part2() {
    let mut pass: Vec<u8> = read_input();

    while !check_pass(&pass) {
        increment_pass(&mut pass);
    }
    increment_pass(&mut pass);
    while !check_pass(&pass) {
        increment_pass(&mut pass);
    }
    println!("{}", str::from_utf8(&pass).unwrap());
}
