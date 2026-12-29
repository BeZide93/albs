#include "Cutscene/DemoAnimList.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoActorBase.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void DemoActorBase::playAnim(s32 index, s32 blendFrame)
{
    mIsBasePlaying = true;
    AnimRequest animRequest((u16)index, blendFrame, false);
    mBaseAnimator->play(&animRequest);
}

void DemoActorBase::playVisibilityAnim(s32 index)
{
    mIsVisibilityPlaying = true;
    AnimRequest animRequest(index, 0, false);
    mVisibilityAnimator->play(&animRequest);
    mVisibilityAnimator->mTracks->mSpeed = 1.0f;
}

void DemoActorBase::setVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

bool DemoActorBase::createAnimators(DemoAnimList* anims)
{
    void* p;
    ModelResource* resource = anims->mResource;
    if (resource) {
        ModelResource* resource2 = sDemoMgr->mResource;
        if (resource2) {
            s32 num = anims->mNum;
            p = new Animator(num, "DemoActorBaseMat", 1);
            mMaterialAnimator = (Animator*)p;
            if (!p) return (s32)p;
            EventPlayer* eventPlayer = getEventPlayer();
            if (eventPlayer && eventPlayer->unk34 == 0) {
                eventPlayer->mAnimator = mMaterialAnimator;
                eventPlayer->unk34 = num;
            }
            s32 i = 0;
            if (num > 0) {
                for (;;) {
                    sead::FixedSafeString<30>* fixedSafeString = &anims->mNames[i];
                    do {
                        DemoAnimList* demoAnimList = anims;
                        if (!resource2->findAnim(*fixedSafeString, 1)) {
                            if ((u32)i < 32) demoAnimList = (DemoAnimList*)&anims->mNames[i];
                            mMaterialAnimator->loadResource(i, *(sead::SafeString*)demoAnimList, resource);
                        } else {
                            if ((u32)i < 32) demoAnimList = (DemoAnimList*)&anims->mNames[i];
                            mMaterialAnimator->loadResource(i, *(sead::SafeString*)demoAnimList, resource2);
                        }
                        mMaterialAnimator->bind(i, mModel);
                        i++;
                        if (i >= num) goto L58;
                        fixedSafeString = &anims->mNames[0];
                    } while ((u32)i >= 32);
                }
            }
        L58:;
            mMaterialAnimator->createBuffers(-1, -1, NULL);
            AnimRequest animRequest(0, 0, false);
            mMaterialAnimator->play(&animRequest);
            return true;
        }
    }
    p = NULL;
    return (s32)p;
}

bool DemoActor::createBaseAnimator(DemoAnimList* anims)
{
    void* p;
    ModelResource* resource = anims->mResource;
    if (resource) {
        ModelResource* resource2 = sDemoMgr->mResource;
        if (resource2) {
            s32 num = anims->mNum;
            p = new Animator(num, "DemoActorBaseSkl", 1);
            mBaseAnimator = (Animator*)p;
            if (!p) return (s32)p;
            EventPlayer* eventPlayer = getEventPlayer();
            if (eventPlayer) {
                eventPlayer->mAnimator = mBaseAnimator;
                eventPlayer->unk34 = num;
            }
            s32 i = 0;
            if (num > 0) {
                for (;;) {
                    sead::FixedSafeString<30>* fixedSafeString = &anims->mNames[i];
                    do {
                        AnimData* animData = resource2->findAnim(*fixedSafeString, 0);
                        if (!animData) {
                            AnimData* animData2 = resource->findAnim(anims->mNames[safeIndex(i, 32)], 0);
                            if (!animData2) goto L5F;
                            mBaseAnimator->loadResource_00169688(i, anims->mNames[safeIndex(i, 32)], resource);
                        } else {
                            mBaseAnimator->loadResource_00169688(i, anims->mNames[safeIndex(i, 32)], resource2);
                        }
                        mBaseAnimator->bind(i, mModel);
                    L5F:;
                        i++;
                        if (i >= num) goto L62;
                        fixedSafeString = &anims->mNames[0];
                    } while ((u32)i >= 32);
                }
            }
        L62:;
            mBaseAnimator->createBuffers(-1, -1, NULL);
            AnimRequest animRequest(0, 0xA, false);
            mBaseAnimator->play(&animRequest);
            return true;
        }
    }
    p = NULL;
    return (s32)p;
}

bool DemoActor::createVisibilityAnimator(DemoAnimList* anims)
{
    void* p;
    ModelResource* resource = anims->mResource;
    if (resource) {
        ModelResource* resource2 = sDemoMgr->mResource;
        if (resource2) {
            s32 num = anims->mNum;
            p = new Animator(num, "DemoActorBaseVis", 1);
            mVisibilityAnimator = (Animator*)p;
            if (!p) return (s32)p;
            EventPlayer* eventPlayer = getEventPlayer();
            if (eventPlayer && eventPlayer->unk34 == 0) {
                eventPlayer->mAnimator = mVisibilityAnimator;
                eventPlayer->unk34 = num;
            }
            for (s32 i = 0; i < num; i++) {
                AnimData* animData = resource2->findAnim(anims->mNames[safeIndex(i, 32)], 2);
                if (!animData) {
                    animData = resource->findAnim(anims->mNames[safeIndex(i, 32)], 2);
                    if (!animData) goto L4E;
                }
                mVisibilityAnimator->setResource(i, animData);
                mVisibilityAnimator->bind(i, mModel);
            L4E:;
            }
            mVisibilityAnimator->createBuffers(-1, -1, NULL);
            AnimRequest animRequest(0, 0, false);
            mVisibilityAnimator->play(&animRequest);
            return true;
        }
    }
    p = NULL;
    return (s32)p;
}

void DemoActorBase::loadModel(const sead::SafeString& name)
{
    s32 b60[20];
    const char* p = name.cstr();
    f32 stringTop = flt((s32)name.mStringTop);
    field<s32>(b60, 0x8) = 0;
    new (b60) sead::SafeString((const char*)data_006C57E0);
    field<s32>(b60, 0xC) = 0;
    field<s32>(b60, 0x10) = 32;
    field<s32>(b60, 0x14) = 0;
    field<s32>(b60, 0x18) = 0;
    field<s32>(b60, 0x1C) = 0;
    field<s32>(b60, 0x20) = 0;
    field<s32>(b60, 0x24) = 0;
    field<s32>(b60, 0x28) = 0;
    new ((void*)((s32)b60 + 0x2C)) sead::SafeString("World");
    field<u8>(b60, 0x34) = 7;
    field<u8>(b60, 0x35) = 4;
    field<u8>(b60, 0x36) = 0;
    field<s32>(b60, 0x3C) = (s32)data_006F5988;
    field<u8>(b60, 0x37) = 0;
    field<u8>(b60, 0x38) = 0;
    field<f32>(b60, 0x40) = stringTop;
    field<s32>(b60, 0x44) = 0;
    field<s32>(b60, 0x48) = 0;
    field<u8>(b60, 0x4C) = 1;
    field<s32>(b60, 0x40) = (s32)p;
    mResource = sModelResourceMgr->load((ModelLoadArg*)b60);
}

void DemoModel::updateMaterialAnim()
{
    if (mIsMaterialPlaying) {
        Animator* materialAnimator = mMaterialAnimator;
        if (materialAnimator) {
            AnimTrack* tracks = materialAnimator->mTracks;
            if (!tracks->mIsLoop) {
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (!(tracks->mFrame <= 0.0f)) goto L2E;
                } else if (tracks->mFrame != tracks->mEndFrame) {
                    goto L2E;
                }
                s32 nextMaterialAnim = mNextMaterialAnim;
                if (nextMaterialAnim >= 0) {
                    mIsMaterialPlaying = true;
                    AnimRequest animRequest(nextMaterialAnim, 0, false);
                    mMaterialAnimator->play(&animRequest);
                    mMaterialAnimator->mTracks->mSpeed = 1.0f;
                }
            }
        L2E:;
            mMaterialAnimator->update();
            mMaterialAnimator->apply(mModel, 0);
        }
    }
}

void DemoModel::updateBaseAnim()
{
    if (mIsBasePlaying) {
        Animator* baseAnimator = mBaseAnimator;
        if (baseAnimator) {
            AnimTrack* tracks = baseAnimator->mTracks;
            if (!tracks->mIsLoop) {
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (!(tracks->mFrame <= 0.0f)) goto L23;
                } else if (tracks->mFrame != tracks->mEndFrame) {
                    goto L23;
                }
                s32 nextBaseAnim = mNextBaseAnim;
                if (nextBaseAnim >= 0) playAnim(nextBaseAnim, mNextBaseAnimBlend);
            }
        L23:;
            mBaseAnimator->update();
            mBaseAnimator->apply(mModel, 0);
        }
    }
}

EventPlayer* DemoActorBase::getEventPlayer()
{
    return NULL;
}
