use md5::{Digest, Md5};
use utils;

fn md5_hash(inp: &str) -> String {
    let mut hasher = Md5::new();
    hasher.update(inp.as_bytes());
    let result = hasher.finalize();
    hex::encode(result)
}

pub fn run_part1() {
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 4) {
        let mut i = 0;
        loop {
            let mut inp = line.clone();
            inp.push_str(&i.to_string());
            let res = md5_hash(&inp);
            if res.chars().take(5).all(|x| x == '0') {
                break;
            }
            i += 1;
        }
        println!("{i}")
    }
}

pub fn run_part2() {
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 4) {
        let mut i = 0;
        loop {
            let mut inp = line.clone();
            inp.push_str(&i.to_string());
            let res = md5_hash(&inp);
            if res.chars().take(6).all(|x| x == '0') {
                break;
            }
            i += 1;
        }
        println!("{i}")
    }
}
