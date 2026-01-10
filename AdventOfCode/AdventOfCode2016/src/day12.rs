use utils;

#[derive(Copy, Clone)]
enum Operand {
    Reg(usize),
    Imm(i32),
}

#[derive(Copy, Clone)]
enum Instruction {
    Copy(Operand, usize),      // Reg or Imm, register
    Increment(usize),          // register
    Decrement(usize),          // register
    JumpNotZero(Operand, i32), // Reg or Imm, offset
}

#[derive(Default)]
struct Computer {
    registers: [i32; 4],
    instruction_pointer: usize,
}

impl Computer {
    fn eval_operand(&self, op: Operand) -> i32 {
        match op {
            Operand::Imm(val) => val,
            Operand::Reg(reg) => self.registers[reg],
        }
    }

    fn jump(&mut self, offset: i32) {
        self.instruction_pointer = self
            .instruction_pointer
            .checked_add_signed(offset as isize)
            .expect("Instruction pointer overflow/underflow in jump()");
    }

    fn copy(&mut self, op: Operand, reg: usize) {
        self.registers[reg] = self.eval_operand(op);
    }

    fn increment(&mut self, reg: usize) {
        self.registers[reg] += 1;
    }

    fn decrement(&mut self, reg: usize) {
        self.registers[reg] -= 1;
    }

    fn jump_not_zero(&mut self, op: Operand, offset: i32) {
        if self.eval_operand(op) == 0 {
            return;
        }

        self.jump(offset);
    }

    pub fn execute(&mut self, program: &[Instruction]) {
        self.instruction_pointer = 0;

        while self.instruction_pointer < program.len() {
            match program[self.instruction_pointer] {
                Instruction::Copy(op, reg) => self.copy(op, reg),
                Instruction::Increment(reg) => self.increment(reg),
                Instruction::Decrement(reg) => self.decrement(reg),
                Instruction::JumpNotZero(op, offset) => self.jump_not_zero(op, offset - 1), // offset -1 as we always increment the instruction pointer at the end of the loop
            }
            self.instruction_pointer += 1;
        }
    }

    pub fn get_registers(&self) -> &[i32] {
        &self.registers
    }

    pub fn set_registers(&mut self, reg: usize, val: i32) {
        self.registers[reg] = val;
    }
}

fn register_name_to_index(reg: &str) -> usize {
    (reg.as_bytes()[0] - b'a') as usize
}

fn parse_operand(op: &str) -> Operand {
    if let Ok(val) = op.parse::<i32>() {
        Operand::Imm(val)
    } else {
        Operand::Reg(register_name_to_index(op))
    }
}

fn parse_instruction(line: &str) -> Instruction {
    let mut tokens = line.split_ascii_whitespace();
    match (tokens.next(), tokens.next(), tokens.next()) {
        (Some("cpy"), Some(op), Some(reg)) => {
            Instruction::Copy(parse_operand(op), register_name_to_index(reg))
        }
        (Some("inc"), Some(reg), None) => Instruction::Increment(register_name_to_index(reg)),
        (Some("dec"), Some(reg), None) => Instruction::Decrement(register_name_to_index(reg)),
        (Some("jnz"), Some(op), Some(offset)) => {
            Instruction::JumpNotZero(parse_operand(op), offset.parse().unwrap())
        }
        _ => panic!("Unhandled instruction {:?}", tokens),
    }
}

fn parse_instructions(lines: &[String]) -> Vec<Instruction> {
    let mut instructions = Vec::new();
    for line in lines {
        instructions.push(parse_instruction(line));
    }
    instructions
}

pub fn run_part1() {
    let program = parse_instructions(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 12));
    let mut computer: Computer = Computer::default();
    computer.execute(&program);

    println!("{}", computer.get_registers()[0]);
}

pub fn run_part2() {
    let program = parse_instructions(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 12));
    let mut computer: Computer = Computer::default();
    computer.set_registers(2, 1); // Initialize register c to 1.
    computer.execute(&program);

    println!("{}", computer.get_registers()[0]);
}
