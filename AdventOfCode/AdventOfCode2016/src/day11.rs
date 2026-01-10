use std::collections::{HashMap, HashSet, VecDeque};
use utils;

/*
Supports up to 8 elements.
microchips are encoded in high 8 bits and generators are encoded in the low 8 bits
*/
#[derive(Debug, Copy, Clone, Hash, PartialEq, Eq)]
struct Floor {
    microchips: u16,
    generators: u16,
}

impl Floor {
    pub fn is_safe(&self) -> bool {
        self.generators == 0 || (!self.generators & (self.microchips >> CHIP_SHIFT)) == 0
    }

    pub fn has_all(&self, n_elements: usize) -> bool {
        self.generators == (1 << n_elements) - 1
            && (self.microchips >> CHIP_SHIFT) == (1 << n_elements) - 1
    }
}

const CHIP_SHIFT: usize = 8;

type StateKey = u128;

// Used for part 1 but too slow for part 2. Moved to canonical state below instead
fn encode_state(floors: &[Floor], elevator: usize) -> StateKey {
    let mut key: u128 = elevator as u128; // low 2 bits
    for (i, floor) in floors.iter().enumerate() {
        let shift = 2 + i * 16 * 2; // 16 bits per generators/microchips
        key |= (floor.generators as u128) << shift;
        key |= (floor.microchips as u128) << (shift + 16);
    }
    key
}

fn encode_canonical_state(floors: &[Floor], elevator: usize, n_elements: usize) -> StateKey {
    // (gen_floor, chip_floor) for each element
    let mut pairs: Vec<(usize, usize)> = Vec::with_capacity(n_elements);

    for i in 0..n_elements {
        let mut gen_floor = 0;
        let mut chip_floor = 0;
        for (f_idx, f) in floors.iter().enumerate() {
            if (f.generators & (1 << i)) != 0 {
                gen_floor = f_idx;
            }
            if (f.microchips >> CHIP_SHIFT & (1 << i)) != 0 {
                chip_floor = f_idx;
            }
        }
        pairs.push((gen_floor, chip_floor));
    }

    // sort by generator-floor, then chip-floor
    pairs.sort_unstable();

    // pack into a single u128
    let mut key = elevator as u128;
    for (i, &(g, c)) in pairs.iter().enumerate() {
        let shift = 4 + i * 8; // adjust depending on max 4 floors
        key |= (g as u128) << shift;
        key |= (c as u128) << (shift + 2);
    }
    key
}

// One floor for each line, and they seem to be in order.
fn parse_input(lines: &[String]) -> Vec<Floor> {
    let mut element_idxs: HashMap<String, usize> = HashMap::new();
    let mut floors = Vec::new();
    for line in lines {
        let cleaned = line.replace(",", "").replace(".", "").replace("and", "");

        let parts: Vec<&str> = cleaned.split_whitespace().collect();
        let mut i = 0;
        let mut generators = 0;
        let mut microchips = 0;
        while i < parts.len() {
            match parts[i] {
                "generator" => {
                    let element = parts[i - 1].to_string();
                    let n = element_idxs.len();
                    let idx = element_idxs.entry(element).or_insert(n);
                    generators |= 1 << *idx;
                }
                "microchip" => {
                    // format: hydrogen-compatible microchip
                    let element = parts[i - 1].split('-').next().unwrap().to_string();
                    let n = element_idxs.len();
                    let idx = element_idxs.entry(element).or_insert(n);
                    microchips |= 1 << *idx;
                }
                _ => {}
            }
            i += 1;
        }
        floors.push(Floor {
            microchips: (microchips << CHIP_SHIFT),
            generators: generators,
        })
    }
    floors
}

fn gen_new_states(curr_floors: &[Floor], curr_elevator_pos: usize) -> Vec<(Vec<Floor>, usize)> {
    let mut new_states = Vec::new();

    let gens = curr_floors[curr_elevator_pos].generators;
    let chips = curr_floors[curr_elevator_pos].microchips;

    let mut moves = Vec::new();
    let available = gens | chips;

    // iterate each set bit
    let mut a = available;
    while a != 0 {
        let b1 = a & (!a + 1); // lowest set bit
        a &= a - 1;

        // single-item move
        moves.push(b1);

        // pair with remaining bits
        let mut b = a;
        while b != 0 {
            let b2 = b & (!b + 1);
            b &= b - 1;

            moves.push(b1 | b2);
        }
    }

    // Try moves
    for m in moves {
        let gen_moves = m & ((1 << CHIP_SHIFT) - 1);
        let chip_moves = m & !((1 << CHIP_SHIFT) - 1);

        // Elevator up
        if curr_elevator_pos + 1 < curr_floors.len() {
            let mut floors = curr_floors.to_vec();
            floors[curr_elevator_pos].generators &= !gen_moves;
            floors[curr_elevator_pos].microchips &= !chip_moves;
            if floors[curr_elevator_pos].is_safe() {
                let dst = &mut floors[curr_elevator_pos + 1];
                dst.generators |= gen_moves;
                dst.microchips |= chip_moves;
                if dst.is_safe() {
                    new_states.push((floors, curr_elevator_pos + 1));
                }
            }
        }
        // Elevator down
        if curr_elevator_pos > 0 {
            let mut floors = curr_floors.to_vec();
            floors[curr_elevator_pos].generators &= !gen_moves;
            floors[curr_elevator_pos].microchips &= !chip_moves;
            if floors[curr_elevator_pos].is_safe() {
                let dst = &mut floors[curr_elevator_pos - 1];
                dst.generators |= gen_moves;
                dst.microchips |= chip_moves;
                if dst.is_safe() {
                    new_states.push((floors, curr_elevator_pos - 1));
                }
            }
        }
    }

    new_states
}

fn find_least_moves(floors: Vec<Floor>, n_elements: usize) -> usize {
    let mut q: VecDeque<(Vec<Floor>, usize, usize)> = VecDeque::new(); // Floor states + elevator pos + curr_moves
    let mut visited: HashSet<StateKey> = HashSet::new();
    q.push_back((floors, 0, 0));

    while q.len() > 0 {
        let (curr_floors, curr_elevator_pos, curr_moves) = q.pop_front().unwrap();

        if curr_floors[3].has_all(n_elements) {
            return curr_moves;
        }

        for (new_floors, new_elevator_pos) in gen_new_states(&curr_floors, curr_elevator_pos) {
            let key = encode_canonical_state(&new_floors, new_elevator_pos, n_elements);
            if visited.insert(key) {
                q.push_back((new_floors, new_elevator_pos, curr_moves + 1));
            }
        }
    }
    0
}

pub fn run_part1() {
    let floors = parse_input(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 11));
    println!("{:?}", find_least_moves(floors, 5))
}

pub fn run_part2() {
    let mut floors = parse_input(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 11));
    // Add extra chips and gens on floor 1. these can be encoded in pos 6 and 7
    floors[0].generators |= (1 << 5) | (1 << 6);
    floors[0].microchips |= ((1 << 5) | (1 << 6)) << CHIP_SHIFT;

    println!("{:?}", find_least_moves(floors, 7))
}
