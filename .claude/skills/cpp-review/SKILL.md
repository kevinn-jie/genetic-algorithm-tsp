---
name: cpp-review
description: Reviews this project's C++ files against its reference books, asks the user specification questions first, and writes the critiques as inline TODO comments with source locations. Use when the user asks to review, critique, or check C++ code in this repository, asks if a C++ file follows the guidelines, or asks to add or update review comments, even if they do not name this skill.
argument-hint: "[file.cpp ...]"
---

# C++ Review

Review C++ code against the project documentation. Ask the user about anything unclear, then write each critique as a comment that names its source.

Files to review: $ARGUMENTS

If no file is named, use the file from the conversation. If there is none, ask which file to review.

## Scope

* Change only comments. The user makes the code changes.
* Follow the rules in `CLAUDE.md`.

## 1. Read the Context

1. Read `CLAUDE.md` for the project aim, the current state, and the list of references.
2. Read each file under review in full, its existing comments, and the files that it includes or that call it.
3. Note each thing that you cannot explain from the code or `CLAUDE.md`. These notes become your questions.

## 2. Ask for the Specification

Do this step before you write critiques. A critique of a deliberate choice is noise, and advice for the wrong goal is worse than no advice.

Use `AskUserQuestion`. It accepts up to four questions in each call. Use more calls when the code is complex or an answer raises a new question. Stop when no remaining answer could change the review.

Ask about the topics that are unclear:

| Topic | Examples |
| --- | --- |
| Architecture | Which component calls this code? Will it run on a worker node or a controller? |
| Design choices | Is this signature, type, or algorithm deliberate? Which alternatives did you reject? |
| Constraints | Which C++ standard and compilers? Are there limits on speed, precision, or dependencies? |
| Inputs and errors | Which input values are valid? Must bad input assert, throw, or return a value? |
| Project aim | Is this code a prototype, or will later sprints build on it? |
| Progress | What changed since the last review? Which existing TODO comments are still correct? |

Write good questions:

* Name the function or line, and say why the answer matters. The user may see only the question.
* Give concrete options with their consequences.
* Do not ask for facts that the code, `CLAUDE.md`, or the conversation already gives.

If nothing is unclear, say so in one line and continue. If the user skips a question, state your assumption in the final summary.

## 3. Find the Guidelines

Read [references/documentation.md](references/documentation.md). It tells you how to search each document and how to cite it.

1. List the candidate critiques: correctness, numerical edge cases, interfaces, names, error handling, constants, and structure.
2. Search the documentation for each one. Read the passage, not only the matching line, because a guideline often has exceptions.
3. Check the mathematics against the mathematics references, not only the C++ style.
4. Web search for facts that the documents do not cover or that can be out of date, such as compiler support.

Keep a critique only if it applies to this code now and agrees with the user's answers. Drop general advice. If two sources disagree, choose the one that fits the project and tell the user.

Never write a citation from memory. If you cannot find a source, either drop the critique or, for a clear bug, write `See: no source found` so that the user knows.

## 4. Write the Comments

Put the comments directly above the function that they apply to. Put file-level critiques above the first function. Use this format:

```cpp
// TODO: group the five double parameters into a struct (they are easy to swap by mistake)
//       See: Beautiful C++, 2.2 (I.23), p. 71; A Tour of C++, 2.6 [2], p. 28
```

* Start with a verb. Put the reason or the condition in parentheses.
* Put the most important critique first.
* Write one critique in each comment.

When the file already has TODO comments:

* Keep those that are still correct, and add a missing `See:` line.
* Update those that are incomplete, and do not add duplicates.
* Remove a comment only if the code now does what it asks, or if the user's answers make it wrong. List each removal in the summary.

## 5. Report

Give a short summary:

* The comments that you added, updated, and removed.
* The most important critique and its effect.
* Your assumptions, and any source that you could not read in full.

If the answers show that `CLAUDE.md` is out of date, offer to update it. Do not edit it without approval.
