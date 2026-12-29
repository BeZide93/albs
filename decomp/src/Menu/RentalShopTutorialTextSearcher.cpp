#include "Menu/RentalShopTutorialTextSearcher.hpp"

#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

void RentalShopTutorialTextSearcher::searchText(nw::lyt::TextInfo* out, const char* label, s32 a3, GameTextBox* textBox, GameLayout* layout)
{
    s32 paneName[3];
    s32 isText;
    field<s32>(paneName, 0x4) = (s32)textBox->mName;
    sRentalShopTutorialTextPaneName.assureTermination();
    const char* searchedName = sRentalShopTutorialTextPaneName.cstr();
    if (searchedName != ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&textBox->mName[0]))->cstr()) {
        const char* stringTop = sRentalShopTutorialTextPaneName.mStringTop;
        s32 i = 0;
        for (;;) {
            s32 stringTop2 = (s8)stringTop[i];
            if (stringTop2 == 0 && field<u8>(field<s32>(paneName, 0x4), i) == 0) goto L34;
            if (stringTop2 == 0) break;
            s8 nameChar = field<s8>(field<s32>(paneName, 0x4), i);
            if (nameChar == 0 || stringTop2 != nameChar) break;
            i++;
            if (i >= 0x40000) goto L34;
        }
        isText = 0;
        goto L37;
    }
L34:;
    isText = 1;
L37:;
    if (isText == 0) {
        LayoutTextSearcher::searchText(out, label, a3, textBox, layout);
    } else {
        out->mBufferLength = 0xB4;
        out->mText = "";
        out->mTextLength = 0;
    }
}
