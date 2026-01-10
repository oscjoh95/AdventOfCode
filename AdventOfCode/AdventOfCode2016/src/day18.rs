use utils;

struct Row {
    row: Vec<bool>,
    safe_count: usize,
}

impl Row {
    fn new(row: Vec<bool>) -> Self {
        let safe_count = row.iter().filter(|&&tile| !tile).count();
        Self {
            row: row,
            safe_count: safe_count,
        }
    }

    fn get_safe_tiles(&self) -> usize {
        self.safe_count
    }

    fn is_safe(&self, idx: isize) -> bool {
        if idx < 0 || idx >= self.row.len() as isize {
            false
        } else {
            self.row[idx as usize]
        }
    }

    fn generate_next_row(&self) -> Row {
        let mut new_row = Row {
            row: Vec::new(),
            safe_count: 0,
        };

        for i in 0..self.row.len() {
            let left = self.is_safe(i as isize - 1) as u8;
            let center = self.is_safe(i as isize) as u8;
            let right = self.is_safe(i as isize + 1) as u8;
            let tile = matches!(
                (left << 2) | (center << 1) | right,
                0b001 | 0b100 | 0b110 | 0b011
            );
            new_row.safe_count += !tile as usize;
            new_row.row.push(tile);
        }

        new_row
    }
}

fn parse_input() -> Vec<bool> {
    let mut v = Vec::new();
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 18) {
        for c in line.chars() {
            v.push(c == '^');
        }
    }
    v
}

pub fn run_part1() {
    let mut row = Row::new(parse_input());
    let mut count = row.get_safe_tiles();
    for _ in 0..39 {
        row = row.generate_next_row();
        count += row.get_safe_tiles();
    }
    println!("{}", count)
}

pub fn run_part2() {
    let mut row = Row::new(parse_input());
    let mut count = row.get_safe_tiles();
    for _ in 0..399999 {
        row = row.generate_next_row();
        count += row.get_safe_tiles();
    }
    println!("{}", count)
}
