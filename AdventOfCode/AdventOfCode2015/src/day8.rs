use escape_bytes;
use utils;

fn count_printable_chars(line: &str) -> usize {
    // Replace "\"" with "\n" as the library soesn't seem to be able to handle "\""
    match escape_bytes::unescaped_len(line.replace("\\\"", "\\n").as_bytes()) {
        Ok(len) => return len - 2, // -2 as we should not count the first and last " that's in every input line
        Err(_err) => return 0,
    }
}

pub fn run_part1() {
    let mut ans = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 8) {
        ans += line.len() - count_printable_chars(&line);
    }
    println!("{}", ans);
}

pub fn run_part2() {
    let mut ans = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 8) {
        ans += escape_bytes::escaped_len(line.replace("\"", "\"\"").as_bytes()) - line.len() + 2; // +2 to Add start and end " for each line
    }
    println!("{}", ans);
}
