use std::collections::VecDeque;

use utils::{Coords, OrtoDirection};

fn valid_directions(inp: &[u8]) -> impl Iterator<Item = OrtoDirection> {
    let hash = utils::md5_hash_bytes(inp);
    // Avoid heap allocation, just for fun, no real performance gain.
    // u8 is copy so it will use the stack instead of heap.
    // Alternative would be let bytes = hash.as_bytes()[0..4].to_owned(); which would use the heap to allocate
    // a new vector
    let b0 = hash.as_bytes()[0];
    let b1 = hash.as_bytes()[1];
    let b2 = hash.as_bytes()[2];
    let b3 = hash.as_bytes()[3];
    OrtoDirection::all().filter(move |dir| match dir {
        OrtoDirection::Up => b0 >= b'b',
        OrtoDirection::Down => b1 >= b'b',
        OrtoDirection::Left => b2 >= b'b',
        OrtoDirection::Right => b3 >= b'b',
    })
}

type QState = (Vec<u8>, Coords); // curr_path, curr_coords
fn find_path(salt: &[u8], end_coordinates: Coords, shortest: bool) -> Vec<u8> {
    let mut q: VecDeque<QState> = VecDeque::new();
    q.push_back((Vec::new(), Coords { i: 0, j: 0 }));
    let mut longest: Vec<u8> = Vec::new();

    while let Some((curr_path, curr_coords)) = q.pop_front() {
        if curr_coords == end_coordinates {
            if shortest {
                return curr_path; // Return first path found
            } else if curr_path.len() > longest.len() {
                longest = curr_path;
            }
            continue;
        }

        let mut buf = Vec::with_capacity(salt.len() + curr_path.len());
        buf.extend_from_slice(salt);
        buf.extend_from_slice(&curr_path);

        for d in valid_directions(&buf) {
            let new_coords = curr_coords + d.coords();
            if new_coords.is_positive_and_bounded(end_coordinates) {
                let mut new_path = curr_path.clone();
                new_path.push(d.to_char() as u8);
                q.push_back((new_path, new_coords));
            }
        }
    }

    longest
}

fn find_shortest_path(salt: &[u8], end_coordinates: Coords) -> String {
    find_path(salt, end_coordinates, true).iter().map(|b| *b as char).collect::<String>()
}

fn find_longest_path_len(salt: &[u8], end_coordinates: Coords) -> usize {
    find_path(salt, end_coordinates, false).len()
}

pub fn run_part1() {
    let shortest_path = find_shortest_path(
        utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 17)[0].as_bytes(),
        Coords { i: 3, j: 3 },
    );
    println!("{:?}", shortest_path)
}

pub fn run_part2() {
    let longest_path_len = find_longest_path_len(
        utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 17)[0].as_bytes(),
        Coords { i: 3, j: 3 },
    );
    println!("{:?}", longest_path_len)
}
