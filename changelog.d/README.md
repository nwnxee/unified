# Changelog fragments

A pull request with a user-facing change adds one file here instead of editing `CHANGELOG.md`, so pull requests
never conflict over the changelog. Name it after the change, e.g. `tweaks-fix-sit-bags.md`.

The file holds what the change adds under `## Unreleased`: one or more of the changelog's section headings, each
with its entries.

```markdown
### Added
- Tweaks: added `NWNX_TWEAKS_OPEN_BAGS_WHILE_SITTING` so a seated player can open their bags.

##### New NWScript Functions
- Creature: SetExtraClassSkill(), GetExtraClassSkill()

### Fixed
- Player: fixed `OpenInventory()` crashing the server for a target that isn't a creature.
```

The headings are `### Added`, `##### New Plugins`, `##### New NWScript Functions`, `### Changed`,
`### Deprecated`, `### Removed` and `### Fixed`. An entry starts with `- `; indent a continuation line by two
spaces. `Scripts/changelog.py check` tests the files, and CI runs it on every pull request.

`Scripts/changelog.py fold` puts each entry at the end of its section in `CHANGELOG.md`, in the order the pull
requests merged, and deletes the files. `Scripts/changelog.py release 8193.37.14` does the same when cutting a
release, then starts a new `## Unreleased`. The documentation site folds them on every build, so its changelog
is always complete.
