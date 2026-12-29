#include "Cutscene/DemoLinkParts.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerAnimResource.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoActorBase.hpp"
#include "Cutscene/DemoAnimList.hpp"
#include "Cutscene/DemoLink.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006F5C0C[];
extern u8 data_006F6BA4[];

bool DemoLink::createAnimators(DemoAnimList* anims)
{
    s32 ba4[23];
    s32 ba0[23];
    s32 b98[23];
    s32 b94[23];
    s32 b90[23];
    s32 result;
    Animator* sheathAnimator;
    f32 sheathFrame;
    AnimTrack* tracks6;
    Animator* bootsAnimator;
    AnimTrack* tracks3;
    if (anims->mNum != 0) {
        result = DemoActorBase::createAnimators(anims);
        if (result == 0) return result;
    }
    result = (s32)mPlayerAnimResource;
    if (result != 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        result = (s32)operator new(0xA8);
        if (result != 0) new ((void*)result) Animator(1, "DemoLinkCloth", 1);
        mClothAnimator = (Animator*)result;
        if (result != 0) {
            s32 v3 = (s32)mResource->findAnim("Link_Change", 1);
            if (v3 != 0) v3 = 1;
            if (v3 == 0) {
                mClothAnimator->loadResource(0, "Link_Change", mPlayerAnimResource);
            } else {
                mClothAnimator->loadResource(0, "Link_Change", mResource);
            }
            mClothAnimator->bind(0, mModel);
            mClothAnimator->createBuffers(-1, -1, NULL);
            new (b98) AnimRequest(0, 0, false);
            mClothAnimator->play((AnimRequest*)b98);
            f32 x29 = 1.0f;
            mClothAnimator->mTracks->mSpeed = 0.0f;
            if (sPlayerMgr2) {
                s32 itemLevel = sPlayerMgr2->getItemLevel(0x1F);
                if (itemLevel == 3) {
                    AnimTrack* tracks = mClothAnimator->mTracks;
                    if (tracks->mFrame == x29) goto L67;
                    tracks->mFrame = x29;
                    tracks->mIsFrameSet = true;
                    goto L67;
                }
                if (itemLevel == 4) {
                    AnimTrack* tracks2 = mClothAnimator->mTracks;
                    if (tracks2->mFrame == 2.0f) goto L67;
                    tracks2->mFrame = 2.0f;
                    tracks2->mIsFrameSet = true;
                    goto L67;
                }
            }
            tracks3 = mClothAnimator->mTracks;
            if (tracks3->mFrame != 0.0f) {
                tracks3->mFrame = 0.0f;
                tracks3->mIsFrameSet = true;
            }
        L67:;
            mClothAnimator->update();
            mClothAnimator->apply(mModel, 0);
            result = (s32)operator new(0xA8);
            if (result != 0) new ((void*)result) Animator(1, "DemoLinkSheath", 1);
            mSheathAnimator = (Animator*)result;
            if (result != 0) {
                field<s32>(b94, 0x0) = (s32)"Link_SheathChange";
                s32 hasSheathAnim = (s32)mResource->findAnim("Link_SheathChange", 1);
                if (hasSheathAnim != 0) hasSheathAnim = 1;
                if (hasSheathAnim == 0) {
                    mSheathAnimator->loadResource(0, "Link_SheathChange", mPlayerAnimResource);
                } else {
                    mSheathAnimator->loadResource(0, "Link_SheathChange", mResource);
                }
                mSheathAnimator->bind(0, mModel);
                mSheathAnimator->createBuffers(-1, -1, NULL);
                new (b90) AnimRequest(0, 0, false);
                mSheathAnimator->play((AnimRequest*)b90);
                s32 swordLevel = 0;
                mSheathAnimator->mTracks->mSpeed = 0.0f;
                if (!sPlayerMgr2) {
                    sheathAnimator = mSheathAnimator;
                } else {
                    swordLevel = sPlayerMgr2->getSwordLevel();
                    sheathAnimator = mSheathAnimator;
                    if (swordLevel != 0) {
                        sheathFrame = x29;
                        goto LCD;
                    }
                }
                sheathFrame = 0.0f;
            LCD:;
                AnimTrack* tracks4 = sheathAnimator->mTracks;
                if (tracks4->mFrame != sheathFrame) {
                    tracks4->mFrame = sheathFrame;
                    tracks4->mIsFrameSet = true;
                }
                mSheathAnimator->update();
                mSheathAnimator->apply(mModel, 0);
                if ((u32)swordLevel >= 4) mModel->setMeshVisible(false, 8);
                result = (s32)operator new(0xA8);
                Animator* animator13 = (Animator*)result;
                if (animator13) {
                    new (animator13) Animator(1, "DemoLinkBracelet", 1);
                    result = (s32)animator13;
                }
                mBraceletAnimator = (Animator*)result;
                if (result != 0) {
                    field<s32>(ba4, 0x0) = (s32)"Link_BraceletChange";
                    s32 hasBraceletAnim = (s32)mResource->findAnim("Link_BraceletChange", 1);
                    if (hasBraceletAnim != 0) hasBraceletAnim = 1;
                    if (hasBraceletAnim == 0) {
                        mBraceletAnimator->loadResource(0, "Link_BraceletChange", mPlayerAnimResource);
                    } else {
                        mBraceletAnimator->loadResource(0, "Link_BraceletChange", mResource);
                    }
                    mBraceletAnimator->bind(0, mModel);
                    mBraceletAnimator->createBuffers(-1, -1, NULL);
                    new (b94) AnimRequest(0, 0, false);
                    mBraceletAnimator->play((AnimRequest*)b94);
                    mBraceletAnimator->mTracks->mSpeed = 0.0f;
                    AnimTrack* tracks5 = mBraceletAnimator->mTracks;
                    if (tracks5->mFrame != 0.0f) {
                        tracks5->mFrame = 0.0f;
                        tracks5->mIsFrameSet = true;
                    }
                    mBraceletAnimator->update();
                    mBraceletAnimator->apply(mModel, 0);
                    if (!sEventMgr->isFlagOn(0xD2)) mModel->setMeshVisible(false, 6);
                    result = (s32)operator new(0xA8);
                    Animator* animator20 = (Animator*)result;
                    if (animator20) {
                        new (animator20) Animator(1, "DemoLinkGlove", 1);
                        result = (s32)animator20;
                    }
                    mGloveAnimator = (Animator*)result;
                    if (result != 0) {
                        s32 hasGloveAnim = (s32)mResource->findAnim("Link_GloveChange", 1);
                        if (hasGloveAnim != 0) hasGloveAnim = 1;
                        if (hasGloveAnim == 0) {
                            mGloveAnimator->loadResource(0, "Link_GloveChange", mPlayerAnimResource);
                        } else {
                            mGloveAnimator->loadResource(0, "Link_GloveChange", mResource);
                        }
                        mGloveAnimator->bind(0, mModel);
                        mGloveAnimator->createBuffers(-1, -1, NULL);
                        new (ba4) AnimRequest(0, 0, false);
                        mGloveAnimator->play((AnimRequest*)ba4);
                        mGloveAnimator->mTracks->mSpeed = 0.0f;
                        if (sPlayerMgr2) {
                            s32 itemLevel2 = sPlayerMgr2->getItemLevel(0x1E);
                            if (itemLevel2 != 0) {
                                s32 v72 = itemLevel2;
                                s32 v73 = 1;
                                if (v72 != v73) {
                                    v72 = itemLevel2;
                                    v73 = 2;
                                }
                                AnimTrack* tracks7 = mGloveAnimator->mTracks;
                                f32 frame = tracks7->mFrame;
                                if (v72 == v73) {
                                    if (frame == x29) goto L1B2;
                                    tracks7->mFrame = x29;
                                } else {
                                    if (frame == 2.0f) goto L1B2;
                                    tracks7->mFrame = 2.0f;
                                }
                                tracks7->mIsFrameSet = true;
                                goto L1B2;
                            }
                        }
                        tracks6 = mGloveAnimator->mTracks;
                        if (tracks6->mFrame != 0.0f) {
                            tracks6->mFrame = 0.0f;
                            tracks6->mIsFrameSet = true;
                        }
                    L1B2:;
                        mGloveAnimator->update();
                        mGloveAnimator->apply(mModel, 0);
                        result = (s32)operator new(0xA8);
                        if (result != 0) new ((void*)result) Animator(1, "DemoLinkBoots", 1);
                        mBootsAnimator = (Animator*)result;
                        if (result != 0) {
                            s32 hasBootsAnim = (s32)mResource->findAnim("Link_BootsChange", 1);
                            if (hasBootsAnim != 0) hasBootsAnim = 1;
                            if (hasBootsAnim == 0) {
                                mBootsAnimator->loadResource(0, "Link_BootsChange", mPlayerAnimResource);
                            } else {
                                mBootsAnimator->loadResource(0, "Link_BootsChange", mResource);
                            }
                            mBootsAnimator->bind(0, mModel);
                            mBootsAnimator->createBuffers(-1, -1, NULL);
                            new (ba0) AnimRequest(0, 0, false);
                            mBootsAnimator->play((AnimRequest*)ba0);
                            mBootsAnimator->mTracks->mSpeed = 0.0f;
                            if (!sPlayerMgr2) {
                                bootsAnimator = mBootsAnimator;
                            } else {
                                s32 itemLevel3 = sPlayerMgr2->getItemLevel(32);
                                bootsAnimator = mBootsAnimator;
                                if (itemLevel3 != 0) goto L213;
                            }
                            x29 = 0.0f;
                        L213:;
                            AnimTrack* tracks8 = bootsAnimator->mTracks;
                            if (tracks8->mFrame != x29) {
                                tracks8->mFrame = x29;
                                tracks8->mIsFrameSet = true;
                            }
                            mBootsAnimator->update();
                            mBootsAnimator->apply(mModel, 0);
                            result = 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}

void DemoLink::loadModel(const sead::SafeString& name)
{
    DemoActorBase::loadModel(name);
    mPlayerAnimResource = getPlayerAnimResource();
}

void DemoActor::playAnim(s32 index, s32 blendFrame)
{
    Animator* transAnimator = mTransAnimator;
    s32 blend = blendFrame;
    if (transAnimator) {
        if ((s32)(mTransAnimMask & lsl(1, (u16)index)) == 0) {
            AnimRequest animRequest(-1, 0xA, false);
            transAnimator->setRequest(&animRequest);
            if (mIsTransPlaying) blend = 0;
            mIsTransPlaying = false;
        } else {
            AnimRequest animRequest2((u16)index, blend, false);
            mTransAnimator->play(&animRequest2);
            bool isTransPlaying = mIsTransPlaying;
            mIsTransPlaying = true;
            if (!isTransPlaying) blend = 0;
        }
    }
    mIsBasePlaying = true;
    AnimRequest animRequest3((u16)index, blend, false);
    mBaseAnimator->play(&animRequest3);
}

bool DemoActor::createTransAnimator(DemoAnimList* anims)
{
    s32 b660[396];
    s32 resource;
    if (!mTransModel) {
        resource = 1;
    } else {
        resource = (s32)sDemoMgr->mResource;
        field<s32>(b660, 0x5C0) = resource;
        if (resource != 0) {
            field<s32>(b660, 0x5BC) = anims->mNum;
            __aeabi_vec_ctor_nocookie_nodtor(b660, (void*)&func_00688EDC, 0x2C, 32);
            field<s32>(b660, 0x580) = 0;
            field<s32>(b660, 0x584) = 0;
            field<s32>(b660, 0x5D0) = (s32)data_006F5988;
            field<s32>(b660, 0x5D8) = (s32)b660 + 0x5E0;
            new ((void*)((s32)b660 + 0x5C8)) sead::SafeString("");
            field<s32>(b660, 0x5DC) = 0x1E;
            field<u8>(b660, 0x5FD) = 0;
            field<s32>(b660, 0x5D4) = (s32)data_006F6BA4;
            ((sead::BufferedSafeString*)((s32)b660 + 0x5D4))->copy(*(sead::SafeString*)((s32)b660 + 0x5C8));
            field<s32>(b660, 0x5D4) = (s32)data_006F5BE4;
            for (s32 i = 0; i < 32; i++) {
                ((sead::BufferedSafeString*)((s32)b660 + i * 0x2C))->copy(*(sead::SafeString*)((s32)b660 + 0x5D4));
            }
            field<s32>(b660, 0x584) = field<s32>(b660, 0x5C0);
            field<s32>(b660, 0x58C) = (s32)b660 + 0x594;
            field<s32>(b660, 0x590) = 0x21;
            field<u8>(b660, 0x5B4) = 0;
            field<u8>(b660, 0x594) = 0;
            field<s32>(b660, 0x588) = (s32)data_006F5C0C;
            s32 j = 0;
            if (field<s32>(b660, 0x5BC) > 0) {
                DemoAnimList* demoAnimList = anims;
                for (;;) {
                    demoAnimList = (DemoAnimList*)&demoAnimList->mNames[j];
                    do {
                        ((sead::BufferedSafeString*)((s32)b660 + 0x588))->copy(*(sead::SafeString*)demoAnimList);
                        field<s32>(b660, 0x5D8) = field<s32>(b660, 0x5D0);
                        field<s32>(b660, 0x5DC) = (s32)"_TR";
                        s32 v2 = field<s32>(b660, 0x58C);
                        s32 v3 = ((sead::SafeString*)((s32)b660 + 0x588))->calcLength();
                        s32 v4 = v3;
                        if (v4 < 0) v4 = 0;
                        s32 v5 = ((sead::SafeString*)((s32)b660 + 0x5D8))->calcLength();
                        s32 v6 = field<s32>(b660, 0x590) - v4;
                        if (v6 <= v5) v5 = v6 - 1;
                        if (v5 > 0) {
                            field<s32>(b660, 0x5CC) = v2 + v4;
                            const char* p2 = ((sead::SafeString*)((s32)b660 + 0x5D8))->cstr();
                            memcpy((void*)field<s32>(b660, 0x5CC), (void*)p2, v5);
                            s32 v9 = v4 + v5;
                            if (v9 > v3) field<u8>(v2, v9) = 0;
                        }
                        AnimData* animData = ((ModelResource*)field<s32>(b660, 0x5C0))->findAnim(*(sead::SafeString*)((s32)b660 + 0x588), 0);
                        if (animData) {
                            mTransAnimMask |= lsl(1, j);
                            ((DemoAnimList*)b660)->add(*(sead::SafeString*)((s32)b660 + 0x588), NULL);
                        }
                        j++;
                        if (j >= field<s32>(b660, 0x5BC)) goto L105;
                        demoAnimList = anims;
                    } while ((u32)j >= 32);
                }
            }
        L105:;
            s32 v13 = sead::BitFlagUtil::countOnBit(mTransAnimMask);
            if (v13 != 0) {
                void* p3 = operator new(0xA8);
                if (p3) {
                    field<s32>(b660, 0x628) = field<s32>(b660, 0x5D0);
                    field<s32>(b660, 0x62C) = (s32)"DemoActorTransSkl";
                    new (p3) Animator(field<s32>(b660, 0x5BC), *(sead::SafeString*)((s32)b660 + 0x628), 1);
                }
                mTransAnimator = (Animator*)p3;
                if (!mTransAnimator) {
                    __aeabi_vec_dtor(b660, (void*)&func_00491184, 0x2C, 32);
                    return false;
                }
                s32 k = 0;
                s32 v17 = k;
                if (field<s32>(b660, 0x5BC) > 0) {
                    do {
                        if ((s32)(mTransAnimMask & lsl(1, v17)) != 0) {
                            sead::SafeString* safeString = (sead::SafeString*)((s32)b660 + safeIndex(k, 32) * 0x2C);
                            k++;
                            AnimData* animData2 = ((ModelResource*)field<s32>(b660, 0x5C0))->findAnim(*safeString, 0);
                            if (animData2) {
                                mTransAnimator->loadResource_00169688(v17, *safeString, (ModelResource*)field<s32>(b660, 0x5C0));
                                mTransAnimator->bind(v17, mTransModel);
                            }
                        }
                        v17++;
                    } while (v17 < field<s32>(b660, 0x5BC));
                }
                mTransAnimator->createBuffers(-1, -1, NULL);
                u32 transAnimMask = mTransAnimMask;
                new ((void*)((s32)b660 + 0x5C8)) AnimRequest(sead::BitFlagUtil::countOnBit((s32)(transAnimMask & -transAnimMask) - 1), 0xA, false);
                mTransAnimator->play((AnimRequest*)((s32)b660 + 0x5C8));
            }
            __aeabi_vec_dtor(b660, (void*)&func_00491184, 0x2C, 32);
            resource = 1;
        }
    }
    return resource;
}

// Called when the actor turns into a painting.
void DemoActor::fadeAfterImage()
{
    xlink::EventELink* event = mAfterImage.mEvent;
    if (event && event->mId == mAfterImage.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
}

EventPlayer* DemoActor::getEventPlayer()
{
    return &mEventPlayer;
}

sead::Vector3f* DemoActor::getEventScale()
{
    s32 model = (s32)mEventPlayer.mModel;
    if (model != 0) {
        field<s32>(model, 0x164) |= 0x40000000;
        model += 0x74;
    }
    return (sead::Vector3f*)model;
}

sead::Matrix34f* DemoActor::getEventMatrix()
{
    s32 model = (s32)mEventPlayer.mModel;
    if (model != 0) model += 0xB0;
    return (sead::Matrix34f*)model;
}
