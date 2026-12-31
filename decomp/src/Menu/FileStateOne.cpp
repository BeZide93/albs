#include "Library/LayoutGroupContainer.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileStateOne.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

FileStateOne::FileStateOne(AnimLayout* parent, const sead::SafeString& name)
{
    mHardModeAnim.mMode = 0;
    mHardModeAnim.mIndex = -1;
    mHardModeAnim.mFrame = 0.0f;
    mHardModeAnim.mLayout = NULL;
    mChangeAnim.mMode = 0;
    mChangeAnim.mIndex = -1;
    mChangeAnim.mFrame = 0.0f;
    mChangeAnim.mLayout = NULL;
    mStateAnim.mMode = 0;
    mStateAnim.mIndex = -1;
    mStateAnim.mFrame = 0.0f;
    mStateAnim.mLayout = NULL;
    mNumberAnim.mMode = 0;
    mNumberAnim.mIndex = -1;
    mNumberAnim.mFrame = 0.0f;
    mNumberAnim.mLayout = NULL;
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mWaitInOutAnim.mMode = 0;
    mWaitInOutAnim.mIndex = -1;
    mWaitInOutAnim.mFrame = 0.0f;
    mWaitInOutAnim.mLayout = NULL;
    mIsHardMode = false;
    AnimLayout* newLayout = new AnimLayout();
    void* layout = newLayout;
    (newLayout)->createPart(parent, name);
    mLayout = (AnimLayout*)layout;
    mFlags |= 16;
    ((AnimLayout*)layout)->createTracks(0x1B);
    ((AnimLayout*)layout)->addTrack(0, "ChangeState", NULL);
    ((AnimLayout*)layout)->addTrack(1, "SetState", NULL);
    ((AnimLayout*)layout)->addTrack(2, "InWait", NULL);
    ((AnimLayout*)layout)->addTrack(3, "Wait", NULL);
    ((AnimLayout*)layout)->addTrack(4, "OutWait", NULL);
    ((AnimLayout*)layout)->addTrack(5, "Number", NULL);
    s32 i = 0;
    sead::FixedSafeString<32> groupName;
    do {
        groupName.format("G_Heart_%02d", i);
        ((AnimLayout*)layout)->addTrack(i + 6, "Heart", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(groupName.cstr()));
        LayoutAnim* layoutAnim = &mHeartAnims[safeIndex(i, 0x14)];
        s32 index = i + 6;
        layoutAnim->mLayout = (AnimLayout*)layout;
        i++;
        layoutAnim->mMode = 5;
        layoutAnim->mIndex = index;
    } while (i < 0x14);
    ((AnimLayout*)layout)->addTrack(0x1A, "HardMode", NULL);
    mChangeAnim.mLayout = (AnimLayout*)layout;
    mChangeAnim.mIndex = 0;
    mChangeAnim.mMode = 0;
    mStateAnim.mLayout = (AnimLayout*)layout;
    mStateAnim.mIndex = 1;
    mStateAnim.mMode = 0;
    mWaitAnim.mLayout = (AnimLayout*)layout;
    mWaitAnim.mIndex = 3;
    mWaitAnim.mMode = 0;
    mNumberAnim.mLayout = (AnimLayout*)layout;
    mNumberAnim.mIndex = 5;
    mNumberAnim.mMode = 5;
    mHardModeAnim.mLayout = (AnimLayout*)layout;
    mHardModeAnim.mIndex = 0x1A;
    mHardModeAnim.mMode = 0;
    mHardModeAnim.showFirstFrame();
}
