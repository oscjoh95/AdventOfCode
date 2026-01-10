use utils;

fn parse_input() -> Vec<Vec<bool>> {
    let mut grid: Vec<Vec<bool>> = vec![Vec::new(); 100]; // We know the input is 100x100
    for (i, line) in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 18)
        .iter()
        .enumerate()
    {
        for c in line.chars() {
            match c {
                '.' => grid[i].push(false),
                '#' => grid[i].push(true),
                _ => panic!("Bad input"), // Panic here since it's advent of code and input should be nice.
            }
        }
    }
    grid
}

fn should_toggle(grid: &Vec<Vec<bool>>, coords: utils::Coords) -> bool {
    let mut on_count = 0;
    for d in utils::DIRS {
        let neighbor: utils::Coords = coords + d;
        if neighbor.i < grid.len().try_into().unwrap()
            && 0 <= neighbor.i
            && neighbor.j < grid[0].len().try_into().unwrap()
            && 0 <= neighbor.j
        {
            if grid[neighbor.i as usize][neighbor.j as usize] {
                on_count += 1;
            }
        }
    }
    // A light which is on stays on if 2 or 3 neighbors are on
    if grid[coords.i as usize][coords.j as usize] {
        on_count < 2 || on_count > 3 // Toggle off if more than 3 or less than 2 neighbors are on
    }
    // A light which is off turns on if exactly 3 neighbors are on
    else {
        on_count == 3 // toggle on if exactly 3 neighbors are on
    }
}

fn update_grid(grid: &mut Vec<Vec<bool>>) {
    let mut toggle_coords: Vec<utils::Coords> = Vec::new();
    for i in 0..grid.len() {
        for j in 0..grid[0].len() {
            if should_toggle(
                grid,
                utils::Coords {
                    i: i as i32,
                    j: j as i32,
                },
            ) {
                toggle_coords.push(utils::Coords {
                    i: i as i32,
                    j: j as i32,
                });
            }
        }
    }

    for coord in toggle_coords {
        grid[coord.i as usize][coord.j as usize] = !grid[coord.i as usize][coord.j as usize];
    }
}

fn count_lights_on(grid: &Vec<Vec<bool>>) -> i32 {
    let mut ans = 0;
    for i in 0..grid.len() {
        for j in 0..grid[0].len() {
            if grid[i][j] {
                ans += 1;
            }
        }
    }
    ans
}

fn turn_on_corner_lights(grid: &mut Vec<Vec<bool>>) {
    *grid.first_mut().unwrap().first_mut().unwrap() = true;
    *grid.last_mut().unwrap().first_mut().unwrap() = true;
    *grid.first_mut().unwrap().last_mut().unwrap() = true;
    *grid.last_mut().unwrap().last_mut().unwrap() = true;
}

pub fn run_part1() {
    let mut grid = parse_input();
    for _ in 0..100 {
        update_grid(&mut grid);
    }
    println!("{}", count_lights_on(&grid));
}

pub fn run_part2() {
    let mut grid = parse_input();
    turn_on_corner_lights(&mut grid);
    for _ in 0..100 {
        update_grid(&mut grid);
        turn_on_corner_lights(&mut grid);
    }
    println!("{}", count_lights_on(&grid));
}
