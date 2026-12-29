#include "Layout/AnimLayoutAddTrack.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/BinaryBlockHeader.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutArchiveMgr.hpp"
#include "Layout/LoadedLayoutAccessor.hpp"
#include "Layout/Material.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutBindAnimation.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/ListFind.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "Sound/SoundArchiveBankInfo.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void setWindowFocusEnabled(void* windowFocusMgr, bool isEnabled)
{
    if (field<u8>(windowFocusMgr, 0xA4) == 0 && isEnabled) field<u8>(windowFocusMgr, 0xA5) = 1;
    field<u8>(windowFocusMgr, 0xA4) = isEnabled;
}

void AnimLayout::addTrack(s32 index, const sead::SafeString& name, nw::lyt::Group* group)
{
    s32 bf0[6];
    s32 shareIndex;
    nw::lyt::AnimTransformBasic* animTransformBasic2;
    s32 groupNum4;
    LoadedLayoutAccessor* loadedLayoutAccessor = &sLayoutArchiveMgr->mLoadedAccessor;
    const char* p = name.cstr();
    sead::FormatFixedSafeString<128> fileName("%s_%s.bflan", mName.cstr(), p);
    const char* p3 = fileName.cstr();
    void* resource = loadedLayoutAccessor->getResource(0x616E696D, p3, NULL);
    AnimLayoutTrack* animLayoutTrack = (u32)mTrackNum <= (u32)index ? mTracks : &mTracks[index];
    animLayoutTrack->mResource.set((nw::ut::BinaryFileHeader*)resource);
    void* shareGroup = NULL;
    s32 shareInfoNum = animLayoutTrack->mResource.getShareInfoNum();
    field<s32>(bf0, 0x8) = shareInfoNum;
    if (shareInfoNum != 0) {
        sead::ListNode* listNode = findInList(&mShareGroups.mStartEnd, animLayoutTrack, mShareGroupsOffset, (void*)&AnimShareGroup::isOtherAnimation);
        if (listNode) {
            s32 shareGroupsOffset = mShareGroupsOffset;
            shareGroup = (u8*)listNode + -shareGroupsOffset;
            if ((u32)(s32)listNode != (u32)shareGroupsOffset) goto LD8;
        }
        shareIndex = 0;
        if (field<s32>(bf0, 0x8) <= 0) goto LF2;
        do {
            s32 shareInfo = (s32)((u8*)animLayoutTrack->mResource.getShareInfos() + shareIndex * 52);
            nw::lyt::Group* sourceGroup = mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)(shareInfo + 0x19)))->cstr());
            if (sourceGroup) {
                s32 memberIndex = 0;
                s32 groupNum = animLayoutTrack->mResource.getGroupNum();
                if (groupNum > 0) {
                    for (;;) {
                        const char* p5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)((u8*)animLayoutTrack->mResource.getGroups() + memberIndex * 28)))->cstr();
                        nw::lyt::Group* memberGroup = mLayout->mGroupContainer->findGroupByName(p5);
                        s32 isMember = memberGroup == sourceGroup ? 1 : 0;
                        if (isMember != 0) break;
                        memberIndex++;
                        s32 groupNum2 = animLayoutTrack->mResource.getGroupNum();
                        if (groupNum2 <= memberIndex) goto LD4;
                    }
                    nw::lyt::Pane* rootPane = mLayout->mRootPane;
                    nw::lyt::Pane* pane = rootPane->findPaneByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)shareInfo))->cstr(), true);
                    if (pane) {
                        if (!shareGroup) {
                            void* p6 = operator new(0x24);
                            if (p6) {
                                s32 v9 = field<s32>(bf0, 0x8);
                                field<s32>(p6, 0x0) = 0;
                                field<s32>(p6, 0x4) = 0;
                                f32 info = flt((s32)animLayoutTrack->mResource.mInfo);
                                f32 tag = flt((s32)animLayoutTrack->mResource.mTag);
                                f32 share = flt((s32)animLayoutTrack->mResource.mShare);
                                field<f32>(p6, 0x8) = flt((s32)animLayoutTrack->mResource.mFile);
                                field<f32>(p6, 0xC) = info;
                                field<f32>(p6, 0x10) = tag;
                                field<f32>(p6, 0x14) = share;
                                field<s32>(p6, 0x18) = 0;
                                field<s32>(p6, 0x1C) = 0;
                                field<s32>(p6, 0x20) = 0;
                                sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)((u8*)p6 + 0x18), v9, NULL, 4);
                            }
                            shareGroup = p6;
                            mShareGroups.mStartEnd.insertFront((sead::ListNode*)((u8*)p6 + mShareGroupsOffset));
                            mShareGroups.mCount++;
                        }
                        void* paneGroup = shareGroup;
                        s32 treeIndex = 0;
                        s32 v11 = field<s32>(paneGroup, 0x18);
                        if (v11 > 0) {
                            s32 v12 = field<s32>(paneGroup, 0x18);
                            do {
                                s32 v13 = (u32)v12 > (u32)treeIndex ? field<s32>(field<s32>(paneGroup, 0x20), treeIndex * 4) : 0;
                                if ((u32)field<s32>(v13, 0x44) == (u32)(s32)pane) goto LD4;
                                treeIndex++;
                            } while (v11 > treeIndex);
                        }
                        void* paneTree = operator new(0x48);
                        if (paneTree) {
                            ((nw::lyt::AnimPaneTree*)paneTree)->initialize();
                            field<s32>(paneTree, 0x3C) = 0;
                            field<s32>(paneTree, 0x44) = (s32)pane;
                            field<s32>(paneTree, 0x40) = 0;
                        }
                        ((nw::lyt::AnimPaneTree*)paneTree)->set(pane, (nw::lyt::AnimResource*)((u8*)paneGroup + 0x8));
                        s32 v18 = field<s32>(paneGroup, 0x18);
                        if (v18 < field<s32>(paneGroup, 0x1C)) {
                            field<s32>(field<s32>(paneGroup, 0x20), v18 * 4) = (s32)paneTree;
                            field<s32>(paneGroup, 0x18)++;
                        }
                    }
                }
            }
        LD4:;
            shareIndex++;
        } while (field<s32>(bf0, 0x8) > shareIndex);
    LD8:;
        animLayoutTrack->mShareGroup = NULL;
        if (!shareGroup || !group) goto LF4;
        animLayoutTrack->mShareGroup = (AnimShareGroup*)shareGroup;
        nw::lyt::AnimTransformBasic* animTransformBasic = ((AnimShareGroup*)shareGroup)->bind(mLayout, group, loadedLayoutAccessor);
        animLayoutTrack->mTransform = animTransformBasic;
        animTransformBasic->setEnabled(false);
        goto L103;
    }
LF2:;
    animLayoutTrack->mShareGroup = NULL;
LF4:;
    animTransformBasic2 = mLayout->createAnimTransform();
    animLayoutTrack->mTransform = animTransformBasic2;
    animTransformBasic2->setResource(animLayoutTrack->mResource.mInfo, loadedLayoutAccessor);
    if (!group) {
        s32 groupIndex = 0;
        s32 groupNum3 = animLayoutTrack->mResource.getGroupNum();
        if (groupNum3 > 0) {
            do {
                void* groups2 = animLayoutTrack->mResource.getGroups();
                nw::lyt::Group* group4 = mLayout->mGroupContainer->findGroupByName((const char*)((u8*)groups2 + groupIndex * 28));
                nw::lyt::bindAnimation(group4, animLayoutTrack->mTransform, false);
                groupIndex++;
                groupNum4 = animLayoutTrack->mResource.getGroupNum();
            } while (groupNum4 > groupIndex);
        }
    } else {
        nw::lyt::bindAnimation(group, animLayoutTrack->mTransform, false);
    }
L103:;
    animLayoutTrack->mEndFrame = (f32)(u32)animLayoutTrack->mResource.mInfo->mFrameNum;
    bool isLoop = animLayoutTrack->mResource.mInfo->mIsLoop;
    if (isLoop != 1) isLoop = false;
    animLayoutTrack->mIsLoop = isLoop;
    animLayoutTrack->mPrevFrame = 0.0f;
    animLayoutTrack->mFrame = 0.0f;
    animLayoutTrack->mRate = 1.0f;
    animLayoutTrack->mLoopCount = 0;
}
