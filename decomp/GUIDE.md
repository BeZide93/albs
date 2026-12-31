# How to decompile a job

The tools already turn every function into C++ that does what the game's code does, and check it by running both. What they
can't know is what anything *means*. That is the work: read the code, understand it, and say what the classes, fields,
functions and variables are. Every name is one line of text; it then appears everywhere at once, in all sources.

Run everything from this folder.

1. `tools/unit.py show --job N` writes the job's text to files and says which: `build/shown/jobN/part01.txt` and so on. It has
   the job's classes as a header would declare them, the structs they use, and every function with who calls it and what is
   known about it upstream. Read all parts.
2. Read all of a class before naming anything in it. What gives things away: strings (sound, animation, model and flag names),
   the class's parents and children, who calls a function and with what, what a constructor sets, what a number is compared
   with, the names in the callers. `tools/unit.py show UNIT` writes any other class to files, `tools/unit.py show ADDRESS...`
   prints single functions, `tools/unit.py find TEXT` every function whose code or name has a text in it.
3. Write lines (below) to a file such as `build/names/jobN_1.txt` and run `tools/unit.py take build/names/jobN_1.txt jobN`. It
   adds the good ones to `config/types/jobN.txt` and says which are wrong and why. Put corrections and the next lines in the
   next file (always `build/names/jobN_…`, others write there, too): a line about the same thing takes the old one's place, and `drop field Foo 14` takes one away.
4. Look at a few functions again with `tools/unit.py show ADDRESS...`: they should read like source that a person wrote.

## The lines

```
class 006E34E8 EventPlayer                                       a class with a table of virtual functions, by its table
class S_0014B1B0 HintMgr                                         a struct, by the name it was given
field EventPlayer 14 bool mActive                                what lies at an offset (hexadecimal)
func 00352210 void EventPlayer::update(bool active, f32 frame)   a function: of a class, or a free one
func 0015F0C4 static Player* Player::get()                       one that has no object
slot EventPlayer 0C bool onEnd(s32 kind)                         a virtual function, by its place in the table; for all children, too
var 0070FB60 PlayerMgr* sPlayerMgr                               a global variable
local 003B7DF4 v=target v2=speed b28=position                    local variables: the name shown = the new one
note 003B7DF4 Swings until the button is let go.                 the comment above a function or, with a class's name, a class
file C_006E34E8 Actor/EventPlayer                                where a unit goes: include/Actor/EventPlayer.hpp and src/Actor/EventPlayer.cpp
enum Actor/Enemy/AttackKind u8 { cAttackKind_Sword = 1, cAttackKind_Bomb = 2 }     named numbers, in a header of their own; then a type like any other
same S_004F7CE4 EnemyBase                                        a struct that is really a class (or another struct) with a name
parent C_006E71B4 BossEvent                                      a class's parent, if the tools show none or a wrong one (for classes with a table: a child has all functions of its parent's table, or its own in their place)
size LayoutAnim C                                                how many bytes a class has (hexadecimal), if it was shown with more
struct SphereSweepQuery 3C SweepQuery                            a new struct that no line above can name: its size and, if it has one, its parent
plain AnimRequest                                                a class of which functions make one on the stack without calling its constructor
template 006624F4 StateMachine<EnemyReaction>::change(s32 state) a copy of a template's function
passes GameWindow 003C1D40                                       a class without a constructor of its own in the game: its constructor hands its arguments to the parent's constructor there
inside MassRock MassRock(ActorParam* param) : MassBase(param), mShapeOffsetY(0.5f) {}      a whole short function that stands in the class's header
under LayoutAllocator nw::os::IAllocator                         a parent that is only an interface: its own table isn't in the game (give its functions `slot` lines)
```

- Class names may have Nintendo's namespace: `class 006F751C sead::Thread`. The library's classes get it, the game's own don't.
- Types: `s8` to `u64`, `f32`, `bool`, `char`, `void`, `sead::Vector3f`, any class or struct (by its old or its new name), `*`,
  `&`, `[N]` behind the name (`s16 mArgs[4]`), `StateMachine<Foo>`, enumerations, and `F3` for what comes back in three float
  registers. A field may be bigger than what was there: `field Foo 30 sead::Vector3f mPosition` takes the place of three floats.
- A `func` line has all parameters with their types. Keep the number of them and which are floats: the code decides that. A
  function of a class without `static` in front looks at its object first; one that has no object is free or `static`.
- A flag that is only ever 0 or 1 is a `bool`, as a field, a parameter and a result. If `take` refuses a line because the code looks
  at more arguments, add the missing ones (`s32 a2` if nothing is known about it).
- One and the same class often appears as several structs (`S_…`), because no function showed that they are the same. Say it with
  `same` as soon as you are sure: the offsets and what is done with them agree, or one is passed where the other is expected.
- `enum` only where at least three of the numbers are known. Enumerators are global: `cAttackKind_Sword`, not `cSword`.
- An enemy's reaction (`selectReaction`, `startReaction`, `EnemyReaction::start`) is an `EnemyReactionKind`, with the game's own names.
- If two lines contradict each other about a class's size, `take` refuses the second and says where the class lies inside another.
- A virtual function gets a `slot` line where it is declared first (the topmost class that has it), not `func` lines in each child.
- Locals: only those whose name says nothing (`v3`, `p2`, `x7`, `b50`) and that matter for understanding the function. Loop
  counters `i`, `j` stay.
- Others work on other jobs at the same time. What already has a name keeps it: `take` says so if you try to give it another.
- A unit is a class, or neighboring functions that belong to none (`F_...`). Each gets a `file` line: the class's name under
  one of the areas Actor, Actor/Enemy, Actor/Npc, Actor/Object, Actor/Player, Actor/Item, Actor/Boss, Camera, Collision,
  Cutscene, Effect, Event, Field, Game, Gfx, Heap, Hud, Input, Layout, Library, Math, Menu, Message, Minigame, Net, Resource,
  Save, Scene, Sound, System (another if none fits); neighbors after what most of them do.

## Functions written by hand

A function that the tools don't get right, or that reads badly, goes into `config/bodies/ADDRESS.cpp`: the whole function, as it
is to stand in the source. It takes the place of the draft everywhere. `tools/draft.py --check ADDRESS...` compares it with the
game's. If the body is right and the check can't see it, `config/explained.tsv` takes a line that says which difference is none,
and why; `config/fewer.json` lists functions whose last arguments are only what was left in the registers, `config/floats.json`
those that take floats where the code only copies words, and `config/thumb.txt` those in Thumb code.

`tools/sources.py` writes headers and sources out of all this into `build/tree/`. That is how `include/` and `src/` came about.
Every function is in now, so change `include/` and `src/` themselves: they have fixes that the drafts don't. `tools/check.py`
checks them.

## Naming

- Name what you know. **No guesses**: a field that is only set to 0 and never read stays `unk1C`; a function whose purpose isn't
  clear stays `func_…`. A wrong name costs more than none. A name that says exactly what the code does (`mTimer`, `isInRange`,
  `updateBlink`) is always better than a story about it.
- The game's own names win: those in strings and tables, upstream's, and the style of Nintendo's library `sead`.
- Classes `UpperCamel`, functions and locals `lowerCamel`, fields `mLowerCamel`, statics `sLowerCamel`, enumerators `cUpperCamel`.
- The same thing has the same name everywhere: `mPosition` (not `mPos`), `mAngle`, `mVelocity`, `mTimer`, `mState`, `mFlags`.
- Notes are one short sentence that says what the code doesn't: what it is for, units, why. Not every function needs one, and
  none retells the code. American English.

## For the port

The port runs this code (`../tools/albw/decomp.py`), and `check.py` can't see everything that matters then: it answers calls
through pointers itself, and compares only what our side passes there. These mistakes passed it, so look for them when you
write a function (in `../tools/albw/`, run on the compiled sources, are the tools that find most of them):

- One object on the stack taken for several variables, or an array that is too small for what the callee writes
  (`decomp_extents.py`), also a compiler's helper: `__aeabi_vec_ctor_nocookie_nodtor` built twenty names of 0x2C bytes in a
  variable of 0x40, and the game stopped after Begin on the file select.
- Something the game puts into a structure on its stack that only the callee reads (`decomp_frames.py`), and variables that are
  passed on though nothing ever filled them (`decomp_unfilled.py`). An `if` with an empty body is often the trace of one.
  Read what `decomp_frames.py --maybe` adds, too: there the callee hands the address on, and the tool can't tell who reads it.
  `WorldCapture::draw` set where its part of the picture starts and not how large it is, and Items and Gear were drawn twice.
- Arguments missing at a call through a table or a pointer, or a 0 in place of the fifth and later ones; and functions that hand on
  arguments they don't look at, declared without them (`decomp_passes.py`).
  `decomp_dropped.py` lists the calls through pointers where the game passes more than the source does; most are registers
  left over: look at what the called functions read. `Curve::interpolateToF32` left out its value.
- A result that the declaration lacks, of a function that is only called through a pointer: factories, delegates
  (`decomp_returns.py`). A caller that goes on using a register the callee leaves alone (`decomp_callers.py`; the port keeps
  such functions right by itself, or recompiles them).
- Something stored on the other side of a call than the game does (`decomp_order.py`). A member that is all zero before its
  constructor runs is `mMember()` with a class that declares no constructor of its own; cleared in the body, after the
  constructor, it loses what the constructor did (Ravio's fade took the heap's list with it, and the next area never loaded).
- `memcpy` where the game calls `moveMemory` (0010E74C): the two areas overlap, and only `memmove` copies them right.
- A `bool` parameter that the source uses again for a number: every number becomes 1 (the hookshot told Link that all it hits
  is of the same material, so he never hung on to a wall).
- A comparison with a local that nothing sets: clang's `-Wuninitialized` names it.
- A field set after a constructor that writes the same word; a store of the wrong width (`decomp_widths.py`); a value kept in a
  variable of an enumeration's type, which is one byte (`decomp_enums.py`).
- A buffer aligned by hand (`x + 0x1F & ~0x1F`) that lost its `+ 0x1F` and starts below itself.
- A header whose fields or virtual functions aren't where the game has them (`decomp_offsets.py`, `decomp_vtables.py`): run both after
  a change to a header.

The last word has the game itself: with `PWR_SHADOW` (`../native/runtime/shadow_check.h`) the port plays on the recompiled code,
runs each decompiled function next to the original as the game calls it, and writes down every byte that differs.

## Rules

- Nothing from the game itself goes in the repo: no dumps, no listings of its instructions, no data.
- Don't copy code whose license doesn't allow it. RedPepper's and sead's names are facts; their text isn't ours.
- `partial` and `untested` are honest results: never change a type to turn a grade green, but a type that turns one red is wrong.
