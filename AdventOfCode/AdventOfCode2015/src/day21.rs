use itertools::Itertools;
use std::cmp;
use std::ops::Add;
use utils;

#[derive(Default)]
struct Character {
    hp: i32,
    damage: i32,
    armor: i32,
}

fn player_from(stats: &Stats) -> Character {
    Character {
        hp: 100,
        damage: stats.damage,
        armor: stats.armor,
    }
}

impl Character {
    fn fight(&self, you: &Character) -> bool {
        let you_damage = cmp::max(1, you.damage - self.armor);
        let ch_damage = cmp::max(1, self.damage - you.armor);
        let you_turns = self.hp / you_damage + (self.hp % you_damage != 0) as i32;
        let ch_turns = you.hp / ch_damage + (you.hp % ch_damage != 0) as i32;
        you_turns <= ch_turns
    }
}

#[derive(Default, Copy, Clone)]
struct Stats {
    cost: i32,
    damage: i32,
    armor: i32,
}
impl Add for Stats {
    type Output = Stats;

    fn add(self, rhs: Stats) -> Stats {
        Stats {
            cost: self.cost + rhs.cost,
            damage: self.damage + rhs.damage,
            armor: self.armor + rhs.armor,
        }
    }
}
impl Add for &Stats {
    type Output = Stats;

    fn add(self, rhs: &Stats) -> Stats {
        Stats {
            cost: self.cost + rhs.cost,
            damage: self.damage + rhs.damage,
            armor: self.armor + rhs.armor,
        }
    }
}

#[derive(Default)]
struct Shop {
    weapons: Vec<Stats>,
    armor: Vec<Stats>,
    rings: Vec<Stats>,
}

fn parse_input() -> (Character, Shop) {
    let mut boss: Character = Character::default();
    let mut shop: Shop = Shop::default();
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 21) {
        let mut parts = line.split_ascii_whitespace();
        match (parts.next(), parts.next(), parts.next(), parts.next()) {
            (Some("Hit"), Some("Points:"), Some(hp), None) => boss.hp = hp.parse().unwrap(),
            (Some("Damage:"), Some(damage), None, None) => boss.damage = damage.parse().unwrap(),
            (Some("Armor:"), Some(armor), None, None) => boss.armor = armor.parse().unwrap(),
            _ => (),
        }
    }

    // Yes, I could have added the shop items to the input file and parsed them.
    // But, as they were not given in the input, but in the decription I jus thardcode them here
    // instead
    shop.weapons.push(Stats {
        cost: 8,
        damage: 4,
        armor: 0,
    });
    shop.weapons.push(Stats {
        cost: 10,
        damage: 5,
        armor: 0,
    });
    shop.weapons.push(Stats {
        cost: 25,
        damage: 6,
        armor: 0,
    });
    shop.weapons.push(Stats {
        cost: 40,
        damage: 7,
        armor: 0,
    });
    shop.weapons.push(Stats {
        cost: 74,
        damage: 8,
        armor: 0,
    });

    shop.armor.push(Stats {
        cost: 13,
        damage: 0,
        armor: 1,
    });
    shop.armor.push(Stats {
        cost: 31,
        damage: 0,
        armor: 2,
    });
    shop.armor.push(Stats {
        cost: 53,
        damage: 0,
        armor: 3,
    });
    shop.armor.push(Stats {
        cost: 75,
        damage: 0,
        armor: 4,
    });
    shop.armor.push(Stats {
        cost: 102,
        damage: 0,
        armor: 5,
    });
    // Add a 0 item that represents no armor
    shop.armor.push(Stats {
        cost: 0,
        damage: 0,
        armor: 0,
    });

    shop.rings.push(Stats {
        cost: 25,
        damage: 1,
        armor: 0,
    });
    shop.rings.push(Stats {
        cost: 50,
        damage: 2,
        armor: 0,
    });
    shop.rings.push(Stats {
        cost: 100,
        damage: 3,
        armor: 0,
    });
    shop.rings.push(Stats {
        cost: 20,
        damage: 0,
        armor: 1,
    });
    shop.rings.push(Stats {
        cost: 40,
        damage: 0,
        armor: 2,
    });
    shop.rings.push(Stats {
        cost: 80,
        damage: 0,
        armor: 3,
    });

    (boss, shop)
}

fn combine(weapon: &Stats, armor: &Stats, rings: &Vec<&Stats>) -> Stats {
    let stats: Stats = weapon
        + armor
        + rings.iter().fold(
            Stats {
                cost: 0,
                damage: 0,
                armor: 0,
            },
            |acc, ring| acc + **ring,
        );
    stats
}

pub fn run_part1() {
    let (boss, shop) = parse_input();

    let ring_combinations: Vec<Vec<&Stats>> = (0..=2)
        .flat_map(|k| shop.rings.iter().combinations(k))
        .collect();
    let loadouts = shop.weapons.iter().flat_map(|w| {
        shop.armor
            .iter()
            .flat_map(|a| ring_combinations.iter().map(|rings| combine(w, a, &rings)))
    });

    let mut lowest_cost = i32::MAX;

    for stats in loadouts {
        if boss.fight(&player_from(&stats)) {
            lowest_cost = std::cmp::min(lowest_cost, stats.cost);
        }
    }

    println!("{}", lowest_cost);
}

pub fn run_part2() {
    let (boss, shop) = parse_input();

    let ring_combinations: Vec<Vec<&Stats>> = (0..=2)
        .flat_map(|k| shop.rings.iter().combinations(k))
        .collect();
    let loadouts = shop.weapons.iter().flat_map(|w| {
        shop.armor
            .iter()
            .flat_map(|a| ring_combinations.iter().map(|rings| combine(w, a, &rings)))
    });

    let mut highest_cost = i32::MIN;

    for stats in loadouts {
        if !boss.fight(&player_from(&stats)) {
            highest_cost = std::cmp::max(highest_cost, stats.cost);
        }
    }

    println!("{}", highest_cost);
}
