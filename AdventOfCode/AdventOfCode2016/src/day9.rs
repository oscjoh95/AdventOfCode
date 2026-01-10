use utils;

fn get_marker_params(marker: &str) -> (usize, usize) {
    let (a, b) = marker.split_once("x").unwrap(); // AxB
    let n_ch = a.parse::<usize>().unwrap();
    let times = b.parse::<usize>().unwrap();
    (n_ch, times)
}

fn generate_text_from_marker(inp: &str) -> (String, usize) {
    // Parsing
    let (marker, following_text) = inp.split_once(")").unwrap();
    let (n_ch, times) = get_marker_params(marker);
    // Returns the generated string as well as the index of the next character to read from the input
    (following_text[..n_ch].repeat(times), marker.len() + n_ch)
}

fn decompress_file(file: &str) -> String {
    let mut decompressed_file: String = String::new();
    // While loop with iterator because I want to manually control how far the iterator steps
    let mut it = file.char_indices();
    while let Some((i, c)) = it.next() {
        match c {
            '(' => {
                let (str_gen, advanced) = generate_text_from_marker(&file[i + 1..]);
                decompressed_file.push_str(&str_gen);
                it.nth(advanced); // Step past the marker and used characters
            }
            _ => decompressed_file.push(c),
        }
    }
    decompressed_file
}

fn count_file_length_without_whitespaces(file: &str) -> usize {
    file.chars().filter(|c| !char::is_whitespace(*c)).count()
}

pub fn run_part1() {
    let decompressed_file =
        decompress_file(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 9)[0]);
    println!(
        "{}",
        count_file_length_without_whitespaces(&decompressed_file)
    );
}

/* Part 2 will make the files huge memory wise and we can't generate the full file so we're using a DFS approach instead.
This part could also easily be used on part 1 as well, but I'll keep the old approach for that one. */

// returns number of times the sequence is repeated, the sequence and advancement of the index
fn parse_marker(inp: &str) -> (usize, &str, usize) {
    // Parsing
    let (marker, following_text) = inp.split_once(")").unwrap();
    let (n_ch, times) = get_marker_params(marker);
    (times, &following_text[..n_ch], marker.len() + n_ch)
}

fn dfs(text: &str) -> usize {
    let mut count = 0;
    let mut it = text.char_indices();
    while let Some((i, c)) = it.next() {
        match c {
            '(' => {
                let (times, chs, advance) = parse_marker(&text[i + 1..]);
                count += times * dfs(&chs);
                it.nth(advance);
            }
            _ => count += 1,
        }
    }
    count
}

pub fn run_part2() {
    let compressed_file = &utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 9)[0];
    println!("{}", dfs(compressed_file));
}
