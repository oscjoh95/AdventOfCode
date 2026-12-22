# Advent of Code – Example Inputs

Each day has a directory containing separate example files for Part 1 and Part 2.

```text
examples/
├── day01/
│   ├── part1.txt
│   └── part2.txt
├── day02/
│   ├── part1.txt
│   └── part2.txt
└── ...
```

## Adding examples

Each file can contain any number of test cases. Test cases are separated by a line containing exactly three dashes (`---`).

Every test case must have two metadata lines followed by the actual puzzle input:

```text
# name: OfficialExample
# expected: 42
Paste the example input here.
It can span multiple lines.
---
# name: MyOwnTest
# expected: 123
Another example input.
Can also span multiple lines.
```

### Rules

- `# name:` specifies the test case name.
- `# expected:` specifies the expected solution output.
- Everything after the metadata is treated as input.
- Input can contain multiple lines, blank lines and special characters.
- `---` on a line by itself separates test cases.
- Each test case must have a unique, descriptive name within its file.
- Expected values are compared as strings, so preserve the exact expected output.

## Part 1 and Part 2

Keep the examples separate:

- `part1.txt` contains examples and expected answers for Part 1.
- `part2.txt` contains examples and expected answers for Part 2.

Part 2 sometimes introduces additional examples or changes the expected interpretation of the original input. You can reuse the Part 1 input if appropriate, or add completely different examples.

## Tips

Tests are generated automatically from these files. No C++ changes are needed when adding or modifying examples.

An empty example file produces no tests.