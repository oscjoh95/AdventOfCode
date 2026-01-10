use std::collections::HashMap;
use utils;

#[derive(Debug, Copy, Clone, PartialEq, Eq, Hash)]
enum SpellType {
    MagicMissile,
    Drain,
    Shield,
    Poison,
    Recharge,
    BossAttack,
}

#[derive(Default, Debug, Copy, Clone, PartialEq, Eq, Hash)]
struct Effects {
    shield: u8,
    poison: u8,
    recharge: u8,
}

#[derive(Debug, Default, Clone)]
struct State {
    player_hp: i32,
    player_mana: i32,
    boss_hp: i32,
    active_effects: Effects,
    player_turn: bool,
    mana_spent: i32,
    boss_damage: i32, // Won't change, but it' a convinient way to pass it into the dfs
}

type Key = (
    i32,     // player_hp
    i32,     // player_mana
    i32,     // boss_hp
    Effects, // active_effects
    bool,    // player_turn
);

fn parse_input() -> (i32, i32) {
    let mut hp = 0;
    let mut damage = 0;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 22) {
        let mut parts = line.split_ascii_whitespace();
        match (parts.next(), parts.next(), parts.next(), parts.next()) {
            (Some("Hit"), Some("Points:"), Some(val), None) => hp = val.parse().unwrap(),
            (Some("Damage:"), Some(val), None, None) => damage = val.parse().unwrap(),
            _ => (),
        }
    }
    (hp, damage)
}

fn apply_effects(state: &mut State) {
    if state.active_effects.shield > 0 {
        state.active_effects.shield -= 1;
    }
    if state.active_effects.poison > 0 {
        state.boss_hp -= 3;
        state.active_effects.poison -= 1;
    }
    if state.active_effects.recharge > 0 {
        state.player_mana += 101;
        state.active_effects.recharge -= 1;
    }
}

fn get_current_armor(active_effects: &Effects) -> i32 {
    let mut armor = 0;
    if active_effects.shield > 0 {
        armor = 7;
    }
    armor
}

fn spell_legal(active_effects: &Effects, spell_type: SpellType) -> bool {
    match spell_type {
        SpellType::Poison => active_effects.poison == 0,
        SpellType::Shield => active_effects.shield == 0,
        SpellType::Recharge => active_effects.recharge == 0,
        _ => true,
    }
}

// Generates the next state based on what spell was cast. returns None if spell lead to invalid state
fn gen_next_state(spell_type: SpellType, curr_state: &State, hard_mode: bool) -> Option<State> {
    let mut new_state = curr_state.clone();

    // Apply hard mode debuff
    if hard_mode && new_state.player_turn {
        new_state.player_hp -= 1;
        if new_state.player_hp == 0 {
            return None;
        }
    }

    // Update effects
    let player_armor = get_current_armor(&new_state.active_effects);
    apply_effects(&mut new_state);

    // Return if boss died from effects
    if new_state.boss_hp <= 0 {
        return Some(new_state);
    }

    // Check that we have a valid spell
    if !(spell_legal(&new_state.active_effects, spell_type)) {
        return None;
    }

    // Transition to new node based on spell
    match spell_type {
        SpellType::MagicMissile => {
            new_state.boss_hp -= 4;
            new_state.player_mana -= 53;
            new_state.mana_spent += 53;
        }
        SpellType::Drain => {
            new_state.boss_hp -= 2;
            new_state.player_hp += 2;
            new_state.player_mana -= 73;
            new_state.mana_spent += 73;
        }
        SpellType::Shield => {
            new_state.active_effects.shield = 6;
            new_state.player_mana -= 113;
            new_state.mana_spent += 113;
        }
        SpellType::Poison => {
            new_state.active_effects.poison = 6;
            new_state.player_mana -= 173;
            new_state.mana_spent += 173;
        }
        SpellType::Recharge => {
            new_state.active_effects.recharge = 5;
            new_state.player_mana -= 229;
            new_state.mana_spent += 229;
        }
        SpellType::BossAttack => {
            new_state.player_hp -= (new_state.boss_damage - player_armor).max(1);
        }
    }
    new_state.player_turn = !new_state.player_turn;

    // Spell lead to out of mana or hp => Invalid node
    if new_state.player_mana < 0 || new_state.player_hp <= 0 {
        return None;
    }

    // Return the new state
    Some(new_state)
}

fn dfs(curr_state: State, best_mana: &mut i32, seen: &mut HashMap<Key, i32>, hard_mode: bool) {
    // Prune
    if curr_state.mana_spent >= *best_mana {
        return;
    }

    let key = (
        curr_state.player_hp,
        curr_state.player_mana,
        curr_state.boss_hp,
        curr_state.active_effects,
        curr_state.player_turn,
    );

    if let Some(&prev) = seen.get(&key) {
        if curr_state.mana_spent >= prev {
            return; // We've already seen this state with less mana spent => prune
        }
    }
    seen.insert(key, curr_state.mana_spent);

    // Win condition
    if curr_state.boss_hp <= 0 {
        println!("Boss dead: {} mana spent", curr_state.mana_spent);
        *best_mana = (*best_mana).min(curr_state.mana_spent);
        return;
    }

    // Visit adjecent nodes
    if curr_state.player_turn {
        for spell in [
            SpellType::MagicMissile,
            SpellType::Drain,
            SpellType::Shield,
            SpellType::Poison,
            SpellType::Recharge,
        ] {
            if let Some(new_state) = gen_next_state(spell, &curr_state, hard_mode) {
                dfs(new_state, best_mana, seen, hard_mode);
            }
        }
    } else {
        if let Some(new_state) = gen_next_state(SpellType::BossAttack, &curr_state, hard_mode) {
            dfs(new_state, best_mana, seen, hard_mode);
        }
    }
}

/* First test with DFS and try to prune aggresively. Feels like the branching won't be too bad since
the mana cost is quite high compared to how much mana we start with so a lot of branches will just run out of mana. */
pub fn run_part1() {
    let (hp, damage) = parse_input();
    let state = State {
        player_hp: 50,
        player_mana: 500,
        boss_hp: hp,
        active_effects: Effects::default(),
        player_turn: true,
        mana_spent: 0,
        boss_damage: damage,
    };

    let mut best = i32::MAX;
    let mut seen = HashMap::new();
    dfs(state, &mut best, &mut seen, false);
    println!("{best}");
}

pub fn run_part2() {
    let (hp, damage) = parse_input();
    let state = State {
        player_hp: 50,
        player_mana: 500,
        boss_hp: hp,
        active_effects: Effects::default(),
        player_turn: true,
        mana_spent: 0,
        boss_damage: damage,
    };

    let mut best = i32::MAX;
    let mut seen = HashMap::new();
    dfs(state, &mut best, &mut seen, true);
    println!("{best}");
}
