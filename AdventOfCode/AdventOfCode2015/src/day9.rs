use std::cmp;
use utils;

fn parse_graph(graph: &mut utils::UndirectedGraph) {
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 9) {
        match line
            .split_ascii_whitespace()
            .collect::<Vec<&str>>()
            .as_slice()
        {
            [from, "to", to, "=", distance] => {
                graph.add_edge(from, to, distance.parse::<i64>().unwrap());
            }
            _ => {
                println!("Bad line: {}", line);
            }
        }
    }
}

pub fn run_part1() {
    let mut graph = utils::UndirectedGraph::new();
    parse_graph(&mut graph);
    let mut ans = i64::MAX;
    for name in graph.get_node_names() {
        ans = cmp::min(graph.shortest_path_visiting_all_nodes(name).unwrap(), ans);
    }
    println!("{ans}");
}

pub fn run_part2() {
    let mut graph = utils::UndirectedGraph::new();
    parse_graph(&mut graph);
    let mut ans = 0;
    for name in graph.get_node_names() {
        ans = cmp::max(graph.longest_path_visiting_all_nodes(name).unwrap(), ans);
    }
    println!("{ans}");
}
