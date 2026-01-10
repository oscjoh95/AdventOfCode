use std::collections::HashMap;
use utils;

fn get_input(lines: &[String]) -> Vec<HashMap<char, usize>> {
    // Assume all of the strings are the same length. Otherwise we don't know what to do anyway
    let mut out = vec![HashMap::new(); lines[0].len()];

    for line in lines {
        line.chars().enumerate().for_each(|(i, c)| {
            out[i].entry(c).and_modify(|v| *v += 1).or_insert(1);
        });
    }
    out
}

fn get_from_freq(
    freq: &[HashMap<char, usize>],
    compare: impl Fn(&(&char, &usize), &(&char, &usize)) -> std::cmp::Ordering,
) -> String {
    let mut out: String = String::new();
    // Take the character according to comparison
    for fr in freq {
        out.push(*fr.iter().max_by(&compare).unwrap().0);
    }
    out
}

pub fn run_part1() {
    let inp = get_input(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 6));
    println!("{}", get_from_freq(&inp, |a, b| a.1.cmp(b.1)));
}

pub fn run_part2() {
    let inp = get_input(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 6));
    println!("{}", get_from_freq(&inp, |a, b| b.1.cmp(a.1)));
}
