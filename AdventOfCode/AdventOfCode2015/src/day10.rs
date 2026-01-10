use utils;

fn process(curr: &[DigitRep], next: &mut Vec<DigitRep>) -> () {
    for dig in curr {
        // number of
        if next.is_empty() || next.last().unwrap().digit != dig.number_of {
            next.push(DigitRep {
                digit: dig.number_of,
                number_of: 1,
            });
        } else {
            next.last_mut().unwrap().number_of += 1;
        }
        // digit
        if next.last().unwrap().digit != dig.digit {
            next.push(DigitRep {
                digit: dig.digit,
                number_of: 1,
            });
        } else {
            next.last_mut().unwrap().number_of += 1;
        }
    }
}

fn read_input(string_vector: &mut Vec<DigitRep>) -> () {
    // Using unwrap as we know the input is well formed
    for c in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 10)[0].chars() {
        if string_vector.is_empty()
            || string_vector.last().unwrap().digit != c.to_digit(10).unwrap()
        {
            string_vector.push(DigitRep {
                digit: c.to_digit(10).unwrap(),
                number_of: 1,
            });
        } else {
            string_vector.last_mut().unwrap().number_of += 1;
        }
    }
}

struct DigitRep {
    digit: u32,
    number_of: u32,
}

// Used for debugging
#[allow(dead_code)]
fn print_string_vector(vec: &Vec<DigitRep>) {
    let mut s = String::new();
    for rep in vec {
        for _ in 0..rep.number_of {
            s.push(rep.digit.to_string().chars().nth(0).unwrap());
        }
    }
    println!("{}", s);
}

fn count_digits(vec: &[DigitRep]) -> u32 {
    return vec.iter().fold(0, |acc, x| acc + x.number_of);
}

pub fn run_part1() {
    let mut string_vector: Vec<DigitRep> = Vec::new();
    read_input(&mut string_vector);

    for _ in 0..40 {
        let mut next: Vec<DigitRep> = Vec::new();
        process(&string_vector, &mut next); // Process it 40 times
        string_vector = next;
    }

    println!("{}", count_digits(&string_vector));
}

pub fn run_part2() {
    let mut string_vector: Vec<DigitRep> = Vec::new();
    read_input(&mut string_vector);

    for _ in 0..50 {
        let mut next: Vec<DigitRep> = Vec::new();
        process(&string_vector, &mut next); // Process it 50 times
        string_vector = next;
    }

    println!("{}", count_digits(&string_vector));
}
