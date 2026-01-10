use utils;

#[derive(Copy, Clone, Debug)]
enum Operand {
    Reg(usize),
    Imm(i32),
}

#[derive(Copy, Clone, Debug)]
enum Instruction {
    Copy(Operand, Operand),        //usize),      // Reg or Imm, register
    Increment(usize),              // register
    Decrement(usize),              // register
    JumpNotZero(Operand, Operand), //i32), // Reg or Imm, offset
    Toggle(usize),                 // Reg or Imm
    Output(Operand),               // Reg or Imm
}

#[derive(Default)]
struct Computer {
    registers: [i32; 4],
    instruction_pointer: usize,
    program: Vec<Instruction>,
    output: Vec<i32>,
}

impl Computer {
    fn reset(&mut self) {
        self.registers = [0; 4];
        self.instruction_pointer = 0;
        self.program.clear();
        self.output.clear();
    }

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

    fn copy(&mut self, op: Operand, reg: Operand) {
        match reg {
            Operand::Imm(_) => return, // Invalid instruction toggled from jnz
            Operand::Reg(reg) => self.registers[reg] = self.eval_operand(op),
        }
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

    fn toggle(&mut self, reg: usize) {
        let instruction_idx = match self
            .instruction_pointer
            .checked_add_signed(self.registers[reg] as isize)
        {
            Some(v) if v < self.program.len() => v,
            // Do nothing if we're pointing to an invalid instruction
            _ => return,
        };

        match self.program[instruction_idx] {
            Instruction::Copy(op, reg) => {
                self.program[instruction_idx] = Instruction::JumpNotZero(op, reg)
            }
            Instruction::Increment(reg) => {
                self.program[instruction_idx] = Instruction::Decrement(reg)
            }
            Instruction::Decrement(reg) => {
                self.program[instruction_idx] = Instruction::Increment(reg)
            }
            Instruction::JumpNotZero(op, offset) => {
                self.program[instruction_idx] = Instruction::Copy(op, offset)
            }
            Instruction::Toggle(reg) => self.program[instruction_idx] = Instruction::Increment(reg),
            _ => panic!("Invalid instruction for toggle"),
        }
    }

    fn output(&mut self, op: Operand) {
        self.output.push(self.eval_operand(op));
    }

    pub fn execute(&mut self, program: &[Instruction]) {
        self.instruction_pointer = 0;
        self.program = Vec::from(program); // We clone the program as we might need to mutate it and we don't want to corrupt the caller's data

        while self.instruction_pointer < self.program.len() && self.output.len() < 100 {
            match self.program[self.instruction_pointer] {
                Instruction::Copy(op, reg) => self.copy(op, reg),
                Instruction::Increment(reg) => self.increment(reg),
                Instruction::Decrement(reg) => self.decrement(reg),
                Instruction::JumpNotZero(op, offset) => {
                    self.jump_not_zero(op, self.eval_operand(offset) - 1) // offset -1 as we always increment the instruction pointer at the end of the loop
                }
                Instruction::Toggle(op) => self.toggle(op),
                Instruction::Output(op) => self.output(op),
            }
            self.instruction_pointer += 1;
        }
    }

    pub fn get_registers(&self) -> &[i32] {
        &self.registers
    }

    pub fn set_register(&mut self, reg: usize, val: i32) {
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
            Instruction::Copy(parse_operand(op), Operand::Reg(register_name_to_index(reg)))
        }
        (Some("inc"), Some(reg), None) => Instruction::Increment(register_name_to_index(reg)),
        (Some("dec"), Some(reg), None) => Instruction::Decrement(register_name_to_index(reg)),
        (Some("jnz"), Some(op), Some(offset)) => {
            Instruction::JumpNotZero(parse_operand(op), parse_operand(offset))
        }
        (Some("tgl"), Some(reg), None) => Instruction::Toggle(register_name_to_index(reg)),
        (Some("out"), Some(op), None) => Instruction::Output(parse_operand(op)),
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

fn is_alternating(v: &[i32], a: i32, b: i32) -> bool {
    if v[0] != a && v[0] != b {
        return false;
    }

    v.windows(2)
        .all(|w| (w[0] == a && w[1] == b) || (w[0] == b && w[1] == a))
}

pub fn run_part1() {
    let program = parse_instructions(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 25));
    let mut computer: Computer = Computer::default();

    for i in 0.. {
        computer.reset();
        computer.set_register(0, i);
        computer.execute(&program); // Stops executing at output length 100
        // Assume an alternating output of 1s and 0s of length 100 means that it's infinite. If wrong, it can always be increased to a longer sequence
        if is_alternating(&computer.output, 0, 1) {
            println!("{i} -> {:?}", computer.output);
            break;
        }
    }
}

pub fn run_part2() {}
