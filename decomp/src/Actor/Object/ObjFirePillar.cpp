#include "Actor/Object/ObjFirePillar.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MaterialInfo.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/MaterialTable.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/EffectLightInfo.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/EffectLightStates.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006A1364[];
extern u8 data_006A136C[];
extern u8 data_006A1374[];
extern s32 data_0070F4A0;
extern s32* sObjFirePillarUpperFrames[3];
extern u8 data_00786338[];
extern u8 data_00786340[];

// Looks up from the ground for how high the pillar can get.
void ObjFirePillar::updateCeiling()
{
    s32 query[11];
    s32 start[3];
    s32 end[3];
    f32 x;
    mIsOnSlope = false;
    mContactY = -1.0f;
    mTargetHeightRate = 1.0f;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    s32 y = bits(mPosition.y);
    s32 startZ = bits(mPosition.z);
    field<s32>(start, 0x0) = bits(mPosition.x);
    field<s32>(start, 0x4) = y;
    field<s32>(start, 0x8) = startZ;
    field<f32>(start, 0x4) = flt(y) + 0.05f;
    s32 endY = bits(mPosition.y);
    s32 endZ = bits(mPosition.z);
    field<s32>(end, 0x0) = bits(mPosition.x);
    field<s32>(end, 0x4) = endY;
    field<s32>(end, 0x8) = endZ;
    field<f32>(end, 0x4) = flt(endY) + mShapeSize.y;
    field<s32>(query, 0x4) = (s32)&mCeilingDelegate;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x14) = 0xD99;
    field<u16>(query, 0x10) = (u16)mRoom;
    mTouchesGround = false;
    clearContacts();
    sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
    f32 contactY = mContactY;
    if (contactY >= 0.0f) {
        f32 rate = (contactY - mPosition.y) / mShapeSize.y;
        if (rate < 0.01f) {
            rate = 0.01f;
        } else if (rate > 1.0f) {
            rate = 1.0f;
        }
        mTargetHeightRate = rate;
    }
}

// A tornado puts it out.
bool ObjFirePillar::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Tornado) {
        s8 state = mStateMachine.mState;
        if (state != 3) {
            if (state != -1) {
                StateMachine<ObjFirePillar>::Exit* exit = mStateMachine.mExit;
                if (field<s32>(exit, state * 8) == 0) {
                    s32 exitKind = field<s32>(exit, state * 8 + 0x4);
                    if ((exitKind & 1) == 0 || exitKind == 0) goto L1E;
                }
                (mStateMachine.mOwner->*exit[state])(3);
            }
        L1E:;
            EventPlayer* events = mStateMachine.mEvents;
            s32 prevState = (u8)mStateMachine.mState;
            mStateMachine.mState = 3;
            mStateMachine.mTimer = 0;
            mStateMachine.mPrevState = prevState;
            if (events) {
                const char* stateName = ((u32)field<s32>(this, 0x418) > 3 ? (sead::SafeString*)(field<s32>(this, 0x41C) + 0x6C) : (sead::SafeString*)field<s32>(this, 0x41C))->cstr();
                mStateMachine.mEvents->start(stateName);
            }
            s8 newState = mStateMachine.mState;
            StateMachine<ObjFirePillar>::Enter* enter = mStateMachine.mEnter;
            if (field<s32>(enter, newState * 8) == 0) {
                s32 enterKind = field<s32>(enter, newState * 8 + 0x4);
                if ((enterKind & 1) == 0 || enterKind == 0) return true;
            }
            (mStateMachine.mOwner->*enter[newState])();
        }
    }
    return true;
}

void ObjFirePillar::executeErase()
{

}

void ObjFirePillar::executeSleep()
{
    mStateMachine.change(cState_Launch);
}

void ObjFirePillar::executeUpper()
{
    if (mIsMoving) updateCeiling();
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
    f32 heightRate = mHeightRate;
    f32 newHeightRate = heightRate + (mTargetHeightRate - heightRate) * 0.08f;
    mHeightRate = newHeightRate;
    u32 timer = mStateMachine.mTimer;
    s32 waveAngle = timer * sObjFirePillarWaveSpeed;
    f32* wave = &sSinCosTable[((u32)waveAngle >> 0x18) * 4];
    mScale.y = newHeightRate - 0.025f + (wave[2] + wave[3] * ((f32)(u32)(waveAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.025f;
    if ((s32)timer >= *sObjFirePillarUpperFrames[mLevel]) mStateMachine.change(cState_Fadeout);
}

void ObjFirePillar::executeLaunch()
{
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
    f32 frame = (f32)(s32)mStateMachine.mTimer;
    mScale.y = mLaunchCurve[0] * (frame * frame) + mLaunchCurve[1] * frame + mLaunchCurve[2];
    if (frame >= 20.0f) mStateMachine.change(cState_Upper);
}

void ObjFirePillar::postCalc(s32 result)
{
    s32 ownerId[2];
    s8 state = mStateMachine.mState;
    if (state == 1 || state == 2) {
        playSE2(sead::SafeString("SE_FirePiller_BURNING"), NULL);
        if (result == 0) {
            EffectLight* effectLight = sLightMgr->mEffectLight;
            field<s32>(ownerId, 0x0) = mId;
            effectLight->start((EffectLightKind)(s8)mLightKind, (s32*)ownerId, &mPosition);
            sLightMgr->mEffectLight->addTarget(&mPosition);
        }
    }
    EventMgr* eventMgr = sEventMgr;
    if (eventMgr && eventMgr->mCurrent && !sPlayerMgr->isChangingRoomFloor()) {
        pauseSounds();
    } else {
        resumeSounds();
    }
    Actor::postCalc(result);
}

void ObjFirePillar::executeFadeout()
{
    mFadeAnimator->update();
    mFadeAnimator->apply(mModel, 0);
    f32* frames = &mFadeAnimator->mTracks->mFrame;
    f32 frame = *frames;
    f32 prevFrame = frames[1];
    f32 endFrame = frames[3];
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((!(20.0f > prevFrame) || !(20.0f <= endFrame)) && !(20.0f <= frame)) goto L30;
        } else if (!(20.0f <= frame)) {
            goto L30;
        }
    } else if (!(prevFrame < 20.0f) || !(frame >= 20.0f)) {
        goto L30;
    }
    mCollider0->mIsEnabled = false;
    mCollider1->mIsEnabled = false;
L30:;
    AnimTrack* tracks = mFadeAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Erase);
    }
}

void ObjFirePillar::enterErase()
{
    mModel->setVisible(false);
    mCollider0->mIsEnabled = false;
    mCollider1->mIsEnabled = false;
    mIsDead = true;
}

void ObjFirePillar::enterSleep()
{
    mModel->setVisible(false);
    mCollider0->mIsEnabled = false;
    mCollider1->mIsEnabled = false;
}

void ObjFirePillar::enterUpper()
{

}

void ObjFirePillar::enterLaunch()
{
    AnimRequest request;
    s32 ownerId[2];
    f32 x;
    mEventPlayer.setVariation(mLevel);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&request);
    mLaunchY = mPosition.y;
    mModel->setVisible(true);
    mCollider1->mIsEnabled = true;
    mCollider0->mIsEnabled = true;
    mScale.x = 1.0f;
    mScale.y = 0.01f;
    mScale.z = 1.0f;
    updateCeiling();
    f32 targetHeightRate = mTargetHeightRate;
    mHeightRate = targetHeightRate;
    mLaunchCurve[0] = -(0.0025000002f * targetHeightRate);
    mLaunchCurve[1] = targetHeightRate * 0.05f * 2.0f;
    mLaunchCurve[2] = 0.01f;
    EffectLight* effectLight = sLightMgr->mEffectLight;
    field<s32>(ownerId, 0x0) = mId;
    effectLight->start((EffectLightKind)(s8)mLightKind, (s32*)ownerId, &mPosition);
}

void ObjFirePillar::updateMove()
{
    s32 buffer[21];
    s32 slopeAngle;
    f32 x;
    mFloorMove.x = 0.0f;
    mFloorMove.y = 0.0f;
    mFloorMove.z = 0.0f;
    mTouchesGround = false;
    mIsMoving = false;
    s8 level = mLevel;
    if (level != 0 && (u8)mStateMachine.mState != cState_Sleep) {
        mPosition.setMulAdd((level == 1 ? 0.035f : 0.065f) + mFloatArg, mVelocity, mPosition);
        mIsMoving = true;
    }
    mPosition.y -= 0.08f;
    f32 sizeX = mShapeSize.x;
    f32 scaleX = mScale.x;
    mCollisionMask = 0xF;
    mIsOnSlope = false;
    f32 radius = sizeX * scaleX * 0.5f;
    ((sead::Vector3f*)((s32)buffer + 8))->setMul(sead::Vector3f::ey, radius);
    copy<3>((void*)((s32)buffer + 0x2C), (void*)((s32)buffer + 8));
    moveAndCollide(&mPosition, (sead::Vector3f*)((s32)buffer + 0x2C), 0xD9F, radius);
    mPosition.setAdd(mPosition, mFloorMove);
    if ((u8)mStateMachine.mState != cState_Fadeout) {
        if (mTouchesGround) {
            if (mIsOnSlope) {
                f32 normalZ = mSlopeNormal.z;
                f32 normalX = mSlopeNormal.x;
                if (normalZ == 0.0f && normalX == 0.0f) {
                    slopeAngle = 0;
                } else if (!(normalZ >= 0.0f)) {
                    if (!(normalX >= 0.0f)) {
                        if (!(normalZ <= normalX)) {
                            slopeAngle = (s32)(s32)0xC0000000 - atanTable(normalZ / normalX);
                        } else {
                            slopeAngle = atanTable(normalX / normalZ) + (s32)(s32)0x80000000;
                        }
                    } else if (!(-normalZ >= normalX)) {
                        slopeAngle = atanTable(-normalZ / normalX) + 0x40000000;
                    } else {
                        slopeAngle = (s32)(s32)0x80000000 - atanTable(normalX / -normalZ);
                    }
                } else if (!(normalX >= 0.0f)) {
                    if (!(normalZ >= -normalX)) {
                        slopeAngle = atanTable(normalZ / -normalX) + (s32)(s32)0xC0000000;
                    } else {
                        slopeAngle = -atanTable(-normalX / normalZ);
                    }
                } else if (!(normalZ >= normalX)) {
                    slopeAngle = 0x40000000 - atanTable(normalZ / normalX);
                } else {
                    slopeAngle = atanTable(normalX / normalZ);
                }
                field<s32>(buffer, 0xC) = mAngle - slopeAngle;
                f32 uphillRate = (f32)(u32)absAngle((s32*)((s32)buffer + 0xC)) * 4.656613e-10f * 2.0f - 1.0f;
                if (uphillRate < -1.0f) {
                    uphillRate = -1.0f;
                } else if (uphillRate > 1.0f) {
                    uphillRate = 1.0f;
                }
                mPosition.y = 0.08f + mSlopeNormal.y * ((u8)mLevel == 1 ? uphillRate * 0.035f : uphillRate * 0.065f) + mSlopePosition.y;
                if (!mTouchesGround) goto LB4;
            }
            mAirFrames = 0;
            goto LBA;
        }
    LB4:;
        if (mHasTouchedGround) mAirFrames++;
    LBA:;
        if (!mIsMoving) {
            f32 moveX = mFloorMove.x;
            if (-1.1920929e-7f <= moveX && moveX <= 1.1920929e-7f) {
                f32 moveY = mFloorMove.y;
                if (-1.1920929e-7f <= moveY && moveY <= 1.1920929e-7f) {
                    f32 moveZ = mFloorMove.z;
                    if (-1.1920929e-7f <= moveZ && 1.1920929e-7f >= moveZ) goto LD4;
                }
            }
            mIsMoving = true;
        }
    LD4:;
        bool isOverValley = touchesValley();
        if (isOverValley) mAirFrames = 4;
    }
    CollisionShape* shape = mShape;
    if ((u8)mStateMachine.mState == cState_Fadeout) {
        f32 scaleY = mScale.y;
        s32 scaleZ = bits(mScale.z);
        f32 timer = (f32)(s32)mStateMachine.mTimer;
        field<s32>(buffer, 0x38) = bits(mScale.x);
        field<f32>(buffer, 0x3C) = 0.0f + scaleY * ((20.0f - timer) * 0.05f);
        field<s32>(buffer, 0x40) = scaleZ;
        multiplyComponents((sead::Vector3f*)((u8*)shape + 0x58), &mShapeSize, (sead::Vector3f*)((s32)buffer + 0x38));
        ((sead::Vector3f*)((s32)buffer + 0x44))->setMul(sead::Vector3f::ey, mShapeSize.y);
        copy<3>((void*)((s32)buffer + 16), (void*)((s32)buffer + 0x44));
        ((sead::Vector3f*)((s32)buffer + 0x44))->setMul(*(sead::Vector3f*)((s32)buffer + 16), mScale.y);
        copy<3>((void*)((s32)buffer + 4), (void*)((s32)buffer + 0x44));
        shape->mPosition.setAdd(*(sead::Vector3f*)((s32)buffer + 4), mPosition);
        ((sead::Vector3f*)((s32)buffer + 0x44))->setMul(sead::Vector3f::ey, field<f32>(shape, 0x5C));
        copy<3>((void*)((s32)buffer + 16), (void*)((s32)buffer + 0x44));
        ((sead::Vector3f*)((s32)buffer + 0x44))->setMul(*(sead::Vector3f*)((s32)buffer + 16), 0.5f);
        copy<3>((void*)((s32)buffer + 4), (void*)((s32)buffer + 0x44));
        shape->mPosition.setSub(shape->mPosition, *(sead::Vector3f*)((s32)buffer + 4));
    } else {
        multiplyComponents((sead::Vector3f*)((u8*)shape + 0x58), &mShapeSize, &mScale);
        ((sead::Vector3f*)((s32)buffer + 0x38))->setMul(sead::Vector3f::ey, field<f32>(shape, 0x5C));
        copy<3>((void*)((s32)buffer + 0xC), (void*)((s32)buffer + 0x38));
        ((sead::Vector3f*)((s32)buffer + 0x38))->setMul(*(sead::Vector3f*)((s32)buffer + 0xC), 0.5f);
        copy<3>(buffer, (void*)((s32)buffer + 0x38));
        shape->mPosition.setAdd(*(sead::Vector3f*)buffer, mPosition);
    }
    shape->update();
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    sinCos((f32*)((s32)buffer + 4), (f32*)((s32)buffer + 8), mAngle);
    f32 cosY = field<f32>(buffer, 0x8);
    f32 sinY = field<f32>(buffer, 0x4);
    model->mMatrix.m[2][1] = 0.0f;
    model->mMatrix.m[1][0] = 0.0f;
    model->mMatrix.m[1][1] = 1.0f;
    model->mMatrix.m[1][2] = 0.0f;
    model->mMatrix.m[0][1] = 0.0f;
    model->mMatrix.m[0][0] = cosY;
    model->mMatrix.m[0][2] = sinY;
    model->mMatrix.m[2][0] = -sinY;
    model->mMatrix.m[2][2] = cosY;
    ActorModel* movedModel = mModel;
    movedModel->mFlags |= 0x40000000;
    movedModel->mMatrix.m[0][3] = mPosition.x;
    movedModel->mMatrix.m[1][3] = mPosition.y;
    movedModel->mMatrix.m[2][3] = mPosition.z;
    ActorModel* scaledModel = mModel;
    scaledModel->mFlags |= 0x40000000;
    multiplyComponents(&scaledModel->mScale, &mStartScale, &mScale);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    EffectLight* state = (EffectLight*)mStateMachine.mState;
    if ((u32)(s32)state == (u32)1 || (u32)(s32)state == (u32)2) {
        EffectLight* effectLight = sLightMgr->mEffectLight;
        field<s32>(buffer, 0x0) = mId;
        effectLight->start((EffectLightKind)(s8)mLightKind, (s32*)buffer, &mPosition);
        state = sLightMgr->mEffectLight;
        state->addTarget(&mPosition);
    }
}

void ObjFirePillar::enterFadeout()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNum = 1;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mFadeAnimator->play(&request);
    mFadeAnimator->mTracks->mSpeed = 1.0f;
    playSE(sead::SafeString("SE_FirePiller_BURN_END"), NULL);
}

bool ObjFirePillar::onCollision(ContactInfo* contact)
{
    sead::Vector3f buffer4;
    sead::Vector3f buffer3;
    sead::Vector3f depthOffset2;
    sead::Vector3f buffer2;
    sead::Vector3f depthOffset;
    sead::Vector3f buffer;
    MaterialInfo* materialInfo = getMaterialInfo((u32)(contact->mAttribute & 0x7E0) >> 5);
    if ((materialInfo->mPassFlags & 8) == 0) {
        if ((u32)(bits(contact->mNormal.y) + (s32)(s32)0xC1B33332) < 0x1199998) {
            mIsOnSlope = true;
            buffer.setMul(contact->mNormal, -contact->mDepth);
            depthOffset = buffer;
            buffer2.setSub(mPosition, depthOffset);
            mSlopePosition = buffer2;
            mSlopeNormal = contact->mNormal;
        }
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_MojSignboard || actorId == cActorId_MojCrossBoard) {
                mHasTouchedGround = true;
                return false;
            }
            if (actorId == cActorId_MojSwitchCandle || actorId == cActorId_MassIceBlock || actorId == cActorId_MojIcePillar || actorId == cActorId_MojIceCube) return false;
            Actor* floorActor = sead::DynamicCast<Actor>(actor);
            if (floorActor && !((ActorParam*)&floorActor->mParamProfile)->isMass()) floorActor->getMove(&mFloorMove, &mPosition);
        }
        clearContacts();
        s32 isTouching = onContact(contact);
        if (isTouching == 0 || !isOnGround() || mGroundMaterial == 0xC) return isTouching;
        mHasTouchedGround = true;
        mTouchesGround = true;
        buffer3.setMul(contact->mNormal, -contact->mDepth);
        depthOffset2 = buffer3;
        buffer4.setSub(mPosition, depthOffset2);
        mContactY = buffer4.y;
        return true;
    }
    return false;
}

bool ObjFirePillar::onCeiling(ContactInfo* contact)
{
    MaterialInfo* materialInfo = getMaterialInfo((u32)(contact->mAttribute & 0x7E0) >> 5);
    if ((materialInfo->mPassFlags & 8) == 0 && contact->mNormal.y < -0.001f) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_MojIcePillar) return false;
        }
        mContactY = contact->mPosition.y;
        return true;
    }
    return false;
}

void ObjFirePillar::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    s8 state = mStateMachine.mState;
    if (state == 1 || state == 2) {
        updateMove();
        if (mAirFrames > 3) mStateMachine.change(cState_Fadeout);
    } else if (state == 3) {
        updateMove();
    }
}

void ObjFirePillar::startFadeout()
{
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 2) return;
    mStateMachine.change(cState_Fadeout);
}

ObjFirePillar::ObjFirePillar(ActorParam* param)
    : Actor(param)
{
    s32 b103c;
    s32 modelCreateArg[15];
    AnimRequest animRequest;
    s32 b3c;
    f32 x;
    f32 y;
    mLevel = (u16)param->mArgs[0];
    unk40E = 0;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mShape = createShape(0);
    mCollider0 = new Collider();
    mCollider1 = new Collider();
    mScale.x = 1.0f;
    mScale.y = 0.01f;
    mScale.z = 1.0f;
    copy<2>((void*)mCollisionDelegate.mFunction, (void*)data_006A1364);
    mCollisionDelegate.mOwner = this;
    copy<2>((void*)mCeilingDelegate.mFunction, (void*)data_006A136C);
    mCeilingDelegate.mOwner = this;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A1374);
    mHitDelegate.mOwner = this;
    mHeightRate = 1.0f;
    mTargetHeightRate = 1.0f;
    mLaunchY = 0.0f;
    mContactY = 0.0f;
    mHasTouchedGround = false;
    mTouchesGround = false;
    mAirFrames = 0;
    mIsMoving = false;
    mSlopePosition = *&sead::Vector3f::zero;
    f32 x13 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    mSlopeNormal.z = sead::Vector3f::zero.z;
    mSlopeNormal.x = x13;
    mSlopeNormal.y = y;
    mIsOnSlope = false;
    mLightKind = 7;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2 && sStageMgr2->mLocation.mCourse == cCourse_FieldDark) {
        s32 stage = sStageMgr2->mLocation.mStage;
        if (stage == 2 || stage == 3 || stage == 4) mLightKind = 8;
    }
    mContactDelegate = (ContactDelegate*)&mCollisionDelegate;
    makeVector(&mVelocity, param->mAngleY, 1.0f);
    mVelocity.y = 0.0f;
    if ((data_0070F4A0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070F4A0) != 0) {
        new ((void*)sObjFirePillarModelNames) sead::SafeString("EfFlamePillar");
        new ((void*)data_00786338) sead::SafeString("EfFlamePillarLv1");
        new ((void*)data_00786340) sead::SafeString("EfFlamePillarLv2");
    }
    ModelResource* modelResource = mProfile->mModelResources[0];
    ModelData* modelData = modelResource->findModel(sObjFirePillarModelNames[mLevel]);
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = modelData;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 0;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ActorModel* actorModel = createModel(((ModelCreateArg*)modelCreateArg), true);
    mModel = actorModel;
    actorModel->setVisible(false);
    mAnimator = new Animator(1, sEmptyString, 1);
    AnimData* animData = modelResource->findAnim(sObjFirePillarModelNames[mLevel], 0);
    mAnimator->setResource(0, animData);
    mAnimator->createBuffers(-1, -1, mModel);
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNumMax = 3;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mMaterialAnimator = new Animator(1, sEmptyString, 1);
    AnimData* animData2 = modelResource->findAnim(sObjFirePillarModelNames[mLevel], 1);
    mMaterialAnimator->setResource(0, animData2);
    mMaterialAnimator->createBuffers(-1, -1, mModel);
    mFadeAnimator = new Animator(1, sEmptyString, 1);
    AnimData* animData3 = mProfile->mModelResources[0]->findAnim("fade", 1);
    mFadeAnimator->setResource(0, animData3);
    mFadeAnimator->createBuffers(-1, -1, mModel);
    mShape->mAttribute = 0x1A0;
    CollisionShape* shape = mShape;
    shape->mFlags |= 0x60008;
    mCollider0->mIsEnabled = false;
    HitAttr* hitAttr = getHitAttr(0);
    b3c = mId;
    initCollider(mCollider0, mShape, hitAttr, &b3c, mRoom, NULL, 0xFFFF);
    mCollider1->mIsEnabled = false;
    HitAttr* hitAttr3 = getHitAttr(1);
    mHitAttr = hitAttr3;
    mDefaultHitAttr = hitAttr3;
    b103c = mId;
    initCollider(mCollider1, mShape, mHitAttr, &b103c, mRoom, NULL, 0xFFFF);
    Course course = sStageMgr->mLocation.mCourse;
    Course v31 = course;
    s32 v32 = 7;
    if (v31 != v32) {
        v31 = course;
        v32 = 0x25;
    }
    s32 level = (u8)mLevel;
    if (v31 == v32) {
        s32 v33 = level == 2 ? 8 : 4;
        mCollider0->mAttr.mDamage = v33;
        mCollider1->mAttr.mDamage = v33;
    } else if (level == 2) {
        Collider* collider0 = mCollider0;
        collider0->mAttr.mDamage = (-1) & collider0->mAttr.mDamage << 1;
    }
    ActorShapeParam* shape2 = mProfile->mShapeTable.getShape(0);
    mShapeSize = shape2->mSize;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Sleep, "cState_Sleep", &ObjFirePillar::enterSleep, &ObjFirePillar::executeSleep, NULL);
    mStateMachine.registerState(cState_Launch, "cState_Launch", &ObjFirePillar::enterLaunch, &ObjFirePillar::executeLaunch, NULL);
    mStateMachine.registerState(cState_Upper, "cState_Upper", &ObjFirePillar::enterUpper, &ObjFirePillar::executeUpper, NULL);
    mStateMachine.registerState(cState_Fadeout, "cState_Fadeout", &ObjFirePillar::enterFadeout, &ObjFirePillar::executeFadeout, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjFirePillar::enterErase, &ObjFirePillar::executeErase, NULL);
    mStateMachine.change(cState_Sleep);
    updateMove();
}

ObjFirePillar::~ObjFirePillar()
{

}

void EffectLight::addTarget(sead::Vector3f* position)
{
    EffectLightKind kind = mKind;
    if (kind == cEffectLightKind_RodFire || kind == cEffectLightKind_RodFireSnow) {
        s32 ptrNum = mTargets.mPtrNum;
        if (ptrNum < mTargets.mPtrNumMax) {
            mTargets.mPtrs[ptrNum] = position;
            mTargets.mPtrNum++;
        }
        mIsSetByEffect = true;
    }
}

void EffectLight::stop()
{
    if (mKind <= cEffectLightKind_HitSwordA) return;
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 2) return;
    mStateMachine.change(3);
}

void EffectLight::start(EffectLightKind kind, s32* ownerId, sead::Vector3f* position)
{
    f32 x;
    s32 keepsPosition = 0;
    EffectLightKind oldKind = mKind;
    if (oldKind != cEffectLightKind_None) {
        if ((u32)(u8)sEffectLightInfos[oldKind].mPriority > (u32)(u8)sEffectLightInfos[kind].mPriority) return;
        if (oldKind == kind) {
            if (mOwnerId == *ownerId) return;
            keepsPosition = oldKind == cEffectLightKind_RodFire || oldKind == cEffectLightKind_RodFireSnow ? 1 : 0;
        }
    }
    mIsSetByEffect = true;
    mKind = kind;
    mOwnerId = *ownerId;
    if (keepsPosition == 0) {
        mPosition.x = position->x;
        mPosition.y = position->y;
        mPosition.z = position->z;
        mStateMachine.change(1);
    }
}
