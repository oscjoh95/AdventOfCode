use utils;

fn get_josephus_survivor(n: usize) -> usize {
    let l = n - utils::bits::highest_bit(n);
    2 * l + 1
}

fn get_josephus_survivor_part2(n: usize) -> usize {
    if n == 1 {
        return 1;
    }

    let mut p = 1;
    while p * 3 <= n {
        p = p * 3;
    }

    if n == p {
        return n;
    } else if n <= 2 * p {
        return n - p;
    } else {
        return 2 * n - 3 * p;
    }
}

pub fn run_part1() {
    println!(
        "{}",
        get_josephus_survivor(
            utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 19)[0]
                .parse::<usize>()
                .expect("Bad input")
        )
    );
}

pub fn run_part2() {
    println!(
        "{}",
        get_josephus_survivor_part2(
            utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 19)[0]
                .parse::<usize>()
                .expect("Bad input"),
        )
    );
}
