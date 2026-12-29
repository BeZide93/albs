#include "Menu/SellKimoTextSearcher.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Menu/SelectButtonBase.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 sSellKimoMaxTextLength;

void SellKimoTextSearcher::searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout)
{
    s32 b58[2];
    MessageInfo message;
    s32 isMessagePane;
    s32 length;
    field<s32>(b58, 0x4) = (s32)textBox->mName;
    sSellKimoMessagePaneName.assureTermination();
    const char* messagePaneName = sSellKimoMessagePaneName.cstr();
    if (messagePaneName != ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&textBox->mName[0]))->cstr()) {
        const char* stringTop = sSellKimoMessagePaneName.mStringTop;
        s32 i = 0;
        for (;;) {
            s32 stringTop2 = (s8)stringTop[i];
            if (stringTop2 == 0 && field<u8>(field<s32>(b58, 0x4), i) == 0) goto L33;
            if (stringTop2 == 0) break;
            s8 v3 = field<s8>(field<s32>(b58, 0x4), i);
            if (v3 == 0 || stringTop2 != v3) break;
            i++;
            if (i >= 0x40000) goto L33;
        }
        isMessagePane = 0;
        goto L36;
    }
L33:;
    isMessagePane = 1;
L36:;
    if (isMessagePane == 0) {
        LayoutTextSearcher::searchText(out, label, a3, textBox, layout);
    } else {
        if (sSellKimoMaxTextLength < 0) {
            message.mText = NULL;
            message.mFile = NULL;
            message.mSize = 0;
            message.mIndex = -1;
            s32 kind = 0;
            do {
                const char* messageLabel = sSellKimoTTextPaneNames[kind].cstr();
                sMessageMgr->getMessage(&message, sSellKimoName, messageLabel);
                s32 sSellKimoMaxTextLength2 = sSellKimoMaxTextLength;
                kind++;
                length = message.mSize >> 1;
                if (sSellKimoMaxTextLength2 > length) length = sSellKimoMaxTextLength2;
                sSellKimoMaxTextLength = length;
            } while (kind < 4);
            sSellKimoMaxTextLength = length << 1;
        }
        out->mText = "";
        out->mTextLength = 0;
        out->mBufferLength = sSellKimoMaxTextLength;
    }
}
