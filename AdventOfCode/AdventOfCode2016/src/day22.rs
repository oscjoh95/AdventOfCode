use std::collections::{HashSet, VecDeque};

use utils::{Coords, ORTO_DIRS};

#[derive(Debug, Clone, Copy, PartialEq)]
enum NodeType {
    Empty,
    Movable,
    Wall,
}

impl NodeType {
    // Ugly, but input shows this is an ok assumption
    fn from_used(used: usize) -> NodeType {
        if used == 0 {
            return Self::Empty;
        } else if used < 100 {
            return Self::Movable;
        }
        Self::Wall
    }
}

#[derive(Clone, Copy)]
struct Node {
    coords: Coords,
    used: usize,
    available: usize,
    node_type: NodeType,
}

impl Node {
    fn can_move_data_to(&self, other: &Node) -> bool {
        // Coords are the id of the node. Can't be two nodes with same coords.
        if self.coords == other.coords {
            return false; // Moving to same node is not allowed
        }
        if self.used == 0 {
            return false; // We can't move data if there's no data
        }
        self.used <= other.available
    }
}

impl std::fmt::Debug for Node {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self.node_type {
            NodeType::Empty => write!(f, "_"),
            NodeType::Movable => write!(f, "."),
            NodeType::Wall => write!(f, "#"),
        }
    }
}

fn parse_coords(node: &str) -> Coords {
    let mut parts = node.split_terminator("-");
    parts.next(); // Skip /dev/grid/node
    Coords {
        i: parts.next().unwrap()[1..].parse().unwrap(),
        j: parts.next().unwrap()[1..].parse().unwrap(),
    }
}

fn parse_input() -> Vec<Node> {
    let mut v = Vec::new();
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 22) {
        let w: Vec<&str> = line.split_ascii_whitespace().collect();
        v.push(Node {
            coords: parse_coords(w[0]),
            used: w[2].trim_end_matches("T").parse().unwrap(),
            available: w[3].trim_end_matches("T").parse().unwrap(),
            node_type: NodeType::from_used(w[2].trim_end_matches("T").parse().unwrap()),
        });
    }
    v
}

fn count_viable_pairs(nodes: &[Node]) -> usize {
    let mut count = 0;
    for i in 0..nodes.len() {
        for j in 0..nodes.len() {
            if nodes[i].can_move_data_to(&nodes[j]) {
                count += 1;
            }
        }
    }
    count
} // 76 + 36*5

pub fn run_part1() {
    let nodes = parse_input();
    println!("{:?}", count_viable_pairs(&nodes));
}

fn convert_to_2d(nodes: &[Node]) -> Vec<Vec<Node>> {
    let mut v = vec![
        Vec::new();
        nodes
            .iter()
            .max_by(|x, y| x.coords.i.cmp(&y.coords.i))
            .unwrap()
            .coords
            .j as usize
            + 1
    ];
    for node in nodes {
        v[node.coords.j as usize].push(*node);
    }
    v
}

fn find_empty_node(nodes: &[Vec<Node>]) -> Coords {
    for i in 0..nodes.len() {
        for j in 0..nodes.first().unwrap().len() {
            if nodes[i][j].node_type == NodeType::Empty {
                return Coords {
                    i: i as i32,
                    j: j as i32,
                };
            }
        }
    }
    Coords { i: 0, j: 0 }
}

fn move_empty_space_to(nodes: &[Vec<Node>], end_coords: Coords) -> usize {
    /* Find empty space and move it with bfs to the coords */
    let mut q: VecDeque<(Coords, usize)> = VecDeque::new();
    let mut visited: HashSet<Coords> = HashSet::new();

    let empty_node = find_empty_node(nodes);
    q.push_back((empty_node, 0));
    visited.insert(empty_node);

    while let Some((curr_coords, steps)) = q.pop_front() {
        if curr_coords == end_coords {
            return steps;
        }

        for d in ORTO_DIRS {
            let new_coords = curr_coords + d;
            if new_coords.is_positive_and_bounded(Coords {
                i: nodes.len() as i32 - 1,
                j: nodes.first().unwrap().len() as i32 - 1,
            }) {
                if !visited.contains(&new_coords)
                    && nodes[new_coords.i as usize][new_coords.j as usize].node_type
                        == NodeType::Movable
                {
                    visited.insert(new_coords);
                    q.push_back((new_coords, steps + 1));
                }
            }
        }
    }
    0
}

fn move_data_all_the_way_to_the_left(data_coords: Coords) -> usize {
    /* Move the data from the coords to the tile all the way to the left. Assuming the empty space is just to the left of the data coords */
    1 + (data_coords.j as usize - 1) * 5
}

pub fn run_part2() {
    let d_nodes = convert_to_2d(&parse_input());
    println!(
        "{}",
        move_empty_space_to(
            &d_nodes,
            Coords {
                i: 0,
                j: d_nodes.first().unwrap().len() as i32 - 2
            }
        ) + move_data_all_the_way_to_the_left(Coords {
            i: 0,
            j: d_nodes.first().unwrap().len() as i32 - 1
        })
    )
}
