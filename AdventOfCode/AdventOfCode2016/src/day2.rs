use utils::{self, Coords, OrtoDirection};

//------------ Part 1 ---------------//
fn follow_3x3_instructions(instructions: &[OrtoDirection], coords: &mut Coords) {
    for instr in instructions {
        match instr {
            OrtoDirection::Up => coords.i = (coords.i - 1).max(0),
            OrtoDirection::Down => coords.i = (coords.i + 1).min(2),
            OrtoDirection::Left => coords.j = (coords.j - 1).max(0),
            OrtoDirection::Right => coords.j = (coords.j + 1).min(2),
        }
    }
}

fn coords_to_button(coords: Coords) -> u8 {
    (coords.i * 3 + coords.j + 1)
        .try_into()
        .expect(format!("Double check your coordinates ({},{})", coords.i, coords.j).as_str())
}
// -------------Part 2--------------//

const KEYPAD: [[Option<char>; 5]; 5] = [
    [None, None, Some('1'), None, None],
    [None, Some('2'), Some('3'), Some('4'), None],
    [Some('5'), Some('6'), Some('7'), Some('8'), Some('9')],
    [None, Some('A'), Some('B'), Some('C'), None],
    [None, None, Some('D'), None, None],
];

fn follow_horrible_keypad_instructions(instructions: &[OrtoDirection], coords: &mut Coords) {
    for instr in instructions {
        let new_coords = *coords + instr.coords();
        if let Some(Some(_)) = KEYPAD
            .get(new_coords.i as usize)
            .and_then(|row| row.get(new_coords.j as usize))
        {
            *coords = new_coords;
        }
    }
}

// --------------------------------//

fn parse_line(line: &str) -> Vec<OrtoDirection> {
    line.chars()
        .map(|c| match c {
            'U' => OrtoDirection::Up,
            'D' => OrtoDirection::Down,
            'L' => OrtoDirection::Left,
            'R' => OrtoDirection::Right,
            _ => unreachable!(),
        })
        .collect()
}

fn instructions_per_line(lines: &[String]) -> impl Iterator<Item = Vec<OrtoDirection>> {
    lines.iter().map(|line| parse_line(line))
}

pub fn run_part1() {
    let mut curr_coords: Coords = Coords { i: 1, j: 1 };
    let mut code: String = "".to_string();
    for button_instructions in
        instructions_per_line(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 2))
    {
        follow_3x3_instructions(&button_instructions, &mut curr_coords);
        code += &coords_to_button(curr_coords).to_string();
    }
    println!("{}", code);
}

pub fn run_part2() {
    let mut curr_coords: Coords = Coords { i: 2, j: 0 };
    let mut code: String = "".to_string();
    for button_instructions in
        instructions_per_line(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 2))
    {
        follow_horrible_keypad_instructions(&button_instructions, &mut curr_coords);
        code.push(KEYPAD[curr_coords.i as usize][curr_coords.j as usize].unwrap()); // We know the current coords always point to a valid key
    }
    println!("{}", code);
}
