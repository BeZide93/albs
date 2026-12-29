#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/KMapArea.hpp"
#include "Menu/KMapLight.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern s32 data_006F28F0;

KMapLight::KMapLight()
{
    s32 i;
    mAreaNum = 9;
    ((void (*)(s32, s32, s32))data_006F28F0)((s32)this, (s32)&sKMapLightLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(mAreaNum + 2);
    mLayout->addTrack(0, "In", NULL);
    mLayout->addTrack(1, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    sead::FixedSafeString<16> groupName;
    sead::FixedSafeString<16> paneName;
    for (i = 0; (u32)mAreaNum > (u32)i; i++) {
        mAreas[safeIndex(i, 0xA)].mArea = i;
        paneName.format("T_KMapLight_%02d", i);
        KMapArea* kMapArea = &mAreas[safeIndex(i, 0xA)];
        nw::lyt::Pane* pane = mLayout->findPane(paneName);
        if (pane) {
            s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
            do {
                if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L5F;
                runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
            } while (runtimeTypeInfo != 0);
        }
        pane = NULL;
    L5F:;
        kMapArea->mText = (GameTextBox*)pane;
        groupName.format("G_KMapLight_%02d", i);
        AnimLayout* layout2 = mLayout;
        layout2->addTrack(i + 2, "Full", layout2->mLayout->mGroupContainer->findGroupByName(groupName.cstr()));
        KMapArea* kMapArea2 = &mAreas[safeIndex(i, 0xA)];
        kMapArea2->mFullAnim.mLayout = mLayout;
        kMapArea2->mFullAnim.mIndex = i + 2;
        kMapArea2->mFullAnim.mMode = 0;
    }
}
