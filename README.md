# Halo Programming Language

## Introduction

Halo is a statically-typed, high-level programming language that emphasizes code clarity, purity, and strict conventions. The language draws inspiration from Python (for readability), C/C++ (for performance and structure), and modern languages (for safety features).

> **Project status:** Halo is a work in progress and the repository is currently private. The compiler is not yet functional — the lexer is not finished, and the codebase currently contains only helper functions and data structures. There is no build system or CI yet, since there is nothing testable at this stage. The rules below are recorded now so they are not forgotten when the repository becomes public.

## Contributions rules

### Before you start

**Check whether the feature is already planned.** Before starting on a new feature, look through the issue tracker and any announced roadmaps. If maintainers have announced that a feature is planned as part of an upcoming major update, that work is already well advanced and will most likely be done better by the people working on the repository full time. Starting on it anyway usually means working for nothing, since the pull request will probably be rejected. In the best case your code might be reused in the official update (with credit to you), but that outcome is rarely worth the effort. If in doubt, ask first.

**Discuss large or invasive changes first.** If your idea requires a very large modification of the source code, touches core parts of the compiler, or significantly changes compiler behavior, notify the maintainers of your idea — and how you plan to implement it — and do not start before they give the go-ahead. Maintainers will discuss whether the feature is worth the risk and effort, and they may propose working on it with you; starting early would mean missing out on that help.

### Dependencies

**Non-free and non-open-source dependencies are forbidden.** Halo aims to be as open source and free as possible. If such a dependency ever appears in the codebase, that is the maintainers' decision and an exception made because the dependency was truly unavoidable. If you need functionality for which no open-source alternative exists, write it yourself — under the same license as Halo — or abandon the idea.

### Coding Standards (C code)

These conventions apply to all C code in the repository.

**Naming:**

- Functions, variables, and structure/union attributes use `snake_case`.
- Structures, unions, and enums use `TitleCase`.
- Constants use `UPPERCASE`. This is about *how a value is used*, not whether the `const` keyword is present — if a value is semantically a constant, name it in `UPPERCASE`.
- Enum members use `UPPERCASE`.
- Names must be written in full words. Abbreviate only for widely recognized short forms (e.g. `len`, `str`, `buf`, `idx`). When in doubt, spell it out.

**Clean code:** Keep functions small, and — more importantly — make each function do exactly one thing. Prefer several small functions over one large function that does the same work.

---

Two notes: I made the status note a blockquote so it's visually distinct from the permanent rules, and I dropped the `-Werror`/warning rule and the test/commit-message guidance entirely, since they belong with the build system and CI that don't exist yet. When the compiler becomes buildable, that's the point to add back the compilation, testing, and commit-message sections.