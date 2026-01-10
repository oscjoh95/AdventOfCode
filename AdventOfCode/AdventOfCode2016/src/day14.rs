use itertools::{Itertools, all};
use md5::{Digest, Md5};
use std::collections::{HashSet, VecDeque};
use utils;

fn find_x_of_a_kind(hash: &str) -> (Option<u8>, Option<u8>) {
    let mut three_of_a_kind = None;
    let mut five_of_a_kind = None;
    let bytes = hash.as_bytes();
    for (i, x) in bytes.iter().enumerate() {
        if three_of_a_kind.is_none()
            && i + 2 < bytes.len()
            && *x == bytes[i + 1]
            && *x == bytes[i + 2]
        {
            three_of_a_kind = Some(*x);
        }
        if five_of_a_kind.is_none()
            && i + 4 < bytes.len()
            && all(bytes[i..i + 5].iter(), |b| *b == *x)
        {
            five_of_a_kind = Some(*x)
        }
    }
    (three_of_a_kind, five_of_a_kind)
}

fn md5_hash(inp: &str, i: usize) -> String {
    let mut hasher = Md5::new();
    hasher.update(inp.as_bytes());
    hasher.update(i.to_string().as_bytes());
    let result = hasher.finalize();
    hex::encode(result)
}

fn stretched_md5_hash(inp: &str, i: usize) -> String {
    let mut hasher = Md5::new();
    hasher.update(inp.as_bytes());
    hasher.update(i.to_string().as_bytes());
    let mut result = hasher.finalize_reset();
    let mut next_inp = hex::encode(result);
    for _ in 0..2016 {
        hasher.update(next_inp.as_bytes());
        result = hasher.finalize_reset();
        next_inp = hex::encode(result);
    }
    next_inp
}

// Can't be bothered to come up with a good function name..
fn find_64th_hash(hashing_func: fn(&str, usize) -> String) -> usize {
    let mut hash_indices: HashSet<usize> = HashSet::new();
    let mut three_of_kind: VecDeque<(usize, u8)> = VecDeque::new();
    let salt = &utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 14)[0];
    let mut first_64_idx: Option<usize> = None;
    for i in 0.. {
        let hash = hashing_func(&salt, i);
        let (three, five) = find_x_of_a_kind(&hash);

        // First, check if we have any three of a kinds matching to the five of a kinds
        if let Some(c) = five {
            for x in &three_of_kind {
                if x.1 == c {
                    // Found a three of a kind that's within 1000 hashes
                    hash_indices.insert(x.0);
                    if first_64_idx.is_none() && hash_indices.len() == 64 {
                        first_64_idx = Some(x.0);
                    };
                    println!("Found good hash at {}", x.0);
                }
            }
        }

        // Add the three of a kinds that we just found
        if let Some(x) = three {
            three_of_kind.push_back((i, x));
        }

        // Remove three of a kinds that's more than 1000 indices back
        while let Some(&(idx, _)) = three_of_kind.front() {
            if i - idx > 1000 {
                three_of_kind.pop_front();
            } else {
                break;
            }
        }

        // We need to check five of a kinds up to at least 1000 indeces after the we found 64 hashes.
        // The reason is that we might verify an earlier hash than the 64th that we found with a later five of a kind
        if first_64_idx.is_some_and(|idx| i > idx + 1000) {
            return *hash_indices.iter().sorted().nth(63).unwrap();
        }
    }
    unreachable!()
}

pub fn run_part1() {
    println!("{}", find_64th_hash(md5_hash));
}

pub fn run_part2() {
    println!("{}", find_64th_hash(stretched_md5_hash));
}
