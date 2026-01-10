use std::fmt;
use utils;

#[derive(Debug)]
enum Instruction {
    Rect(usize, usize),         // i,j
    RotateRow(usize, usize),    // i, steps
    RotateColumn(usize, usize), // j, steps
}

struct Display {
    grid: [[bool; 50]; 6],
}

impl fmt::Debug for Display {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        for row in &self.grid {
            writeln!(
                f,
                "{}",
                row.iter()
                    .map(|&c| if c { '#' } else { '.' })
                    .collect::<String>()
            )?;
        }
        Ok(())
    }
}

fn parse_instructions(lines: &[String]) -> Vec<Instruction> {
    let mut instructions = Vec::new();
    for line in lines {
        let mut parts = line.split_ascii_whitespace();
        match (
            parts.next(),
            parts.next(),
            parts.next(),
            parts.next(),
            parts.next(),
        ) {
            (Some("rect"), Some(dims), None, None, None) => {
                let (w, t) = dims.split_once("x").unwrap();
                instructions.push(Instruction::Rect(t.parse().unwrap(), w.parse().unwrap()));
            }
            (Some("rotate"), Some(dim), Some(idx), Some("by"), Some(dist)) => {
                let d = idx.split_once("=").unwrap().1.parse::<usize>().unwrap();
                let di = dist.parse::<usize>().unwrap();
                if dim == "row" {
                    instructions.push(Instruction::RotateRow(d, di));
                } else {
                    instructions.push(Instruction::RotateColumn(d, di));
                }
            }
            _ => {}
        }
    }
    instructions
}

fn rotate_column(col: usize, steps: usize, display: &mut Display) {
    // Accept cloning here as the grid is small 6x50 values
    // Sure it could be done in place but considerging the size it's not worth the effort
    let mut column: Vec<bool> = display.grid.iter().map(|row| row[col].clone()).collect();

    // Rotate column
    column.rotate_right(steps);

    // Write back
    for (row, value) in display.grid.iter_mut().zip(column) {
        row[col] = value;
    }
}

fn rotate_row(row: usize, steps: usize, display: &mut Display) {
    display.grid[row].rotate_right(steps);
}

fn fill_rect(i_max: usize, j_max: usize, display: &mut Display) {
    for row in &mut display.grid[..i_max] {
        for element in &mut row[..j_max] {
            *element = true;
        }
    }
}

// Executes instructions on the passed in display
fn execute_instructions(instructions: &[Instruction], display: &mut Display) {
    for instr in instructions {
        match instr {
            Instruction::Rect(i, j) => fill_rect(*i, *j, display),
            Instruction::RotateColumn(j, steps) => rotate_column(*j, *steps, display),
            Instruction::RotateRow(i, steps) => rotate_row(*i, *steps, display),
        }
    }
}

fn count_lit_pixels(display: &Display) -> i32 {
    display.grid.iter().fold(0, |acc, row| {
        acc + row.iter().fold(0, |acc2, val| acc2 + (*val == true) as i32)
    })
}

pub fn run_part1() {
    let mut display = Display {
        grid: [[false; 50]; 6],
    };
    let instructions = parse_instructions(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 8));
    execute_instructions(&instructions, &mut display);
    println!("{:?}", count_lit_pixels(&display));
}

pub fn run_part2() {
    let mut display = Display {
        grid: [[false; 50]; 6],
    };
    let instructions = parse_instructions(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 8));
    execute_instructions(&instructions, &mut display);
    println!("{:?}", display); // Text reads: AFBUPZBJPS 
}
