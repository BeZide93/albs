#pragma once

#include "Types.hpp"

class MessageTag;
struct S_00582388;
namespace nw { namespace font { class PrintContext; } }
namespace nw { namespace font { class TextWriterBase; } }

// A command in a text: the letter 0xE, group, kind, size, and what belongs to the command.
// 0x10 bytes, as far as is known
class MessageTag
{
public:
    u16 mCode; // 0
    u16 mGroup; // 2
    u16 mKind; // 4
    u16 mSize; // 6
    u8 mArgs[5]; // 8
    u8 unkD[0x3];
};

// 0x4 bytes, as far as is known
struct S_00582388
{
    s32 unk0; // 0
};

// What the writer hands to its tag processor: itself, the place in the text and where the line started.
// 0x24 bytes, as far as is known
class nw::font::PrintContext
{
public:
    nw::font::TextWriterBase* mWriter; // 0
    const char16* mText; // 4
    const char16* mTextEnd; // 8
    f32 mOriginX; // C
    f32 mOriginY; // 10
    f32 mScaleX; // 14
    f32 mScaleY; // 18
    u32 mFlags; // 1C
    u16 mPreviousCode; // 20
    u8 unk22[0x2];
};
