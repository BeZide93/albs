#include "Menu/MapIcon.hpp"

#include "Cutscene/DemoMgrRead5.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/WarpBalloon.hpp"
#include "Menu/WarpIcon.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void WarpIcon::updateWait()
{
    WarpBalloon* balloon = mBalloon;
    if (balloon && (u32)mWaitFrames > 0x3C) balloon->mWaitAnim.play(1.0f);
    mWaitFrames++;
}

void WarpIcon::startWait()
{
    LayoutWidget::startWait();
    mWaitAnim.play(1.0f);
    WarpBalloon* balloon = mBalloon;
    if (balloon && (u8)balloon->mState == 0 && (u8)balloon->mNextState == 0) {
        balloon->mNextState = 1;
        mBalloon->mWaitAnim.showFirstFrame();
    }
    mWaitFrames = 0;
}

void WarpIcon::startOut()
{
    InOutWidget::startOut();
    WarpBalloon* balloon = mBalloon;
    if (!balloon || (u8)balloon->mState != 3 || (u8)balloon->mNextState != 3) return;
    balloon->requestOut();
}

// Only the new point gets a balloon.
void WarpIcon::setPoint(MapIcon* icon, WarpBalloon* balloon)
{
    s32 b120[63];
    AnimLayout* layout = mLayout;
    f32 mapX = 20.0f + icon->mPosition.x * 0.671875f;
    s32 v = toInt(mapX);
    f32 x2 = (f32)v;
    f32 x3 = mapX;
    if (x2 != x3) {
        x2 = 0.0f;
        x3 = mapX;
    }
    f32 z = icon->mPosition.z;
    if (!(x2 <= x3)) v--;
    f32 paneX = (f32)v;
    f32 mapY = 17.0f - z * 0.671875f;
    s32 v2 = toInt(mapY);
    if ((f32)v2 != mapY && !(0.0f <= mapY)) v2--;
    nw::lyt::Pane* rootPane = layout->mLayout->mRootPane;
    f32 paneY = (f32)v2;
    rootPane->mTranslate.x = paneX;
    rootPane->mTranslate.y = paneY;
    rootPane->mTranslate.z = 0.0f;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
    if (!balloon) {
        AnimLayout* layout2 = mLayout;
        nw::lyt::Pane* unlockedPane = mLayout->findPane("P_IconUnlocked_00");
        if (unlockedPane) {
            u8 flags = unlockedPane->mFlags;
            if ((flags & 1) == 0) {
                unlockedPane->mFlags = flags & 0xFE | 1;
                layout2->mFlags |= 2;
            }
        }
        nw::lyt::Pane* newPane = mLayout->findPane("P_IconNew_00");
        if (newPane) {
            u8 flags2 = newPane->mFlags;
            if ((flags2 & 1) != 0) newPane->mFlags = flags2 & 0xFE;
        }
        nw::lyt::Pane* newFramePane = mLayout->findPane("P_IconNewF_00");
        if (newFramePane) {
            u8 flags3 = newFramePane->mFlags;
            if ((flags3 & 1) != 0) newFramePane->mFlags = flags3 & 0xFE;
        }
    } else {
        nw::lyt::Pane* unlockedPane2 = mLayout->findPane("P_IconUnlocked_00");
        if (unlockedPane2) {
            u8 flags4 = unlockedPane2->mFlags;
            if ((flags4 & 1) != 0) unlockedPane2->mFlags = flags4 & 0xFE;
        }
        AnimLayout* layout3 = mLayout;
        nw::lyt::Pane* newPane2 = mLayout->findPane("P_IconNew_00");
        if (newPane2) {
            u8 flags5 = newPane2->mFlags;
            if ((flags5 & 1) == 0) {
                newPane2->mFlags = flags5 & 0xFE | 1;
                layout3->mFlags |= 2;
            }
        }
        AnimLayout* layout4 = mLayout;
        nw::lyt::Pane* newFramePane2 = mLayout->findPane("P_IconNewF_00");
        if (newFramePane2) {
            u8 flags6 = newFramePane2->mFlags;
            if ((flags6 & 1) == 0) {
                newFramePane2->mFlags = flags6 & 0xFE | 1;
                layout4->mFlags |= 2;
            }
        }
        mBalloon = balloon;
        field<s32>(b120, 0x4) = (s32)b120 + 0xC;
        field<s32>(b120, 0x8) = 32;
        field<u8>(b120, 0x2B) = 0;
        field<u8>(b120, 0xC) = 0;
        field<s32>(b120, 0x0) = (s32)data_006F5BF8;
        field<s32>(b120, 0x30) = (s32)b120 + 0x38;
        field<s32>(b120, 0x34) = 32;
        field<u8>(b120, 0x57) = 0;
        field<s32>(b120, 0x2C) = (s32)data_006F5BF8;
        field<u8>(b120, 0x38) = 0;
        icon->getMessageFile((sead::BufferedSafeString*)b120);
        icon->getMessageLabel((sead::BufferedSafeString*)((s32)b120 + 0x2C));
        new ((void*)((s32)b120 + 0xAC)) sead::FixedSafeString<64>(*(sead::SafeString*)((s32)b120 + 0x2C));
        new ((void*)((s32)b120 + 0x60)) sead::FixedSafeString<64>(*(sead::SafeString*)b120);
        balloon->setPoint(*(sead::SafeString*)((s32)b120 + 0x60), *(sead::SafeString*)((s32)b120 + 0xAC), paneX, paneY);
    }
}

void WarpIcon::onHidden()
{
    InOutWidget::onHidden();
    WarpBalloon* balloon = mBalloon;
    if (balloon && ((u8)balloon->mState != 0 || (u8)balloon->mNextState != 0)) {
        balloon->onHidden();
        balloon->mNextState = 0;
        balloon->mState = 0;
    }
    mBalloon = NULL;
}
