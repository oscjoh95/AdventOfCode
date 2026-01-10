use utils;

fn generate_data(initial_data: &[u8], n: usize) -> Vec<u8> {
    let mut out = initial_data.to_vec();
    out.reserve(n.saturating_sub(out.len())); // Yes, I'm being pedantic. I know jut n would suffice 
    while out.len() < n {
        let len = out.len();
        out.push(0);
        for i in (0..len).rev() {
            out.push(1 - out[i]);
        }
    }
    out.truncate(n);
    out
}

fn parse_data(line: &String) -> Vec<u8> {
    let mut v = Vec::new();
    for c in line.chars() {
        match c {
            '1' => v.push(1),
            '0' => v.push(0),
            _ => panic!("Invalid character in input: {}", c),
        }
    }
    v
}

fn calculate_checksum(data: &[u8]) -> Vec<u8> {
    let mut out = data.to_vec();
    let mut len = out.len();
    while len % 2 == 0 {
        for i in 0..len / 2 {
            out[i] = (out[2 * i] == out[2 * i + 1]) as u8;
        }
        len /= 2;
    }
    out.truncate(len);
    out
}

pub fn run_part1() {
    let initial_state = parse_data(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 16)[0]);
    let generated_data = generate_data(&initial_state, 272);
    let checksum = calculate_checksum(&generated_data);
    println!(
        "{:?}",
        checksum
            .iter()
            .map(|b| (b'0' + b) as char)
            .collect::<String>()
    )
}

pub fn run_part2() {
    let initial_state = parse_data(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 16)[0]);
    let generated_data = generate_data(&initial_state, 35651584);
    let checksum = calculate_checksum(&generated_data);
    println!(
        "{:?}",
        checksum
            .iter()
            .map(|b| (b'0' + b) as char)
            .collect::<String>()
    )
}
