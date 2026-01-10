use utils;

#[derive(Debug)]
struct Range {
    from: usize,
    to: usize,
}

impl Range {
    pub fn merge(&mut self, other: &Range) -> bool {
        // Only merge if overlapping or touching
        if self.from <= other.to + 1 && self.to + 1 >= other.from {
            self.from = self.from.min(other.from);
            self.to = self.to.max(other.to);
            return true; // merged
        }
        false // not merged
    }
}

fn parse_input() -> Vec<Range> {
    let mut v = Vec::new();
    for range in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 20)
        .iter()
        .map(|line| line.split_once("-").unwrap())
    {
        v.push(Range {
            from: range.0.parse().unwrap(),
            to: range.1.parse().unwrap(),
        });
    }
    v
}

// Returns the number of merged ranges
fn merge_all(ranges: &mut Vec<Range>) -> usize {
    let mut count = 0;
    let mut i = ranges.len();
    while i > 1 {
        i -= 1;

        let merged = {
            let (left, right) = ranges.split_at_mut(i);
            let a = &mut left[i - 1];
            let b = &right[0];
            a.merge(b)
        };

        if merged {
            ranges.remove(i);
            count += 1;
        }
    }
    count
}

pub fn run_part1() {
    let mut ranges = parse_input();
    ranges.sort_by_key(|r| r.from); // Sort to make merging work correctly
    merge_all(&mut ranges);
    println!("{}", ranges[0].to + 1); // Print first non blocked value
}

pub fn run_part2() {
    let mut ranges = parse_input();
    ranges.sort_by_key(|r| r.from); // Sort to make merging work correctly
    while merge_all(&mut ranges) != 0 {}

    let mut unblocked_ips = ranges
        .windows(2)
        .map(|r| r[1].from - r[0].to - 1) // -1 as ranges are inclusive
        .sum::<usize>();

    // Handle beginning and end of ip ranges
    unblocked_ips += ranges.first().unwrap().from;
    unblocked_ips += 4294967295 - ranges.last().unwrap().to;

    println!("{}", unblocked_ips); // Print number of unblocked ips
}
