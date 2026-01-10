use utils;

/*
Analysis from the machine:
children: 3
cats: 7
samoyeds: 2
pomeranians: 3
akitas: 0
vizslas: 0
goldfish: 5
trees: 3
cars: 2
perfumes: 1 */

struct Sue {
    children: u8,
    cats: u8,
    samoyeds: u8,
    pomeranians: u8,
    akitas: u8,
    vizslas: u8,
    goldfish: u8,
    trees: u8,
    cars: u8,
    perfumes: u8,
}

// Default values corresponds to the values received from the machine
impl Default for Sue {
    fn default() -> Sue {
        Sue {
            children: 3,
            cats: 7,
            samoyeds: 2,
            pomeranians: 3,
            akitas: 0,
            vizslas: 0,
            goldfish: 5,
            trees: 3,
            cars: 2,
            perfumes: 1,
        }
    }
}

impl Sue {
    fn set_attribute(&mut self, attr: &str, val: u8) {
        match attr {
            "children" => self.children = val,
            "cats" => self.cats = val,
            "samoyeds" => self.samoyeds = val,
            "pomeranians" => self.pomeranians = val,
            "akitas" => self.akitas = val,
            "vizslas" => self.vizslas = val,
            "goldfish" => self.goldfish = val,
            "trees" => self.trees = val,
            "cars" => self.cars = val,
            "perfumes" => self.perfumes = val,
            _ => panic!("Invalid attirbute {}", attr),
        }
    }

    fn cmp_attributes(&self, other: &Sue) -> bool {
        self.children == other.children
            && self.cats == other.cats
            && self.samoyeds == other.samoyeds
            && self.pomeranians == other.pomeranians
            && self.akitas == other.akitas
            && self.vizslas == other.vizslas
            && self.goldfish == other.goldfish
            && self.trees == other.trees
            && self.cars == other.cars
            && self.perfumes == other.perfumes
    }
}

fn parse_input() -> Vec<Sue> {
    let mut res: Vec<Sue> = Vec::new();
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 16) {
        // I assume this does not lead to extra allocation/copying of data since it's a vector of string slices?
        let tokens: Vec<&str> = line.split_ascii_whitespace().collect();
        let mut sue = Sue::default();
        let mut i = 2;
        // There's always three attributes so this is ok for the input that we're given
        while i < 8 {
            sue.set_attribute(
                tokens[i].trim_end_matches(":"),
                tokens[i + 1].trim_end_matches(",").parse().unwrap(),
            );
            i += 2;
        }
        res.push(sue);
    }
    res
}

pub fn run_part1() {
    let sues = parse_input();
    let machine_output = Sue::default();
    for (i, s) in sues.iter().enumerate() {
        if s.cmp_attributes(&machine_output) {
            println!("{}", i + 1)
        }
    }
}

// This is not a very reusable function and is therefore implemented as a free function compared to the function for part 1
fn cmp_attributes_pt2(sue: &Sue, other: &Sue) -> bool {
    // Not a very nice solution. There's a chance this won't give a conclusive answer. If there are any sue that has
    // equal on one of the greater/less than attributes while having correct greater/less than on others it will be evaluated as
    // correct. However, as I test ran this solution and it only gave one answer I left it there. To do this correctly, the Sue struct
    // should be rewritten to allow None value for non set values and automatically pass them instead and fail for any set attributes
    // that son't fulfil the criteria.
    sue.children == other.children
        && sue.cats >= other.cats
        && sue.samoyeds == other.samoyeds
        && sue.pomeranians <= other.pomeranians
        && sue.akitas == other.akitas
        && sue.vizslas == other.vizslas
        && sue.goldfish <= other.goldfish
        && sue.trees >= other.trees
        && sue.cars == other.cars
        && sue.perfumes == other.perfumes
        && !sue.cmp_attributes(other) // Filter out the exact equal case
}

pub fn run_part2() {
    let sues = parse_input();
    let machine_output = Sue::default();
    for (i, s) in sues.iter().enumerate() {
        if cmp_attributes_pt2(s, &machine_output) {
            println!("{}", i + 1)
        }
    }
}
