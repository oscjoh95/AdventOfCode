use std::cmp::max;
use utils;

struct Ingredient {
    stats: Vec<i64>, // What is this? Baking RPG?
}

impl Ingredient {
    pub fn new() -> Self {
        Self { stats: vec![0; 5] }
    }
}

struct Recipe<'a> {
    ratios: Vec<i64>,
    ingredients: &'a [Ingredient],
}

impl Recipe<'_> {
    pub fn calculate_score(&self) -> i64 {
        let mut acc = Ingredient::new();
        for (i, ingredient) in self.ingredients.iter().enumerate() {
            for (j, stat) in acc.stats.iter_mut().enumerate() {
                *stat += ingredient.stats[j] * self.ratios[i];
            }
        }
        acc.stats[0..acc.stats.len() - 1]
            .iter()
            .map(|x| max(0, *x))
            .product()
    }

    pub fn get_calories(&self) -> i64 {
        self.ingredients.iter().enumerate().fold(0, |acc, (i, x)| {
            acc + x.stats.last().unwrap() * self.ratios[i]
        })
    }
}

fn parse_input(ingredients: &mut Vec<Ingredient>) {
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 15) {
        let nums: Vec<i64> = line
            .split_ascii_whitespace()
            .filter_map(|w| w.trim_end_matches(",").parse().ok())
            .collect();

        ingredients.push(Ingredient { stats: nums });
    }
}

pub fn run_part1() {
    let mut ingredients: Vec<Ingredient> = Vec::new();
    parse_input(&mut ingredients);
    let mut recipe = Recipe {
        ratios: vec![0; 5],
        ingredients: &ingredients,
    };
    let mut ans = 0;
    for i in 0..=100 {
        for j in 0..=100 - i {
            for k in 0..100 - i - j {
                recipe.ratios = [i, j, k, 100 - i - j - k].to_vec();
                ans = max(ans, recipe.calculate_score());
            }
        }
    }
    println!("{}", ans);
}

pub fn run_part2() {
    let mut ingredients: Vec<Ingredient> = Vec::new();
    parse_input(&mut ingredients);
    let mut recipe = Recipe {
        ratios: vec![0; 5],
        ingredients: &ingredients,
    };
    let mut ans = 0;
    for i in 0..=100 {
        for j in 0..=100 - i {
            for k in 0..100 - i - j {
                recipe.ratios = [i, j, k, 100 - i - j - k].to_vec();
                if recipe.get_calories() == 500 {
                    ans = max(ans, recipe.calculate_score());
                }
            }
        }
    }
    println!("{}", ans);
}
