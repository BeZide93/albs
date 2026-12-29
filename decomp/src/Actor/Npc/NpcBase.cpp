#include "Actor/Npc/NpcBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcBaseTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcMaple.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcMoveState.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Npc/NpcZelda.hpp"
#include "Actor/Npc/NpcZeldaStateBase.hpp"
#include "Actor/Npc/NpcZoraQueenBig.hpp"
#include "Actor/Npc/NpcZoraQueenBigStateBase.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjCrystal.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjTriForceBrave.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Camera/TagSageRoomCameraMgr.hpp"
#include "Camera/TagSageRoomCameraMgrTriForce.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Field/RailWalkResult.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/CompareText.hpp"
#include "Math/AngleTables.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Resource/ModelResource.hpp"
#include "Resource/Path.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_0070D980;
extern ActorMgr* data_0070D984;
extern s32 data_0070D988;
extern u8 data_0070D98C[];

void ObjCrystal::appear(sead::Vector3f* position, s32* angle)
{
    f32 x;
    f32 y = position->y;
    f32 z = position->z;
    mPrevPosition.x = position->x;
    mPrevPosition.y = y;
    mPrevPosition.z = z;
    f32 y2 = position->y;
    f32 z2 = position->z;
    mPosition.x = position->x;
    mPosition.y = y2;
    mPosition.z = z2;
    mAngle = *angle;
    mStateMachine.change(cState_Appear);
}

bool ObjCrystal::isAppearEnd()
{
    return (u8)mStateMachine.mState != cState_Appear ? 1 : 0;
}

void ObjTriForceBrave::appear(s32 angle)
{
    f32 x = sObjTriForceBravePosition.x;
    f32 z = sObjTriForceBravePosition.z;
    f32 x2 = sObjTriForceBravePosition.y + 6.8f;
    mAngle = angle;
    mPrevPosition.x = x;
    mPrevPosition.y = x2;
    mPrevPosition.z = z;
    mPosition.x = x;
    mPosition.y = x2;
    mPosition.z = z;
    sead::Vector3f* vector3f = &mShape->mPosition;
    vector3f->x = x;
    vector3f->y = x2 + 11.2f;
    vector3f->z = z;
    mShape->update();
    mStateMachine.change(cState_Appear);
}

bool ObjTriForceBrave::isAppearEnd()
{
    return (u8)mStateMachine.mState != cState_Appear ? 1 : 0;
}

void func_00336A60(S_00336A60* a0, s32 a1)
{
    s32 v;
    if (a1 == cActorId_NpcWoodGirl) {
        v = 0;
    } else if (a1 == cActorId_NpcPriestGirl) {
        v = 1;
    } else {
        v = a1 == cActorId_NpcSahasGirl ? 2 : (a1 == cActorId_NpcMaple ? 3 : (a1 == cActorId_NpcInpa ? 4 : (a1 == cActorId_NpcMountaineer ? 5 : 6)));
    }
    field<f32>(field<s32>(field<s32>(a0, safeIndex(v, 7) * 4 + 0x450), 0x14), 0x10) = 1.0f;
}

void NpcBase::warpToRail(s32 rail, s32 isAtEnd)
{
    s32 v2;
    MapMgr* sMapMgr2 = sMapMgr;
    if ((sMapMgr2->hasRails() ^ 1) == 0) {
        sead::PtrArrayImpl* rails = sMapMgr2->getRails();
        if ((u32)rails->mPtrNum > (u32)rail) {
            void* ptrs = rails->mPtrs[rail];
            if (ptrs) {
                s32 v = field<s32>(ptrs, 0x28);
                if (isAtEnd == 0) {
                    if (v == 0 || field<s32>(ptrs, 0x20) == 0) return;
                    v2 = field<s32>(v, 0x0);
                } else {
                    if (v == 0) return;
                    s32 v3 = field<s32>(ptrs, 0x20);
                    if ((u32)v3 <= (u32)(v3 - 1)) return;
                    v2 = field<s32>(v, v3 * 4 - 0x4);
                }
                if (v2 != 0) {
                    f32 x = field<f32>(v2, 0x18);
                    f32 x2 = field<f32>(v2, 0x1C);
                    f32 x3 = field<f32>(v2, 0x20);
                    mPrevPosition.x = x;
                    mPrevPosition.y = x2;
                    mPrevPosition.z = x3;
                    mPosition.x = x;
                    mPosition.y = x2;
                    mPosition.z = x3;
                }
            }
        }
    }
}

void NpcBase::init()
{
    s32 v5;
    if (mIsDead) return;
    TalkActor::init();
    if (mBodyState == 0) {
        CollisionBody* body = mBody;
        CollisionMgr* sCollisionMgr2 = sCollisionMgr;
        if (mMoveKind == cNpcMoveKind_Stand) {
            sCollisionMgr2->addStaticBody(body, 3);
            v5 = 3;
        } else {
            sCollisionMgr2->addBody(body, 3);
            v5 = 1;
        }
        mBodyState = v5;
    }
    if ((mNpcFlags & 64) == 0) {
        mShadow = createShadow(0);
        updateShadow(1);
    }
    initJoints();
    s32 headJoint = mHeadJoint;
    mLookCallback.mHeadJoint = headJoint;
    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
    h3dBoneTransform->mFlags |= 16;
    mModel->mJointCallback = &mLookCallback;
    if ((mNpcFlags & 0x400) == 0) {
        s32 spineJoint = mSpineJoint;
        mLookCallback.mSpineJoint = spineJoint;
        H3dBoneTransform* h3dBoneTransform2 = &mModel->mSkeletonState->mTransforms[spineJoint];
        h3dBoneTransform2->mFlags |= 16;
        mModel->mJointCallback = &mLookCallback;
    }
    s32 headJoint2 = mHeadJoint;
    f32 x17 = mModel->mSkeletonState->mMatrices[headJoint2].m[1][3] - mPosition.y;
    mHeadHeight = x17;
    if (x17 < 0.0f) {
        mHeadHeight = 0.0f;
    } else {
        if (x17 > 0.85f) x17 = 0.85f;
        mHeadHeight = x17;
    }
    attachModel(mSubModel, mSubModelJoint);
    attachModel(mSubModel2, mSubModel2Joint);
}

// Called every frame for the character's own work, unless its update is stopped.
void NpcBase::updateNpc()
{

}

void NpcBase::hide()
{
    bool isHidden = mIsHidden;
    if (!isHidden) {
        mIsHidden = true;
        mModel->setVisible(false);
        mIsSubModelHidden = true;
        ActorModel* subModel = mSubModel;
        if (subModel) subModel->setVisible(false);
        Shadow* shadow = mShadow;
        if (shadow) shadow->setVisible(false);
        isHidden = false;
        if (&mInteractCollider) mInteractCollider.mIsEnabled = isHidden;
        CollisionBody* body = mBody;
        if (body) body->mIsEnabled = isHidden;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mLookTimer = isHidden;
        mStillTargetTimer = isHidden;
    }
}

void NpcBase::updateModel()
{
    sead::Vector3f vector;
    vector = mPosition;
    s32 v = mAngleX;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    if (v == 0) {
        makeMatrixY(&model->mMatrix, mAngle, &vector);
    } else {
        makeMatrix(&model->mMatrix, mAngleX, mAngle, &vector);
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    Animator* textureAnimator = mTextureAnimator;
    if (textureAnimator && mIsTextureAnimOn) {
        textureAnimator->update();
        mTextureAnimator->apply(mModel, 0);
    }
    updateLook();
    mModel->updateMatrix();
    updateRootPosition(&vector, 0);
    updateShadow(0);
    unk913 = 2;
}

void NpcBase::postCalc(s32 result)
{
    Actor::postCalc(result);
    f32* isCulled = &mInteractOffset.z;
    if (!mIsHidden) {
        isCulled = (f32*)field<u8>(isCulled, 0x5E);
        if (!isCulled) {
            isCulled = (f32*)mIsCulled;
            if (!isCulled) {
                u8 v3 = unk912;
                if (v3 != 0) {
                    if (v3 == 1) {
                        ActorModel* subModel = mSubModel;
                        if (subModel) {
                            attachModel(subModel, mSubModelJoint);
                            unk912 = 2;
                        }
                    } else if (v3 == 2) {
                        unk912 = 1;
                    }
                }
                isCulled = (f32*)mRootFollowState;
                if ((u32)(s32)isCulled == (u32)2) {
                    isCulled = (f32*)unk913;
                    if (isCulled) {
                        if ((u32)(s32)isCulled == (u32)1) {
                            updateRootPosition(&mPosition, 1);
                            updateShadow(0);
                            return;
                        }
                        if ((u32)(s32)isCulled == (u32)2) unk913 = 1;
                    }
                }
            }
        }
    }
}

void NpcBase::applyVelocity()
{
    f32 x;
    mPosition.setAdd(mPosition, mVelocity);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void NpcMaple::exitEvAppearInit(s32 next)
{
    show(true);
}

void NpcBase::show(bool withSubModel)
{
    CollisionBody* isHidden = (CollisionBody*)mIsHidden;
    if (isHidden) {
        mIsHidden = false;
        mModel->setVisible(true);
        if (withSubModel) {
            ActorModel* subModel = mSubModel;
            mIsSubModelHidden = false;
            if (subModel) subModel->setVisible(true);
        }
        Shadow* shadow = mShadow;
        if (shadow) shadow->setVisible(true);
        if (&mInteractCollider) mInteractCollider.mIsEnabled = true;
        isHidden = mBody;
        if (isHidden) isHidden->mIsEnabled = true;
    }
}

bool NpcBase::walkRailUntilEnd()
{
    NpcMoveState moveState = mMoveState;
    if (moveState == cNpcMoveState_None || moveState == cNpcMoveState_AtRailEnd) startRailWalk(0, 0);
    return vcall<bool>(this, 0x84);
}

void NpcBase::startSagePose(s32 a1)
{

}

void func_004BCBA0()
{

}

void NpcParam::set(s32 blendFrames, s8 cameraPitch, s8 minHeadPitch, f32 walkSpeed, f32 scale, f32 lookTurnMin, f32 lookTurnMax, f32 lookDistance, f32 interactRadius, s8 maxHeadPitch, s8 maxHeadYaw, s8 maxSpineYaw, s16 lookAngle, s16 talkAngle)
{
    mWalkSpeed = walkSpeed;
    mScale = scale;
    mLookTurnMin = lookTurnMin;
    mLookTurnMax = lookTurnMax;
    mLookDistance = lookDistance;
    mInteractRadius = interactRadius;
    mBlendFrames = blendFrames;
    mLookAngle = lookAngle;
    mTalkAngle = talkAngle;
    mCameraPitch = cameraPitch;
    mMinHeadPitch = minHeadPitch;
    mMaxHeadPitch = maxHeadPitch;
    mMaxHeadYaw = maxHeadYaw;
    mMaxSpineYaw = maxSpineYaw;
}

bool NpcBase::playAnimByName(const sead::SafeString& name)
{
    s32 string[67];
    s32 b184[67];
    s32 b60[10];
    s32 b38[5];
    s32 j;
    s32 v8;
    s32 v = name.calcLength();
    s32 v2 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(":"))->calcLength();
    s32 i = 0;
    field<s32>(((sead::FixedSafeString<256>*)string), 0x20) = v - v2;
    if (v - v2 >= 0) {
        do {
            new ((void*)&((sead::FixedSafeString<256>*)string)->mBuffer[12]) sead::SafeString(&name.mStringTop[i]);
            s32 v3 = v2;
            ((void (*)(s32))data_006F5990)((s32)&((sead::FixedSafeString<256>*)string)->mBuffer[12]);
            const char* p = ((sead::SafeString*)&((sead::FixedSafeString<256>*)string)->mBuffer[12])->cstr();
            const char* p2 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(":"))->cstr();
            if (p != p2) {
                if (v3 > 0x40000) {
                    v3 = 0x40000;
                    j = 0;
                } else {
                    j = 0;
                    if (v3 <= 0) goto L59;
                }
                s32 v6 = field<s32>(((sead::FixedSafeString<256>*)string), 0x1C);
                for (;;) {
                    s8 v7 = field<s8>(v6, j);
                    if (v7 == 0 && p2[j] == 0) goto L59;
                    if (v7 == 0) break;
                    s32 p22 = (s8)p2[j];
                    if (p22 == 0 || v7 != p22) break;
                    j++;
                    if (j >= v3) goto L59;
                }
                v8 = 0;
                goto L5C;
            }
        L59:;
            v8 = 1;
        L5C:;
            if (v8 != 0) goto L63;
            i++;
        } while (field<s32>(((sead::FixedSafeString<256>*)string), 0x20) >= i);
    }
    i = -1;
L63:;
    field<s32>(b60, 0x24) = (s32)&mSubModelAnimator;
    field<s32>(b38, 0x8) = (s32)&mTextureAnimator;
    field<s32>(b38, 0xC) = (s32)&mAnimator;
    if (i == -1) {
        mNextAnim = mAnimator->findAnim(name, 0);
        Animator* textureAnimator = mTextureAnimator;
        if (textureAnimator) mNextTextureAnim = textureAnimator->findAnim(name, 0);
        Animator* subModelAnimator = mSubModelAnimator;
        if (subModelAnimator) mNextSubModelAnim = subModelAnimator->findAnim(name, 0);
        mFollowingAnim = -1;
        mFollowingTextureAnim = -1;
        mFollowingSubModelAnim = -1;
        replaceAnim(&mNextAnim, &mNextTextureAnim, &mNextSubModelAnim);
    } else {
        s32 v14 = name.calcLength();
        field<s32>(b38, 0x10) = (s32)data_006F7088;
        new (((sead::FixedSafeString<256>*)string)) sead::FixedSafeString<256>(name);
        s32 v15 = v14 - i;
        const char* stringTop = ((sead::FixedSafeString<256>*)string)->mStringTop;
        s32 v16 = ((sead::FixedSafeString<256>*)string)->calcLength();
        if (v15 >= 0) {
            if (v15 > v16) v15 = v16;
            ((char*)stringTop)[v16 + v15 * -1] = 0;
        }
        s32 v17 = i + 1;
        const char* stringTop2 = (const char*)name.calcLength();
        const char* p3 = (const char*)v17;
        s32 v18 = 0;
        if ((s32)p3 >= v18) {
            p3 = stringTop2;
            v18 = v17;
            if ((s32)p3 >= v18) stringTop2 = name.mStringTop;
        }
        if ((s32)p3 < v18) stringTop2 = data_00725978;
        field<s32>(b184, 0x4) = (s32)b184 + 0xC;
        s32 v19 = field<s32>(b184, 0x4);
        if ((s32)p3 >= v18) stringTop2 = &stringTop2[v17];
        field<s32>(b184, 0x8) = 0x100;
        field<u8>(v19, 0xFF) = 0;
        field<s32>(b184, 0x0) = (s32)data_006F6B90;
        ((sead::BufferedSafeString*)b184)->copy(stringTop2);
        field<s32>(b184, 0x0) = (s32)data_006F5BD0;
        mNextAnim = mAnimator->findAnim((*(sead::FixedSafeString<256>*)string), 0);
        mFollowingAnim = ((Animator*)field<s32>(field<s32>(b38, 0xC), 0x0))->findAnim(*(sead::SafeString*)b184, 0);
        Animator* textureAnimator2 = mTextureAnimator;
        if (textureAnimator2) {
            mNextTextureAnim = textureAnimator2->findAnim((*(sead::FixedSafeString<256>*)string), 0);
            mFollowingTextureAnim = ((Animator*)field<s32>(field<s32>(b38, 0x8), 0x0))->findAnim(*(sead::SafeString*)b184, 0);
        }
        Animator* subModelAnimator2 = mSubModelAnimator;
        if (subModelAnimator2) {
            mNextSubModelAnim = subModelAnimator2->findAnim((*(sead::FixedSafeString<256>*)string), 0);
            mFollowingSubModelAnim = ((Animator*)field<s32>(field<s32>(b60, 0x24), 0x0))->findAnim(*(sead::SafeString*)b184, 0);
        }
        replaceAnim(&mNextAnim, &mNextTextureAnim, &mNextSubModelAnim);
        replaceAnim(&mFollowingAnim, &mFollowingTextureAnim, &mFollowingSubModelAnim);
    }
    if (!mIsTurning && changeAnim(mNextAnim)) {
        playTextureAnim(mNextTextureAnim);
        playSubModelAnim(mNextSubModelAnim);
    }
    return true;
}

// Plays an animation of the table together with those of the texture and the second model; -1 frames for the usual blend.
void NpcBase::playAnim(u8 anim, s32 blendFrames)
{
    if (mAnimNum > anim && mAnim != anim) {
        mAnim = anim;
        s32 v = blendFrames == -1 ? mBlendFrames : blendFrames;
        AnimRequest animRequest(anim, v, false);
        mAnimator->play(&animRequest);
        mAnimator->mTracks->mSpeed = 1.0f;
        if (mAnimTableSize > anim) {
            if (mTextureAnimator) {
                NpcAnimEntry* subModelAnimTable = mSubModelAnimTable;
                if (!subModelAnimTable) subModelAnimTable = mAnimTable;
                s8 textureAnim = subModelAnimTable[anim].mTextureAnim;
                if (textureAnim == -1) {
                    if (mIsTextureAnimOn) {
                        s32 eyeMaterial = mEyeMaterial;
                        if (eyeMaterial != 0xFFFF) mModel->resetMaterial(eyeMaterial);
                        s32 mouthMaterial = mMouthMaterial;
                        if (mouthMaterial != 0xFFFF) mModel->resetMaterial(mouthMaterial);
                    }
                    mIsTextureAnimOn = false;
                } else {
                    mIsTextureAnimOn = true;
                    AnimRequest animRequest2(textureAnim, v, false);
                    mTextureAnimator->play(&animRequest2);
                    mTextureAnimator->mTracks->mSpeed = 1.0f;
                }
            }
            if (mSubModelAnimator) {
                NpcAnimEntry* subModelAnimTable2 = mSubModelAnimTable;
                if (subModelAnimTable2) {
                    s8 subModelAnim = subModelAnimTable2[anim].mSubModelAnim;
                    if (subModelAnim != -1) {
                        mIsSubModelAnimOn = true;
                        AnimRequest animRequest3(subModelAnim, v, false);
                        mSubModelAnimator->play(&animRequest3);
                        mSubModelAnimator->mTracks->mSpeed = 1.0f;
                        return;
                    }
                    mIsSubModelAnimOn = false;
                }
            }
        } else {
            if (mIsTextureAnimOn) {
                s32 eyeMaterial2 = mEyeMaterial;
                if (eyeMaterial2 != 0xFFFF) mModel->resetMaterial(eyeMaterial2);
                s32 mouthMaterial2 = mMouthMaterial;
                if (mouthMaterial2 != 0xFFFF) mModel->resetMaterial(mouthMaterial2);
            }
            mIsTextureAnimOn = false;
            mIsSubModelAnimOn = false;
        }
    }
}

// A sage who was just rescued starts hidden, with the player turned to the place.
void NpcBase::initSage()
{
    if (((ActorParam*)&mParamProfile)->isAppearFlagOn() && !isFlagOn(0)) {
        hide();
        s32 v5 = mAngle + (s32)(s32)0x80000000;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) sPlayerMgr2->setPosition(Actor::getPlayerPosition(), v5);
    } else if (((ActorParam*)&mParamProfile)->isAppearFlagOn()) {
        mFlags |= 2;
    }
}

void NpcBase::endSagePose()
{

}

bool NpcBase::areAllSagesRescued()
{
    bool v3;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        s32 i = 0;
        s32 v = i;
        for (;;) {
            s32 sSageActorIds2 = sSageActorIds[v];
            ActorBase** p = sActorMgr2->findNextActor(sSageActorIds2, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != p) {
                ActorBase* p2 = *p;
                if (p2) {
                    v3 = ((ActorParam*)&p2->mParamProfile)->isAppearFlagOn();
                    if (!v3) return v3;
                }
                p = sActorMgr2->findNextActor(sSageActorIds2, &p[1]);
            }
            i++;
            if (i >= 7) break;
            v = (u32)i >= 7 ? 0 : i;
        }
    }
    v3 = true;
    return v3;
}

void NpcBase::startRailWalk(u8 rail, u8 isReversed)
{
    f32 x;
    NpcMoveState moveState = mMoveState;
    if (moveState != cNpcMoveState_AtRailEnd || mWalkedRail != rail || (s8)mIsWalkReversed != isReversed) {
        u8 bodyState = mBodyState;
        mWalkedRail = rail;
        NpcMoveState v = (NpcMoveState)bodyState;
        s32 v2 = 3;
        mViewDistanceSq = -1.0f;
        if (v == v2) {
            v = moveState;
            v2 = 0;
        }
        mIsWalkReversed = isReversed;
        if (v == v2) {
            sCollisionMgr->removeBody(mBody);
            sCollisionMgr->addBody(mBody, 3);
        }
        mSpeed = 0.0f;
        if (mAnim != mRunAnim) playAnim(mWalkAnim, -1);
        mRailWalker.start(this, rail, isReversed, mAnim == mRunAnim ? mRunSpeed : mWalkSpeed, true);
        mRailWalker.mSlowsInTurns = 1 & ~((u32)mNpcFlags >> 0xD);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mMoveState = cNpcMoveState_OnRail;
    }
}

void NpcBase::onEnterWait()
{

}

void NpcBase::initRail(ActorParam* param)
{
    void* ptrs;
    s32 v5;
    s32 rails = param->mRails[0];
    if (rails >= 0) {
        MapMgr* sMapMgr2 = sMapMgr;
        if ((sMapMgr2->hasRails() ^ 1) == 0) {
            sead::PtrArrayImpl* rails2 = sMapMgr2->getRails();
            if ((u32)rails2->mPtrNum > (u32)rails) {
                ptrs = rails2->mPtrs[rails];
                goto L13;
            }
        }
        ptrs = NULL;
    L13:;
        mRail = (Rail*)ptrs;
        if (ptrs) {
            mRailPoint = 1;
            s32 v = field<s32>(ptrs, 0x28);
            if (v != 0 && field<s32>(ptrs, 0x20) != 0) {
                s32 v2 = field<s32>(v, 0x0);
                if (v2 != 0) {
                    s32 v3 = field<s32>(v2, 0x44);
                    s32 v4 = field<s32>(v2, 0x48);
                    if (v3 != 0) {
                        if (v3 == 1) {
                            if (mRunAnim < 4) goto L2F;
                            v5 = 2;
                        } else {
                            if (v3 != 2) goto L32;
                            v5 = 3;
                        }
                        mMoveKind = (NpcMoveKind)v5;
                        goto L32;
                    }
                L2F:;
                    mMoveKind = cNpcMoveKind_Walk;
                L32:;
                    if (v4 == 0) mWaitsBeforeWalk = true;
                    copy<3>(&mPrevPosition, (void*)(v2 + 0x18));
                    f32 x = field<f32>(v2, 0x18);
                    f32 x2 = field<f32>(v2, 0x1C);
                    mPosition.z = field<f32>(v2, 0x20);
                    mPosition.x = x;
                    mPosition.y = x2;
                }
            }
        }
    }
}

void NpcBase::advanceSageRoomCamera()
{
    s32 sageCameraHandle = mSageCameraHandle;
    if (sageCameraHandle == 0) return;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        Actor* actor = sActorMgr2->mTable.findById(sageCameraHandle);
        if (actor) ((TagSageRoomCameraMgr*)actor)->advance();
    }
}

void placeActorFacing(Actor* actor, sead::Vector3f* target, sead::Matrix34f* matrix)
{
    sead::Vector3f vector;
    f32 x;
    actor->mPosition.x = matrix->m[0][3];
    actor->mPosition.y = matrix->m[1][3];
    actor->mPosition.z = matrix->m[2][3];
    vector.setSub(*target, actor->mPosition);
    actor->mAngle = getAngle(vector.x, vector.z);
}

// When a named animation is at its end, plays the one after it, or the talk animation.
void NpcBase::playNextAnim()
{
    if (!mIsTurning && (mNpcFlags & 0x8000) == 0 && (mNextAnim != -1 || mFollowingAnim != -1) && isAnimEnd()) {
        s16 followingAnim = mFollowingAnim;
        if (followingAnim != -1) {
            if (mNextAnim == -1) {
                mFollowingAnim = -1;
                mFollowingTextureAnim = -1;
                mFollowingSubModelAnim = -1;
            } else {
                if (changeAnim(followingAnim)) {
                    playTextureAnim(mFollowingTextureAnim);
                    playSubModelAnim(mFollowingSubModelAnim);
                }
                if (mFollowingAnim != -1) goto L30;
            }
        }
        playAnim(mTalkAnim, -1);
    L30:;
        if (mNextAnim != -1) {
            mNextAnim = -1;
            mNextTextureAnim = -1;
            mNextSubModelAnim = -1;
        }
    }
}

void NpcBase::disableCollision()
{
    if (&mInteractCollider) mInteractCollider.mIsEnabled = false;
    CollisionBody* body = mBody;
    if (body) body->mIsEnabled = false;
}

void NpcBase::requestTalk()
{
    mIsTalkRequested = true;
}

void NpcBase::setShapeRadius(CollisionShape* shape, f32 radius)
{
    if (shape) {
        CollisionShapeType type = shape->mType;
        if (type == cCollisionShapeType_Sphere) {
            field<f32>(shape, 0x58) = radius;
        } else if (type == cCollisionShapeType_Cylinder) {
            f32 x = radius * 2.0f;
            field<f32>(shape, 0x58) = x;
            field<f32>(shape, 0x60) = x;
        }
    }
}

void NpcBase::updateShadow(s32 isForced)
{
    sead::Matrix33f matrix;
    Shadow* shadow = mShadow;
    if (shadow) {
        if (mRootFollowState == 2) {
            shadow->setPosition(&mRootPosition);
        } else {
            shadow->followActor();
        }
        shadow = (Shadow*)&mShadow->mScale;
        if (flt((s32)shadow->mActor) != shadow->mOffset.y) {
            s32 angle = mAngle;
            if (mShadowAngle != angle || isForced != 0) {
                makeRotationXYZ(&matrix, 0, angle, 0);
                mShadow->setRotation(&matrix);
            }
            shadow = (Shadow*)mAngle;
            mShadowAngle = (s32)shadow;
        }
    }
}

void NpcBase::createAnimators(u8 tableSize, s32 extraNum, NpcAnimEntry* table)
{
    ModelResource* modelResources = unk798;
    if (!modelResources) {
        modelResources = mProfile->mModelResources[0];
        unk798 = modelResources;
    }
    s32 ptrNum = modelResources->mAnims.mPtrNum;
    s32 i = 0;
    s32 v = i;
    s32 v2 = i;
    if (ptrNum > 0) {
        do {
            ModelResource* modelResource = unk798;
            if ((u32)modelResource->mAnims.mPtrNum > (u32)v2) {
                void* ptrs = modelResource->mAnims.mPtrs[v2];
                if (ptrs) {
                    u8 v3 = field<u8>(field<s32>(ptrs, 0x0), 0x5);
                    if (v3 == 0) {
                        v++;
                    } else if (v3 == 1) {
                        i++;
                    }
                }
            }
            v2++;
        } while (v2 < ptrNum);
    }
    Animator* extraAnimator = mExtraAnimator;
    if (extraAnimator) {
        i -= extraAnimator->mResourceNum;
        if (i <= 0) i = 0;
    }
    if (!mSubModelAnimTable) mAnimTable = table;
    createAnimators(ptrNum, v, i, tableSize, extraNum);
}

void NpcBase::initBody()
{
    sead::Vector3f vector2;
    sead::Matrix33f matrix;
    sead::Vector3f vector;
    s32 b24;
    f32 x;
    CollisionShape* bodyShape = mBodyShape;
    if (bodyShape) {
        CollisionShapeType type = bodyShape->mType;
        if (type == cCollisionShapeType_Sphere) {
            mBodyOffset.y = field<f32>(bodyShape, 0x58);
        } else if (type == cCollisionShapeType_Cylinder) {
            makeRotationXY(&matrix, 0, mAngle);
            vector.setMul(sead::Vector3f::ey, getShapeHalfSize(0, 1));
            vector2 = vector;
            transformVector(&bodyShape->mPosition, &matrix, &vector2);
            mBodyOffset.y = bodyShape->mPosition.y;
            bodyShape->mPosition.setAdd(bodyShape->mPosition, mPosition);
        }
        f32 x16 = mPosition.y + mBodyOffset.y;
        sead::Vector3f* vector3f = &mBodyShape->mPosition;
        f32 z = mPosition.z;
        vector3f->x = mPosition.x;
        vector3f->y = x16;
        vector3f->z = z;
        field<u16>(&vector2, 0x0) = 0x245;
        mBodyShape->mAttribute = 0x245;
        mBodyShape->update();
    }
    mBody->mShape = mBodyShape;
    b24 = mId;
    mBody->setOwner(&b24);
    mBody->mRoom = (u16)mRoom;
}

void NpcBase::registerMovingBody()
{
    CollisionBody* body;
    s32 v;
    u8 bodyState = mBodyState;
    CollisionMgr* sCollisionMgr2 = sCollisionMgr;
    if (bodyState == 0) {
        body = mBody;
        v = 3;
    } else {
        if (bodyState != 3) goto L11;
        sCollisionMgr2->removeBody(mBody);
        body = mBody;
        sCollisionMgr2 = sCollisionMgr;
        v = 3;
    }
    sCollisionMgr2->addBody(body, v);
L11:;
    mBodyState = 1;
}

void NpcBase::startAllSagePoses(s32 a0)
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        s32 i = 0;
        s32 v = i;
        for (;;) {
            s32 sSageActorIds2 = sSageActorIds[v];
            ActorBase** p = sActorMgr2->findNextActor(sSageActorIds2, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != p) {
                ActorBase* p2 = *p;
                if (p2) vcall<void>(p2, 0x9C, a0);
                p = sActorMgr2->findNextActor(sSageActorIds2, &p[1]);
            }
            i++;
            if (i >= 7) break;
            v = (u32)i >= 7 ? 0 : i;
        }
    }
}

void func_004BDFF8()
{

}

void NpcBase::initAnim(u8 tableSize, s32 a2, const sead::SafeString& a3, NpcAnimEntry* table)
{
    createAnimators(tableSize, 0, table);
    startAnim(0);
}

void NpcBase::startAnim(s32 needsBuffers)
{
    if (needsBuffers != 0) {
        mAnimator->createBuffers(-1, -1, NULL);
        Animator* textureAnimator = mTextureAnimator;
        if (textureAnimator) textureAnimator->createBuffers(-1, -1, NULL);
    }
    mEyeMaterial = mModel->findMaterial("eye");
    mMouthMaterial = mModel->findMaterial("mouth");
    playAnim(0, 0);
    mAnimator->apply(mModel, 0);
    mAnimator->mTracks->mSpeed = 1.0f;
    Animator* textureAnimator2 = mTextureAnimator;
    if (textureAnimator2 && mIsTextureAnimOn) {
        textureAnimator2->apply(mModel, 0);
        mTextureAnimator->mTracks->mSpeed = 1.0f;
    }
    Animator* subModelAnimator = mSubModelAnimator;
    if (subModelAnimator) {
        if (!mIsSubModelAnimOn) {
            AnimRequest animRequest(0, 0, false);
            mSubModelAnimator->play(&animRequest);
            mSubModelAnimator->mTracks->mSpeed = 0.0f;
            return;
        }
        subModelAnimator->apply(mSubModel, 0);
        mSubModelAnimator->mTracks->mSpeed = 1.0f;
    }
}

// The angle that the character turns back to after a talk.
s32 NpcBase::getHomeAngle()
{
    return mStartAngleY;
}

void NpcBase::createAnimators(s32 resourceNum, s32 animNum, u16 textureAnimNum, u8 tableSize, s32 extraNum)
{
    s32 string[2];
    s32 b70[4];
    s32 b60[2];
    s32 b58[9];
    s32 v20;
    void* p3;
    s32 v22;
    Animator* animator;
    s32 m;
    NpcAnimEntry* animTable2;
    NpcAnimEntry* subModelAnimTable2;
    s8 textureAnim;
    s32 v37;
    s32 v41;
    s32 v43;
    mAnimator = createAnimator(animNum + extraNum, true);
    if (textureAnimNum > 0) mTextureAnimator = createAnimator(textureAnimNum, false);
    mAnimTableSize = tableSize;
    s32 v3 = animNum + extraNum - 1;
    mAnimNum = animNum + extraNum;
    s32 v4 = textureAnimNum - 1;
    new ((void*)((s32)b70 + 8)) sead::SafeString(NULL);
    if (resourceNum > 0) {
        do {
            s32 v5 = field<s32>(b70, 0xC);
            ModelResource* modelResource = unk798;
            if ((u32)modelResource->mAnims.mPtrNum > (u32)v5) {
                void* ptrs = modelResource->mAnims.mPtrs[v5];
                if (ptrs) {
                    s32 v6 = field<s32>(ptrs, 0x0);
                    if (v6 != 0) {
                        u8 v7 = field<u8>(v6, 0x5);
                        if (v7 == 0) {
                            s32 i = 0;
                            NpcAnimEntry* animTable = mAnimTable;
                            NpcAnimEntry* subModelAnimTable = mSubModelAnimTable;
                            if (tableSize > 0) {
                                for (;;) {
                                    if (subModelAnimTable) {
                                        s32 v8 = field<s32>(v6, 0x0);
                                        field<s32>(b60, 0x0) = field<s32>(b70, 0x8);
                                        field<s32>(b60, 0x4) = v8;
                                        field<s32>(b58, 0x18) = (s32)b60;
                                        vcall<void>(subModelAnimTable, 0x8);
                                        const char* p = subModelAnimTable->mName.cstr();
                                        ((void (*)(s32))field<s32>(field<s32>(b60, 0x0), 0x8))(field<s32>(b58, 0x18));
                                        if ((u32)(s32)p == (u32)field<s32>(b60, 0x4)) goto L8E;
                                        s32 v13 = field<s32>(b60, 0x4);
                                        const char* stringTop = subModelAnimTable->mName.mStringTop;
                                        for (s32 j = 0; j <= 0x40000; j++) {
                                            s32 stringTop2 = (s8)stringTop[j];
                                            if (stringTop2 != field<s8>(v13, j)) break;
                                            if (stringTop2 == 0) goto L8E;
                                        }
                                    }
                                    if (animTable) {
                                        s32 v14 = field<s32>(v6, 0x0);
                                        field<s32>(b58, 0x0) = field<s32>(b70, 0x8);
                                        field<s32>(b58, 0x4) = v14;
                                        field<s32>(b58, 0x18) = (s32)b58;
                                        vcall<void>(animTable, 0x8);
                                        const char* p2 = animTable->mName.cstr();
                                        ((void (*)(s32))field<s32>(field<s32>(b58, 0x0), 0x8))(field<s32>(b58, 0x18));
                                        if ((u32)(s32)p2 == (u32)field<s32>(b58, 0x4)) goto L8E;
                                        s32 v19 = field<s32>(b58, 0x4);
                                        const char* stringTop3 = animTable->mName.mStringTop;
                                        for (s32 k = 0; k <= 0x40000; k++) {
                                            s32 stringTop32 = (s8)stringTop3[k];
                                            if (stringTop32 != field<s8>(v19, k)) break;
                                            if (stringTop32 == 0) goto L8E;
                                        }
                                    }
                                    v20 = 0;
                                    goto L87;
                                L8E:;
                                    v20 = 1;
                                L87:;
                                    if (v20 != 0) break;
                                    if (subModelAnimTable) {
                                        subModelAnimTable = (NpcAnimEntry*)((u8*)subModelAnimTable + 0xC);
                                    } else if (animTable) {
                                        animTable = (NpcAnimEntry*)((u8*)animTable + 0xC);
                                    }
                                    i++;
                                    if (i >= tableSize) goto L98;
                                }
                                p3 = ptrs;
                                v22 = i;
                                animator = mAnimator;
                                goto L104;
                            }
                        L98:;
                            mAnimator->setResource(v3, (AnimData*)ptrs);
                            v3--;
                            goto L12D;
                        }
                        if (v7 != 1 || !mTextureAnimator) goto L12D;
                        m = 0;
                        animTable2 = mAnimTable;
                        subModelAnimTable2 = mSubModelAnimTable;
                        if (tableSize > 0) {
                            for (;;) {
                                if (subModelAnimTable2) {
                                    textureAnim = subModelAnimTable2->mTextureAnim;
                                } else {
                                    if (!animTable2) goto L111;
                                    textureAnim = animTable2->mTextureAnim;
                                }
                                if (textureAnim != -1) {
                                    field<s32>(b58, 0x14) = 0;
                                    if (subModelAnimTable2) {
                                        s32 v23 = field<s32>(v6, 0x0);
                                        s32 v24 = field<s32>(b70, 0x8);
                                        field<s32>(b58, 0x1C) = (s32)b58;
                                        field<s32>(b58, 0x0) = v24;
                                        field<s32>(b58, 0x4) = v23;
                                        vcall<void>(subModelAnimTable2, 0x8);
                                        const char* p4 = subModelAnimTable2->mName.cstr();
                                        ((void (*)(s32))field<s32>(field<s32>(b58, 0x0), 0x8))(field<s32>(b58, 0x1C));
                                        if ((u32)(s32)p4 == (u32)field<s32>(b58, 0x4)) goto L10A;
                                        s32 v29 = field<s32>(b58, 0x4);
                                        const char* stringTop4 = subModelAnimTable2->mName.mStringTop;
                                        for (s32 n = 0; n <= 0x40000; n++) {
                                            s32 stringTop42 = (s8)stringTop4[n];
                                            if (stringTop42 != field<s8>(v29, n)) break;
                                            if (stringTop42 == 0) goto L10A;
                                        }
                                    }
                                    if (animTable2) {
                                        s32 v30 = field<s32>(v6, 0x0);
                                        field<s32>(b60, 0x0) = field<s32>(b70, 0x8);
                                        field<s32>(b60, 0x4) = v30;
                                        field<s32>(b58, 0x1C) = (s32)b60;
                                        field<s32>(b58, 0x14) = 1;
                                        vcall<void>(animTable2, 0x8);
                                        const char* p5 = animTable2->mName.cstr();
                                        ((void (*)(s32))field<s32>(field<s32>(b60, 0x0), 0x8))(field<s32>(b58, 0x1C));
                                        s32 v35 = field<s32>(b60, 0x4);
                                        if ((u32)(s32)p5 == (u32)v35) goto L10A;
                                        const char* stringTop5 = animTable2->mName.mStringTop;
                                        for (s32 v36 = 0; v36 <= 0x40000; v36++) {
                                            s32 stringTop52 = (s8)stringTop5[v36];
                                            if (stringTop52 != field<s8>(v35, v36)) break;
                                            if (stringTop52 == 0) goto L10A;
                                        }
                                    }
                                    v37 = 0;
                                    goto LFE;
                                L10A:;
                                    v37 = 1;
                                LFE:;
                                    if (v37 != 0) break;
                                }
                                if (subModelAnimTable2) {
                                    subModelAnimTable2 = (NpcAnimEntry*)((u8*)subModelAnimTable2 + 0xC);
                                } else if (animTable2) {
                                    animTable2 = (NpcAnimEntry*)((u8*)animTable2 + 0xC);
                                }
                            L111:;
                                m++;
                                if (m >= tableSize) goto L114;
                            }
                            p3 = ptrs;
                            v22 = textureAnim;
                            animator = mTextureAnimator;
                            goto L104;
                        }
                    L114:;
                        if (mExtraAnimator) {
                            s32 v39 = field<s32>(v6, 0x0);
                            field<s32>(b70, 0x0) = field<s32>(b70, 0x8);
                            field<s32>(b70, 0x4) = v39;
                            if (mExtraAnimator->findAnim(*(sead::SafeString*)b70, 0) != -1) {
                                v41 = 0;
                                goto L123;
                            }
                        }
                        v41 = 1;
                    L123:;
                        if (v41 == 0) goto L12D;
                        mTextureAnimator->setResource(v4, (AnimData*)ptrs);
                        v4--;
                        goto L12D;
                    L104:;
                        animator->setResource(v22, (AnimData*)p3);
                    }
                }
            }
        L12D:;
            v43 = field<s32>(b70, 0xC) + 1;
            field<s32>(b70, 0xC) = v43;
        } while (v43 < resourceNum);
    }
    if (extraNum == 0) {
        mAnimator->createBuffers(-1, -1, NULL);
        Animator* textureAnimator = mTextureAnimator;
        if (textureAnimator) textureAnimator->createBuffers(-1, -1, NULL);
    }
    field<s32>(((sead::SafeString*)string), 0x0) = field<s32>(b70, 0x8);
    ((sead::SafeString*)string)->mStringTop = "step";
    if (mAnimator->findAnim((*(sead::SafeString*)string), 0) == -1) mNpcFlags |= 16;
}

// Turns head and spine back to the front step by step.
void NpcBase::resetLook()
{
    f32 x11;
    if (mHeadYaw != 0 || mSpineYaw != 0) {
        chaseRate(&mHeadYaw, 0, 0x16C16C1, 0x7FFFFFFF, 0.02f);
        chaseRate(&mSpineYaw, 0, 0x16C16C1, 0x7FFFFFFF, 0.01f);
        s32 spineJoint = mSpineJoint;
        if (spineJoint != -1) {
            if (mHeadJoint != spineJoint) {
                if ((mNpcFlags & 0x400) == 0) mLookCallback.mSpineYaw = mSpineYaw;
            } else {
                mLookCallback.mHeadPitch = 0;
                mLookCallback.mHeadYaw = mSpineYaw;
            }
        }
    }
    chaseRate(&mHeadPitch, calcCameraPitch(), 0xB60B60, 0x7FFFFFFF, 0.02f);
    if (mHeadJoint != -1) {
        mLookCallback.mHeadPitch = mHeadPitch;
        mLookCallback.mHeadYaw = mHeadYaw;
    }
    f32 headTurnRate = mHeadTurnRate;
    if (headTurnRate != 0.0f) {
        if (-headTurnRate > 0.075f) {
            x11 = headTurnRate + 0.075f;
        } else {
            if (!(-headTurnRate < -0.075f)) {
                mHeadTurnRate = 0.0f;
                return;
            }
            x11 = headTurnRate - 0.075f;
        }
        mHeadTurnRate = x11;
    }
}

void NpcBase::updateSubModel(s32 keepsAnim)
{
    if (mSubModel) {
        Animator* subModelAnimator = mSubModelAnimator;
        if (subModelAnimator && mIsSubModelAnimOn && keepsAnim == 0) {
            subModelAnimator->update();
            mSubModelAnimator->apply(mSubModel, 0);
        }
        attachModel(mSubModel, mSubModelJoint);
        unk912 = 2;
    }
}

// The talk actions of a sage in the Chamber of Sages: 0 appears from the crystal, 1 the Triforce appears once all seven are there, 2 all pose.
bool NpcBase::updateSageTalkAction(s32 action)
{
    sead::Vector3f vector;
    ActorBase* p42;
    ActorBase* p52;
    s32 v11;
    ActorBase* p62;
    f32 x;
    s32 v;
    ActorBase* p2;
    ActorBase* p32;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        s32 v2 = 1;
        ActorTable* actorTable = &sActorMgr->mTable;
        if (action == 0) {
            u16 talkActionStep = mTalkActionStep;
            if (talkActionStep != 0) {
                if (talkActionStep == 1) {
                    v11 = 2;
                } else {
                    if (talkActionStep == 2) {
                        Actor* actor = actorTable->findById(mCrystalHandle);
                        if (actor) ((ObjCrystal*)actor)->appear(&mPosition, &mAngle);
                        Actor* actor2 = actorTable->findById(mSagesPlaceStepHandle);
                        if (actor2) func_00336A60((S_00336A60*)actor2, getActorId());
                    } else if (talkActionStep == 3) {
                        Actor* actor3 = actorTable->findById(mCrystalHandle);
                        if (!actor3 || !((ObjCrystal*)actor3)->isAppearEnd()) goto L1D6;
                        s32 sageCameraHandle = mSageCameraHandle;
                        if (sageCameraHandle != 0) {
                            ActorMgr* sActorMgr6 = sActorMgr;
                            if (sActorMgr6) {
                                Actor* actor4 = sActorMgr6->mTable.findById(sageCameraHandle);
                                if (actor4) ((TagSageRoomCameraMgr*)actor4)->advance();
                            }
                        }
                        show(false);
                        mSageTimer = 0x3C;
                        mSageAlpha = 0.0f;
                        mModel->mAlpha = 0.0f;
                    } else if (talkActionStep == 4) {
                        f32 sageAlpha = mSageAlpha;
                        f32 x42 = 1.0f - sageAlpha;
                        if (!(x42 > 0.067f)) {
                            if (!(x42 < -0.067f)) {
                                mSageAlpha = 1.0f;
                            } else {
                                v2 = 0;
                                mSageAlpha = sageAlpha - 0.067f;
                            }
                        } else {
                            v2 = 0;
                            mSageAlpha = sageAlpha + 0.067f;
                        }
                        mModel->mAlpha = mSageAlpha;
                        if (v2 == 0) goto L1D6;
                    } else {
                        if (talkActionStep != 5) {
                            if (talkActionStep != 6 || !sPlayerMgr->hasReachedTarget()) goto L1D6;
                            goto L204;
                        }
                        u16 sageTimer = mSageTimer;
                        if (sageTimer != 0) {
                            mSageTimer = sageTimer - 1;
                            goto L1D6;
                        }
                        for (s32 i = 0; i < 7; i++) {
                            ActorMgr* sActorMgr7 = sActorMgr;
                            s32 sSageActorIds2 = sSageActorIds[i];
                            if (sActorMgr7) {
                                ActorBase** p6 = sActorMgr7->findNextActor(sSageActorIds2, sActorMgr7->mTable.mActors);
                                if (sActorMgr7->mTable.mEnd != p6) {
                                    for (;;) {
                                        p62 = *p6;
                                        if (p62) break;
                                        p6 = sActorMgr7->findNextActor(sSageActorIds2, &p6[1]);
                                        if (sActorMgr7->mTable.mEnd == p6) goto L12B;
                                    }
                                    bool v22 = ((ActorParam*)&p62->mParamProfile)->isAppearFlagOn();
                                    if (v22) mRescuedSageNum++;
                                }
                            }
                        L12B:;
                        }
                        if (mRescuedSageNum >= 7) {
                            sSoundMgr->prepareBgm((const char*)data_0070D980);
                            goto L204;
                        }
                        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                        f32 x55 = playerPosition->x;
                        f32 y = playerPosition->y;
                        vector.z = playerPosition->z;
                        vector.x = x55;
                        vector.y = y;
                        s32 v26 = mAngle + (s32)(s32)0x80000000;
                        moveByAngle(&vector, v26, 2.5f);
                        sPlayerMgr->startWalkToTarget(&vector, v26);
                    }
                    v11 = mTalkActionStep + 1;
                }
                mTalkActionStep = v11;
                goto L1D6;
            }
            if (mCrystalHandle == 0) {
                ActorBase** p = sActorMgr2->findNextActor(cActorId_ObjCrystal, actorTable->mActors);
                if (sActorMgr2->mTable.mEnd != p) {
                    for (;;) {
                        p2 = *p;
                        if (p2) break;
                        p = sActorMgr2->findNextActor(cActorId_ObjCrystal, &p[1]);
                        if (sActorMgr2->mTable.mEnd == p) goto L46;
                    }
                    mCrystalHandle = p2->mId;
                }
            }
        L46:;
            if (mSagesPlaceStepHandle == 0) {
                ActorMgr* sActorMgr3 = sActorMgr;
                if (sActorMgr3) {
                    ActorBase** p3 = sActorMgr3->findNextActor(cActorId_MojSagesPlaceStep, sActorMgr3->mTable.mActors);
                    if (sActorMgr3->mTable.mEnd != p3) {
                        for (;;) {
                            p32 = *p3;
                            if (p32) break;
                            p3 = sActorMgr3->findNextActor(cActorId_MojSagesPlaceStep, &p3[1]);
                            if (sActorMgr3->mTable.mEnd == p3) goto L64;
                        }
                        mSagesPlaceStepHandle = p32->mId;
                    }
                }
            }
        L64:;
            if (mSageCameraHandle == 0) {
                ActorMgr* sActorMgr4 = sActorMgr;
                if (sActorMgr4) {
                    ActorBase** p4 = sActorMgr4->findNextActor(cActorId_TagSageRoomCameraMgr, sActorMgr4->mTable.mActors);
                    if (sActorMgr4->mTable.mEnd != p4) {
                        for (;;) {
                            p42 = *p4;
                            if (p42) break;
                            p4 = sActorMgr4->findNextActor(cActorId_TagSageRoomCameraMgr, &p4[1]);
                            if (sActorMgr4->mTable.mEnd == p4) goto L82;
                        }
                        mSageCameraHandle = p42->mId;
                    }
                }
            }
        L82:;
            if (mTriForceHandle == 0) {
                ActorMgr* sActorMgr5 = sActorMgr;
                if (sActorMgr5) {
                    ActorBase** p5 = sActorMgr5->findNextActor(cActorId_ObjTriForceBrave, sActorMgr5->mTable.mActors);
                    if (sActorMgr5->mTable.mEnd != p5) {
                        for (;;) {
                            p52 = *p5;
                            if (p52) break;
                            p5 = sActorMgr5->findNextActor(cActorId_ObjTriForceBrave, &p5[1]);
                            if (sActorMgr5->mTable.mEnd == p5) goto LA5;
                        }
                        mTriForceHandle = p52->mId;
                        field<s32>(p52, 0x3E8) = mAngle;
                        field<s32>(p52, 0x4C0) = mId;
                    }
                }
            }
        } else if (action == 1) {
            u16 talkActionStep2 = mTalkActionStep;
            if (talkActionStep2 != 0) {
                if (talkActionStep2 != 1) goto L1D6;
                Actor* actor7 = actorTable->findById(mTriForceHandle);
                if (!actor7 || !((ObjTriForceBrave*)actor7)->isAppearEnd()) goto L1D6;
                s32 sageCameraHandle3 = mSageCameraHandle;
                if (sageCameraHandle3 == 0) goto L204;
                ActorMgr* sActorMgr9 = sActorMgr;
                if (!sActorMgr9) goto L204;
                Actor* actor8 = sActorMgr9->mTable.findById(sageCameraHandle3);
                if (!actor8) goto L204;
                ((TagSageRoomCameraMgr*)actor8)->advance();
                goto L204;
            }
            s32 j = 0;
            s32 v31 = j;
            for (;;) {
                s32 sSageActorIds3 = sSageActorIds[v31];
                ActorBase** p7 = sActorMgr2->findNextActor(sSageActorIds3, sActorMgr2->mTable.mActors);
                while (sActorMgr2->mTable.mEnd != p7) {
                    ActorBase* p72 = *p7;
                    if (p72 && !((ActorParam*)&p72->mParamProfile)->isAppearFlagOn()) goto L204;
                    p7 = sActorMgr2->findNextActor(sSageActorIds3, &p7[1]);
                }
                j++;
                if (7 <= j) break;
                v31 = (u32)j >= 7 ? 0 : j;
            }
            Actor* actor5 = sActorMgr2->mTable.findById(mTriForceHandle);
            if (actor5) ((ObjTriForceBrave*)actor5)->appear(mAngle);
            sSoundMgr->prepareBgm_004EA120((const char*)data_0070D984);
            s32 sageCameraHandle2 = mSageCameraHandle;
            if (sageCameraHandle2 != 0) {
                ActorMgr* sActorMgr8 = sActorMgr;
                if (sActorMgr8) {
                    Actor* actor6 = sActorMgr8->mTable.findById(sageCameraHandle2);
                    if (actor6) ((TagSageRoomCameraMgr*)actor6)->advance();
                }
            }
        } else {
            if (action != 2) goto L204;
            if (mTalkActionStep != 0) {
                if (mAnim == mFollowingAnim) goto L204;
                goto L1D6;
            }
            s32 k = 0;
            s32 v42 = k;
            for (;;) {
                s32 sSageActorIds4 = sSageActorIds[v42];
                ActorBase** p8 = sActorMgr2->findNextActor(sSageActorIds4, sActorMgr2->mTable.mActors);
                while (sActorMgr2->mTable.mEnd != p8) {
                    ActorBase* p82 = *p8;
                    if (p82) vcall<void>(p82, 0x9C, 1);
                    p8 = sActorMgr2->findNextActor(sSageActorIds4, &p8[1]);
                }
                k++;
                if (k >= 7) break;
                v42 = (u32)k >= 7 ? 0 : k;
            }
        }
    LA5:;
        mTalkActionStep++;
    L1D6:;
        v = 0;
        return v;
    L204:;
        mTalkActionStep = 0;
        return true;
    }
    v = 1;
    return v;
}

// Puts this character's own wait and talk animations in place of numbers 0 and 1.
void NpcBase::replaceAnim(s16* anim, s16* textureAnim, s16* subModelAnim)
{
    NpcAnimEntry* subModelAnimTable2;
    u8 talkAnim;
    s16 anim2 = *anim;
    if (anim2 == 1) {
        talkAnim = mTalkAnim;
        if (talkAnim == 1) return;
        *anim = talkAnim;
        if (mTextureAnimator) {
            NpcAnimEntry* subModelAnimTable = mSubModelAnimTable;
            s32 v = talkAnim * 3;
            if (!subModelAnimTable) subModelAnimTable = mAnimTable;
            *textureAnim = field<s8>(subModelAnimTable, v * 4 + 0x8);
        }
        if (!mSubModelAnimator) return;
        subModelAnimTable2 = mSubModelAnimTable;
        if (!subModelAnimTable2) return;
    } else {
        if (anim2 != 0) return;
        talkAnim = mWaitAnim;
        if (talkAnim == 0) return;
        *anim = talkAnim;
        if (mTextureAnimator) {
            NpcAnimEntry* subModelAnimTable3 = mSubModelAnimTable;
            s32 v2 = talkAnim * 3;
            if (!subModelAnimTable3) subModelAnimTable3 = mAnimTable;
            *textureAnim = field<s8>(subModelAnimTable3, v2 * 4 + 0x8);
        }
        if (!mSubModelAnimator) return;
        subModelAnimTable2 = mSubModelAnimTable;
        if (!subModelAnimTable2) return;
    }
    *subModelAnim = subModelAnimTable2[talkAnim].mSubModelAnim;
}

void NpcBase::updateLook()
{
    sead::Vector3f vector3;
    s32 b1064;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    f32 y;
    f32 z;
    s32 npcFlags = mNpcFlags;
    if ((npcFlags & 4) == 0) {
        if (!mUsesLookDirection) {
            s32 v = 0;
            s32 v2 = v;
            if ((npcFlags & 2) == 0) {
                if (!mIsTalking) {
                    if ((npcFlags & 1) == 0) goto LB0;
                    f32 lookDistance = mLookDistance;
                    if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, lookDistance, 5.5f)) goto LB0;
                    u8 idleAnim = mIdleAnim;
                    if (idleAnim != 0xFF && mAnim == idleAnim) goto LB0;
                } else {
                    s32 talkTargetHandle = mTalkTargetHandle;
                    if (talkTargetHandle == 0 && mMoveState == cNpcMoveState_OnRail) {
                        if (isInView(&mLookTarget, 0x71C71C71, mAngle, mLookDistance, 2.0f)) goto LB0;
                        mLookTimer = 0;
                        goto LB0;
                    }
                    if (talkTargetHandle == mId) goto LB0;
                }
                if (!mIsTalking) {
                    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                    mLookTarget.x = playerPosition->x;
                    mLookTarget.y = playerPosition->y;
                    mLookTarget.z = playerPosition->z;
                    mLookTarget.y += 1.0f;
                }
                unk87C = mLookTarget;
                y = mPosition.y;
                z = mPosition.z;
                vector2.x = mPosition.x;
                vector2.y = y;
                vector2.z = z;
                vector2.y = y + mHeadHeight;
                vector.setSub(unk87C, vector2);
                v = 1;
                vector.y *= 0.5f;
                if (mIsTalking) {
                    v2 = 1;
                    mLookTimer = 0x3C;
                } else {
                    s32 angle = getAngle(vector.x, vector.z);
                    b1064 = angle - mAngle;
                    s32 v5 = absAngle(&b1064);
                    if ((u32)mLookAngle > (u32)v5) {
                        v2 = 1;
                        f32 x13 = mPrevLookTarget.x - mLookTarget.x;
                        f32 x14 = mPrevLookTarget.y - mLookTarget.y;
                        f32 x15 = mPrevLookTarget.z - mLookTarget.z;
                        if (x13 * x13 + x14 * x14 + x15 * x15 >= 1.0000001e-6f) {
                            mStillTargetTimer = 0;
                        } else {
                            s32 v6 = (u16)(mStillTargetTimer + 1);
                            mStillTargetTimer = v6;
                            if ((u32)v6 > 0xF0) {
                                mStillTargetTimer = 0xF0;
                                goto LA8;
                            }
                        }
                        if (mSpeed <= 0.001f) {
                            mLookTimer = 0x3C;
                        } else if ((s32)sPadMgr->mRandom.getU32(0x12C) == 0) {
                            mLookTimer = 0x28;
                        }
                    }
                }
            LA8:;
                mPrevLookTarget = mLookTarget;
                if (v2 != 0) goto LB2;
            }
        LB0:;
            mStillTargetTimer = 0;
        LB2:;
            u16 lookTimer = mLookTimer;
            if (lookTimer == 0) {
                resetLook();
                return;
            }
            mLookTimer = lookTimer - 1;
            if (v == 0) {
                if (!mIsTalking) {
                    sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                    mLookTarget.x = playerPosition2->x;
                    mLookTarget.y = playerPosition2->y;
                    mLookTarget.z = playerPosition2->z;
                    mLookTarget.y += 1.0f;
                }
                unk87C = mLookTarget;
                f32 y2 = mPosition.y;
                f32 z2 = mPosition.z;
                vector3.x = mPosition.x;
                vector3.y = y2;
                vector3.z = z2;
                vector3.y = y2 + mHeadHeight;
                vector.setSub(unk87C, vector3);
                vector.y *= 0.5f;
            }
            turnHead(&vector);
            return;
        }
        turnHead(&mLookDirection);
    }
}

void NpcBase::updateRootPosition(sead::Vector3f* position, s32 isForced)
{
    s32 b5c[9];
    f32 x;
    f32 x22;
    f32 x23;
    f32 y;
    s32 m;
    u8 rootFollowState = mRootFollowState;
    if (rootFollowState != 0) {
        x = 0.0f;
        s32 v = 0;
        if (rootFollowState == 1) {
            mRootPosition = *position;
            if (mRootJoint - 0xFF00 == 0xFF) {
                mRootFollowState = v;
                goto LA2;
            }
            field<f32>(b5c, 0xC) = x;
            field<f32>(b5c, 0x10) = x;
            field<f32>(b5c, 0x14) = x;
            s32 rootJoint = mRootJoint;
            sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[rootJoint];
            field<s32>(b5c, 0xC) = bits(matrix34f->m[0][3]);
            field<s32>(b5c, 0x10) = bits(matrix34f->m[1][3]);
            m = bits(matrix34f->m[2][3]);
            field<s32>(b5c, 0x14) = m;
            unk8C0 = flt(m);
            ((sead::Vector3f*)b5c)->setSub(*position, *(sead::Vector3f*)((s32)b5c + 0xC));
            copy<3>(&mRootOffset, b5c);
            mRootFollowState = 2;
            goto LA2;
        }
        if (rootFollowState == 2) {
            s32 rootJoint2 = mRootJoint;
            sead::Matrix34f* matrix34f2 = &mModel->mSkeletonState->mMatrices[rootJoint2];
            f32 m2 = matrix34f2->m[0][3];
            f32 m3 = matrix34f2->m[2][3];
            if (isForced != 0 || Actor::isPlayerScaled()) {
                ActorModel* model = mModel;
                f32 x6 = field<f32>(model, 0xF8);
                f32 x7 = field<f32>(model, 0xE0);
                f32 x8 = field<f32>(model, 0xEC);
                f32 x9 = field<f32>(model, 0xFC);
                f32 x10 = field<f32>(model, 0x100);
                f32 x11 = x6;
                if (!(x6 > x)) x11 = -x11;
                if (1.0f - x11 >= 1.1920929e-7f) {
                    v = getAngle(x9, x10);
                    if (!(x <= -x6)) {
                        atanTable(-x6 >= -0.70710677f ? -(-x6) / __builtin_sqrtf(1.0f - -x6 * -x6) : -__builtin_sqrtf(1.0f - -x6 * -x6) / -x6);
                    } else {
                        f32 x15 = __builtin_sqrtf(1.0f - -x6 * -x6);
                        if (-x6 <= 0.70710677f) {
                            atanTable(-x6 / x15);
                        } else {
                            atanTable(x15 / -x6);
                        }
                    }
                    x22 = x7;
                    x23 = x8;
                } else {
                    x23 = -field<f32>(model, 0xE4);
                    x22 = -(x6 * field<f32>(model, 0xE8));
                }
                getAngle(x23, x22);
                f32 x24 = 1.0f - (f32)((s32)(s32)0xFF49F49F - v) * 2.7939677e-9f;
                if (x24 > 1.0f) {
                    x24 = 1.0f;
                } else if (x24 < x) {
                    x24 = x;
                }
                x = x24 * 0.3f;
            }
            y = position->y;
            f32 x25 = m3 + mRootOffset.z - x;
            mRootPosition.x = m2 + mRootOffset.x;
            mRootPosition.y = y;
            mRootPosition.z = x25;
            goto LA2;
        }
        if (rootFollowState != 3) goto LA2;
    }
    mRootPosition = *position;
LA2:;
    CollisionShape* bodyShape = mBodyShape;
    if (bodyShape) {
        copy<3>((void*)((s32)b5c + 4), &mRootPosition);
        ((sead::Vector3f*)((s32)b5c + 4))->setAdd(*(sead::Vector3f*)((s32)b5c + 4), mBodyOffset);
        bodyShape->mPosition.x = field<f32>(b5c, 0x4);
        bodyShape->mPosition.y = field<f32>(b5c, 0x8);
        bodyShape->mPosition.z = field<f32>(b5c, 0xC);
        bodyShape->update();
    }
    CollisionShape* interactShape = mInteractShape;
    if (interactShape) {
        copy<3>((void*)((s32)b5c + 4), &mRootPosition);
        ((sead::Vector3f*)((s32)b5c + 4))->setAdd(*(sead::Vector3f*)((s32)b5c + 4), mInteractOffset);
        interactShape->mPosition.x = field<f32>(b5c, 0x4);
        interactShape->mPosition.y = field<f32>(b5c, 0x8);
        interactShape->mPosition.z = field<f32>(b5c, 0xC);
        interactShape->update();
    }
    if (mBodyState != 2) return;
    mBodyState = 3;
    sCollisionMgr->removeBody(mBody);
    sCollisionMgr->addStaticBody(mBody, 3);
}

void NpcBase::vf84()
{
    if (mMoveState == cNpcMoveState_AtRailEnd) {
    }
}

bool NpcBase::isInRange()
{
    Shadow* shadow;
    s32 v9;
    ActorModel* subModel2;
    s32 v2 = InteractActor::isInRange();
    if (!mIsHidden && !mIsUpdateStopped) {
        bool isCulled = mIsCulled;
        s32 v3 = isCulled;
        s32 v4 = 0;
        if (v3 != v4) {
            v3 = v2;
            v4 = 0;
            if (v3 != v4) {
                mIsCulled = false;
                mModel->setVisible(true);
                ActorModel* subModel = mSubModel;
                if (subModel && !mIsSubModelHidden) subModel->setVisible(true);
                shadow = mShadow;
                if (!shadow) return v2;
                v9 = 1;
                goto L25;
            }
        }
        if ((isCulled | v2) != 0) return v2;
        mIsCulled = true;
        mModel->setVisible(false);
        subModel2 = mSubModel;
        if (subModel2 && !mIsSubModelHidden) subModel2->setVisible(false);
        shadow = mShadow;
        if (!shadow) return v2;
        v9 = 0;
    L25:;
        shadow->setVisible(v9);
    } else if (&mInteractCollider) {
        mInteractCollider.mIsEnabled = false;
    }
    return v2;
}

void NpcBase::initJoints()
{
    mHeadJoint = mModel->findJoint("Head");
    if ((mNpcFlags & 0x400) == 0) mSpineJoint = mModel->findJoint("Spine");
}

RailWalkResult NpcBase::walkRail(sead::Vector3f* position, s32* angle, u8* point, f32 speed, Rail* rail)
{
    RailWalkResult v2 = mRailWalker.walk(position, angle, point, speed, rail);
    f32 x5 = mSpeed / (mAnim == mRunAnim ? mRunSpeed : mWalkSpeed) * 1.2f;
    if (x5 > 1.2f) {
        x5 = 1.2f;
    } else if (x5 < 0.75f) {
        x5 = 0.75f;
    }
    mAnimator->mTracks->mSpeed = x5;
    if (mIsTalking || (mNpcFlags & 0x200) != 0) {
        mCollisionMask = 1;
        moveWithCollision(NULL, (sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, 0.1f);
    }
    return v2;
}

void NpcBase::createExtraAnimator(u16 num, sead::SafeString* names, s32 isPlaying, f32 frame)
{
    createExtraAnimatorFor(num, names, isPlaying, frame, 1);
}

void NpcBase::updateExtraAnim()
{
    Animator* extraAnimator = mExtraAnimator;
    if (!extraAnimator) return;
    extraAnimator->update();
    mExtraAnimator->apply(mModel, 0);
}

// Looks at the one it talks to, or else at the player.
void NpcBase::updateTalkTarget()
{
    s32 b20;
    s32 v;
    ActorTalker* id = &mTalker;
    if (id) {
        Talker* talkTarget = id->mTalkTarget;
        if (!talkTarget || talkTarget == id) {
            id = NULL;
        } else {
            id = (ActorTalker*)talkTarget->getActor();
        }
        s32 talkTargetHandle = mTalkTargetHandle;
        if (talkTargetHandle != 0) {
            if (talkTargetHandle != mId) {
                if (id) {
                    id = (ActorTalker*)field<s32>(id, 0x2CC);
                    if ((u32)(s32)id == (u32)talkTargetHandle) {
                        s32 playerId2 = sPlayerMgr->getPlayerId();
                        if (mTalkTargetHandle == playerId2) goto L2E;
                        getLookTargetFrom(&mTalkTargetHandle);
                        return;
                    }
                }
            } else if (!id) {
                return;
            }
            mTalkTargetHandle = 0;
            return;
        }
        if (!id) {
            id = (ActorTalker*)this;
            if (mId == 0) return;
            goto L3A;
        }
        v = field<s32>(id, 0x2CC);
        b20 = v;
        id = (ActorTalker*)mId;
        if (!id) return;
        if ((u32)v != (u32)(s32)id) {
            s32 playerId = sPlayerMgr->getPlayerId();
            if (b20 != playerId) {
                getLookTargetFrom(&b20);
                return;
            }
        }
    L2E:;
    L3A:;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        mLookTarget.x = playerPosition->x;
        mLookTarget.y = playerPosition->y;
        mLookTarget.z = playerPosition->z;
        mLookTarget.y += 1.0f;
    }
}

void NpcBase::accelerate()
{
    f32 x = mAnim == mRunAnim ? mRunSpeed : mWalkSpeed;
    f32 x2 = (x - 0.005f) * 0.05f;
    f32 speed = mSpeed;
    f32 x3 = x - speed;
    if (x3 > x2) {
        x = speed + x2;
    } else if (x3 < -x2) {
        x = speed - x2;
    }
    mSpeed = x;
}

void NpcBase::setParam(NpcParam* param)
{
    f32 x;
    ActorModel* model = mModel;
    if (!model || !param) return;
    mWalkSpeed = param->mWalkSpeed;
    f32 scale = param->mScale;
    mScale = scale;
    u32 flags = model->mFlags;
    model->mScale.x = scale;
    model->mFlags = flags | 0x40000000;
    model->mScale.y = scale;
    model->mScale.z = scale;
    mBlendFrames = param->mBlendFrames;
    mLookTurnMin = toInt(param->mLookTurnMin * 11930464.0f);
    mLookTurnMax = toInt(param->mLookTurnMax * 11930464.0f);
    mCameraPitch = param->mCameraPitch * 0xB60B60;
    mMinHeadPitch = param->mMinHeadPitch * 0xB60B60;
    mMaxHeadPitch = param->mMaxHeadPitch * 0xB60B60;
    mMaxHeadYaw = param->mMaxHeadYaw * 0xB60B60;
    mMaxSpineYaw = param->mMaxSpineYaw * 0xB60B60;
    mLookDistance = param->mLookDistance;
    mLookAngle = param->mLookAngle * 0xB60B60;
    CollisionShape* interactShape = mInteractShape;
    f32 interactRadius = param->mInteractRadius;
    if (interactShape) {
        CollisionShapeType type = interactShape->mType;
        if (type == cCollisionShapeType_Sphere) {
            field<f32>(interactShape, 0x58) = interactRadius;
        } else if (type == cCollisionShapeType_Cylinder) {
            x = interactRadius * 2.0f;
            field<f32>(interactShape, 0x58) = x;
            field<f32>(interactShape, 0x60) = x;
        }
    }
    mTalkAngle = param->mTalkAngle * 0xB60B60;
}

void NpcBase::startRequestedTalk()
{
    u8 b10;
    if (mIsTalkRequested) {
        initTalkOption(&b10);
        mTalkEvent.requestTalk(NULL, &b10, mModelName);
        mIsTalkRequested = false;
    }
}

void NpcBase::playTextureAnim(s32 anim)
{
    if (mTextureAnimator) {
        if (anim == -1) {
            if (mIsTextureAnimOn) {
                s32 eyeMaterial = mEyeMaterial;
                if (eyeMaterial != 0xFFFF) mModel->resetMaterial(eyeMaterial);
                s32 mouthMaterial = mMouthMaterial;
                if (mouthMaterial != 0xFFFF) mModel->resetMaterial(mouthMaterial);
            }
            mIsTextureAnimOn = false;
            return;
        }
        mIsTextureAnimOn = true;
        AnimRequest animRequest(anim, mBlendFrames, false);
        mTextureAnimator->play(&animRequest);
        mTextureAnimator->mTracks->mSpeed = 1.0f;
    }
}

bool NpcBase::changeAnim(s32 anim)
{
    if (anim < 0 || mAnim == anim || mAnimNum <= anim) return false;
    mAnim = anim;
    AnimRequest animRequest(anim, mBlendFrames, false);
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 1.0f;
    return true;
}

void NpcBase::attachModel(ActorModel* model, s32 joint)
{
    sead::Matrix34f matrix;
    f32* p;
    sead::Matrix34f* matrix34f;
    if (!model) return;
    if (joint - 0xFF00 == 0xFF) {
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    } else {
        s32 v3 = joint * 3;
        if (bits(mScale) == 0x3F800000) {
            model->mFlags |= 0x40000000;
            matrix34f = &model->mMatrix;
            p = &mModel->mSkeletonState->mMatrices->m[v3][0];
        } else {
            nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)mModel->mSkeletonState->mMatrices->m[v3]);
            f32 x9 = 1.0f / mScale;
            scaleMatrix(&matrix, x9, x9, x9);
            p = (f32*)&matrix;
            model->mFlags |= 0x40000000;
            matrix34f = &model->mMatrix;
        }
        copyMatrix(matrix34f, (sead::Matrix34f*)p);
    }
    model->updateMatrix();
}

void NpcBase::resetMove()
{
    mMoveState = cNpcMoveState_None;
    mIsTurning = false;
    mNextAnim = -1;
    mNextTextureAnim = -1;
    mNextSubModelAnim = -1;
    mFollowingAnim = -1;
    mFollowingTextureAnim = -1;
    mFollowingSubModelAnim = -1;
}

void NpcBase::createSubModelExtraAnimator(u16 num, sead::SafeString* names, s32 isPlaying, f32 frame)
{
    createExtraAnimatorFor(num, names, isPlaying, frame, 0);
}

void NpcBase::createSubModel(s32 tableSize, NpcAnimEntry* table, sead::SafeString* jointName, s32 modelIndex, s32 a5)
{
    s32 v8;
    unk79C = (S_C_006EB7B0_79C*)mProfile->mModelResources[modelIndex];
    ActorModel* actorModel = createModel(a5, modelIndex, 0, false, 0, 0);
    mSubModel = actorModel;
    if (jointName) {
        if (actorModel) actorModel->mTiltBackRate = 0.0f;
        mSubModelJoint = mModel->findJoint(*jointName);
    }
    s32 i = 0;
    S_C_006EB7B0_79C* s_C_006EB7B0_79C = unk79C;
    s32 v3 = s_C_006EB7B0_79C->unkD4;
    s32 v4 = i;
    if (v3 > 0) {
        s32 v5 = s_C_006EB7B0_79C->unkD4;
        do {
            if ((u32)v5 > (u32)v4) {
                S_C_006EB7B0_79C_DC_0* s_C_006EB7B0_79C_DC_0 = s_C_006EB7B0_79C->unkDC[v4].unk0;
                if (s_C_006EB7B0_79C_DC_0 && s_C_006EB7B0_79C_DC_0->unk0->unk5 == 0) i++;
            }
            v4++;
        } while (v3 > v4);
        if (i != 0) {
            mSubModelAnimator = createAnimator(i, false);
            mSubModelAnimTable = table;
            s32 v7 = i - 1;
            for (s32 j = 0; j < v3; j++) {
                S_C_006EB7B0_79C* s_C_006EB7B0_79C2 = unk79C;
                if ((u32)s_C_006EB7B0_79C2->unkD4 > (u32)j) {
                    S_C_006EB7B0_79C_DC_0* s_C_006EB7B0_79C_DC_02 = s_C_006EB7B0_79C2->unkDC[j].unk0;
                    if (s_C_006EB7B0_79C_DC_02) {
                        S_C_006EB7B0_79C_DC_0_0* s_C_006EB7B0_79C_DC_0_0 = s_C_006EB7B0_79C_DC_02->unk0;
                        if (s_C_006EB7B0_79C_DC_0_0 && s_C_006EB7B0_79C_DC_0_0->unk5 == 0) {
                            s32 k = 0;
                            if (tableSize > 0) {
                                for (;;) {
                                    NpcAnimEntry* npcAnimEntry = &table[k];
                                    if (npcAnimEntry->mSubModelAnim != -1) {
                                        if (npcAnimEntry->mName.isEqual((const char*)s_C_006EB7B0_79C_DC_0_0->unk0)) {
                                            v8 = 1;
                                        } else {
                                            v8 = 0;
                                        }
                                        if (v8 != 0) break;
                                    }
                                    k++;
                                    if (k >= tableSize) goto L95;
                                }
                                mSubModelAnimator->setResource(table[k].mSubModelAnim, (AnimData*)s_C_006EB7B0_79C_DC_02);
                                goto L9D;
                            }
                        L95:;
                            mSubModelAnimator->setResource(v7, (AnimData*)s_C_006EB7B0_79C_DC_02);
                            v7--;
                        }
                    }
                }
            L9D:;
            }
            mSubModelAnimator->createBuffers(-1, -1, NULL);
        }
    }
}

void NpcBase::initModelMaterial()
{
    Actor::initModelMaterial();
    if (mSubModel) {
        ActorModel* model = mModel;
        if (model) {
            s32 groundMaterial = model->getGroundMaterial();
            mSubModel->setGroundMaterial(groundMaterial);
            s32 groundKind = mModel->getGroundKind();
            mSubModel->setGroundKind(groundKind);
        }
    }
    if (mSubModel2) {
        ActorModel* model2 = mModel;
        if (model2) {
            s32 groundMaterial2 = model2->getGroundMaterial();
            mSubModel2->setGroundMaterial(groundMaterial2);
            s32 groundKind2 = mModel->getGroundKind();
            mSubModel2->setGroundKind(groundKind2);
        }
    }
}

// How far the head is tilted so that the camera above sees the face; most when the character faces the camera.
s32 NpcBase::calcCameraPitch()
{
    s32 b10;
    s32 v = 0;
    if (!Actor::isPlayerScaled() && (mNpcFlags & 0x1000) == 0) {
        b10 = mSpineYaw + mHeadYaw + mAngle;
        f32 x = 1.0f;
        f32 x2 = x - (f32)(u32)absAngle(&b10) * 9.313226e-10f;
        if (x2 <= 1.0f) {
            x = 0.0f;
            if (!(x2 < x)) goto L1F;
        }
        x2 = x;
    L1F:;
        v = toInt(x2 * x2 * (f32)mCameraPitch);
    }
    return v;
}

void NpcBase::playSubModelAnim(s32 anim)
{
    if (mSubModelAnimator) {
        if (anim == -1) {
            mIsSubModelAnimOn = false;
        } else {
            mIsSubModelAnimOn = true;
            AnimRequest animRequest(anim, mBlendFrames, false);
            mSubModelAnimator->play(&animRequest);
            mSubModelAnimator->mTracks->mSpeed = 1.0f;
        }
    }
}

void NpcBase::turnHead(sead::Vector3f* direction)
{
    s32 b30;
    s32 b2c;
    s32 b28[2];
    f32 x;
    f32 z;
    s32 headJoint = mHeadJoint;
    if ((mNpcFlags & 0x400) == 0) {
        if (headJoint == 0xFFFF || mSpineJoint == 0xFFFF) return;
    } else if (headJoint == 0xFFFF) {
        return;
    }
    s32 angle = getAngle(direction->x, direction->z);
    b30 = angle;
    s32 v = angle - mAngle;
    b30 = v;
    field<s32>(b28, 0x0) = v;
    s32 maxSpineYaw = mMaxSpineYaw;
    clampAngle((s32*)b28, -maxSpineYaw, maxSpineYaw);
    chaseRate(&mSpineYaw, field<s32>(b28, 0x0), mLookTurnMin, mLookTurnMax, 0.15f);
    s32 spineJoint = mSpineJoint;
    if (spineJoint != -1) {
        if (mHeadJoint != spineJoint) {
            if ((mNpcFlags & 0x400) == 0) mLookCallback.mSpineYaw = mSpineYaw;
        } else {
            mLookCallback.mHeadPitch = 0;
            mLookCallback.mHeadYaw = mSpineYaw;
        }
    }
    b30 -= mSpineYaw;
    s32 maxHeadYaw = mMaxHeadYaw;
    clampAngle(&b30, -maxHeadYaw, maxHeadYaw);
    f32 headTurnRate = mHeadTurnRate;
    s32 v4 = b30;
    f32 x3 = 0.4f - headTurnRate;
    if (x3 > 0.002f) {
        mHeadTurnRate = headTurnRate + 0.002f;
    } else {
        mHeadTurnRate = x3 < -0.002f ? headTurnRate - 0.002f : 0.4f;
    }
    chaseRate(&mHeadYaw, v4, mLookTurnMin, mLookTurnMax, mHeadTurnRate);
    f32 x6 = direction->x;
    z = direction->z;
    b2c = -getAngle(direction->y, __builtin_sqrtf(x6 * x6 + z * z));
    s32 v7 = calcCameraPitch();
    b2c += v7;
    clampAngle(&b2c, mMinHeadPitch + v7, mMaxHeadPitch + v7);
    chaseRate(&mHeadPitch, b2c, mLookTurnMin, mLookTurnMax, 0.4f);
    if (mHeadJoint != -1) {
        mLookCallback.mHeadPitch = mHeadPitch;
        mLookCallback.mHeadYaw = mHeadYaw;
    }
}

bool NpcBase::turnToPlayer(f32 rate, f32 minStep, f32 maxStep)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    vector.z = playerPosition->z;
    vector.x = x;
    vector.y = y;
    vector2.x = 0.0f;
    vector2.y = 0.0f;
    vector2.z = 0.0f;
    vector2.setSub(vector, mPosition);
    return chaseRate(&mAngle, getAngle(vector2.x, vector2.z), toInt(minStep), toInt(maxStep), rate);
}

bool NpcBase::isPlayerInView(s32 maxAngle, f32 distance, f32 height)
{
    return isInView(Actor::getPlayerPosition(), maxAngle, mAngle, distance, height);
}

bool NpcBase::isInView(sead::Vector3f* position, s32 maxAngle, s32 angle, f32 distance, f32 height)
{
    sead::Vector3f vector;
    s32 b14[2];
    f32 x = position->y - mPosition.y;
    if (!(x < -height) && !(x > height)) {
        f32 x2 = mPosition.x - position->x;
        f32 x3 = mPosition.z - position->z;
        if (!(x2 * x2 + x3 * x3 > distance * distance)) {
            if ((u32)maxAngle < (u32)(s32)(s32)0x80000000) {
                vector.x = 0.0f;
                vector.y = 0.0f;
                vector.z = 0.0f;
                vector.setSub(*position, mPosition);
                field<s32>(b14, 0x0) = getAngle(vector.x, vector.z) - angle;
                if ((u32)absAngle((s32*)b14) >= (u32)maxAngle) return false;
            }
            return true;
        }
    }
    return false;
}

void NpcBase::createExtraAnimatorFor(u16 num, sead::SafeString* names, s32 isPlaying, f32 frame, s32 isMainModel)
{
    Animator** p;
    if (isMainModel == 0) {
        p = &mSubModelExtraAnimator;
    } else {
        p = &mExtraAnimator;
        if (!unk798) unk798 = mProfile->mModelResources[(isMainModel ^ 1)];
    }
    *p = createAnimator(num, false);
    for (s32 i = 0; i < num; i++) {
        (*p)->loadResource(i, names[i], isMainModel != 0 ? unk798 : (ModelResource*)unk79C);
    }
    (*p)->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0, false);
    (*p)->play(&animRequest);
    AnimTrack* tracks = (*p)->mTracks;
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
    (*p)->mTracks->mSpeed = isPlaying != 0 ? 1.0f : 0.0f;
    if (isMainModel == 0) {
        (*p)->apply(mSubModel, 0);
        return;
    }
    (*p)->apply(mModel, 0);
}

void NpcFortuneBase::executeShopBaseWait()
{
    makePlayerLook();
}

// A player close by turns the head to this character.
void NpcBase::makePlayerLook()
{
    sead::Vector3f vector;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = mPosition.x;
    f32 z = mPosition.z;
    f32 x2 = playerPosition->x - x;
    f32 x3 = playerPosition->z - z;
    if (x2 * x2 + x3 * x3 < 12.25f) {
        f32 y = mPosition.y;
        f32 headHeight = mHeadHeight;
        vector.x = x;
        vector.y = y + headHeight;
        vector.z = z;
        sPlayerMgr->requestLookAt(&vector, 1, 0.07f);
    }
}

bool NpcBase::isPlayerInFront()
{
    if ((mNpcFlags & 0x800) != 0) return false;
    f32 x = mSpeed * 50.0f;
    if (x < 1.0f) {
        x = 1.0f;
    } else if (x > 2.0f) {
        x = 2.0f;
    }
    return isInView(Actor::getPlayerPosition(), 0x20000000, mAngle, x * 1.5f, 5.5f);
}

// Walks along the rail, or turns to the target angle.
void NpcBase::updateMove(bool isTalking)
{
    if (mMoveState == cNpcMoveState_OnRail) {
        RailWalkResult v = walkRail(&mPosition, &mAngle, NULL, mSpeed, NULL);
        if (v == cRailWalkResult_AtEnd) {
            playAnim(mWaitAnim, -1);
            mSpeed = 0.0f;
            onRailEnd();
            mMoveState = cNpcMoveState_AtRailEnd;
        } else if ((mNpcFlags & 0x4000) == 0) {
            if (v == cRailWalkResult_NearEnd && mAnim != mRunAnim) {
                chaseRate(&mSpeed, 0.018f, 0.02f, 0.0003f, 3.40282347e38f);
            } else {
                accelerate();
            }
        }
        if ((mNpcFlags & 0x100) == 0) snapToGround(0.25f, -0.25f);
    } else if (mIsTurning && chaseRate(&mAngle, mTargetAngle, mTurnSpeedMin, mTurnSpeedMax, 0.1f)) {
        mIsTurning = false;
        s16 nextAnim = mNextAnim;
        if (nextAnim == -1) {
            playAnim(isTalking ? mTalkAnim : mWaitAnim, -1);
            return;
        }
        bool v14 = changeAnim(nextAnim);
        if (v14) {
            playTextureAnim(mNextTextureAnim);
            playSubModelAnim(mNextSubModelAnim);
        }
    }
}

void NpcBase::onRailEnd()
{

}

void NpcBase::initAnimInOwnHeap(u8 tableSize, s32 a2, const sead::SafeString& a3, NpcAnimEntry* table)
{
    s32 v3;
    mAnimHeap.create(false);
    sead::Heap* heap = mAnimHeap.mHeap;
    if (!heap) {
        v3 = 1;
    } else {
        v3 = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    createAnimators(tableSize, 0, table);
    startAnim(0);
    sead::Heap* heap2 = (sead::Heap*)v3;
    if (v3 == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

// From now on shadow and shapes follow the model's root joint, for animations that move it.
void NpcBase::followRootJoint()
{
    u8 rootFollowState = mRootFollowState;
    if (rootFollowState != 2) {
        if (rootFollowState == 0) mRootJoint = mModel->findJoint("skl_root");
        mRootFollowState = 1;
    }
}

void NpcBase::createSubModelInOwnHeap(s32 tableSize, NpcAnimEntry* table, sead::SafeString* jointName, s32 modelIndex, s32 a5)
{
    s32 v3;
    mSubModelHeap.create(false);
    sead::Heap* heap = mSubModelHeap.mHeap;
    if (!heap) {
        v3 = 1;
    } else {
        v3 = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    createSubModel(tableSize, table, jointName, modelIndex, a5);
    sead::Heap* heap2 = (sead::Heap*)v3;
    if (v3 == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

NpcAnimEntry::~NpcAnimEntry()
{

}

void NpcBase::calc()
{
    if (mIsUpdateStopped) return;
    updateNpc();
}

NpcBase::NpcBase(ActorParam* param, s8 runAnim, NpcModelInfo* model)
    : TalkActor(param, 0xB), mBodyShape(createShape(0))
{
    f32 x;
    mShadow = NULL;
    mAnimTable = NULL;
    mSubModelAnimTable = NULL;
    unk798 = NULL;
    unk79C = NULL;
    mModel = NULL;
    mSubModel = NULL;
    mSubModel2 = NULL;
    mAnimator = NULL;
    mTextureAnimator = NULL;
    mExtraAnimator = NULL;
    mSubModelAnimator = NULL;
    mSubModelExtraAnimator = NULL;
    mRail = NULL;
    mLookTarget.x = 0.0f;
    mLookTarget.y = 0.0f;
    mLookTarget.z = 0.0f;
    mInteractOffset.x = 0.0f;
    mInteractOffset.y = 0.5f;
    mInteractOffset.z = 0.0f;
    mBodyOffset.x = 0.0f;
    mBodyOffset.y = 0.5f;
    mBodyOffset.z = 0.0f;
    mTalkTargetHandle = 0;
    mSagesPlaceStepHandle = 0;
    mTargetAngle = 0;
    mHeadPitch = 0;
    mHeadYaw = 0;
    mSpineYaw = 0;
    mAngleX = 0;
    mShadowAngle = 0;
    mScale = 1.0f;
    mSpeed = 0.0f;
    mHeadHeight = 0.0f;
    mBaseViewDistanceSq = -1.0f;
    mHeadJoint = 0xFFFF;
    mSpineJoint = 0xFFFF;
    mWalkWaitTimer = 0;
    mWaitDelay = 0;
    mLookTimer = 0;
    mStillTargetTimer = 0;
    mIdleAnimTimer = 0;
    mAnim = 0xFF;
    mWaitAnim = 0;
    mTurnAnim = 2;
    mTalkAnim = 1;
    mWalkAnim = 3;
    mMoveKind = cNpcMoveKind_Stand;
    mMoveState = cNpcMoveState_None;
    mWalkedRail = 0;
    mBodyState = 0;
    mRailPoint = 0;
    mRunAnim = runAnim;
    mIsTalking = false;
    mIsUpdateStopped = false;
    mIsTurning = false;
    mIsHidden = false;
    mTurnsBackAfterTalk = false;
    mAnimHeap.mHeap = NULL;
    mSubModelHeap.mHeap = NULL;
    mBody = new CollisionBody();
    mPrevLookTarget.x = 0.0f;
    mPrevLookTarget.y = 0.0f;
    mPrevLookTarget.z = 0.0f;
    unk87C.x = 0.0f;
    unk87C.y = 0.0f;
    unk87C.z = 0.0f;
    mRootPosition.x = 0.0f;
    mRootPosition.y = 0.0f;
    mRootPosition.z = 0.0f;
    mRootOffset.x = 0.0f;
    mRootOffset.y = 0.0f;
    mRootOffset.z = 0.0f;
    mLookDirection.x = 0.0f;
    mLookDirection.y = 0.0f;
    mLookDirection.z = 0.0f;
    mNpcFlags = 0;
    mAnimNum = 0;
    mAnimTableSize = 0;
    mWalkSpeed = 0.02f;
    mRunSpeed = 0.06f;
    mHeadTurnRate = 0.0f;
    unk8C0 = 0.0f;
    mLookTurnMin = 0x16C16C1;
    mLookTurnMax = 0x2D82D82;
    mCameraPitch = (s32)(s32)0xF3333334;
    mMinHeadPitch = (s32)(s32)0xF1C71C72;
    mMaxHeadPitch = ((s32)0xF1C71C72 >> 2) + 0xE38E38E;
    mMaxHeadYaw = 0x238E38E3;
    mMaxSpineYaw = 0x15555555;
    mEyeMaterial = 0xFFFF;
    mMouthMaterial = 0xFFFF;
    mLookDistance = 3.0f;
    mBlendFrames = 0xA;
    mLookAngle = 0x438E38E3;
    mTalkAngle = (s32)(s32)0x80000000;
    mRootJoint = 0xFFFF;
    mSubModelJoint = 0xFFFF;
    mSubModel2Joint = 0xFFFF;
    mNextAnim = -1;
    mNextTextureAnim = -1;
    mNextSubModelAnim = -1;
    mFollowingAnim = -1;
    mFollowingTextureAnim = -1;
    mFollowingSubModelAnim = -1;
    mRootFollowState = 0;
    mIdleAnim = 0xFF;
    unk912 = 0;
    unk913 = 0;
    mWaitsBeforeWalk = false;
    mIsCulled = false;
    mIsTextureAnimOn = false;
    mIsSubModelAnimOn = false;
    mIsWalkReversed = 0;
    mIsSubModelHidden = false;
    mUsesLookDirection = false;
    mLookCallback.mOwner = this;
    mLookCallback.mHeadJoint = 0xFFFF;
    mLookCallback.mHeadPitch = 0;
    mLookCallback.mSpineJoint = 0xFFFF;
    mLookCallback.mHeadYaw = 0;
    mLookCallback.mSpineYaw = 0;
    mTalkTurnSpeedMin = 0x38E38E3;
    mTalkTurnSpeedMax = 0xE38E38E;
    mTurnSpeedMin = 0x2D82D82 >> 2;
    mTurnSpeedMax = 0x2D82D82;
    mCrystalHandle = 0;
    mTriForceHandle = 0;
    mSageCameraHandle = 0;
    mSageAlpha = 0.0f;
    mSageTimer = 0;
    mTalkActionStep = 0;
    mRescuedSageNum = 0;
    s32 modelIndex = model->mModelIndex;
    if (modelIndex >= 0) mModel = createModel(model->mType, modelIndex, model->mIndex, true, 0, model->unkD == 0 ? 1 : 0);
    initRail(param);
    createInteractShape(model->mInteractShapeIndex);
    registerInteractCollider();
    initBody();
    mNpcFlags |= 9;
    mTalkTargetHandle = 0;
    if (mMoveKind == cNpcMoveKind_Stand) mViewDistanceSq = 225.0f;
    mBaseViewDistanceSq = mViewDistanceSq;
    bool v12 = ((ActorParam*)&mParamProfile)->isEraseFlagOn();
    if (v12) mIsDead = true;
}

void ActorModel::resetMaterial(s32 material)
{
    s32 v = material * 0x11;
    resetMaterialTextures(mModelData->mModel, (u16)material, (H3dMaterialState*)((u8*)mMaterialStates->mStates + v * 20));
}

s32 NpcBase::getAction(ActionInfo* info)
{
    s32 b28[2];
    s32 b20;
    sead::Vector3f vector;
    f32 x;
    s32 action = TalkActor::getAction(info);
    if (action != 0) {
        if (!mIsHidden && !mIsUpdateStopped) {
            if ((data_0070D988 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070D988) != 0) new ((void*)data_0070D98C) sead::SafeString("Invalid");
            sead::SafeString* modelName = mModelName;
            if (modelName && !isEqual(*modelName, *(sead::SafeString*)data_0070D98C) && (mNpcFlags & 8) != 0) {
                vector.setSub(*Actor::getPlayerPosition(), mPosition);
                s32 v3 = getAngle(vector.x, vector.z);
                b20 = v3 - mAngle;
                s32 v4 = absAngle(&b20);
                if ((u32)mTalkAngle > (u32)v4) {
                    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                    if (sPlayerMgr2) {
                        field<s32>(b28, 0x0) = v3 - *sPlayerMgr2->mPlayerAngle + (s32)(s32)0x80000000;
                        if ((u32)absAngle((s32*)b28) < 0x40000000) {
                            action = 0xB;
                            return action;
                        }
                    }
                }
            }
        }
        action = 0;
    }
    return action;
}

bool NpcBase::isAnimEnd()
{
    Animator* animator = mAnimator;
    if (animator) {
        AnimTrack* tracks = animator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (tracks->mFrame <= 0.0f) return true;
            } else if (tracks->mFrame == tracks->mEndFrame) {
                return true;
            }
        }
        return false;
    }
    return true;
}

s32 NpcBase::getTalkPosition(sead::Vector3f* out)
{
    NpcBase* self = this;
    if (out) {
        out->x = self->mPosition.x;
        out->y = self->mPosition.y;
        f32 z = self->mPosition.z;
        self = (NpcBase*)&self->mInteractOffset.z;
        out->z = z;
        out->y += field<f32>(self, 0x38);
    }
    return (s32)self;
}

void NpcZoraQueenBigStateBase::changeState(s32 state, u8 talkPhase)
{
    if (mStateMachine.mState != state) {
        mTalkPhase = talkPhase;
        s8 state2 = mStateMachine.mState;
        if (state2 != -1) {
            StateMachine<NpcZoraQueenBig>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state2 * 8) == 0) {
                s32 v = field<s32>(exit, state2 * 8 + 0x4);
                if ((v & 1) == 0 || v == 0) goto L1B;
            }
            (mStateMachine.mOwner->*exit[state2])(state);
        }
    L1B:;
        ((StateMachineBase*)&mStateMachine)->setState((s8)state);
        StateMachine<NpcZoraQueenBig>::Enter* enter = mStateMachine.mEnter;
        s8 state3 = mStateMachine.mState;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 v6 = field<s32>(enter, state3 * 8 + 0x4);
            if ((v6 & 1) == 0 || v6 == 0) return;
        }
        (mStateMachine.mOwner->*enter[state3])();
    }
}

bool NpcZoraQueenBig::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcZoraQueenBig::enterWait()
{
    s32 v3;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        v3 = 0;
    } else {
        v3 = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = v3;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcZoraQueenBig::executeWait()
{
    updateWait(true);
}

void NpcZeldaStateBase::changeState(s32 state, u8 talkPhase)
{
    if (mStateMachine.mState != state) {
        mTalkPhase = talkPhase;
        s8 oldState = mStateMachine.mState;
        if (oldState != -1) {
            StateMachine<NpcZelda>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, oldState * 8) == 0) {
                s32 v = field<s32>(exit, oldState * 8 + 0x4);
                if ((v & 1) == 0 || v == 0) goto L1B;
            }
            (mStateMachine.mOwner->*exit[oldState])(state);
        }
    L1B:;
        ((StateMachineBase*)&mStateMachine)->setState((s8)state);
        StateMachine<NpcZelda>::Enter* enter = mStateMachine.mEnter;
        s8 newState = mStateMachine.mState;
        if (field<s32>(enter, newState * 8) == 0) {
            s32 v6 = field<s32>(enter, newState * 8 + 0x4);
            if ((v6 & 1) == 0 || v6 == 0) return;
        }
        (mStateMachine.mOwner->*enter[newState])();
    }
}

s32 NpcBase::func_00636748(s32 a1)
{
    if (a1 != 0) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return 1;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return 1;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return 1;
                }
            }
            if (!mRail) return 1;
            ((NpcZeldaStateBase*)this)->changeState(1, 0);
        }
        return 0;
    }
    return 1;
}

void NpcZelda::enterWait()
{
    s32 v3;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        v3 = 0;
    } else {
        v3 = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = v3;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcZelda::executeWait()
{
    func_00636748(1);
}
