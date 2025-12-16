use std::fs;

pub fn read_lines(path: &str) -> Vec<String> {
    fs::read_to_string(path)
        .expect("Failed to read input")
        .lines()
        .map(String::from)
        .collect()
}

pub fn read_day_lines(day: u32) -> Vec<String> {
    println!("Reading input from: input/day{}.txt", day);
    read_lines(&format!("input/day{}.txt", day))
}

#[allow(dead_code)]
#[derive(Eq, PartialEq, Hash, Clone, Copy)]
pub struct Coords{
    pub i: i32,
    pub j: i32,
}
