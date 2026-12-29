#include "Menu/RentalShopTutorial.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/TextBox.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/EmptyFunction.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern u8 data_006F41F4[];

void RentalShopTutorial::onHidden()
{
    InOutWidget::onHidden();
    if (!mText) return;
    func_005452D4();
}

RentalShopTutorial::RentalShopTutorial()
    : LayoutWindow(0)
{
    s32 layoutName[2];
    LayoutTextSearcher textSearcher;
    mItemAnim.mMode = 0;
    mItemAnim.mIndex = -1;
    mItemAnim.mFrame = 0.0f;
    mItemAnim.mLayout = NULL;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    mNameText = NULL;
    mText = NULL;
    sLayoutArchiveMgr->load(0xE, NULL);
    field<s32>(&textSearcher, 0x0) = (s32)data_006F41F4;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_RentalShopTutorialB");
    init((*(sead::SafeString*)layoutName), &textSearcher);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Item", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mItemAnim.mLayout = layout;
    mItemAnim.mIndex = 2;
    mItemAnim.mMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    nw::lyt::Pane* pane = mLayout->findPane("T_Itm_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L69;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L69:;
    mNameText = (nw::lyt::TextBox*)pane;
    nw::lyt::Pane* pane2 = mLayout->findPane(sRentalShopTutorialTextPaneName);
    if (pane2) {
        s32 runtimeTypeInfo7 = pane2->getRuntimeTypeInfo();
        while ((u32)runtimeTypeInfo7 != (u32)(s32)&sTextBoxTypeInfo) {
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
            if (runtimeTypeInfo7 == 0) goto L82;
        }
        if (pane2) {
            s32 runtimeTypeInfo13 = pane2->getRuntimeTypeInfo();
            do {
                if ((u32)runtimeTypeInfo13 == (u32)(s32)&sGameTextBoxTypeInfo) goto L83;
                runtimeTypeInfo13 = field<s32>(runtimeTypeInfo13, 0x0);
            } while (runtimeTypeInfo13 != 0);
        }
    }
L82:;
    pane2 = NULL;
L83:;
    mText = (GameTextBox*)pane2;
    mPriority = 64;
}
