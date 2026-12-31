#include "Menu/SRCSignBoardTextSearcher.hpp"

#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Net/ShadowLinkRoomMessage.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 sSRCSignBoardMaxTextLength;

void SRCSignBoardTextSearcher::searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout)
{
    s32 b58[2];
    MessageInfo message;
    s32 isMessagePane;
    field<s32>(b58, 0x4) = (s32)textBox->mName;
    sSRCSignBoardTMessagePaneName.assureTermination();
    const char* messagePaneName = sSRCSignBoardTMessagePaneName.cstr();
    if (messagePaneName != ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&textBox->mName[0]))->cstr()) {
        const char* stringTop = sSRCSignBoardTMessagePaneName.mStringTop;
        s32 i = 0;
        for (;;) {
            s32 stringTop2 = (s8)stringTop[i];
            if (stringTop2 == 0 && field<u8>(field<s32>(b58, 0x4), i) == 0) goto L35;
            if (stringTop2 == 0) break;
            s8 v3 = field<s8>(field<s32>(b58, 0x4), i);
            if (v3 == 0 || stringTop2 != v3) break;
            i++;
            if (i >= 0x40000) goto L35;
        }
        isMessagePane = 0;
        goto L38;
    }
L35:;
    isMessagePane = 1;
L38:;
    if (isMessagePane == 0) {
        field<s32>(b58, 0x0) = (s32)textBox;
        field<s32>(b58, 0x4) = (s32)layout;
        LayoutTextSearcher::searchText(out, label, a3, (GameTextBox*)field<s32>(b58, 0x0), (GameLayout*)field<s32>(b58, 0x4));
    } else {
        if (sSRCSignBoardMaxTextLength < 0) {
            message.mText = NULL;
            message.mFile = NULL;
            message.mIndex = -1;
            message.mSize = 0;
            for (s32 j = 0; j < 128; j++) {
                if (getShadowLinkRoomMessage(&message, j)) {
                    s32 sSRCSignBoardMaxTextLength2 = sSRCSignBoardMaxTextLength;
                    s32 length = message.mSize >> 1;
                    if (sSRCSignBoardMaxTextLength2 > length) length = sSRCSignBoardMaxTextLength2;
                    sSRCSignBoardMaxTextLength = length;
                }
            }
        }
        out->mText = "";
        out->mTextLength = 0;
        out->mBufferLength = sSRCSignBoardMaxTextLength << 1;
    }
}
