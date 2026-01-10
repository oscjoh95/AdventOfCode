use utils;

#[derive(Debug)]
enum Instruction {
    Half(usize),
    Triple(usize),
    Increment(usize),
    Jump(i32),
    JumpEqual(usize, i32),
    JumpOne(usize, i32),
}

#[derive(Default)]
struct Computer {
    registers: Vec<usize>,
    current_instruction: usize,
    program: Vec<Instruction>,
}

impl Computer {
    pub fn new() -> Self {
        Self {
            registers: vec![0; 2],
            current_instruction: 0,
            program: Vec::new(),
        }
    }

    pub fn set_registers(&mut self, reg_values: &[usize]) {
        self.registers = reg_values.to_vec(); // Copy is ok for small number of registers
    }

    fn apply_offset(&mut self, offset: i32) {
        // Should be safe as we are sure of no negative overflow in aoc
        self.current_instruction = (self.current_instruction as isize + offset as isize) as usize;
    }

    pub fn run(&mut self) {
        while self.current_instruction < self.program.len() {
            match self.program[self.current_instruction] {
                Instruction::Half(reg) => {
                    self.registers[reg] /= 2;
                }
                Instruction::Triple(reg) => {
                    self.registers[reg] *= 3;
                }
                Instruction::Increment(reg) => {
                    self.registers[reg] += 1;
                }
                // Offsets -1 as we alway increment the instruction counter at the end of the loop
                Instruction::Jump(offset) => {
                    self.apply_offset(offset - 1);
                }
                Instruction::JumpEqual(reg, offset) => {
                    if self.registers[reg] % 2 == 0 {
                        self.apply_offset(offset - 1);
                    }
                }
                Instruction::JumpOne(reg, offset) => {
                    if self.registers[reg] == 1 {
                        self.apply_offset(offset - 1);
                    }
                }
            }
            self.current_instruction += 1;
        }
    }
}

fn get_register(reg: &str) -> usize {
    match reg {
        "a" => 0,
        "b" => 1,
        _ => panic!("Bad register"),
    }
}

fn parse_input() -> Vec<Instruction> {
    let mut instructions = Vec::new();
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 23) {
        let mut parts = line.split_ascii_whitespace();
        match (parts.next(), parts.next(), parts.next()) {
            (Some("hlf"), Some(reg), None) => {
                instructions.push(Instruction::Half(get_register(reg)))
            }
            (Some("tpl"), Some(reg), None) => {
                instructions.push(Instruction::Triple(get_register(reg)))
            }
            (Some("inc"), Some(reg), None) => {
                instructions.push(Instruction::Increment(get_register(reg)))
            }
            (Some("jmp"), Some(offset), None) => {
                instructions.push(Instruction::Jump(offset.parse().unwrap()))
            }
            (Some("jie"), Some(reg), Some(offset)) => instructions.push(Instruction::JumpEqual(
                get_register(reg.trim_end_matches(",")),
                offset.parse().unwrap(),
            )),
            (Some("jio"), Some(reg), Some(offset)) => instructions.push(Instruction::JumpOne(
                get_register(reg.trim_end_matches(",")),
                offset.parse().unwrap(),
            )),
            _ => panic!("Unknown instruction"),
        }
    }
    instructions
}

pub fn run_part1() {
    let mut computer = Computer::new();
    computer.program = parse_input();

    computer.run();

    println!("{}", computer.registers[1]);
}

pub fn run_part2() {
    let mut computer = Computer::new();
    computer.program = parse_input();
    computer.set_registers(&[1, 0]);

    computer.run();

    println!("{}", computer.registers[1]);
}
