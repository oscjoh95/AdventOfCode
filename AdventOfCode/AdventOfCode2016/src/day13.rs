use std::{
    collections::{HashSet, VecDeque},
    usize,
};

use utils::Coords;

struct Office {
    favourite_number: i32,
}

impl Office {
    pub fn new(favourite_number: i32) -> Self {
        Self { favourite_number }
    }

    fn is_open_space(&self, coords: Coords) -> bool {
        let x = coords.i;
        let y = coords.j;
        let v = x * x + 3 * x + 2 * x * y + y + y * y + self.favourite_number;
        v.count_ones() % 2 == 0
    }

    fn is_valid_coordinates(&self, coords: Coords) -> bool {
        coords.i >= 0 && coords.j >= 0
    }

    fn get_valid_new_coords(&self, curr_coords: Coords, visited: &HashSet<Coords>) -> Vec<Coords> {
        let mut v = Vec::new();
        for d in utils::ORTO_DIRS {
            let new_coords = curr_coords + d;
            if self.is_valid_coordinates(new_coords)
                && !visited.contains(&new_coords)
                && self.is_open_space(new_coords)
            {
                v.push(new_coords);
            }
        }
        v
    }

    // A standard bfs should be enough to find the shortest path as long as we never visit the same node twice.
    pub fn find_shortest_path(&self, from: Coords, to: Coords) -> usize {
        let mut visited: HashSet<Coords> = HashSet::new();
        let mut q: VecDeque<(Coords, usize)> = VecDeque::new(); // (x, y), curr_steps
        q.push_back((from, 0));
        visited.insert(from);

        while q.len() > 0 {
            let (curr, curr_cost) = q.pop_front().unwrap();

            if curr == to {
                return curr_cost;
            }

            for new_coords in self.get_valid_new_coords(curr, &visited) {
                visited.insert(new_coords);
                q.push_back((new_coords, curr_cost + 1));
            }
        }
        usize::MAX // No path to destination found
    }

    // Very similar to find_shortest path but we end at curr_cost == steps and exhaust the full queue
    // then return the number of locations we've seen instead.
    pub fn distinct_locations_in_steps(&self, from: Coords, steps: usize) -> usize {
        let mut visited: HashSet<Coords> = HashSet::new();
        let mut q: VecDeque<(Coords, usize)> = VecDeque::new(); // (x, y), curr_steps
        q.push_back((from, 0));
        visited.insert(from);

        while q.len() > 0 {
            let (curr, curr_cost) = q.pop_front().unwrap();

            if curr_cost == steps {
                continue;
            }

            for new_coords in self.get_valid_new_coords(curr, &visited) {
                visited.insert(new_coords);
                q.push_back((new_coords, curr_cost + 1));
            }
        }
        visited.len()
    }
}

pub fn run_part1() {
    let office = Office::new(
        utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 13)[0]
            .parse()
            .unwrap(),
    );

    println!(
        "{}",
        office.find_shortest_path(Coords { i: 1, j: 1 }, Coords { i: 31, j: 39 })
    );
}

pub fn run_part2() {
    let office = Office::new(
        utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 13)[0]
            .parse()
            .unwrap(),
    );

    println!(
        "{}",
        office.distinct_locations_in_steps(Coords { i: 1, j: 1 }, 50)
    );
}
