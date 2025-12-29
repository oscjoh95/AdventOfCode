use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};
use std::fs;
use std::ops::Add;

#[allow(dead_code)]
pub fn read_lines(path: &str) -> Vec<String> {
    fs::read_to_string(path)
        .expect("Failed to read input")
        .lines()
        .map(String::from)
        .collect()
}

#[allow(dead_code)]
pub fn read_day_lines(day: u32) -> Vec<String> {
    println!("Reading input from: input/day{}.txt", day);
    read_lines(&format!("input/day{}.txt", day))
}

#[allow(dead_code)]
#[derive(Eq, PartialEq, Hash, Clone, Copy)]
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

#[allow(dead_code)]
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

pub struct UndirectedGraph {
    adj: Vec<Vec<(usize, i64)>>,
    ids: HashMap<String, usize>,
}

#[allow(dead_code)]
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

    // Shortest path visiting all nodes in the graph
    pub fn shortest_path_visiting_all_nodes(&self, from: &str) -> Option<i64> {
        let start = *self.ids.get(from)?;
        let n = self.adj.len();
        let full_mask = (1usize << n) - 1;

        let mut dp = vec![vec![i64::MAX; n]; 1 << n];
        dp[1 << start][start] = 0;

        for mask in 0..full_mask {
            for u in 0..n {
                let cost = dp[mask][u];
                if cost == i64::MAX {
                    continue;
                }

                for &(v, w) in &self.adj[u] {
                    let bit = 1 << v;
                    if mask & bit == 0 {
                        let next = mask | bit;
                        dp[next][v] = dp[next][v].min(cost + w);
                    }
                }
            }
        }
        dp[full_mask].iter().copied().min()
    }

    // Longest path visiting all nodes in the graph
    pub fn longest_path_visiting_all_nodes(&self, from: &str) -> Option<i64> {
        let start = *self.ids.get(from)?;
        let n = self.adj.len();
        let full_mask = (1usize << n) - 1;

        let mut dp = vec![vec![i64::MIN; n]; 1 << n];
        dp[1 << start][start] = 0;

        for mask in 0..full_mask {
            for u in 0..n {
                let cost = dp[mask][u];
                if cost == i64::MIN {
                    continue;
                }

                for &(v, w) in &self.adj[u] {
                    let bit = 1 << v;
                    if mask & bit == 0 {
                        let next = mask | bit;
                        dp[next][v] = dp[next][v].max(cost + w);
                    }
                }
            }
        }
        dp[full_mask].iter().copied().max()
    }
}
