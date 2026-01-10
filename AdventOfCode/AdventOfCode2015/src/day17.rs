use itertools::Itertools;
use utils;

fn find_number_of_ways_to_fit_eggnog(
    containers: &[u16],
    amount_eggnog: u16,
    num_containers: usize,
) -> u16 {
    let mut ans = 0;
    for comb in containers.iter().combinations(num_containers) {
        if comb.iter().copied().sum::<u16>() == amount_eggnog {
            ans += 1;
        }
    }
    ans
}

pub fn run_part1() {
    // u16 to ovoid any potential overflow issues
    let containers: Vec<u16> = utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 17)
        .iter()
        .map(|x| x.parse::<u16>().unwrap())
        .collect();
    let mut ans = 0;
    for i in 1..containers.len() + 1 {
        ans += find_number_of_ways_to_fit_eggnog(&containers, 150, i);
    }
    println!("{}", ans);
}

pub fn run_part2() {
    let containers: Vec<u16> = utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 17)
        .iter()
        .map(|x| x.parse::<u16>().unwrap())
        .collect();
    let mut ans = 0;
    let mut num_containers = 1;
    while ans == 0 {
        ans += find_number_of_ways_to_fit_eggnog(&containers, 150, num_containers);
        num_containers += 1;
    }
    println!("{}", ans);
}
