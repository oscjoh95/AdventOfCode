use std::collections::HashSet;
use utils;

#[derive(Debug)]
enum ChipReceiver {
    Output(usize),
    Bot(usize),
}

#[derive(Debug)]
enum Instruction {
    NewChip(usize, ChipReceiver),               // chip value, receiver
    Compare(usize, ChipReceiver, ChipReceiver), // bot, low_to, high_to
}

struct Bot {
    chips: [Option<usize>; 2],
    compares: (usize, usize),
}

impl Bot {
    pub fn new() -> Self {
        Self {
            chips: [None; 2],
            compares: (0, 0),
        }
    }
}

impl Bot {
    pub fn receive_chip(&mut self, chip_nbr: usize) {
        if let Some(slot) = self.chips.iter_mut().find(|c| c.is_none()) {
            let _ = slot.insert(chip_nbr);
            return;
        }
        panic!("Tried handing chip {} to bot with full inventory", chip_nbr)
    }

    pub fn compare(&mut self) -> Option<(usize, usize)> {
        if let (Some(chip_a), Some(chip_b)) = (self.chips[0], self.chips[1]) {
            let chips = (chip_a.min(chip_b), chip_a.max(chip_b));
            self.compares = chips; // Store the comparison this bot does
            return Some(chips);
        }
        None
    }

    pub fn get_compared_chips(&self) -> (usize, usize) {
        self.compares
    }
}

fn get_receiver(receiver_type: &str, id: &str) -> ChipReceiver {
    match receiver_type {
        "bot" => return ChipReceiver::Bot(id.parse::<usize>().unwrap()),
        "output" => return ChipReceiver::Output(id.parse::<usize>().unwrap()),
        _ => panic!("Unknown receiver type {}", receiver_type),
    }
}

// Not a robust parsing function, but works fine when input is predictable
fn parse_instructions(instr: &[String]) -> Vec<Instruction> {
    let mut instructions = Vec::new();

    for instr_str in instr {
        // Assumes well formatted input. Should be totally fine for AoC
        let mut parts = instr_str.split_ascii_whitespace();
        // Parse interesting parts
        match (
            parts.nth(1),
            parts.nth(3),
            parts.next(),
            parts.nth(3),
            parts.next(),
        ) {
            (Some(chip_value), Some(bot), None, None, None) => {
                instructions.push(Instruction::NewChip(
                    chip_value.parse().unwrap(),
                    ChipReceiver::Bot(bot.parse().unwrap()),
                ));
            }

            (
                Some(bot),
                Some(receiver_type_a),
                Some(low_to),
                Some(receiver_type_b),
                Some(high_to),
            ) => instructions.push(Instruction::Compare(
                bot.parse().unwrap(),
                get_receiver(receiver_type_a, low_to),
                get_receiver(receiver_type_b, high_to),
            )),
            _ => panic!("Unhandled instruction: {}", instr_str),
        }
    }
    instructions
}

fn give_chip_to_receiver(
    chip_value: usize,
    receiver: &ChipReceiver,
    bots: &mut [Bot],
    outputs: &mut [Vec<usize>],
) {
    match receiver {
        ChipReceiver::Bot(id) => bots[*id].receive_chip(chip_value),
        ChipReceiver::Output(id) => outputs[*id].push(chip_value),
    }
}

fn execute_instructions(
    instructions: &[Instruction],
    bots: &mut [Bot],
    outputs: &mut [Vec<usize>],
) {
    let mut executed: HashSet<usize> = HashSet::new();
    // Run until all instructions are executed
    while executed.len() < instructions.len() {
        for (i, instr) in instructions.iter().enumerate() {
            if !executed.contains(&i) {
                match instr {
                    Instruction::NewChip(chip_value, receiver) => {
                        give_chip_to_receiver(*chip_value, receiver, bots, outputs);
                        executed.insert(i);
                    }
                    Instruction::Compare(bot, low_to, high_to) => {
                        if let Some((low_chip, high_chip)) = bots[*bot].compare() {
                            give_chip_to_receiver(low_chip, low_to, bots, outputs);
                            give_chip_to_receiver(high_chip, high_to, bots, outputs);
                            executed.insert(i);
                        }
                    }
                }
            }
        }
    }
}

pub fn run_part1() {
    let instructions = parse_instructions(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 10));
    // not sure how many bots we have, but looking at the input it seems to be less than 255
    let mut bots: [Bot; 255] = std::array::from_fn(|_| Bot::new()); // idx = bot_id
    // Let's go with 20 outputs to start with. 20 was not enough 30 maybe?
    let mut outputs: [Vec<usize>; 30] = std::array::from_fn(|_| Vec::new());

    // Execute all instructions
    execute_instructions(&instructions, &mut bots, &mut outputs);

    // Iterate the bots and find the one that handles 17 and 61 comparison
    for (i, bot) in bots.iter().enumerate() {
        if bot.get_compared_chips() == (17, 61) {
            println!("{}", i)
        }
    }
}

pub fn run_part2() {
    let instructions = parse_instructions(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 10));
    let mut bots: [Bot; 255] = std::array::from_fn(|_| Bot::new()); // idx = bot_id
    let mut outputs: [Vec<usize>; 30] = std::array::from_fn(|_| Vec::new());

    // Execute all instructions
    execute_instructions(&instructions, &mut bots, &mut outputs);

    // multiply together the chip values of the chips in output 0, 1 and 2. Assume there's one chip in each of the outputs
    println!("{}", outputs[0..=2].iter().fold(1, |acc, v| acc * v[0]))
}
