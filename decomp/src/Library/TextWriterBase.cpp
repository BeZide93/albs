#include "Library/TextWriterBase.hpp"

#include "Field/StrTreeMap.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Library/FontResFontBase.hpp"
#include "Library/PaneVisitor.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

f32 nw::font::TextWriterBase::getLineHeight()
{
    nw::font::ResFontBase* font = mFont;
    if (font) font = (nw::font::ResFontBase*)font->getLineFeed();
    return mLineSpace + (f32)(s32)font * mScaleY;
}

void nw::font::TextWriterBase::calcStringRect(nw::ut::Rect* rect, const char16* text, s32 length)
{
    nw::font::TextWriterBase writer;
    memcpy(&writer, this, 0x48);
    writer.calculateStringRect(rect, text, length);
}

sead::StrTreeMapNode* sead::StrTreeMap::find(sead::StrTreeMapNode* node, const sead::SafeString& key)
{
    s32 keyLetter;
    s32 nodeLetter;
    sead::StrTreeMapNode* current = node;
    if (current) {
    L4:;
        for (;;) {
            vcall<void>(&key, 0x8);
            const char* keyText = key.cstr();
            const char* nodeText = current->mKey.cstr();
            if (keyText == nodeText) break;
            const char* stringTop = key.mStringTop;
            s32 i = 0;
            for (;;) {
                keyLetter = (s8)stringTop[i];
                if (keyLetter == 0 && nodeText[i] == 0) return current;
                if (keyLetter == 0) break;
                nodeLetter = (s8)nodeText[i];
                if (nodeLetter != 0) {
                    if (keyLetter < nodeLetter) break;
                    if (keyLetter <= nodeLetter) {
                        i++;
                        if (0x40000 > i) continue;
                        return current;
                    }
                }
                current = current->mRight;
            L2D:;
                if (current) goto L4;
                return NULL;
            }
            current = current->mLeft;
            goto L2D;
        }
        return current;
    }
    return NULL;
}
