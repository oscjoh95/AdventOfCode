use itertools::Itertools;

use utils;

const FIRST_CODE: u128 = 20151125;
const MULTIPLIER: u128 = 252533;
const DIVIDER: u128 = 33554393;

fn coordinates_to_code_nbr(row: usize, column: usize) -> usize {
    let m = row + column - 1;
    (1..m).sum::<usize>() + row.abs_diff(m) + 1
}

// we know the input will always contain exactly two numbers in the order row, column similar to:
// "To continue, please consult the code grid in the manual.  Enter the code at row 2947, column 3029."
fn parse_input() -> (usize, usize) {
    utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 25)[0]
        .split_ascii_whitespace()
        .filter_map(|token| {
            token
                .trim_end_matches(|c: char| !c.is_ascii_digit())
                .parse::<usize>()
                .ok()
        })
        .collect_tuple()
        .unwrap()
}

fn calculate_code(code_nbr: usize) -> u128 {
    let mut code = FIRST_CODE;
    for _ in 1..code_nbr {
        code = code * MULTIPLIER % DIVIDER;
    }
    code
}

pub fn run_part1() {
    let coords = parse_input();
    println!(
        "{}",
        calculate_code(coordinates_to_code_nbr(coords.0, coords.1))
    );
}

pub fn run_part2() {}
