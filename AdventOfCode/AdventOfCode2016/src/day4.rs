use itertools::{Itertools, all};
use utils;

#[derive(Debug)]
struct Room {
    name: String,
    letter_count: [(u8, usize); 26],
    sector_id: usize,
    checksum: Vec<u8>,
}
impl Default for Room {
    fn default() -> Self {
        Self {
            name: String::new(),
            letter_count: std::array::from_fn(|i| (i as u8, 0)),
            sector_id: 0,
            checksum: Vec::new(),
        }
    }
}

fn parse_room(line: &str) -> Room {
    let mut room = Room::default();

    // Separate the sector ID and checksum
    let (first, last) = line.split_at(line.rfind("-").unwrap() + 1);

    // Store room name for part 2
    room.name = first.to_string();

    // Count characters
    for c in first.chars() {
        match c {
            '-' => continue,
            _ => {
                room.letter_count.get_mut(c as usize - 97).unwrap().1 += 1;
            }
        }
    }
    // Sort the count, first by number of occurences and then alphabetically
    room.letter_count
        .sort_by(|a, b| b.1.cmp(&a.1).then_with(|| a.0.cmp(&b.0)));

    // Parse sector ID and checksum
    let (sector_id, checksum) = last
        .split_terminator("[")
        .map(|token| token.trim_end_matches("]"))
        .collect_tuple()
        .unwrap();
    room.sector_id = sector_id.parse().unwrap();
    checksum
        .as_bytes()
        .iter()
        .for_each(|x| room.checksum.push(*x - 97));

    room
}

fn get_rooms(lines: &[String]) -> impl Iterator<Item = Room> {
    lines.iter().map(|line| parse_room(line))
}

fn verify_checksum(count: &[(u8, usize)], checksum: &[u8]) -> bool {
    all(count[..5].iter().enumerate(), |(i, x)| x.0 == checksum[i])
}

fn decrypt_room_name(room: &Room) -> String {
    let mut decrypted_name = String::new();
    for c in room.name.chars() {
        match c {
            '-' => decrypted_name.push(' '),
            _ => decrypted_name.push(
                char::from_u32((((c as usize - 97 + room.sector_id) % 26) + 97) as u32).unwrap(), // Convert char to 0-26, do mod addition and convert back
            ),
        }
    }
    decrypted_name
}

pub fn run_part1() {
    let mut count = 0;
    for room in get_rooms(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 4)) {
        if verify_checksum(&room.letter_count, &room.checksum) {
            count += room.sector_id;
        }
    }
    println!("{:?}", count);
}

pub fn run_part2() {
    let mut decrypted_name: String;
    for room in get_rooms(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 4)) {
        decrypted_name = decrypt_room_name(&room);

        // Assume the room we're looking for contain "object storage" in the name
        if decrypted_name.contains("object storage") {
            println!("{}: {}", decrypted_name, room.sector_id);
        }
    }
}
