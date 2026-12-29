#include "Menu/SRCRecordTextSearcher.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Menu/SRCRecordListParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 sSRCRecordTextBufferLength;

void SRCRecordTextSearcher::searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout)
{
    s32 b80[2];
    MessageInfo message;
    s32 isRecordText;
    s32 length;
    field<s32>(b80, 0x4) = (s32)textBox->mName;
    sSRCRecordTextPaneName.assureTermination();
    const char* p = sSRCRecordTextPaneName.cstr();
    if (p != ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&textBox->mName[0]))->cstr()) {
        const char* stringTop = sSRCRecordTextPaneName.mStringTop;
        s32 i = 0;
        for (;;) {
            s32 stringTop2 = (s8)stringTop[i];
            if (stringTop2 == 0 && field<u8>(field<s32>(b80, 0x4), i) == 0) goto L34;
            if (stringTop2 == 0) break;
            s8 v3 = field<s8>(field<s32>(b80, 0x4), i);
            if (v3 == 0 || stringTop2 != v3) break;
            i++;
            if (i >= 0x40000) goto L34;
        }
        isRecordText = 0;
        goto L37;
    }
L34:;
    isRecordText = 1;
L37:;
    if (isRecordText == 0) {
        LayoutTextSearcher::searchText(out, label, a3, textBox, layout);
    } else {
        if (sSRCRecordTextBufferLength < 0) {
            s32 number = 1;
            message.mText = NULL;
            message.mFile = NULL;
            message.mIndex = -1;
            message.mSize = 0;
            do {
                sead::FormatFixedSafeString<32> messageLabel(sSRCRecordMessageLabelFormat.cstr(), number);
                const char* p3 = messageLabel.cstr();
                sMessageMgr->getMessage(&message, sSRCRecordMessageFile, p3);
                s32 sSRCRecordTextBufferLength2 = sSRCRecordTextBufferLength;
                number++;
                length = message.mSize >> 1;
                if (sSRCRecordTextBufferLength2 > length) length = sSRCRecordTextBufferLength2;
                sSRCRecordTextBufferLength = length;
            } while (number <= 0x32);
            sSRCRecordTextBufferLength = length << 1;
        }
        out->mText = "";
        out->mTextLength = 0;
        out->mBufferLength = sSRCRecordTextBufferLength;
    }
}
