#!/usr/bin/env python3
import re
from collections import Counter
from pathlib import Path


ROOT = Path(__file__).resolve().parent
DIFFICULTIES = ["easy", "medium", "hard"]
PATTERN = re.compile(r"^(\d+)_(.+)\.([^.]+)$")


def scan(folder: Path):
    """Returns (problems, languages).

    problems:  {problem_number: problem_name}
    languages: Counter of extensions (one per solution file)
    """
    problems, languages = {}, Counter()
    for f in sorted(folder.iterdir()):
        m = PATTERN.match(f.name)
        number, name, ext = int(m.group(1)), m.group(2), m.group(3)
        problems[number] = name
        languages[ext] += 1

    return problems, languages


def main():
    total = 0
    all_languages = Counter()
    all_numbers = Counter()
    all_ignored = []
    rows = []

    for diff in DIFFICULTIES:
        folder = ROOT / diff
        problems, languages = scan(folder)
        rows.append((diff, len(problems), languages))
        total += len(problems)
        all_languages.update(languages)
        all_numbers.update(problems.keys())

    print("=" * 36)
    print(" Solution Progress")
    print("=" * 36)
    for diff, count, languages in rows:
        langs = ", ".join(f".{ext} ({n})" for ext, n in languages.most_common())
        print(f" {diff.capitalize():<8} {count:>4}   {langs}")
    print("-" * 36)
    print(f" {'Total':<8} {total:>4}")

    print("\nLanguages overall:")
    for ext, n in all_languages.most_common():
        print(f"  .{ext:<6} {n} file(s)")


if __name__ == "__main__":
    main()