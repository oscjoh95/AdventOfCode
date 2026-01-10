use json::JsonValue;
use regex::Regex;
use utils;

// If the object contains a "red" value we return 0
fn parse_json_object(json: &JsonValue, ignore_value: &str) -> Option<i64> {
    let mut sum = 0;
    for el in json.entries() {
        if el.1.is_object() {
            sum += parse_json_object(el.1, ignore_value)
                .or_else(|| Some(0))
                .unwrap();
        } else if el.1.is_array() {
            sum += parse_json_array(el.1, ignore_value)
                .or_else(|| Some(0))
                .unwrap();
        } else if el.1 == ignore_value {
            return Some(0); // invalid objec tif the value is ignore_value
        } else {
            sum += el.1.as_i64().or_else(|| Some(0)).unwrap();
        }
    }
    return Some(sum);
}

fn parse_json_array(json: &JsonValue, ignore_value: &str) -> Option<i64> {
    let mut sum = 0;
    for el in json.members() {
        if el.is_object() {
            sum += parse_json_object(el, ignore_value)
                .or_else(|| Some(0))
                .unwrap();
        } else if el.is_array() {
            sum += parse_json_array(el, ignore_value)
                .or_else(|| Some(0))
                .unwrap();
        } else {
            sum += el.as_i64().or_else(|| Some(0)).unwrap();
        }
    }
    return Some(sum);
}

// Yes, that's the function name I choose. Deal with it..
fn count_unignored_object_numbers(line: &str, ignore_value: &str) -> i64 {
    let parsed = json::parse(line).unwrap(); // Assume well behaved input
    return parse_json_array(&parsed, ignore_value)
        .or_else(|| Some(0))
        .unwrap(); // We know the top element is an array
}

pub fn run_part1() {
    let mut sum = 0;
    let re = Regex::new(r"-?\d+").unwrap();

    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 12) {
        sum += re
            .find_iter(&line)
            .map(|d| d.as_str().parse::<i64>().unwrap())
            .sum::<i64>();
    }
    println!("{}", sum);

    // Alternative solution for part 1 after implementing part 2:
    sum = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 12) {
        sum += count_unignored_object_numbers(&line, "");
    }
    println!("Alt: {}", sum);
}

pub fn run_part2() {
    let mut ans = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 12) {
        ans += count_unignored_object_numbers(&line, "red");
    }
    println!("{}", ans);
}
