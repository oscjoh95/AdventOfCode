use std::collections::{HashMap, HashSet, VecDeque};

use utils::{Coords, ORTO_DIRS};

#[derive(Default)]
struct DuctLayout {
    grid: Vec<Vec<bool>>,
    important_locations: HashMap<usize, Coords>,
}

impl DuctLayout {
    fn get_tile(&self, coords: Coords) -> Option<bool> {
        self.grid
            .get(coords.i as usize)
            .and_then(|row| row.get(coords.j as usize))
            .copied()
    }

    //bfs to find the shortest path between coordinates.
    fn find_shortest_path(&self, from: Coords, to: Coords) -> Option<usize> {
        if self.get_tile(from)? && self.get_tile(to)? {
            let mut q: VecDeque<(Coords, usize)> = VecDeque::new();
            let mut visited: HashSet<Coords> = HashSet::new();

            q.push_back((from, 0));
            visited.insert(from);

            while let Some((curr_cords, steps)) = q.pop_front() {
                if curr_cords == to {
                    return Some(steps);
                }

                for d in ORTO_DIRS {
                    let new_coords = curr_cords + d;
                    if self.get_tile(new_coords).is_some_and(|x| x == true)
                        && visited.insert(new_coords)
                    {
                        q.push_back((new_coords, steps + 1));
                    }
                }
            }
        }
        None // No path found
    }
}

fn parse_input() -> DuctLayout {
    let mut out = DuctLayout::default();

    for (i, line) in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 24)
        .iter()
        .enumerate()
    {
        out.grid.push(
            line.chars()
                .enumerate()
                .map(|(j, c)| match c {
                    '#' => false,
                    '0'..='9' => {
                        out.important_locations.insert(
                            c.to_digit(10).expect("Bad important location number") as usize,
                            Coords {
                                i: i as i32,
                                j: j as i32,
                            },
                        );
                        true
                    }
                    _ => true,
                })
                .collect(),
        )
    }
    out
}

pub fn run_part1() {
    let ducts = parse_input();
    let mut graph = utils::UndirectedGraph::new();
    for i in ducts.important_locations.keys() {
        for j in ducts.important_locations.keys() {
            if i == j {
                continue;
            }
            if let Some(cost) =
                ducts.find_shortest_path(ducts.important_locations[i], ducts.important_locations[j])
            {
                graph.add_edge(&i.to_string(), &j.to_string(), cost as i64);
            }
        }
    }
    println!(
        "{}",
        graph
            .shortest_path_visiting_all_nodes("0")
            .expect("Not able to visit all nodes")
    );
}

pub fn run_part2() {
    let ducts = parse_input();
    let mut graph = utils::UndirectedGraph::new();
    for i in ducts.important_locations.keys() {
        for j in ducts.important_locations.keys() {
            if i == j {
                continue;
            }
            if let Some(cost) =
                ducts.find_shortest_path(ducts.important_locations[i], ducts.important_locations[j])
            {
                graph.add_edge(&i.to_string(), &j.to_string(), cost as i64);
            }
        }
    }
    println!(
        "{}",
        graph
            .shortest_path_visiting_all_nodes_and_return("0")
            .expect("Not able to visit all nodes")
    );
}
