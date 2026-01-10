use itertools::Itertools;
use std::cmp::max;
use std::collections::HashMap;
use utils;

fn parse_graph(adj: &mut HashMap<String, HashMap<String, i64>>) {
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 13) {
        match line
            .split_ascii_whitespace()
            .collect::<Vec<&str>>()
            .as_slice()
        {
            [
                from,
                "would",
                kind,
                cost,
                "happiness",
                "units",
                "by",
                "sitting",
                "next",
                "to",
                to,
            ] => {
                let mut c: i64 = cost.parse().unwrap();
                if *kind == "lose" {
                    c = -c;
                }

                *adj.entry(from.to_string())
                    .or_insert(HashMap::new())
                    .entry(to.trim_end_matches(".").to_string())
                    .or_insert(c) = c;
            }
            _ => {
                panic!("Bad line: {}", line);
            }
        }
    }
}

fn calculate_arrangement_happiness(
    arrangement: &[&String],
    adj: &HashMap<String, HashMap<String, i64>>,
) -> i64 {
    let mut happiness = 0;
    for i in 0..arrangement.len() {
        happiness += adj[arrangement[i]][arrangement[(i + 1) % arrangement.len()]]
            + adj[arrangement[(i + 1) % arrangement.len()]][arrangement[i]];
    }
    return happiness;
}

// Definitely possible to brute force this. At least for part 1.
// 8 attendees => 8! = ~40000 arrangements for seating.
// Let's go for that for part 1 and see if we need to optimize for part 2 later.
pub fn run_part1() {
    let mut adj: HashMap<String, HashMap<String, i64>> = HashMap::new();
    parse_graph(&mut adj);

    let mut ans = i64::MIN;
    for comb in adj.keys().permutations(adj.keys().len()) {
        ans = max(ans, calculate_arrangement_happiness(comb.as_slice(), &adj));
    }
    println!("{}", ans)
}

// Adding one additional node for part 2 doesn't change much in brute forceablity.
// 9! = ~350000. Good enough for same approach
pub fn run_part2() {
    let mut adj: HashMap<String, HashMap<String, i64>> = HashMap::new();
    parse_graph(&mut adj);

    // Add the apathic myself to the graph
    let mut me_entry: HashMap<String, i64> = HashMap::new();
    for attendee in adj.iter_mut() {
        attendee.1.insert("me".to_string(), 0);
        me_entry.insert(attendee.0.to_string(), 0);
    }
    adj.insert("me".to_string(), me_entry);

    // calculate optimal happiness
    let mut ans = i64::MIN;
    for comb in adj.keys().permutations(adj.keys().len()) {
        ans = max(ans, calculate_arrangement_happiness(comb.as_slice(), &adj));
    }
    println!("{}", ans)
}
