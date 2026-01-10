use utils;

fn get_triangles(lines: &[String]) -> impl Iterator<Item = [usize; 3]> + '_ {
    lines.iter().map(|s| {
        let mut it = s
            .split_ascii_whitespace()
            .map(|token| token.parse::<usize>().unwrap());
        [it.next().unwrap(), it.next().unwrap(), it.next().unwrap()]
    })
}

fn get_triangles_vertically(lines: &[String]) -> Vec<[usize; 3]> {
    let rows: Vec<[usize; 3]> = get_triangles(lines).collect();

    rows.chunks(3)
        .flat_map(|chunk| {
            let [a, b, c] = chunk else { unreachable!() };
            [[a[0], b[0], c[0]], [a[1], b[1], c[1]], [a[2], b[2], c[2]]]
        })
        .collect()
}

pub fn run_part1() {
    let mut valid_triangles = 0;
    for mut triangle in get_triangles(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 3)) {
        triangle.sort();
        if triangle[0] + triangle[1] > triangle[2] {
            valid_triangles += 1;
        }
    }
    println!("{}", valid_triangles);
}

pub fn run_part2() {
    let mut valid_triangles = 0;
    for mut triangle in
        get_triangles_vertically(&utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 3))
    {
        triangle.sort();
        if triangle[0] + triangle[1] > triangle[2] {
            valid_triangles += 1;
        }
    }
    println!("{}", valid_triangles);
}
