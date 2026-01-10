use utils;

pub fn run_part1() {
    let mut ans: i32 = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 2) {
        let mut dimensions: Vec<i32> = line.split("x").map(|s| s.parse::<i32>().unwrap()).collect();
        dimensions.sort();

        let l = dimensions[0];
        let h = dimensions[1];
        let w = dimensions[2];

        ans += 2 * (l * w + l * h + h * w) + l * h; // All sides multiplied + slack
    }
    println!("{ans}");
}

pub fn run_part2() {
    let mut ans: i32 = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 2) {
        let mut dimensions: Vec<i32> = line.split("x").map(|s| s.parse::<i32>().unwrap()).collect();
        dimensions.sort();

        let l = dimensions[0];
        let h = dimensions[1];
        let w = dimensions[2];

        ans += 2 * (l + h) + l * h * w; // Smallest perimeter + volume
    }
    println!("{ans}");
}
