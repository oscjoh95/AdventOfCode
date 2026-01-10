use std::collections::HashSet;
use utils;

pub fn run_part1() {
    let mut visited: HashSet<utils::Coords> = HashSet::new();
    let mut coords: utils::Coords = utils::Coords { i: 0, j: 0 };
    visited.insert(coords);
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 3) {
        for c in line.chars() {
            match c {
                '^' => coords.i -= 1,
                '>' => coords.j += 1,
                'v' => coords.i += 1,
                '<' => coords.j -= 1,
                _ => (),
            }
            visited.insert(coords);
        }
    }
    println!("{}", visited.len());
}

pub fn run_part2() {
    let mut visited: HashSet<utils::Coords> = HashSet::new();
    let mut santa_coords: utils::Coords = utils::Coords { i: 0, j: 0 };
    let mut robo_coords: utils::Coords = utils::Coords { i: 0, j: 0 };
    visited.insert(santa_coords);
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 3) {
        for (i, c) in line.chars().enumerate() {
            let coords = if i % 2 == 0 {
                &mut santa_coords
            } else {
                &mut robo_coords
            };
            match c {
                '^' => coords.i -= 1,
                '>' => coords.j += 1,
                'v' => coords.i += 1,
                '<' => coords.j -= 1,
                _ => (),
            }
            visited.insert(*coords);
        }
    }
    println!("{}", visited.len());
}
