---
name: cpp-review
description: Reviews this project's C++ code against its reference books, first each file and then the architecture (module dependencies, responsibilities, interfaces). Asks the user specification questions first, compares alternative designs, and writes the critiques as inline TODO comments with source locations. Use when the user asks to review, critique, or check C++ code, design, or architecture in this repository, asks if a C++ file follows the guidelines, asks how modules should fit together, or asks to add or update review comments, even if they do not name this skill.
argument-hint: "[file.cppm ...]"
---

# C++ Review

Review C++ code against the project documentation, first each file and then the architecture. Ask the user about anything unclear, then write each critique as a comment that names its source.

Files to review: $ARGUMENTS

If no file is named, use the file from the conversation. If the user asks about the architecture or the full project, use all files in `src/`. If there is still no file, ask which file to review.

## Scope

* Change only comments, and only in the files under review. The user makes the code changes.
* Always do the file review and the architecture review. The architecture review adds to the file review and does not replace it.
* Follow the rules in `CLAUDE.md`.

## 1. Read the Context

1. Read `CLAUDE.md` for the project aim, the current state, and the list of references.
2. Read `.claude/used_documentation/a_tour_of_cpp_3rd_edition_critical_points.md` in full. It lists the rules that apply to every file. If it is missing, tell the user, and use the "Advice" sections of *A Tour of C++* (see the documentation guide).
3. Read each file under review in full, with its existing comments.
4. Read the other files in `src/`, also when only one file is under review. The architecture review needs the full picture. If the project is too large for this, read the files that import the file under review or that it imports, and the exported interfaces of the others.
5. Note each thing that you cannot explain from the code or `CLAUDE.md`. These notes become your questions.

## 2. Ask for the Specification

Do this step before you write critiques. A critique of a deliberate choice is noise, and advice for the wrong goal is worse than no advice.

Use `AskUserQuestion`. It accepts up to four questions in each call. Use more calls when the code is complex or an answer raises a new question. Stop when no remaining answer could change the review.

Ask about the topics that are unclear:

| Topic | Examples |
| --- | --- |
| Architecture | Which module will call this code? Which parts do you expect to change or to replace? |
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

## 3. Review Each File

Read [references/documentation.md](references/documentation.md). It tells you how to search each document and how to cite it.

Do these steps for one file at a time, and complete all files before step 4:

1. List the candidate critiques: correctness, numerical edge cases, interfaces, names, error handling, constants, and structure.
2. Check the file against each rule in the critical points file. Add each rule that the code breaks to the candidates. Do not skip a rule because it looks small.
3. Search the documentation for each one. Read the passage, not only the matching line, because a guideline often has exceptions.
4. Check the mathematics against the mathematics references, not only the C++ style.
5. Web search for facts that the documents do not cover or that can be out of date, such as compiler support.
6. Write the findings to a notes file in the session scratchpad directory, not in the repository. For each finding, record an ID, the file and function, the critique, its effect, and its source. If there is no scratchpad, keep the list in memory.

The notes keep the details safe while you look at the full project. Do not skip small findings because an architecture finding can be more interesting.

Rules for all critiques, also in step 4:

* Keep a critique only if it applies to this code now, or to a next step that `CLAUDE.md` or the user names. It must agree with the user's answers. Drop general advice.
* If two sources disagree, choose the one that fits the project and tell the user.
* Do not cite the critical points file. It is a summary. Find the rule in the book and cite the book.
* Never write a citation from memory. If you cannot find a source, either drop the critique or, for a clear bug, write `See: no source found` so that the user knows.

## 4. Review the Architecture

Look at how the files work together. *C++ Software Design* is the primary source, with *A Tour of C++* and *Beautiful C++*. Start with "Architecture Topics" in the documentation guide.

1. Make a map of the project in the notes: each module, its one responsibility, what it exports, what it imports, and which imported names it really uses.
2. Compare the map with the pipeline in `CLAUDE.md`. Find where the next steps will connect.
3. Ask these questions:

| Topic | Question |
| --- | --- |
| Responsibility | Does each module have one reason to change? |
| Dependencies | Does a module import another one for only a small part of it? Is there a cycle? Does the algorithm depend on details such as file input? |
| Interfaces | Does a module export too much, or keep private what its callers need? |
| Ownership | Who owns each large object, and is its lifetime clear to the modules that refer to it? |
| Consistency | Do the modules agree on types, index conventions, error handling, and names? Is a rule or a calculation in two places? |
| Change | Which parts will the user probably replace, such as an operator or a stop condition? How many files must change? |
| Testability | Can a test use each part alone, with a fixed random seed and without a file? |
| Performance | Does a boundary between modules add cost to a hot path, or prevent parallel work? |

4. Add each finding to the notes. Name the files, and describe one concrete change that the current design makes difficult. If you cannot name such a change, drop the finding.

Do not recommend a pattern, a base class, or a template only because a book describes it. Guidelines 2 and 5 of *C++ Software Design* warn against premature abstraction. If the architecture is good, say so. A review with no architecture finding is a correct result.

If a finding depends on a plan that you do not know, ask the user, as in step 2.

## 5. Compare Alternatives

Do this step for each architecture finding, and for each file finding that has more than one good solution.

1. List two or three solutions. Always include the current design, because no change is also an option.
2. Web search for other solutions and for experience with them. Search for the general problem, and do not put project names or code in the search. Prefer the C++ Core Guidelines, cppreference, and known C++ authors. Use these results to find options and facts. The project books decide good practice.
3. Compare the solutions in the notes: the change that becomes easier, the added code and complexity, the run time cost, and the agreement with the books and with the user's answers.
4. Choose one. If the choice depends on the user's preference, ask, and give the comparison in the question.

## 6. Combine the Findings

Read the notes again, and compare each file finding with each chosen design:

| Case | Action |
| --- | --- |
| No relation | Keep the two findings. |
| Same cause | Keep the architecture finding. Keep the file finding too if the code needs it before the design changes. |
| Conflict, for example the design removes the function | Change or drop the file finding, and write the reason in the notes. |
| Several file findings show the same problem in different files | Make one architecture finding from them. |

Never drop a file finding only to make the review shorter. Always keep a bug, also when a new design will later remove the code.

## 7. Write the Comments

Put the comments directly above the function that they apply to. Put file-level critiques above the first function. Use this format for a file critique:

```cpp
// TODO: group the five double parameters into a struct (they are easy to swap by mistake)
//       See: Beautiful C++, 2.2 (I.23), p. 71; A Tour of C++, 2.6 [2], p. 28
```

Use this format for an architecture critique:

```cpp
// TODO(architecture): pass the report format as a parameter (each new format now changes two modules)
//       Affects: report.cppm, main.cpp
//       See: C++ Software Design, Guideline 19, PDF p. 207
```

* Write an architecture critique one time only, where the change starts. `Affects:` names the other files.
* Put a critique of a module as a whole directly above its `export module` line.
* If the change starts in a file that is not under review, put the critique in the report and not in a comment.
* Start with a verb. Put the reason or the condition in parentheses.
* Put the most important critique first.
* Write one critique in each comment.

When the file already has TODO comments:

* Keep those that are still correct, and add a missing `See:` line.
* Update those that are incomplete, and do not add duplicates.
* Remove a comment only if the code now does what it asks, or if the user's answers make it wrong. List each removal in the summary.

## 8. Report

Give a short summary:

* The comments that you added, updated, and removed.
* The most important file critique and the most important architecture critique, with their effects.
* For each architecture critique, the alternatives that you compared and the reason for your choice, in one or two lines.
* The file findings that step 6 changed or dropped, with the reason.
* Your assumptions, and any source that you could not read in full.

If the answers show that `CLAUDE.md` is out of date, offer to update it. Do not edit it without approval.
