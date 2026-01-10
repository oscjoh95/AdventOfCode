use std::collections::HashSet;

use utils::{Coords, ORTO_DIRS, read_day_lines};

#[derive(Debug)]
enum Instruction {
    Right(usize),
    Left(usize),
}

fn parse_input() -> Vec<Instruction> {
    read_day_lines(env!("CARGO_MANIFEST_DIR"), 1)[0]
        .split_terminator(", ")
        .map(|s| {
            let (dir, dist) = s.split_at(1);
            match dir {
                "R" => Instruction::Right(dist.parse().expect("Invalid distance")),
                "L" => Instruction::Left(dist.parse().expect("Invalid distance")),
                _ => panic!("Invalid instruction {}", s),
            }
        })
        .collect()
}

fn follow_instructions(instructions: &[Instruction]) -> Coords {
    let mut curr_coords = Coords { i: 0, j: 0 };
    let mut curr_dir = 0; // Start facing north

    for instr in instructions {
        match instr {
            Instruction::Right(dist) => {
                curr_dir = (curr_dir + 1) % ORTO_DIRS.len();
                curr_coords += ORTO_DIRS[curr_dir] * dist;
            }
            Instruction::Left(dist) => {
                curr_dir = (curr_dir + ORTO_DIRS.len() - 1) % ORTO_DIRS.len();
                curr_coords += ORTO_DIRS[curr_dir] * dist;
            }
        }
    }
    curr_coords
}

fn follow_instructions_part2(instructions: &[Instruction]) -> Option<Coords> {
    let mut curr_coords = Coords { i: 0, j: 0 };
    let mut curr_dir = 0; // Start facing north
    let mut curr_dist: usize;
    let mut visited: HashSet<Coords> = HashSet::new();

    for instr in instructions {
        match instr {
            Instruction::Right(dist) => {
                curr_dir = (curr_dir + 1) % ORTO_DIRS.len();
                curr_dist = *dist;
            }
            Instruction::Left(dist) => {
                curr_dir = (curr_dir + ORTO_DIRS.len() - 1) % ORTO_DIRS.len();
                curr_dist = *dist;
            }
        }
        for _ in 0..curr_dist {
            curr_coords += ORTO_DIRS[curr_dir];
            if visited.contains(&curr_coords) {
                return Some(curr_coords);
            }
            visited.insert(curr_coords);
        }
    }
    None
}

pub fn run_part1() {
    let instructions = parse_input();
    let end = follow_instructions(&instructions);
    println!("{}", end.manhattan_distance(&Coords { i: 0, j: 0 }));
}

pub fn run_part2() {
    let instructions = parse_input();
    let end = follow_instructions_part2(&instructions).expect("No location visited twice");
    println!("{}", end.manhattan_distance(&Coords { i: 0, j: 0 }));
}
