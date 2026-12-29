#include "Message/MessageInfoText.hpp"

#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AutoScaleTextBoxFit.hpp"
#include "Library/Font.hpp"
#include "Library/FontResFont.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The width of the longest line, as a part of the given width.
f32 getTextWidthRate(TextSpan* text, nw::font::Font* font, f32 width)
{
    f32 result;
    const char* tag;
    const char* pos = text->mText;
    if (!pos) {
        result = -1.0f;
    } else {
        f32 width2 = 0.0f;
        f32 maxWidth = width2;
        f32 x4 = width2;
        nw::font::ResFont* fonts = sFontMgr->mFonts[0];
        for (;;) {
            u16 letter = field<u16>(pos, 0x0);
            const char* size = &pos[(s32)text->mText * -1];
            if (letter == 0 || (u32)text->mSize <= (u32)(s32)size) break;
            if (letter == 0xA) {
                if (maxWidth < width2) maxWidth = width2;
                width2 = x4;
            }
            if (letter == 0xE) {
                tag = pos;
                pos = &pos[field<u16>(pos, 0x6) + 8];
            } else {
                if (letter != 0xF) goto L2F;
                tag = pos;
                pos = &pos[6];
            }
            if (tag) continue;
        L2F:;
            if (!font) {
                width2 = (f32)fonts->getCharWidth(field<u16>(pos, 0x0)) + width2;
            } else {
                width2 = (f32)font->getCharWidth(field<u16>(pos, 0x0)) + width2;
            }
            pos = &pos[2];
        }
        if (maxWidth < width2) maxWidth = width2;
        result = maxWidth / width;
    }
    return result;
}

// Copies the message without its tags; returns the number of characters.
s32 MessageInfo::copyText(sead::WBufferedSafeString* out)
{
    const char16* text;
    char16 letter;
    const char16* tag;
    const char16* endLetter;
    s32 end;
    if (out) {
        text = mText;
        if (!text) return (s32)text;
        s32 bufferSize = out->mBufferSize;
        if (bufferSize >= 1) {
            s32 i = 0;
            const char16* outText = out->cstr();
            const char16* text2 = mText;
            for (;;) {
                letter = *text2;
                if (letter == 0) break;
                if (letter == 0xE) {
                    tag = text2;
                    text2 = (const char16*)((u8*)text2 + text2[3] + 0x8);
                } else {
                    if (letter != 0xF) goto L3E;
                    tag = text2;
                    text2 = &text2[3];
                }
                if (tag) continue;
            L3E:;
                if (i < bufferSize) {
                    char16 copiedLetter = *text2;
                    text2 = &text2[1];
                    const char16* p6 = &outText[i];
                    i++;
                    *((char16*)p6) = copiedLetter;
                    continue;
                }
                end = i;
                if (i >= out->mBufferSize) {
                    const char16* p5 = out->cstr();
                    s32 k = 0;
                    for (;;) {
                        if (p5[k] == 0) return i;
                        k++;
                        if (k > 0x40000) return i;
                    }
                }
                if (end >= 0) goto L59;
            L36:;
                end = 0;
            L59:;
                endLetter = &out->mStringTop[end];
            L5B:;
                *((char16*)endLetter) = 0;
                return i;
            }
            if (i < bufferSize) {
                endLetter = &outText[i];
                i++;
                goto L5B;
            }
            end = i;
            if (i < out->mBufferSize) {
                if (end >= 0) goto L59;
                goto L36;
            }
            const char16* p3 = out->cstr();
            s32 j = 0;
            for (;;) {
                if (p3[j] == 0) return i;
                j++;
                if (j > 0x40000) return i;
            }
        }
    }
    text = NULL;
    return (s32)text;
}
