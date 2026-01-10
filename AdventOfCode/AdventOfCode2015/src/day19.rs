use std::collections::HashMap;
use std::{collections::HashSet, mem};

use utils;

struct Replacement {
    from: Vec<u8>,
    to: Vec<u8>,
}

fn parse_input() -> (Vec<Replacement>, Vec<u8>) {
    let mut replacements: Vec<Replacement> = Vec::new();
    let mut molecule: Option<Vec<u8>> = None;
    for line in utils::read_day_lines(env!("CARGO_MANIFEST_DIR"), 19) {
        let mut parts = line.split_ascii_whitespace();
        match (parts.next(), parts.next(), parts.next()) {
            (Some(from), Some("=>"), Some(to)) => replacements.push(Replacement {
                from: from.as_bytes().to_vec(),
                to: to.as_bytes().to_vec(),
            }),
            (Some(mol), None, None) => molecule = Some(mol.as_bytes().to_vec()),
            _ => {}
        }
    }
    (replacements, molecule.unwrap())
}

fn try_replace(molecule: &[u8], replacement: &Replacement, rep_set: &mut HashSet<Vec<u8>>) {
    let from_len = replacement.from.len();
    if from_len > molecule.len() {
        return;
    }
    for start in 0..=molecule.len().saturating_sub(from_len) {
        if molecule[start..start + from_len] == replacement.from {
            // build new molecule
            let mut new_molecule =
                Vec::with_capacity(molecule.len() - from_len + replacement.to.len());
            new_molecule.extend_from_slice(&molecule[..start]);
            new_molecule.extend_from_slice(&replacement.to);
            new_molecule.extend_from_slice(&molecule[start + from_len..]);

            rep_set.insert(new_molecule);
        }
    }
}

fn get_new_molecules(molecule: &[u8], replacement: &Replacement) -> Vec<Vec<u8>> {
    let mut out: Vec<Vec<u8>> = Vec::new();
    let from_len = replacement.from.len();
    for start in 0..=molecule.len().saturating_sub(from_len) {
        if molecule[start..start + from_len] == replacement.from {
            // build new molecule
            let mut new_molecule =
                Vec::with_capacity(molecule.len() - from_len + replacement.to.len());
            new_molecule.extend_from_slice(&molecule[..start]);
            new_molecule.extend_from_slice(&replacement.to);
            new_molecule.extend_from_slice(&molecule[start + from_len..]);

            out.push(new_molecule);
        }
    }
    out
}

pub fn run_part1() {
    let (replacements, molecule) = parse_input();
    let mut molecules: HashSet<Vec<u8>> = HashSet::new();
    for rep in replacements {
        try_replace(molecule.as_slice(), &rep, &mut molecules);
    }

    println!("{}", molecules.len());
}

fn dsp(
    molecule: &[u8],
    cost: usize,
    replacements: &[Replacement],
    memo: &mut HashMap<Vec<u8>, usize>,
) {
    // Return if we've already searched this branch
    if memo.get(molecule) != None && *memo.get(molecule).unwrap() <= cost {
        return;
    }
    memo.insert(molecule.to_vec(), cost);
    // If we reached the goal molecule we return
    if molecule == [b'e'] {
        return;
    }
    // Return after we found a soluion as the greedy approach works
    if memo.get(&[b'e'].to_vec()) != None {
        return;
    }

    for rep in replacements {
        if rep.from.len() > molecule.len() {
            continue;
        }
        for new_mol in get_new_molecules(molecule, rep) {
            dsp(new_mol.as_slice(), cost + 1, replacements, memo);
        }
    }
}

/* feels like a graph based approach fanning out from e would explode quickly before reaching the
target molecule. Maybe it would be possible to go the other direction by flipping the replacements
and going from the final molecule to e instead. In addition to this I could also add a memo to
not explore more paths than necessary. */
/* Apparently it seems like we can just be greedy wit hthe replacements, start with long ones and go
towards shorter ones and then pick the first solution we find, which is also the optimal one.. */
pub fn run_part2() {
    let (mut replacements, molecule) = parse_input();
    for rep in &mut replacements {
        mem::swap(&mut rep.to, &mut rep.from);
    }

    // sort replacements to try long ones first to reduce size of molecule quickly
    replacements.sort_by(|x, y| x.from.len().cmp(&y.from.len()).reverse());

    let mut memo: HashMap<Vec<u8>, usize> = HashMap::new();
    dsp(molecule.as_slice(), 0, replacements.as_slice(), &mut memo);
    println!("{}", memo[&[b'e'].to_vec()]);
}
