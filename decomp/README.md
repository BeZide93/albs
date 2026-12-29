# A Link Between Worlds decompilation

C and C++ that does what the code of *The Legend of Zelda: A Link Between Worlds* (Nintendo 3DS, USA, `CTR-P-BZLE`) does,
for [A Link Between Screens](../README.md), the PC port. Every function of the game is written, with classes, names and
comments, and checked against the game's own code. The port runs 23,953 of the 26,068 functions from here
(`../tools/albw/decomp.py`); the rest is recompiled from the player's copy.

It includes no assets from the game: working on it takes your own copy, which building the port doesn't. The port's license
covers the port, not this folder: the game is Nintendo's.

It began with **[albw-decomp-ai](https://github.com/7akeem0/albw-decomp-ai)** by 7akeem0, matthis (mmaupas), Zamanax and
contributors, a matching decompilation under the MIT license. Their functions compile to the game's exact bytes with the
game's own compiler; many names here are theirs. `upstream/` has their license and README, and `upstream/SOURCE.txt` says which
version this began with. Their sources aren't needed to build or check anything here; `tools/upstream.py` brings them from a
clone for the tools that compare with them.

## What is here

| | |
|---|---|
| `include/`, `src/` | The game's source: a header and a `.cpp` file for each class or group of functions, by area (`Actor`, `Camera`, `Menu`, ...) |
| `config/types/` | What everything is called and what type it has: classes, fields, functions, variables, locals, comments |
| `config/bodies/` | The functions that were written by hand |
| `tools/` | What writes the sources and checks them |
| `upstream/` | albw-decomp-ai's license and README |

The files under `include/` and `src/` were written by `tools/sources.py` out of `config/`, until every function was in. Since
then they are the source: change them directly. Some fixes are only there, so a new draft from `config/` (it goes into
`build/tree/`) is behind them. [GUIDE.md](GUIDE.md) says what to look out for.

## How it is checked

The sources aren't a *matching* decompilation: they don't compile to the game's exact bytes, which would take the game's own
compiler (ARM Compiler 4.1, build 1049, not included). Instead `tools/check.py` compiles them with clang for the 3DS's
processor and runs each function and the game's own side by side on the same made-up memory, about fifty times, and compares
everything they do: what they write, what they return, which functions they call, in which order and with what.

| | Functions | Bytes of code |
|---|---:|---:|
| The same in all runs | 22,477 | 4,054,558 (69.4%) |
| The same, with made-up answers from the functions they call | 2,085 | 1,119,588 (19.2%) |
| The same up to rounding | 20 | 23,012 (0.4%) |
| The same, and made by a macro, a template or the compiler | 1,276 | 293,844 (5.0%) |
| Not fully reached | 130 | 284,326 (4.9%) |
| No clear result | 74 | 63,928 (1.1%) |
| Pieces of the compiler's library, in assembly | 6 | 1,834 (0.0%) |
| All | 26,068 | 5,841,090 |

- **The same in all runs** means that no run showed a difference and that the runs reached the function's code.
- **Rounding** differs in a float's last digits, because clang does the same arithmetic in another order.
- **Not fully reached** had no difference either, but the made-up memory didn't lead into every part of the function.
- **Made by a macro, a template or the compiler** have no text of their own: mostly the type checks of the classes
  (`SEAD_RTTI_OVERRIDE`), copies of a template's functions, destructors, and short jumps from one parent of a class to
  another. Each was compared by itself.
- **No clear result** are functions that keep a difference, or that never come to an end in the made-up memory. About
  half were read against the game's code, and those differ only in memory that the game never has: objects that overlap, a
  division by zero, times beyond the largest number, or a constructor that returns another address than its object's. The
  others, mostly constructors, show the same pattern but weren't read. `config/progress.tsv` marks them all `WRONG` or
  `untested`, and the port doesn't use them.

Two things in the game's code aren't functions of the source: pieces of assembly in the compiler's library, some of which
functions jump into the middle of, and the linker's short jumps between ARM and Thumb code. And some of the source isn't in
the game: its linker left out virtual functions that nothing calls. The headers declare them, as they have their places in
the classes' tables, and say so: `// never called: not in the game`.

`config/progress.tsv` has each function's result, and `config/explained.tsv` the differences that are none, with the reason.

The port takes the functions that passed. It leaves out the ones not fully reached or without a clear result, those that need
something without an address in the game, and those whose callers go on using a register in a way that C++ can't say
(`config/callers.tsv`). `config/symbols.tsv` has the addresses of all names, for its linker.

## Setup

- `orig/code.bin`: the decompressed `.code` of your own dump (`../tools/albw/recomp/ctr.py` writes it), 6,455,296 bytes,
  SHA-1 `e6ab7d66ee62e879248b0660aaf38d22202e604b`. Git-ignored.
- Python 3 and MSYS2's clang (`CLANG` to choose another).

## Tools

- `tools/check.py`: checks the sources: `tools/check.py Actor/EventPlayer` one unit, without a name all of them.
  `tools/selftest.py` plants mistakes to see whether it notices.
- `tools/sources.py`: writes `include/` and `src/`.
- `tools/draft.py`: one function as it comes out of the machine code with the names and types known so far. `--check ADDRESS...`
  checks it.
- `tools/unit.py`: for working on names: shows a unit, finds functions, takes lines in.
- `tools/arm.py`, `flow.py`, `translate.py`: machine code to C++. `classes.py`, `rtti.py`, `states.py`, `infer.py`, `structs.py`:
  classes, parents, sizes and types out of the whole program. `idioms.py`, `machines.py`, `texts.py`: the library's inlined
  functions as calls again.
- `tools/units.py`, `upstream.py`: albw-decomp-ai's sources and which function each address is in them.
