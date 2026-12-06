# Documentation Guide

The PDF files are in `.claude/used_documentation/`. `CLAUDE.md` has the current list. If it names a document that is not in this guide, search that document in the same way and tell the user that this guide needs an update.

## Search a PDF

The PDF files are large, so search them before you read them. Run this command in Bash from the repository root. It prints the PDF page of each match and writes no files.

```bash
pdftotext -layout .claude/used_documentation/a_tour_of_cpp_3rd_edition.pdf - |
  LC_ALL=C awk -v RS='\f' -v pat='magic constants' \
  '{n=split($0,a,"\n"); for(i=1;i<=n;i++) if (a[i] ~ pat) print "PDF page " NR ": " a[i]}'
```

Then read the full page. Use the PDF page number for `-f` and `-l`:

```bash
pdftotext -layout -f 32 -l 32 .claude/used_documentation/a_tour_of_cpp_3rd_edition.pdf -
```

Extracted text can lose symbols in formulas. Use the `Read` tool with `pages` to see a formula as it is printed.

## Cite a Document

| Document | Cite | Page to write |
| --- | --- | --- |
| *A Tour of C++* | Section, and advice number in brackets | PDF page - 13 |
| *C++ Software Design* | Guideline number | PDF page, written as `PDF p.` (the file has no printed page numbers) |
| *Beautiful C++* | Chapter and Core Guideline ID | Chapter start page from the table below |
| *Options, Futures, and Other Derivatives* | Section | PDF page - 22 |
| *Lecture 7: Black-Scholes Theory* | Section or equation number | PDF page, written as `PDF p.` |
| C++ Core Guidelines (online) | Rule ID | None |

## A Tour of C++

Most chapters end with an "Advice" section. Start there, then read the section that the advice refers to.

| Topic | Advice section | Printed page |
| --- | --- | --- |
| Functions, names, constants, comments | 1.10 | 19 |
| User-defined types | 2.6 | 28 |
| Headers, namespaces, arguments | 3.5 | 42 |
| Errors, assertions, `noexcept` | 4.6 | 51 |
| Classes | 5.6 | 69 |
| Copy, move, and resources | 6.7 | 85 |
| Templates | 7.5 | 102 |
| Concepts | 8.6 | 117 |
| Algorithms | 13.7 | 183 |
| Pointers and containers | 15.5 | 212 |
| Numerics and random numbers | 17.10 | 235 |
| Concurrency | 18.7 | 253 |

## C++ Software Design

This book is about dependencies and structure, not syntax. Search for `Guideline N:` to find a guideline. Each one ends with a summary box.

Guidelines 1 to 5 (change, interfaces, testability, extension) apply to most code. Guidelines 2 and 5 also warn against abstraction that the project does not need yet. Use the design pattern guidelines only when the code has several types or interchangeable algorithms.

## Beautiful C++

There is no local copy. The contents below come from the [publisher's page](https://www.informit.com/store/beautiful-c-plus-plus-30-core-guidelines-for-writing-9780137647842). Each chapter explains one C++ Core Guideline, so read the rule text in the [official Core Guidelines](https://raw.githubusercontent.com/isocpp/CppCoreGuidelines/master/CppCoreGuidelines.md). Do not claim that you read the book's own text.

| Chapter | Rule | Page | Title |
| --- | --- | --- | --- |
| 1.1 | P.2 | 3 | Write in ISO Standard C++ |
| 1.2 | F.51 | 13 | Where there is a choice, prefer default arguments over overloading |
| 1.3 | C.45 | 23 | Don't define a default constructor that only initializes data members |
| 1.4 | C.131 | 31 | Avoid trivial getters and setters |
| 1.5 | ES.10 | 41 | Declare one name (only) per declaration |
| 1.6 | NR.2 | 49 | Don't insist to have only a single return-statement in a function |
| 2.1 | P.11 | 61 | Encapsulate messy constructs, rather than spreading through the code |
| 2.2 | I.23 | 71 | Keep the number of function arguments low |
| 2.3 | I.26 | 79 | If you want a cross-compiler ABI, use a C-style subset |
| 2.4 | C.47 | 87 | Define and initialize member variables in the order of member declaration |
| 2.5 | CP.3 | 97 | Minimize explicit sharing of writable data |
| 2.6 | T.120 | 107 | Use template metaprogramming only when you really need to |
| 3.1 | I.11 | 121 | Never transfer ownership by a raw pointer or reference |
| 3.2 | I.3 | 129 | Avoid singletons |
| 3.3 | C.90 | 139 | Rely on constructors and assignment operators, not memset and memcpy |
| 3.4 | ES.50 | 149 | Don't cast away const |
| 3.5 | E.28 | 159 | Avoid error handling based on global state (e.g. errno) |
| 3.6 | SF.7 | 169 | Don't write using namespace at global scope in a header file |
| 4.1 | F.21 | 181 | To return multiple "out" values, prefer returning a struct or tuple |
| 4.2 | Enum.3 | 193 | Prefer class enums over "plain" enums |
| 4.3 | ES.5 | 201 | Keep scopes small |
| 4.4 | Con.5 | 213 | Use constexpr for values that can be computed at compile time |
| 4.5 | T.1 | 225 | Use templates to raise the level of abstraction of code |
| 4.6 | T.10 | 235 | Specify concepts for all template arguments |
| 5.1 | P.4 | 247 | Ideally, a program should be statically type safe |
| 5.2 | P.10 | 259 | Prefer immutable data to mutable data |
| 5.3 | I.30 | 267 | Encapsulate rule violations |
| 5.4 | ES.22 | 275 | Don't declare a variable until you have a value to initialize it with |
| 5.5 | Per.7 | 285 | Design to enable optimization |
| 5.6 | E.6 | 293 | Use RAII to prevent leaks |

## Mathematics References

- ***Options, Futures, and Other Derivatives*:** Use it for pricing formulas, boundary conditions, and limits. Chapter 14 covers Black-Scholes-Merton.
- ***Lecture 7: Black-Scholes Theory*:** Use it for derivations.
