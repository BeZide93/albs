#include "Menu/KMap.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/LifeGaugeParts.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/KMapArea.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void KMap::updateWait()
{
    s32 total = sPlayerMgr->getKinStaTotal();
    if (mShownTotal != total) {
        updateNumbers(true);
        mShownTotal = total;
    }
}

void KMap::startIn()
{
    f32 x;
    InOutWidget::startIn();
    updateNumbers(false);
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    rootPane->mTranslate.x = -15.0f;
    rootPane->mTranslate.y = 16.0f;
    rootPane->mTranslate.z = 0.0f;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
}

void KMap::updateNumbers(bool isAnimated)
{
    sead::WFixedSafeString<16> number;
    for (s32 i = 0; (u32)mAreaNum > (u32)i; i++) {
        KMapArea* kMapArea = &mAreas[safeIndex(i, 0xA)];
        if (kMapArea->mArea > -1) {
            s32 num = sMapMgr->getKinStaRestNum((s16)mAreas[safeIndex(i, 0xA)].mArea);
            KMapArea* kMapArea2 = &mAreas[safeIndex(i, 0xA)];
            if (kMapArea2->mShownNum != num) {
                number.format(L"%d", num);
                GameTextBox* text = mAreas[safeIndex(i, 0xA)].mText;
                s32 v5 = (u16)number.calcLength();
                const char16* string = number.cstr();
                text->setString(string, 0, v5);
                mAreas[safeIndex(i, 0xA)].mShownNum = num;
                if (num == 0) {
                    if (!isAnimated) {
                        mAreas[safeIndex(i, 0xA)].mFullAnim.showLastFrame();
                    } else {
                        mAreas[safeIndex(i, 0xA)].mFullAnim.play(1.0f);
                    }
                }
            }
        }
    }
}

KMap::KMap()
    : LayoutWindow(0)
{
    mAreaNum = 0;
    mShownTotal = 0;
    s32 i = 0;
    do {
        s32 index = i;
        mAreas[((u32)index < 0xA ? i : 0)].mArea = -1;
        KMapArea* kMapArea = &mAreas[((u32)index < 0xA ? i : 0)];
        KMapArea* kMapArea2 = &mAreas[0];
        kMapArea->mShownNum = -1;
        if ((u32)index < 0xA) kMapArea = (KMapArea*)(i * 3);
        i++;
        if ((u32)index < 0xA) kMapArea2 = (KMapArea*)((u8*)kMapArea2 + (s32)kMapArea * 8);
        kMapArea2->mText = NULL;
    } while (i < 0xA);
    mPriority = 0x4E;
}

s32 MapMgr::getKinStaRestNum(s32 area)
{
    s32 num;
    if (sStageMgr->mIsCourseLoading) {
        num = 0;
    } else {
        CourseInfo* courseInfo = mCourseInfo;
        s32* kinStaNums = courseInfo->mKinStaNums;
        if (!kinStaNums) {
            num = -1;
        } else {
            if ((u32)courseInfo->mAreaNum > (u32)area) kinStaNums = &kinStaNums[area];
            num = (s16)*kinStaNums;
        }
    }
    return num;
}
