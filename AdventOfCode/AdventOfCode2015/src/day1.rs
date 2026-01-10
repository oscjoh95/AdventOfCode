use utils;

pub fn run_part1() {
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 1) {
        let mut floor = 0;
        for c in line.chars() {
            if c == '(' {
                floor += 1;
            } else {
                floor -= 1;
            }
        }
        println!("{}", floor);
    }
}

pub fn run_part2() {
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 1) {
        let mut floor = 0;
        let mut index = 0;

        for c in line.chars() {
            index += 1;
            match c {
                '(' => floor += 1,
                ')' => floor -= 1,
                _ => (),
            }
            if floor == -1 {
                break;
            }
        }
        println!("{}", index);
    }
}
