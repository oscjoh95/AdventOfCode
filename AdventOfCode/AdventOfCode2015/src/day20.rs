use utils;

fn list_factors(n: usize) -> Vec<usize> {
    let mut factors: Vec<usize> = Vec::new();
    let mut i = 1;
    while i * i < n {
        if n % i == 0 {
            factors.push(i);
            if i * i != n {
                factors.push(n / i);
            }
        }
        i += 1;
    }
    factors
}

// Ok to brute force as the input is small (34e6)
// And yes, I decided to start at 9. The example shows that the result for 9 is clearly smaller than my input.
// I'm saving so much time with that..
pub fn run_part1() {
    let inp = utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 20)[0]
        .parse()
        .unwrap(); // Only one line today
    for n in 9.. {
        if list_factors(n).iter().fold(0, |acc, x| acc + x * 10) >= inp {
            println!("{}", n);
            return;
        }
    }
}

// Same as solution for part 1, but filter away any factors that has already delivered to 50 houses.
// And adjust to deliver 11x factor to each house
pub fn run_part2() {
    let inp = utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 20)[0]
        .parse()
        .unwrap(); // Only one line today
    for n in 9.. {
        if list_factors(n)
            .iter()
            .filter(|x| *x * 50 >= n)
            .fold(0, |acc, x| acc + x * 11)
            >= inp
        {
            println!("{}", n);
            return;
        }
    }
}
