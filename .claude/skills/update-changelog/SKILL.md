---
name: update-changelog
description: Adds curated entries to the Unreleased section of a project's CHANGELOG.md in the Keep a Changelog format, from the net code diff since the last commit that changed the changelog. Confirms with the user which changes are notable, shows a draft, and edits the file only after the user approves. Use when the user asks to update, add to, or catch up the changelog, or to record recent changes in CHANGELOG.md, even if they do not name this skill.
---

# Update Changelog

Add entries for notable code changes to `## [Unreleased]` in `CHANGELOG.md`. Follow Keep a Changelog 1.1.0 (https://keepachangelog.com/en/1.1.0/).

## Scope

* Edit only the `## [Unreleased]` section of `CHANGELOG.md`. Do not change other sections or the link references.
* Do not create `CHANGELOG.md`, add an `Unreleased` section, make a release, or mark a release as yanked. Tell the user to do these.
* Use only read-only git commands. The user permits the commands in steps 1 and 2 when they start this skill. Never run a command that changes the repository, such as `add`, `commit`, `tag`, `checkout`, `reset`, `stash`, or `push`.

## 1. Check the File

1. Find the repository root (`<root>`): `git rev-parse --show-toplevel`.
2. Read `CHANGELOG.md` at the root in full.
3. Stop and tell the user if one of these is true:
   * `CHANGELOG.md` is missing or empty.
   * It has no `## [Unreleased]` heading.

## 2. Read the Code Diff

The source is the net diff, not the commits. Many commits are small or are only skeletons, so do not use commit messages to decide what changed.

Run each command from the repository root, with `git -C <root>`. Use double quotes, because single quotes do not work in all shells.

1. Find the start point: `git -C <root> log -1 --format=%H -- CHANGELOG.md`. The changelog already records the changes up to that commit.
   * If it gives nothing, use the tag or the last commit of the newest release in the file. Tell the user the start point that you used.
2. List the changed files, without the documentation: `git -C <root> diff --stat -M <start> HEAD -- . ":(exclude)*.md" ":(exclude).claude"`.
3. Read the diff of the files in that list: `git -C <root> diff -M <start> HEAD -- <path>`. For a large data file, the list is sufficient.
4. If the list is empty, tell the user that no entry is necessary and stop.

Do not read uncommitted changes. Only committed changes go into the changelog.

## 3. Select and Group the Changes

Write for the humans who use or contribute to the project. A commit log is not a changelog.

1. Keep a change only if a user or contributor must know about it. Examples: a new feature, a changed behavior, a removed file or option, a fixed bug, a security fix, a deprecation, a breaking change.
2. Drop noise: formatting, bracket style, whitespace, comments, typo fixes, skeleton code that does nothing yet, and all documentation, plans, and agent files.
3. Merge related changes into one entry. A new module, tool, or feature gets one entry, not one for each of its functions, rules, or checks.
4. Drop a change that `CHANGELOG.md` already records, in `Unreleased` or in a release section. Compare the meaning, not the words.
5. Put each entry under one type. Use only these six types:

| Type | Use for |
| --- | --- |
| `Added` | New features. |
| `Changed` | Changes in existing features. |
| `Deprecated` | Features that the project will remove soon. |
| `Removed` | Features that the project removed. |
| `Fixed` | Bug fixes. |
| `Security` | Fixes for vulnerabilities. |

A fix to a feature that is also in `Unreleased` is not a separate `Fixed` entry: the feature was not released with the bug.

Always record removals and breaking changes, also of features from an earlier release. Put them under `Removed` or `Changed`. Say what a user must do differently only if the entry does not make it clear.

## 4. Confirm the Scope

Confirm the scope with the user before you write entries. Do not ask about noise.

1. Sort each change from step 3 into one of three groups:
   * **Keep**: clearly notable.
   * **Uncertain**: possibly notable.
   * **Drop**: noise, or already in `CHANGELOG.md`.
2. Show the keep and uncertain groups, with one short line for each change: the summary and the proposed type. Do not list the drop group.
3. Use `AskUserQuestion` if it is available:
   * Ask about each uncertain change: keep it, merge it into another entry, or drop it.
   * Ask if the keep group is correct.
4. Use the answers. If an answer changes the scope, show the groups again. Continue only when the user agrees with the scope.
5. If the agreed scope is empty, tell the user that no entry is necessary and stop.

## 5. Write the Entries

Keep entries short. A reader must be able to scan the full section in a few seconds.

* Write one line for each entry, and start it with `- `. Use one sentence or a noun phrase, with no more than 20 words. Add a second sentence only if the reader needs it to act.
* Say what changed for the user. Do not give reasons, internal details, error cases, or lists of functions.
* For a new module, give its name and its purpose. For a renamed or moved file, give the new and the old path.
* Use ASD-STE100: active voice, simple tenses, and common words.
* Put names of files, modules, options, and keywords in backticks.
* Do not add commit hashes, authors, or dates.

Example:

```markdown
Too long:
- The `distance` module. `DistanceMatrix` calculates all distances one time and stores them in one vector.
- `compute_tour_length` adds the edges of a tour, with the closing edge, and asserts that the tour is not empty.

Correct:
- The `distance` module, which gives a precomputed distance matrix and the length of a tour.
```

## 6. Show the Draft

Write entries only for the changes in the scope from step 4. Before you show the draft, remove each word, entry, or detail that the reader does not need.

Show only the entries, under their type headings, in the order of the table in step 3.

Ask the user to approve or change the wording. Use `AskUserQuestion` if it is available. Do not edit the file until the user approves. If the user asks for changes, show the new draft.

## 7. Edit the File

1. Put each entry under `## [Unreleased]`.
2. If the type heading (for example `### Added`) is already in `Unreleased`, add the entry at the end of its list. If not, add the heading in the order of the table in step 3.
3. Keep one blank line between headings and lists, as in the rest of the file.
4. Do not change any other line.

## 8. Report

Use no more than three short lines:

* The number of entries that you added.
* That the user must commit `CHANGELOG.md`, or the skill reads the same diff again.
