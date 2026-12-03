# Contributing

## Use ReproBit

[ReproBit](https://github.com/xsyetopz/reprobit-next) (`rbit`) is the tool for every compile, compiler install and comparison in this project. Use `rbit build`, `rbit setup`, `rbit tool`, `rbit score` and `rbit diff` before writing a script of your own.

When ReproBit has a gap or a bug that blocks your work, report it to reprobit-next, or send the fix there. Do not add a workaround to this repository. If a script in `tools/` does something ReproBit already does, removing the script is a good change.

Compiler packages and downloadable or compilable SDK and library pieces belong in ReproBit's catalog and recipes, not here.

## Matching with Claude Code

Install the ReproBit plugins from the `xsyetopz/reprobit-next` marketplace: `reprobit` and `reprobit-agents`. Match functions with the `reprobit-match` skill. To split work across agents, use `reprobit-coordinate`: give each worker one source file, so two workers never edit the same `src/game/<File>.cpp` or its header.

## Rules for Functions

- Write `// FUNCTION: 0xADDR MANGLED` only when `.venv/bin/python tools/fncmp.py FILE 0xADDR` exits 0 (MATCH).
- Write `// DRAFT: 0xADDR MANGLED <note>` for code that compiles but does not match. The note is one line.
- Original assembly never counts as matched. Do not paste it into a source to raise the count.
- Use inline asm only for instructions the compiler cannot emit.
- After you edit a header, run `fncmp.py` again on every `// FUNCTION:` that uses it.
- Keep functions in address order. File names come from the executable's `__FILE__` strings and `config/tus.tsv`.
- Before you finish, `ninja` must end with `build/SLUS_207.22: OK`.

## Game Assets & Third-Party Code

Never commit the ISO, `original/`, `ext/`, or anything extracted from them. SDK and third-party code is not decompiled; see the README.

## Commits

Use Conventional Commits, such as `feat(game): match Foo::Bar`. Make one logical change per commit, and stage files by path, not with `git add -A`. Contributions are accepted under MPL-2.0.
