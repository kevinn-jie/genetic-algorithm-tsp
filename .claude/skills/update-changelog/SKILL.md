---
name: update-changelog
description: Adds curated entries to the Unreleased section of a project's CHANGELOG.md in the Keep a Changelog format, from the git commits made since the last commit that changed the changelog. Confirms with the user which changes are notable, shows a draft, and edits the file only after the user approves. Use when the user asks to update, add to, or catch up the changelog, or to record recent changes in CHANGELOG.md, even if they do not name this skill.
---

# Update Changelog

Add entries for new commits to `## [Unreleased]` in `CHANGELOG.md`. Follow Keep a Changelog 1.1.0 (https://keepachangelog.com/en/1.1.0/).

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

## 2. Find the New Commits

Run each command from the repository root, with `git -C <root>`. Use double quotes around format strings, because single quotes do not work in all shells.

1. Find the start point: `git -C <root> log -1 --format=%H -- CHANGELOG.md`.
   * If it gives a commit, the range is `<commit>..HEAD`. The changes in that commit are already in the changelog.
   * If it gives nothing, no commit has changed the file. The range is all of the history, `HEAD`. Tell the user this. If the file has release sections, the commits up to the newest release are probably recorded. Find the newest release date or its git tag, read the later commits in detail, and tell the user the cut-off that you used.
2. List the commits and their changed files in one call: `git -C <root> log --reverse --no-merges --stat --format="=== %h %s%n%b" <range>`.
3. If a subject does not tell what changed, or can be larger or smaller than the change, read the diff: `git -C <root> show <hash> -- <path>`. For a large commit, read the `--stat` and the files that it changed most. To see a file at a commit, use `git -C <root> show <hash>:<path>`.
4. If there are no new commits, tell the user and stop.

Do not read uncommitted changes. Only commits go into the changelog.

## 3. Select and Group the Changes

Write for the humans who use or contribute to the project. A commit log is not a changelog.

1. Keep a change only if a user or contributor must know about it. Examples: a new feature, a changed behavior, a removed file or option, a fixed bug, a security fix, a deprecation, a breaking change.
2. Drop noise: merge commits, formatting, whitespace, comments, typo fixes, and changes to internal notes, unless they change what a user sees. Internal notes include agent instruction files (for example `CLAUDE.md` and `AGENTS.md`), plan files, and to-do lists.
3. Look at each change in a commit separately. One commit can have a notable change and noise.
4. Record only the net result of the range. Drop a change that a later commit in the range reverts. If a commit removes something and a later commit adds it again, record only the difference.
5. Merge related commits into one entry. Make each entry one rule, feature, or fix that a reader can understand alone.
6. Drop a change that `CHANGELOG.md` already records, in `Unreleased` or in a release section. Compare the meaning, not the words. This is important when the range is all of the history.
7. Put each entry under one type. Use only these six types:

| Type | Use for |
| --- | --- |
| `Added` | New features. |
| `Changed` | Changes in existing features. |
| `Deprecated` | Features that the project will remove soon. |
| `Removed` | Features that the project removed. |
| `Fixed` | Bug fixes. |
| `Security` | Fixes for vulnerabilities. |

Do not sort by the commit type alone. For example, a `refactor` commit can change behavior (`Changed`), and a `chore` commit can remove a file that users need (`Removed`). A fix to a feature that is also in `Unreleased` is not a separate `Fixed` entry: the feature was not released with the bug.

Always record removals and breaking changes, also of features from an earlier release. Put them under `Removed` or `Changed`, and say what a user must do differently.

## 4. Confirm the Scope

Some commits are small or done on impulse. Examples: edits to agent instructions such as `CLAUDE.md`, a few deleted lines, style changes. Do not decide alone if they are notable. Confirm the scope with the user before you write entries.

1. Sort each change from step 3 into one of three groups:
   * **Keep**: clearly notable.
   * **Uncertain**: possibly notable, or a commit subject that is larger or smaller than its diff.
   * **Drop**: noise, or already in `CHANGELOG.md`.
2. Show the three groups. For each change, give the commits, a one-line summary from the diff, and the proposed type.
3. Use `AskUserQuestion` if it is available:
   * Ask about each uncertain change: keep it, merge it into another entry, or drop it.
   * Ask if the keep and drop groups are correct.
4. Use the answers. If an answer changes the scope, show the groups again. Continue only when the user agrees with the scope.
5. If the agreed scope is empty, tell the user that no entry is necessary and stop.

If the range has many commits, group related changes first, so the user answers about changes, not single commits.

## 5. Write the Entries

Write in ASD-STE100 Simplified Technical English:

* Write one change in each entry. Start each entry with `- `.
* Use short sentences: no more than 20 words.
* Use the active voice and the simple present or past tense. Use approved, common words, and give each word one meaning.
* Write about the result for the user, not the work that you did. Write "The loader rejects files with ...", not "Refactored the loader".
* If the project is a library or is not yet runnable, the user is a developer who calls the code. Name the modules, classes, and functions.
* Put names of files, functions, options, and keywords in backticks.
* Do not add commit hashes, authors, or dates to the entries.

## 6. Show the Draft

Write entries only for the changes in the scope from step 4. Show the draft before you edit the file:

* The range that you read, and the number of commits.
* The entries, under their type headings, in the order of the table in step 3.

Ask the user to approve or change the wording. Use `AskUserQuestion` if it is available. Do not edit the file until the user approves. If the user asks for changes, show the new draft.

## 7. Edit the File

1. Put each entry under `## [Unreleased]`.
2. If the type heading (for example `### Added`) is already in `Unreleased`, add the entry at the end of its list. If not, add the heading in the order of the table in step 3.
3. Keep one blank line between headings and lists, as in the rest of the file.
4. Do not change any other line.

## 8. Report

Give a short summary:

* The number of entries that you added, for each type.
* The commits that you dropped.
* That the start point moves only when the user commits `CHANGELOG.md`. Until then, the skill reads the same commits again and step 3.6 drops the duplicates.
