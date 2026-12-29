#include "Layout/AutoScaleTextBoxParts.hpp"

#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/AutoScaleTextBoxFit.hpp"
#include "Layout/MatrixContext.hpp"
#include "Layout/TextBox.hpp"
#include "Library/CompareText.hpp"
#include "Library/PaneVisitor.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageInfoText.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays6.hpp"
#include "Types.hpp"

extern s32 data_0070B87C;
extern u8 data_0074F5B0[];
extern u8 data_0074F5B8[];

void GameTextBox::setUpTextWriter(nw::font::TextWriterBase* writer)
{
    nw::lyt::TextBox::setUpTextWriter(writer);
    f32 x5 = unk108;
    S_00545248* s_00545248 = func_00545248((S_00545248_*)&mGameTagProcessor);
    f32 x6 = flt(unk104);
    if (s_00545248) x5 = unk144 + x5;
    writer->mCursorX = x6;
    writer->mCursorY = x5;
}

void GameTextBox::scaleText(TextSpan* text)
{
    f32 scaleX = mOriginalFontSize.x;
    f32 scaleY = mOriginalFontSize.y;
    f32 widthRate = getTextWidthRate(text, mFont, mSize.x * mScale.x);
    if (widthRate > 1.0f) {
        f32 rate = 1.0f / widthRate;
        f32 normalScaleX = mOriginalFontSize.x;
        if (rate < 0.8f) rate = 0.8f;
        f32 percent = normalScaleX * rate * 100.0f;
        s32 wholePercent = toInt(percent);
        f32 x5 = (f32)wholePercent;
        f32 x6 = percent;
        if (x5 != x6) {
            x5 = 0.0f;
            x6 = percent;
        }
        if (!(x5 <= x6)) wholePercent--;
        scaleX = (f32)wholePercent * 0.01f;
    }
    s32 isSame = mFontSize.x != scaleX || mFontSize.y != scaleY ? 0 : 1;
    mTextFlags = mTextFlags | (isSame ^ 1) << 2;
    if ((isSame ^ 1) != 0) {
        mFontSize.x = scaleX;
        mFontSize.y = scaleY;
    }
}

void GameTextBox::readUserData()
{
    bool isEqual;
    if ((data_0070B87C & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070B87C) != 0) {
        new ((void*)sLayoutUserDataNames) sead::SafeString("RubyMode");
        new ((void*)data_0074F5B0) sead::SafeString("RubyColor");
        new ((void*)data_0074F5B8) sead::SafeString("AutoScale");
    }
    s32 num = getUserDataNum();
    s32 list = getUserData();
    s32 i = 0;
    if (num > 0) {
    L25:;
        for (;;) {
            s32 j = 0;
            s32 entry = list + i * 0xC;
            s32 nameOffset = field<s32>(entry, 0x0);
            for (;;) {
                isEqual = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(nameOffset != 0 ? (const char*)(entry + nameOffset) : NULL))->isEqual(sLayoutUserDataNames[j]);
                if (isEqual) break;
                j++;
                if (j < 3) continue;
            L4E:;
                i++;
                if (i < num) goto L25;
                return;
            }
            if (j == 0 || j == 1 || j != 2) goto L4E;
            mAutoScale = true;
            goto L4E;
        }
    }
}

u16 GameTextBox::setString(const char16* string, s32 offset)
{
    s32 text[2];
    TextSpan span;
    if (mAutoScale) {
        ((sead::SafeString*)text)->mStringTop = (const char*)&string[offset];
        field<s32>(((sead::SafeString*)text), 0x0) = (s32)data_006F599C;
        ((sead::SafeString*)text)->cstr();
        f32 stringTop = flt((s32)((sead::SafeString*)text)->mStringTop);
        s32 length = ((sead::WSafeString*)((sead::SafeString*)text))->calcLength();
        span.unkC = -1;
        span.unk4 = 0;
        (f32&)span.mText = stringTop;
        span.mSize = (u32)(length << 16) >> 0xF;
        scaleText(&span);
    }
    u16 copyLength = nw::lyt::TextBox::setString(string, offset);
    mDispStringBuffer->mAreCommandsMade = false;
    return copyLength;
}

u16 GameTextBox::setString(const char16* string, s32 offset, s32 length)
{
    TextSpan span;
    if (mAutoScale) {
        span.unkC = -1;
        span.mSize = length << 1;
        span.mText = (const char*)&string[offset];
        span.unk4 = 0;
        scaleText(&span);
    }
    u16 copyLength = nw::lyt::TextBox::setString(string, offset, length);
    mDispStringBuffer->mAreCommandsMade = false;
    return copyLength;
}

void GameTextBox::calculateMatrix(nw::lyt::MatrixContext* context, bool isParentDirty)
{
    nw::lyt::TextBox::calculateMatrix(context, isParentDirty);
}

S_00545248* func_00545248(S_00545248_* a0)
{
    S_00545248* s_00545248 = a0->unk14;
    if (s_00545248) s_00545248 = (S_00545248*)s_00545248->unk2C;
    return s_00545248;
}

s32 GameTextBox::getUserData()
{
    s32 extUserData = (s32)mExtUserData;
    if (extUserData != 0) extUserData += 0xC;
    return extUserData;
}
