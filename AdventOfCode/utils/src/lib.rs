use md5::{Digest, Md5};
use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};
use std::fs;
use std::ops::Mul;
use std::ops::{Add, AddAssign, SubAssign};
use std::path::{Path, PathBuf};

pub fn read_lines<P: AsRef<Path>>(path: P) -> Vec<String> {
    fs::read_to_string(path)
        .expect("Failed to read input")
        .lines()
        .map(String::from)
        .collect()
}

pub fn read_day_lines(root: &str, day: u32) -> Vec<String> {
    let mut path = PathBuf::from(root);
    path.push("input");
    path.push(format!("day{}.txt", day));
    println!("Reading input from: {:?}", path);
    read_lines(path)
}

#[derive(Eq, PartialEq, Hash, Clone, Copy, Debug)]
pub struct Coords {
    pub i: i32,
    pub j: i32,
}
impl Add for Coords {
    type Output = Coords;
    fn add(self, other: Coords) -> Coords {
        Coords {
            i: self.i + other.i,
            j: self.j + other.j,
        }
    }
}
impl AddAssign for Coords {
    fn add_assign(&mut self, rhs: Self) {
        self.i += rhs.i;
        self.j += rhs.j;
    }
}
impl SubAssign for Coords {
    fn sub_assign(&mut self, rhs: Self) {
        self.i -= rhs.i;
        self.j -= rhs.j;
    }
}
impl Mul<usize> for Coords {
    type Output = Coords;
    fn mul(self, other: usize) -> Coords {
        let scalar = i32::try_from(other).expect("scalar too large for i32");
        Coords {
            i: self.i * scalar,
            j: self.j * scalar,
        }
    }
}
impl Mul<&usize> for Coords {
    type Output = Coords;
    fn mul(self, other: &usize) -> Coords {
        let scalar = i32::try_from(*other).expect("scalar too large for i32");
        Coords {
            i: self.i * scalar,
            j: self.j * scalar,
        }
    }
}
impl Coords {
    pub fn manhattan_distance(&self, other: &Coords) -> usize {
        (self.i.abs_diff(other.i) + self.j.abs_diff(other.j))
            .try_into()
            .expect("Distance too large for usize")
    }

    pub fn is_positive(&self) -> bool {
        self.i >= 0 && self.j >= 0
    }

    pub fn is_positive_and_bounded(&self, max_value: Coords) -> bool {
        self.is_positive() && self.i <= max_value.i && self.j <= max_value.j
    }
}
pub const DIRS: [Coords; 8] = [
    Coords { i: -1, j: -1 },
    Coords { i: -1, j: 0 },
    Coords { i: -1, j: 1 },
    Coords { i: 0, j: 1 },
    Coords { i: 1, j: 1 },
    Coords { i: 1, j: 0 },
    Coords { i: 1, j: -1 },
    Coords { i: 0, j: -1 },
];
// Direction vector. idx+ turning right and idx- turning left
pub const ORTO_DIRS: [Coords; 4] = [
    Coords { i: -1, j: 0 }, // Up
    Coords { i: 0, j: 1 },  // Right
    Coords { i: 1, j: 0 },  // Down
    Coords { i: 0, j: -1 }, // Left
];
#[derive(Copy, Clone, Debug)]
pub enum OrtoDirection {
    Up = 0,
    Right = 1,
    Down = 2,
    Left = 3,
}
impl OrtoDirection {
    pub fn coords(&self) -> Coords {
        ORTO_DIRS[*self as usize]
    }

    pub fn to_char(&self) -> char {
        match *self {
            OrtoDirection::Up => 'U',
            OrtoDirection::Right => 'R',
            OrtoDirection::Down => 'D',
            OrtoDirection::Left => 'L',
        }
    }

    pub fn all() -> impl Iterator<Item = OrtoDirection> {
        [
            OrtoDirection::Up,
            OrtoDirection::Right,
            OrtoDirection::Down,
            OrtoDirection::Left,
        ]
        .into_iter()
    }
}

pub struct UndirectedGraph {
    adj: Vec<Vec<(usize, i64)>>,
    ids: HashMap<String, usize>,
}

impl UndirectedGraph {
    pub fn new() -> Self {
        Self {
            adj: Vec::new(),
            ids: HashMap::new(),
        }
    }

    pub fn get_node_names(&self) -> impl Iterator<Item = &String> {
        self.ids.keys()
    }

    fn node_id(&mut self, name: &str) -> usize {
        if let Some(&id) = self.ids.get(name) {
            return id;
        }
        let id = self.adj.len();
        self.adj.push(Vec::new());
        self.ids.insert(name.to_string(), id);
        id
    }

    pub fn add_edge(&mut self, from: &str, to: &str, cost: i64) {
        let u = self.node_id(from);
        let v = self.node_id(to);
        self.adj[u].push((v, cost));
        self.adj[v].push((u, cost));
    }

    // Shortest path from A to B using Dijkstra
    pub fn shortest_path(&self, from: &str, to: &str) -> Option<i64> {
        let start = *self.ids.get(from)?;
        let goal = *self.ids.get(to)?;

        let mut dist = vec![i64::MAX; self.adj.len()];
        let mut heap: BinaryHeap<(Reverse<i64>, usize)> = BinaryHeap::new();

        dist[start] = 0;
        heap.push((Reverse(0), start));

        while let Some((Reverse(cost), u)) = heap.pop() {
            if cost > dist[u] {
                continue;
            }

            if u == goal {
                return Some(cost);
            }

            for &(v, w) in &self.adj[u] {
                let next = cost + w;
                if next < dist[v] {
                    dist[v] = next;
                    heap.push((Reverse(next), v));
                }
            }
        }
        return None;
    }

    fn tsp_dp_generic<F>(&self, start: usize, init: i64, f: F) -> Vec<i64>
    where
        F: Fn(i64, i64) -> i64 + Copy,
    {
        let n = self.adj.len();
        let full_mask = (1usize << n) - 1;

        let mut dp = vec![vec![init; n]; 1 << n];
        dp[1 << start][start] = 0;

        for mask in 0..full_mask {
            for u in 0..n {
                let cost = dp[mask][u];
                if cost == init {
                    continue;
                }

                for &(v, w) in &self.adj[u] {
                    let bit = 1 << v;
                    if mask & bit == 0 {
                        let next = mask | bit;
                        dp[next][v] = f(dp[next][v], cost + w);
                    }
                }
            }
        }

        dp.into_iter().last().unwrap() // dp[full_mask]
    }

    pub fn shortest_path_visiting_all_nodes(&self, from: &str) -> Option<i64> {
        let start = *self.ids.get(from)?;
        let last_row = self.tsp_dp_generic(start, i64::MAX, i64::min);
        last_row.iter().copied().min()
    }

    pub fn shortest_path_visiting_all_nodes_and_return(&self, from: &str) -> Option<i64> {
        let start = *self.ids.get(from)?;
        let last_row = self.tsp_dp_generic(start, i64::MAX, i64::min);
        // Add the cost to return to start from each node
        self.adj
            .iter()
            .enumerate()
            .filter_map(|(u, edges)| {
                let cost_to_return = edges.iter().find(|&&(v, _)| v == start).map(|&(_, w)| w)?;
                last_row.get(u).copied().map(|c| c + cost_to_return)
            })
            .min()
    }

    pub fn longest_path_visiting_all_nodes(&self, from: &str) -> Option<i64> {
        let start = *self.ids.get(from)?;
        let last_row = self.tsp_dp_generic(start, i64::MIN, i64::max);
        last_row.iter().copied().max()
    }

    pub fn longest_path_visiting_all_nodes_and_return(&self, from: &str) -> Option<i64> {
        let start = *self.ids.get(from)?;
        let last_row = self.tsp_dp_generic(start, i64::MIN, i64::max);
        self.adj
            .iter()
            .enumerate()
            .filter_map(|(u, edges)| {
                let cost_to_return = edges.iter().find(|&&(v, _)| v == start).map(|&(_, w)| w)?;
                last_row.get(u).copied().map(|c| c + cost_to_return)
            })
            .max()
    }
}

pub fn lcm(a: usize, b: usize) -> usize {
    a / gcd(a, b) * b
}

pub fn gcd(mut a: usize, mut b: usize) -> usize {
    while b != 0 {
        (a, b) = (b, a % b);
    }
    a
}

pub fn md5_hash(inp: &str) -> String {
    let mut hasher = Md5::new();
    hasher.update(inp.as_bytes());
    let result = hasher.finalize();
    hex::encode(result)
}

pub fn md5_hash_bytes(inp: &[u8]) -> String {
    let mut hasher = Md5::new();
    hasher.update(inp);
    let result = hasher.finalize();
    hex::encode(result)
}

// Bit manipulation
pub mod bits {
    pub fn highest_bit(num: usize) -> usize {
        if num == 0 {
            0
        } else {
            1 << (usize::BITS - 1 - num.leading_zeros()) as usize
        }
    }

    pub fn highest_bit_idx(num: usize) -> Option<usize> {
        (num != 0).then(|| (usize::BITS - 1 - num.leading_zeros()) as usize)
    }
}
