use std::{u128, usize};

use itertools::Itertools;
use utils;

fn parse_input() -> Vec<usize> {
    utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 24)
        .iter()
        .map(|line| line.parse().unwrap())
        .collect()
}

fn can_partition(
    packages: &[usize],
    used: &mut Vec<bool>,
    start: usize,
    current_sum: usize,
    target: usize,
    groups: usize,
) -> bool {
    if groups == 1 {
        return packages
            .iter()
            .enumerate()
            .filter(|(i, _)| !used[*i])
            .map(|(_, v)| *v)
            .sum::<usize>()
            == target;
    }
    if current_sum == target {
        return can_partition(packages, used, 0, 0, target, groups - 1);
    }
    for i in start..packages.len() {
        if used[i] {
            continue;
        }
        let next = current_sum + packages[i];
        if next > target {
            continue;
        }

        used[i] = true;

        if can_partition(packages, used, i + 1, next, target, groups) {
            return true;
        }
        used[i] = false;
    }
    false
}

fn find_best_partition_qe(packages: &[usize], partitions: usize) -> u128 {
    let config_sum: usize = packages.iter().sum::<usize>() / partitions;
    let mut best_qe = u128::MAX;
    let n = packages.len();

    // Enough to iterate up to nbr packages/partitions as the best solution can't be larger than that. Then one of the other
    // partitions would be smaller.
    for i in 1..packages.len() / partitions {
        // work with indices
        for config in (0..n).combinations(i) {
            let mut sum = 0;
            let mut qe = 1;

            for &idx in &config {
                sum += packages[idx];
                if sum > config_sum {
                    break;
                }
                qe *= packages[idx] as u128;
            }

            // prune on qe and sum
            if sum != config_sum || qe >= best_qe {
                continue;
            }

            // check if we can find a vlaid configuration from this first configuration
            let mut used = vec![false; packages.len()]
                .iter()
                .enumerate()
                .map(|(i, _)| config.contains(&i))
                .collect();
            if can_partition(packages, &mut used, 0, 0, config_sum, partitions - 1) {
                best_qe = qe;
            }
        }
        if best_qe != u128::MAX {
            break;
        }
    }
    best_qe
}

pub fn run_part1() {
    let mut packages = parse_input();
    // Sort in reverse order for faster pruning
    packages.sort_unstable_by(|a, b| b.cmp(a));
    let qe = find_best_partition_qe(&packages, 3);
    println!("{qe}")
}

pub fn run_part2() {
    let mut packages = parse_input();
    // Sort in reverse order for faster pruning
    packages.sort_unstable_by(|a, b| b.cmp(a));
    let qe = find_best_partition_qe(&packages, 4);
    println!("{qe}")
}
