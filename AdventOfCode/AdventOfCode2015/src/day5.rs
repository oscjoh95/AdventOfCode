use utils;

fn has_double_letter(word: &str) -> bool {
    for i in 1..word.len() {
        if word.chars().nth(i) == word.chars().nth(i - 1) {
            return true;
        }
    }
    return false;
}

fn count_vowels(word: &str) -> i32 {
    let mut count = 0;
    word.chars().for_each(|x| {
        if x == 'a' || x == 'e' || x == 'i' || x == 'o' || x == 'u' {
            count += 1;
        }
    });
    return count;
}

fn check_substrings(word: &str) -> bool {
    if word.contains("ab") || word.contains("cd") || word.contains("pq") || word.contains("xy") {
        return false;
    }
    return true;
}

pub fn run_part1() {
    let mut count = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 5) {
        if has_double_letter(&line) && count_vowels(&line) >= 3 && check_substrings(&line) {
            count += 1;
        }
    }
    println!("{}", count)
}

fn check_matching_seq(word: &str) -> bool {
    for i in 0..word.len() {
        for j in (i + 2)..word.len() {
            if word.chars().nth(i) == word.chars().nth(j)
                && word.chars().nth(i + 1) == word.chars().nth(j + 1)
            {
                return true;
            }
        }
    }
    return false;
}

fn check_repeating_letter(word: &str) -> bool {
    for i in 2..word.len() {
        if word.chars().nth(i) == word.chars().nth(i - 2) {
            return true;
        }
    }
    return false;
}

pub fn run_part2() {
    let mut count = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 5) {
        if check_matching_seq(&line) && check_repeating_letter(&line) {
            count += 1;
        }
    }
    println!("{}", count)
}
