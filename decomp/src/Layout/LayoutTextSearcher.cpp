#include "Layout/LayoutTextSearcher.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/Font.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void LayoutTextSearcher::searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout)
{
    MessageInfo message;
    s32 wSafeString[2];
    const char16* p;
    const char16* text;
    GameLayout* messageFile = layout;
    if ((s32)textBox != -0x99 && textBox->mUserData[0] == 64) {
        f32 width = textBox->mSize.x;
        f32 height = textBox->mSize.y;
        nw::font::Font* font = textBox->mFont;
        s32 letterSize = font->getDefaultCharWidths();
        s32 letterNum = toInt(width / (f32)(u32)((u32)(letterSize << 8) >> 0x18)) * toInt(height / textBox->mFontSize.y);
        f64 x2 = (f64)(letterNum * 3 + 16);
        if (x2 < 32.0) {
            x2 = 32.0;
        } else if (x2 > 256.0) {
            x2 = 256.0;
        }
        messageFile = (GameLayout*)0x1680F8;
        out->mText = (const char*)messageFile;
        out->mBufferLength = (s32)x2;
        out->mTextLength = (s32)x2;
    } else if (label && *label != 64) {
        message.mText = NULL;
        message.mFile = NULL;
        message.mIndex = -1;
        message.mSize = 0;
        const char* name = messageFile->mName;
        messageFile = (GameLayout*)&sMessageMgr;
        MessageMgr* messageMgr = (MessageMgr*)field<s32>(messageFile, 0x0);
        if (messageMgr) {
            messageFile = (GameLayout*)messageMgr->getMessageFile(name);
            if (messageFile) {
                bool message2 = messageMgr->getMessage(&message, name, label);
                if (!message2) {
                    text = (const char16*)0x1680A8;
                    message.mText = text;
                } else {
                    text = message.mText;
                }
                out->mText = (const char*)text;
                const char16* text2 = message.mText;
                field<s32>(((sead::WSafeString*)wSafeString), 0x0) = (s32)data_006F599C;
                ((sead::WSafeString*)wSafeString)->mStringTop = text2;
                s32 v2 = ((sead::WSafeString*)wSafeString)->calcLength();
                const char16* text3 = message.mText;
                s32 length = v2 + 1;
                for (;;) {
                    char16 text32 = *text3;
                    if (text32 == 0) break;
                    if (text32 == 0xE) {
                        p = text3;
                        text3 = (const char16*)((u8*)text3 + text3[3] + 0x8);
                    } else {
                        if (text32 != 0xF) goto L84;
                        p = text3;
                        text3 = &text3[3];
                    }
                    if (p) {
                        length += 16;
                        textBox->setUserData("!");
                        continue;
                    }
                L84:;
                    text3 = &text3[1];
                }
                out->mBufferLength = length <= 16 ? 16 : (length < 32 ? 32 : (length < 64 ? 64 : (length < 128 ? 128 : 0x100)));
            }
        }
    }
}

void nw::lyt::Pane::setUserData(const char* data)
{
    char data2;
    s32 i = 0;
    const char* p = &mUserData[0];
    s32 v = i;
    do {
        i++;
        *((char*)p) = *data;
        p = &p[1];
        data2 = data[1];
        data = &data[1];
    } while (data2 != 0 && 8 > (u32)i);
    *((char*)p) = v;
}
