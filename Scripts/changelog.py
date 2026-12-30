#!/usr/bin/env python3
"""Changelog entries live in changelog.d/ until they are folded into CHANGELOG.md.

Every pull request adds its own file to changelog.d/ instead of editing CHANGELOG.md, so two pull requests never
conflict over the changelog. A fragment is the part of `## Unreleased` the change would have added: section headings
and their bullets, see changelog.d/README.md. Folding puts each bullet at the end of its section, in the order the
fragments reached master, which is the CHANGELOG.md the pull requests would have written by hand.

Usage: Scripts/changelog.py <command>
  check            each fragment is valid; in a pull request (GITHUB_BASE_REF set) also warns about new lines
                   under `## Unreleased` in CHANGELOG.md
  fold [--keep]    folds the fragments into `## Unreleased` and deletes them (--keep leaves them, for the docs build)
  release VERSION  folds, then `## Unreleased` becomes `## VERSION` (e.g. 8193.37.14) and a new empty one starts
"""

import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LOG = os.path.join(ROOT, "CHANGELOG.md")
DIR = os.path.join(ROOT, "changelog.d")

# The sections of a release, in order. The two ##### ones belong to Added.
SECTIONS = ["### Added", "##### New Plugins", "##### New NWScript Functions",
            "### Changed", "### Deprecated", "### Removed", "### Fixed"]
EMPTY = "- N/A"
COMMENT = re.compile(r"^\s*<!--.*-->\s*$")


class Error(Exception):
    pass


def fragment_files():
    if not os.path.isdir(DIR):
        return []
    return sorted(f for f in os.listdir(DIR) if f.endswith(".md") and f != "README.md")


def merged_order(names):
    """The fragments in the order they reached the checked-out branch (first-parent history), then the rest by name."""
    def added(name):
        path = os.path.relpath(os.path.join(DIR, name), ROOT)
        try:
            out = subprocess.run(["git", "-C", ROOT, "log", "--first-parent", "--diff-filter=A", "--format=%ct",
                                  "--", path], capture_output=True, text=True, check=True).stdout.split()
        except (OSError, subprocess.CalledProcessError):
            out = []
        # Newest first: the last line is when it was added. Uncommitted fragments go last.
        return (int(out[-1]) if out else float("inf"), name)
    return sorted(names, key=added)


def parse_fragment(name):
    """{section heading: [lines]} of one fragment."""
    with open(os.path.join(DIR, name), encoding="utf-8") as f:
        lines = [line.rstrip("\r\n").rstrip() for line in f]
    entries, section, errors = {}, None, []
    for number, line in enumerate(lines, 1):
        where = f"changelog.d/{name}:{number}"
        if not line or COMMENT.match(line):
            continue
        if line.startswith("#"):
            if line not in SECTIONS:
                errors.append(f"{where}: unknown heading '{line}'; use one of: {', '.join(SECTIONS)}")
                section = None
            else:
                section = line
                entries.setdefault(section, [])
            continue
        if section is None:
            errors.append(f"{where}: an entry needs a section heading above it, such as '### Fixed'")
        elif line.startswith("- ") or (line.startswith("  ") and entries[section]):
            if line == EMPTY:
                errors.append(f"{where}: leave out '{EMPTY}', the fold writes it")
            else:
                entries[section].append(line)
        else:
            errors.append(f"{where}: an entry starts with '- ' (or continues the one above with two spaces)")
    for section, body in entries.items():
        if not body:
            errors.append(f"changelog.d/{name}: '{section}' has no entries")
    if not entries and not errors:
        errors.append(f"changelog.d/{name}: no entries")
    if errors:
        raise Error("\n".join(errors))
    return entries


def unreleased_bounds(lines):
    start = next((i for i, line in enumerate(lines) if line.rstrip() == "## Unreleased"), None)
    if start is None:
        raise Error("CHANGELOG.md has no '## Unreleased' section")
    end = next((i for i in range(start + 1, len(lines)) if lines[i].startswith("## ")), len(lines))
    return start, end


def fold_into(lines, fragments):
    """CHANGELOG.md's lines with every fragment's entries at the end of their sections of `## Unreleased`."""
    start, end = unreleased_bounds(lines)
    region = lines[start + 1:end]
    for entries in fragments:
        for section, body in entries.items():
            heads = {line.rstrip(): i for i, line in enumerate(region) if line.rstrip() in SECTIONS}
            if section in heads:
                i = heads[section] + 1
                nxt = min([j for j in heads.values() if j >= i] + [len(region)])
                last = max([j for j in range(i, nxt) if region[j].strip()], default=None)
                if last is not None and region[last].rstrip() == EMPTY and \
                        not any(region[j].strip() for j in range(i, last)):
                    region[last:last + 1] = body
                else:
                    at = (last + 1) if last is not None else i
                    region[at:at] = body
            else:
                # Before the first later section that is there, or at the end.
                later = [heads[s] for s in SECTIONS[SECTIONS.index(section) + 1:] if s in heads]
                if later:
                    at = min(later)
                    region[at:at] = [section] + body + [""]
                else:
                    while region and not region[-1].strip():
                        region.pop()
                    region += [""] + [section] + body + [""]
    return lines[:start + 1] + region + lines[end:]


def read_log():
    with open(LOG, encoding="utf-8", newline="") as f:
        text = f.read()
    return text.split("\n")


def write_log(lines):
    with open(LOG, "w", encoding="utf-8", newline="") as f:
        f.write("\n".join(lines))


def load_fragments():
    names = merged_order(fragment_files())
    errors, fragments = [], []
    for name in names:
        try:
            fragments.append(parse_fragment(name))
        except Error as e:
            errors.append(str(e))
    if errors:
        raise Error("\n".join(errors))
    return names, fragments


def fold(keep):
    names, fragments = load_fragments()
    write_log(fold_into(read_log(), fragments))
    if not keep:
        for name in names:
            os.remove(os.path.join(DIR, name))
    print(f"folded {len(names)} fragment(s) into CHANGELOG.md")


def release(version):
    if not re.fullmatch(r"\d+\.\d+\.\d+", version):
        raise Error("release needs a version such as 8193.37.14")
    names, fragments = load_fragments()
    lines = fold_into(read_log(), fragments)
    if any(line.rstrip() == f"## {version}" for line in lines):
        raise Error(f"CHANGELOG.md already has a '## {version}' section")
    start, end = unreleased_bounds(lines)
    link = start + 1
    match = re.fullmatch(r"(\S+/compare/)build(\S+)\.\.\.HEAD", lines[link].strip()) if link < end else None
    if not match:
        raise Error("the line after '## Unreleased' must be its compare link, '.../compare/build<previous>...HEAD'")
    base, previous = match.groups()
    new = ["## Unreleased", f"{base}build{version}...HEAD", ""]
    for section in SECTIONS:
        new += [section, EMPTY, ""]
    lines[start:link + 1] = new + [f"## {version}", f"{base}build{previous}...build{version}"]
    write_log(lines)
    for name in names:
        os.remove(os.path.join(DIR, name))
    print(f"folded {len(names)} fragment(s); ## Unreleased is now ## {version}")


def check():
    load_fragments()
    base = os.environ.get("GITHUB_BASE_REF")
    if base:
        try:
            old = subprocess.run(["git", "-C", ROOT, "show", f"origin/{base}:CHANGELOG.md"], capture_output=True,
                                 text=True, check=True).stdout.split("\n")
            new = read_log()
            o0, o1 = unreleased_bounds(old)
            n0, n1 = unreleased_bounds(new)
            before = set(old[o0:o1])
            added = [line for line in new[n0:n1] if line.startswith("- ") and line not in before and line != EMPTY]
            if added:
                print(f"::warning file=CHANGELOG.md::this pull request adds {len(added)} line(s) under ## Unreleased: "
                      "put them in a file of their own in changelog.d/ instead (see changelog.d/README.md), so other "
                      "pull requests don't conflict with it")
        except (OSError, subprocess.CalledProcessError, Error):
            pass
    print(f"{len(fragment_files())} fragment(s) OK")


def main(argv):
    try:
        if argv[:1] == ["check"] and len(argv) == 1:
            check()
        elif argv[:1] == ["fold"] and argv[1:] in ([], ["--keep"]):
            fold(keep=argv[1:] == ["--keep"])
        elif argv[:1] == ["release"] and len(argv) == 2:
            release(argv[1])
        else:
            print(__doc__.strip(), file=sys.stderr)
            return 2
    except Error as e:
        print(e, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
