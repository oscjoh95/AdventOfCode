use utils;

fn toggle(grid: &mut Vec<Vec<bool>>, x1: usize, x2: usize, y1: usize, y2: usize) {
    for i in x1..=x2 {
        for j in y1..=y2 {
            grid[i][j] = !grid[i][j];
        }
    }
}

fn turn(grid: &mut Vec<Vec<bool>>, x1: usize, x2: usize, y1: usize, y2: usize, on: bool) {
    for i in x1..=x2 {
        for j in y1..=y2 {
            grid[i][j] = on;
        }
    }
}

pub fn run_part1() {
    let mut grid: Vec<Vec<bool>> = vec![vec![false; 1000]; 1000];

    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 6) {
        let tokens: Vec<&str> = line.split_ascii_whitespace().collect();
        let end: Vec<usize> = tokens[tokens.len() - 1]
            .split(',')
            .map(|x| x.parse::<usize>().unwrap())
            .collect();
        let start: Vec<usize> = tokens[tokens.len() - 3]
            .split(',')
            .map(|x| x.parse::<usize>().unwrap())
            .collect();
        if tokens[0] == "toggle" {
            toggle(&mut grid, start[0], end[0], start[1], end[1]);
        } else if tokens[1] == "on" {
            turn(&mut grid, start[0], end[0], start[1], end[1], true);
        } else {
            // turn off
            turn(&mut grid, start[0], end[0], start[1], end[1], false);
        }
    }

    let mut count = 0;
    for i in 0..grid.len() {
        for j in 0..grid[0].len() {
            if grid[i][j] == true {
                count += 1;
            }
        }
    }

    println!("{}", count);
}

fn change_brightness(
    grid: &mut Vec<Vec<i32>>,
    x1: usize,
    x2: usize,
    y1: usize,
    y2: usize,
    val: i32,
) {
    for i in x1..=x2 {
        for j in y1..=y2 {
            grid[i][j] += val;
            if grid[i][j] < 0 {
                grid[i][j] = 0;
            }
        }
    }
}

pub fn run_part2() {
    let mut grid: Vec<Vec<i32>> = vec![vec![0; 1000]; 1000];

    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 6) {
        // Toggle
        let tokens: Vec<&str> = line.split_ascii_whitespace().collect();
        let end: Vec<usize> = tokens[tokens.len() - 1]
            .split(',')
            .map(|x| x.parse::<usize>().unwrap())
            .collect();
        let start: Vec<usize> = tokens[tokens.len() - 3]
            .split(',')
            .map(|x| x.parse::<usize>().unwrap())
            .collect();
        if tokens[0] == "toggle" {
            change_brightness(&mut grid, start[0], end[0], start[1], end[1], 2);
        } else if tokens[1] == "on" {
            change_brightness(&mut grid, start[0], end[0], start[1], end[1], 1);
        } else {
            // turn off
            change_brightness(&mut grid, start[0], end[0], start[1], end[1], -1);
        }
    }

    let mut total_brightness = 0;
    for i in 0..grid.len() {
        for j in 0..grid[0].len() {
            total_brightness += grid[i][j];
        }
    }
    println!("{}", total_brightness);
}
