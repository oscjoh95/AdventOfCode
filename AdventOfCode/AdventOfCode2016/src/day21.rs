use utils;

#[derive(Debug, Copy, Clone)]
enum Instruction {
    SwapPosition(usize, usize),
    SwapLetter(u8, u8),
    RotateRight(usize),
    RotateLeft(usize),
    RotateBasedOnLetter(u8),
    Reverse(usize, usize),
    Move(usize, usize),
}

fn parse_instruction(line: &str) -> Instruction {
    let w: Vec<&str> = line.split_whitespace().collect();

    match w[..] {
        ["swap", "position", a, "with", "position", b] => {
            Instruction::SwapPosition(a.parse().unwrap(), b.parse().unwrap())
        }

        ["swap", "letter", a, "with", "letter", b] => {
            Instruction::SwapLetter(a.as_bytes()[0], b.as_bytes()[0])
        }

        ["rotate", "left", n, _] => Instruction::RotateLeft(n.parse().unwrap()),

        ["rotate", "right", n, _] => Instruction::RotateRight(n.parse().unwrap()),

        ["rotate", "based", "on", "position", "of", "letter", c] => {
            Instruction::RotateBasedOnLetter(c.as_bytes()[0])
        }

        ["reverse", "positions", a, "through", b] => {
            Instruction::Reverse(a.parse().unwrap(), b.parse().unwrap())
        }

        ["move", "position", a, "to", "position", b] => {
            Instruction::Move(a.parse().unwrap(), b.parse().unwrap())
        }

        _ => panic!("Unknown instruction: {line}"),
    }
}

fn parse_instructions() -> Vec<Instruction> {
    let mut v = Vec::new();
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 21) {
        v.push(parse_instruction(&line));
    }
    v
}

fn execute_instruction(password: &mut [u8], instruction: Instruction) {
    match instruction {
        Instruction::SwapPosition(i, j) => password.swap(i, j),
        Instruction::SwapLetter(a, b) => password.swap(
            password.iter().position(|x| *x == a).unwrap(),
            password.iter().position(|x| *x == b).unwrap(),
        ),
        Instruction::RotateRight(steps) => password.rotate_right(steps % password.len()),
        Instruction::RotateLeft(steps) => password.rotate_left(steps % password.len()),
        Instruction::RotateBasedOnLetter(a) => {
            let idx = password.iter().position(|x| *x == a).unwrap();
            let mut steps = idx + 1;
            if idx >= 4 {
                steps += 1;
            }
            password.rotate_right(steps % password.len());
        }
        Instruction::Reverse(i, j) => password[i..=j].reverse(),
        Instruction::Move(i, j) => {
            if i < j {
                password[i..=j].rotate_left(1)
            } else {
                password[j..=i].rotate_right(1);
            }
        }
    }
}

fn reverse_instruction(password: &mut [u8], instruction: Instruction) {
    match instruction {
        Instruction::SwapPosition(i, j) => password.swap(i, j),
        Instruction::SwapLetter(a, b) => password.swap(
            password.iter().position(|x| *x == a).unwrap(),
            password.iter().position(|x| *x == b).unwrap(),
        ),
        Instruction::RotateRight(steps) => password.rotate_left(steps % password.len()),
        Instruction::RotateLeft(steps) => password.rotate_right(steps % password.len()),
        // This is the tricky one to reverse.
        Instruction::RotateBasedOnLetter(a) => {
            fn calc_new_idx(pass: &[u8], a: u8) -> usize {
                let idx = pass.iter().position(|x| *x == a).unwrap();
                let mut steps = idx + 1;
                if idx >= 4 {
                    steps += 1;
                }
                (idx + steps) % pass.len()
            }
            let new_idx = password.iter().position(|x| *x == a).unwrap();
            while calc_new_idx(password, a) != new_idx {
                password.rotate_left(1);
            }
        }
        Instruction::Reverse(i, j) => password[i..=j].reverse(),
        Instruction::Move(i, j) => {
            if i < j {
                password[i..=j].rotate_right(1)
            } else {
                password[j..=i].rotate_left(1);
            }
        }
    }
}

fn scramble_password(password: &mut [u8], instructions: &[Instruction]) {
    for instruction in instructions {
        execute_instruction(password, *instruction);
    }
}

fn unscramble_password(password: &mut [u8], instructions: &[Instruction]) {
    for instruction in instructions.iter().rev() {
        reverse_instruction(password, *instruction);
    }
}

pub fn run_part1() {
    let instructions = parse_instructions();
    let mut password = "fbgdceah".as_bytes().to_vec();
    scramble_password(&mut password, &instructions);
    println!("{:?}", String::from_utf8(password));
}

pub fn run_part2() {
    let instructions = parse_instructions();
    let mut password = "fbgdceah".as_bytes().to_vec();
    unscramble_password(&mut password, &instructions);
    println!("{:?}", String::from_utf8(password));
}
