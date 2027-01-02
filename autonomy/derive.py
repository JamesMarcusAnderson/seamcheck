#!/usr/bin/env python3
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def derived():
    cases = 0
    with open(os.path.join(ROOT, "tests", "run_tests.sh")) as fh:
        for line in fh:
            if re.match(r"(run_case|run_exact) ", line):
                cases += 1
    models = 0
    mdir = os.path.join(ROOT, "tests", "models")
    for name in os.listdir(mdir):
        if name.endswith(".hfw"):
            models += 1
    return {"cases": cases, "models": models}


def drifts():
    d = derived()
    with open(os.path.join(ROOT, "README.md")) as fh:
        readme = fh.read()
    out = []
    m = re.search(r"runs the suite \((\d+) cases\)", readme)
    if not m or int(m.group(1)) != d["cases"] or d["models"] != d["cases"]:
        out.append({"path": "README.md",
                    "old": m.group(0) if m else "",
                    "new": "runs the suite (%d cases)" % d["cases"],
                    "claim": "suite_cases"})
    return out


def main():
    d = drifts()
    score = 1000 - 100 * len(d)
    if not os.path.isfile(os.path.join(ROOT, "AUTONOMY.md")):
        score -= 25
    if len(sys.argv) > 1 and sys.argv[1] == "--edits":
        print(json.dumps([e for e in d if e["old"]]))
    else:
        print(score)
    return 0


if __name__ == "__main__":
    sys.exit(main())
