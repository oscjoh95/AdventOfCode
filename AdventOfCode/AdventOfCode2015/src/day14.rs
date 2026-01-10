use std::cmp::{max, min};
use utils;

struct Reindeer {
    speed: u64,
    moving_time: u64,
    resting_time: u64,
}

fn parse_input(reindeers: &mut Vec<Reindeer>) {
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 14) {
        match line
            .split_ascii_whitespace()
            .collect::<Vec<&str>>()
            .as_slice()
        {
            [
                _name,
                "can",
                "fly",
                speed,
                "km/s",
                "for",
                moving_time,
                "seconds,",
                "but",
                "then",
                "must",
                "rest",
                "for",
                resting_time,
                "seconds.",
            ] => reindeers.push(Reindeer {
                speed: speed.parse().unwrap(),
                moving_time: moving_time.parse().unwrap(),
                resting_time: resting_time.parse().unwrap(),
            }),
            _ => panic!("Bad input line"),
        }
    }
}

fn calculate_distance_covered(r: &Reindeer, race_time: u64) -> u64 {
    let cycle_time = r.moving_time + r.resting_time;
    let mut distance = 0;
    distance += race_time / cycle_time * (r.moving_time * r.speed);

    // Last cycle
    // Yes, this looks a bit weird, but integer division trunactes the decimals of race_time/cycle_time
    // to get the number of full cycles before multiplying by cycle_time again.
    let left = race_time - race_time / cycle_time * cycle_time;
    distance += min(left, r.moving_time) * r.speed;
    distance
}

fn simulate_race(reindeers: &Vec<Reindeer>, race_time: u64) -> u64 {
    let mut distances: Vec<u64> = vec![0; reindeers.len()];
    let mut points: Vec<u64> = vec![0; reindeers.len()];
    for i in 1..=race_time {
        for j in 0..reindeers.len() {
            distances[j] = calculate_distance_covered(&reindeers[j], i);
        }
        // Give one point to each reindeer in the lead
        for j in distances
            .iter()
            .enumerate()
            .filter(|x| x.1 == distances.iter().max().unwrap())
        {
            points[j.0] += 1;
        }
    }
    *points.iter().max().unwrap()
}

pub fn run_part1() {
    let mut reindeers: Vec<Reindeer> = Vec::new();
    parse_input(&mut reindeers);

    let mut ans = 0;
    for r in reindeers {
        ans = max(ans, calculate_distance_covered(&r, 2503));
    }
    println!("{ans}");
}

pub fn run_part2() {
    let mut reindeers: Vec<Reindeer> = Vec::new();
    parse_input(&mut reindeers);

    let ans = simulate_race(&reindeers, 2503);
    println!("{ans}");
}
