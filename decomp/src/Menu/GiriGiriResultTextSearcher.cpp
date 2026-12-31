#include "Menu/GiriGiriResultTextSearcher.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Menu/GiriGiriResultParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersShadowLinkStateSandRod.hpp"
#include "Types.hpp"

extern s32 sGiriGiriResultMaxTextLength;

void GiriGiriResultTextSearcher::searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout)
{
    s32 paneName[2];
    MessageInfo message;
    s32 isResultText;
    field<s32>(paneName, 0x4) = (s32)textBox->mName;
    sGiriGiriResultTextPaneName.assureTermination();
    const char* searchedName = sGiriGiriResultTextPaneName.cstr();
    if (searchedName != ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&textBox->mName[0]))->cstr()) {
        const char* stringTop = sGiriGiriResultTextPaneName.mStringTop;
        s32 i = 0;
        for (;;) {
            s32 stringTop2 = (s8)stringTop[i];
            if (stringTop2 == 0 && field<u8>(field<s32>(paneName, 0x4), i) == 0) goto L35;
            if (stringTop2 == 0) break;
            s8 nameChar = field<s8>(field<s32>(paneName, 0x4), i);
            if (nameChar == 0 || stringTop2 != nameChar) break;
            i++;
            if (i >= 0x40000) goto L35;
        }
        isResultText = 0;
        goto L38;
    }
L35:;
    isResultText = 1;
L38:;
    if (isResultText == 0) {
        LayoutTextSearcher::searchText(out, label, a3, textBox, layout);
    } else {
        if (sGiriGiriResultMaxTextLength < 0) {
            message.mIndex = -1;
            message.mText = NULL;
            message.mFile = NULL;
            message.mSize = 0;
            sMessageMgr->getMessage(&message, sGiriGiriResultTLayoutName, sGiriGiriResultLabel);
            if (message.mText) sGiriGiriResultMaxTextLength = message.mSize >> 1;
            sMessageMgr->getMessage(&message, sGiriGiriResultTLayoutName, sGiriGiriBonusLabel);
            if (message.mText) {
                s32 size = message.mSize;
                s32 sGiriGiriResultMaxTextLength2 = sGiriGiriResultMaxTextLength;
                if (sGiriGiriResultMaxTextLength2 <= size >> 1) sGiriGiriResultMaxTextLength2 = size >> 1;
                sGiriGiriResultMaxTextLength = sGiriGiriResultMaxTextLength2;
            }
        }
        out->mText = "";
        out->mTextLength = 0;
        out->mBufferLength = sGiriGiriResultMaxTextLength;
    }
}
