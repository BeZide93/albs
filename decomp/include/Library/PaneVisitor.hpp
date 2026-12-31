#pragma once

#include "Gfx/Color4u8.hpp"
#include "Library/Font/DispCharacter.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003FFE34;
struct S_003FFE6C;
struct S_0040566C_0;
struct S_0041E2D8__24_0;
struct S_0041E2D8__44_0;
struct S_0041E61C_24_0;
struct S_00568A68_0;
struct S_00568B3C;
struct S_0056F89C__0;
struct S_0067F944;
struct S_0067F944_;
struct S_0067FB90__;
struct S_0067FB90__24;
struct S_0067FB90__24_0;
struct S_0067FB90__44_0;
namespace nw { namespace font { class DispStringBuffer; } }
namespace nw { namespace font { class Glyph; } }
namespace nw { namespace font { class ResFontBase; } }
namespace nw { namespace font { class TagProcessorBase; } }
namespace nw { namespace font { class TextWriterBase; } }
namespace nw { namespace lyt { class Bounding; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class PaneVisitor; } }
namespace nw { namespace lyt { class Parts; } }
namespace nw { namespace lyt { class Picture; } }
namespace nw { namespace lyt { class TextBox; } }
namespace nw { namespace lyt { class Window; } }
namespace nw { namespace os { class IAllocator; } }
namespace nw { namespace ut { class Rect; } }

// 0x1c bytes, as far as is known
struct S_003FFE34
{
    u8 unk0[0x10];
    nw::ut::internal::LinkListImpl unk10; // 10
};

// Called for each pane with the pane's kind; the answer tells whether to go on to its children.
// 0x4 bytes, as far as is known
class nw::lyt::PaneVisitor
{
public:
    virtual bool visitPane(nw::lyt::Pane* pane) = 0; // v00
    virtual bool visitBounding(nw::lyt::Bounding* bounding) = 0; // v04
    virtual bool visitPicture(nw::lyt::Picture* picture) = 0; // v08
    virtual bool visitTextBox(nw::lyt::TextBox* textBox) = 0; // v0C
    virtual bool visitWindow(nw::lyt::Window* window) = 0; // v10
    virtual bool visitParts(nw::lyt::Parts* parts) = 0; // v14

};

// 0x10 bytes, as far as is known
struct S_0040566C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0041E61C_24_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_003FFE6C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_00568A68_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x54 bytes, as far as is known
struct S_0056F89C__0
{
    u8 unk0[0x50];
    s32 unk50; // 50
};

// 0x4 bytes, as far as is known
struct S_0067F944
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0067F944_
{
    f32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0067FB90__
{
    s32 unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_0067FB90__24_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x14 bytes, as far as is known
struct S_0067FB90__44_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_0041E2D8__44_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x50 bytes, as far as is known
struct S_0041E2D8__24_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x48 bytes, as far as is known
class nw::font::TextWriterBase
{
public:
    ~TextWriterBase(); // 0041E7BC
    f32 getFontWidth(); // 0056F3E4
    f32 getFontHeight(); // 0056F43C
    f32 getLineHeight(); // 0069141C
    nw::font::TextWriterBase* construct(); // 006806AC
    nw::font::TextWriterBase* initialize(); // 0041E750
    void setFontSize(f32 width, f32 height); // 0041E694
    void startPrint(); // 0041E61C
    void endPrint(); // 0041E744
    f32 printGlyph(nw::font::Glyph* glyph); // 0041E2D8
    void printGlyphAt(nw::font::Glyph* glyph, f32 x); // 0041E368
    f32 getFontAscent(); // 0056F410
    void print(const char16* text, s32 length); // 006800B0
    f32 printImpl(const char16* text, s32 length); // 0068010C
    f32 adjustCursor(f32* x, f32* y, const char16* text, s32 length); // 0067F944
    bool calculateLineRect(nw::ut::Rect* rect, const char16**text, s32 length); // 0067FB90
    void calculateStringRect(nw::ut::Rect* rect, const char16* text, s32 length); // 0067FFC8
    void calcStringRect(nw::ut::Rect* rect, const char16* text, s32 length); // 00691454
    f32 calculateLineWidth(const char16* text, s32 length); // 0067FB14

    sead::Color4u8 mTextColors[2]; // 0
    f32 mScaleX; // 8
    f32 mScaleY; // C
    f32 mCursorX; // 10
    f32 mCursorY; // 14
    u8 unk18[0x4];
    f32 mFixedWidth; // 1C
    f32 mItalicRatio; // 20
    nw::font::ResFontBase* mFont; // 24
    nw::font::DispStringBuffer* mString; // 28
    bool mIsPrinting; // 2C
    bool mIsWidthFixed; // 2D
    u8 unk2E[0x2];
    f32 mWidthLimit; // 30
    f32 mCharSpace; // 34
    f32 mLineSpace; // 38
    s32 mTabWidth; // 3C
    s32 mDrawFlags; // 40
    nw::font::TagProcessorBase* mTagProcessor; // 44
};

// The characters of one text, ready to be drawn, with the command list made from them.
// 0x64 bytes, as far as is known
class nw::font::DispStringBuffer
{
public:
    DispStringBuffer(s32 charNum, void* commandBuffer, s32 commandBufferSize); // 00420500
    static nw::font::DispStringBuffer* create(void* memory, void* commandBuffer, s32 commandBufferSize, s32 charNum); // 0041E6F0
    static s32 getCommandBufferSize(s32 charNum); // 0041E710
    static s32 getMemorySize(s32 charNum); // 0041E728

    s32 mCharNumMax; // 0
    u16 mCharNum; // 4
    bool mAreCommandsMade; // 6
    u8 mCallFlags; // 7
    u8* mDrawnBits; // 8
    s32 mCommandWords; // C
    void* mCommandBuffer; // 10
    void* mSecondCommandBuffer; // 14
    s32 mCommandWordsMax; // 18
    sead::Color4u8 mTextColors[2]; // 1C
    sead::Color4u8 mShadowColors[2]; // 24
    sead::Vector2f mShadowOffset; // 2C
    sead::Vector2f mShadowScale; // 34
    s16 mItalicOffset; // 3C
    s16 mShadowItalicOffset; // 3E
    u8 mShadowFlags; // 40
    u8 mBorderFlags; // 41
    u8 unk42[0x2];
    nw::font::DispCharacter mCharacters[1]; // 44
};

// 0xa bytes, as far as is known
struct S_00568B3C
{
    u8 unk0[0x8];
    u16 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0067FB90__24
{
    S_0067FB90__24_0* unk0; // 0
};

namespace nw { namespace lyt { void freeMemory(void* p); } } // 0040411C
namespace nw { namespace lyt { void* allocateMemory(s32 size, s32 alignment); } } // 00404138
f32 ceilf(f32 x); // 0059090C

extern nw::os::IAllocator* sLayoutAllocator;
extern s32 sPartsTypeInfo;
extern nw::font::TagProcessorBase sDefaultTagProcessor;
