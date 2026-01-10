use md5::{Digest, Md5};
use utils;

fn md5_hash(door_id: &str, i: u128) -> Option<String> {
    let mut hasher = Md5::new();
    hasher.update(door_id.as_bytes());
    hasher.update(i.to_string().as_bytes());
    let result = hasher.finalize();
    if result[0] == 0 && result[1] == 0 && result[2] & 0xF0 == 0 {
        return Some(hex::encode(result));
    }
    None
}

/* 
Very slow in debug build. Runs in seconds in release.
*/

pub fn run_part1() {
    let door_id = utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 5)[0].to_owned();
    let mut pass = String::new();
    for i in 0..u128::MAX {
        if let Some(hash) = md5_hash(&door_id, i) {
            pass.push(hash.chars().nth(5).unwrap());
            println!("{pass}");
            if pass.len() == 8 {
                break;
            }
        }
    }
    println!("{pass}")
}

pub fn run_part2() {
    let door_id = utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 5)[0].to_owned();
    let mut pass: [char; 8] = ['x'; 8];
    let mut n = 0;
    for i in 0..u128::MAX {
        if let Some(hash) = md5_hash(&door_id, i)  {
            let pos = hash.chars().nth(5).unwrap() as usize - b'0' as usize;
            if pass.get(pos).is_some_and(|v| *v == 'x') {
                pass[pos] = hash.chars().nth(6).unwrap();
                n += 1;
                println!("{} - {}", pass.iter().collect::<String>(), hash);
                if n == 8 {
                    break;
                }
            }
        }
    }
    println!("{}", pass.iter().collect::<String>());
}
