use utils;

#[derive(Debug)]
struct Disc {
    n_positions: usize,
    start_position: usize,
}

impl Disc {
    pub fn is_misaligned_at_time(&self, time: usize) -> bool {
        (time + self.start_position) % self.n_positions != 0
    }
}

// A bit clunky, but it's aoc, it's not about parsing. As long as it works it's fine
fn parse_disc(line: &String) -> Disc {
    let mut numbers = line
        .trim_end_matches(".")
        .split_ascii_whitespace()
        .filter_map(|token| token.parse().ok());
    Disc {
        n_positions: numbers.next().unwrap(),
        start_position: numbers.next().unwrap(),
    }
}

// Assuming each line represents a disc in order from 1-> and that all
// lines has time=0
fn parse_input(lines: &[String]) -> Vec<Disc> {
    let mut v = Vec::new();

    for line in lines {
        v.push(parse_disc(line));
    }
    v
}

fn first_time_to_align(discs: &[Disc]) -> usize {
    // Start with all time valid
    let mut step = 1;
    let mut first_button_press_time = 0;
    // Modify valid button press times for each disc
    for (offset, disc) in discs.iter().enumerate() {
        while disc.is_misaligned_at_time(first_button_press_time + 1 + offset) {
            first_button_press_time += step;
        }
        step = utils::lcm(step, disc.n_positions);
    }
    first_button_press_time
}

pub fn run_part1() {
    let discs = parse_input(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 15));
    println!("{}", first_time_to_align(&discs))
}

pub fn run_part2() {
    let mut discs = parse_input(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 15));
    discs.push(Disc {
        n_positions: 11,
        start_position: 0,
    }); // Add the new disc at the bottom
    println!("{}", first_time_to_align(&discs))
}
