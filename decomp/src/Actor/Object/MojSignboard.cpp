#include "Actor/Object/MojSignboard.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Message/SpeakerKind.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

extern u8 data_0069D838[];
extern f32 sMojSignboardPivotHeights[2];
extern s32 sMojSignboardStartSpins[2];

s32 MojSignboard::startAction(ActionInfo* info)
{
    mHitCooldown = 5;
    if ((u8)mStateMachine.mState != cState_Normal) return 0;
    return TalkActor::startAction(info);
}

void MojSignboard::executeBroken()
{
    mStateMachine.change(cState_Delete);
}

void MojSignboard::executeDelete()
{

}

void MojSignboard::executeNormal()
{
    sead::Vector3f vector;
    f32 y;
    s32 nextState;
    EventMgr* sEventMgr3;
    EventMgr* sEventMgr2;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = mPosition.x;
    f32 z = mPosition.z;
    f32 distanceX = playerPosition->x - x;
    f32 distanceZ = playerPosition->z - z;
    if (distanceX * distanceX + distanceZ * distanceZ < 16.0f) {
        y = mPosition.y;
        vector.x = x;
        vector.y = y + 0.5f;
        vector.z = z;
        sPlayerMgr->requestLookAt(&vector, 1, 0.07f);
    }
    mHitInfo->reset();
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1F00, NULL, NULL);
    HitKind kind = mHitInfo->mKind;
    if (kind != cHitKind_Hammer) {
        if (kind >= cHitKind_Hammer) {
            if (kind == cHitKind_Boomerang) goto L42;
            if (kind != cHitKind_Lantern) {
                if (kind != cHitKind_Bomb) goto L64;
                goto L4D;
            }
        } else if (kind != cHitKind_Fire) {
            if (kind == cHitKind_Ice) goto L4D;
            if (kind != cHitKind_Sword) goto L64;
            goto L42;
        }
        nextState = 2;
        if (mHitCooldown != 0) goto L64;
        sEventMgr2 = sEventMgr;
        if (sEventMgr2 && sEventMgr2->mCurrent) goto L64;
        goto L62;
    L42:;
        nextState = 1;
        if (mHitCooldown != 0) goto L64;
        EventMgr* sEventMgr4 = sEventMgr;
        if (sEventMgr4 && sEventMgr4->mCurrent) goto L64;
        goto L62;
    }
L4D:;
    nextState = 3;
    if (mHitCooldown != 0) goto L64;
    sEventMgr3 = sEventMgr;
    if (sEventMgr3 && sEventMgr3->mCurrent) goto L64;
L62:;
    mStateMachine.change(nextState);
L64:;
    bool isScaled = Actor::isPlayerScaled();
    if (mIsPlayerScaled != isScaled) {
        mIsPlayerScaled = isScaled;
        f32 x18 = mPosition.x;
        f32 z2 = mPosition.z;
        f32 x19 = mPosition.y + 0.6f;
        sead::Vector3f* vector3f = &mShape->mPosition;
        if ((isScaled ^ 1) != 0) z2 -= 0.3f;
        vector3f->z = z2;
        vector3f->x = x18;
        vector3f->y = x19;
        mShape->update();
    }
    u16 hitCooldown = mHitCooldown;
    if (hitCooldown != 0) mHitCooldown = hitCooldown - 1;
}

void MojSignboard::onTalkEnd()
{
    TalkActor::onTalkEnd();
    mHitCooldown = 0xA;
}

void MojSignboard::enterCut()
{
    sead::Vector3f vector2;
    sead::Vector3f toSign;
    sead::Vector3f vector;
    mAlpha = 1.0f;
    mAlphaStep = 0.001f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    vector2.z = playerPosition->z;
    vector2.x = x;
    vector2.y = y;
    vector.setSub(mPosition, vector2);
    toSign = vector;
    s32 flyAngle = angleOf(toSign);
    s32 i = 0;
L24:;
    for (;;) {
        s32 range = 0xE38E38E;
        for (;;) {
            u32 turn = sPadMgr->mRandom.getU32(range);
            if ((u32)(flyAngle + 0x3FFFFFFF) >= 0x3FFFFFFF && (flyAngle <= 0x40000000 || (u32)flyAngle >= (u32)(s32)(s32)0x80000000)) {
                mPartAngleY[i] = turn;
            } else {
                mPartAngleY[i] = -turn;
            }
            s32 v5 = (s32)((u8*)this + i * 4);
            mUpperSpeed = 0.13f;
            field<s32>(v5, 0x82C) = flyAngle;
            if (i == 1) {
                u32 spread = sPadMgr->mRandom.getU32(0x238E38E3);
                mPartDirections[1] = spread + mPartDirections[1];
            }
            mUpperVelocityY = 0.15f;
            s32 startSpin = sMojSignboardStartSpins[i];
            s32 positionOwner = (s32)((u8*)this + i * 12);
            i++;
            field<s32>(v5, 0x80C) = startSpin;
            field<s32>(positionOwner, 0x834) = bits(mPosition.x);
            field<s32>(positionOwner, 0x838) = bits(mPosition.y);
            field<s32>(positionOwner, 0x83C) = bits(mPosition.z);
            if (i >= 2) break;
            if (i != 1) goto L24;
            range = 0x238E38E3;
        }
        mBounceSpeed = 0.27f;
        mCutDelay = 3;
        mWobbleVelocity = (s32)(s32)0xF1C71C72;
        sCollisionMgr->removeBody(mCollisionBody);
        playSE(sead::SafeString("SE_Signboard_CUT"), NULL);
        return;
    }
    mBounceSpeed = 0.27f;
    mCutDelay = 3;
    mWobbleVelocity = (s32)(s32)0xF1C71C72;
    sCollisionMgr->removeBody(mCollisionBody);
    playSE(sead::SafeString("SE_Signboard_CUT"), NULL);
}

void MojSignboard::enterFire()
{
    mAlpha = 1.0f;
    sCollisionMgr->removeBody(mCollisionBody);
    playSE(sead::SafeString("SE_Signboard_BURN"), NULL);
}

void MojSignboard::enterBroken()
{
    sCollisionMgr->removeBody(mCollisionBody);
    for (s32 i = 0; i < 2; i++) {
        mModels[i]->setVisible(false);
    }
    playSE(sead::SafeString("SE_Signboard_BREAK"), NULL);
}

void MojSignboard::enterDelete()
{
    mShadow->setVisible(false);
    for (s32 i = 0; i < 2; i++) {
        mModels[i]->setVisible(false);
    }
}

void MojSignboard::enterNormal()
{

}

void MojSignboard::onEventCalc(Event* event)
{
    sead::Vector3f vector2;
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    s32 angleDiff[2];
    f32 x;
    sead::Vector3f* playerPosition;
    f32 x5;
    f32 y;
    s32 playerAngle;
    if (mIsTalkRequested) {
        LightMgr* sLightMgr2 = sLightMgr;
        if (sLightMgr2) {
            LightTransition* transition = sLightMgr2->mTransition;
            if (transition) {
                DarkLightFollower* darkLights = transition->mDarkLights;
                if (darkLights && darkLights->mLevel == 0 && startTalk(&sMojSignboardDarkLabel)) goto L17;
            }
        }
        playerPosition = Actor::getPlayerPosition();
        x5 = playerPosition->x;
        y = playerPosition->y;
        vector2.z = playerPosition->z;
        vector2.x = x5;
        vector2.y = y;
        vector.setSub(vector2, mPosition);
        toPlayer = vector;
        playerAngle = angleOf(toPlayer);
        field<s32>(angleDiff, 0x0) = playerAngle - mAngle;
        if (0x471C71C7 > (u32)absAngle((s32*)angleDiff)) {
            if (!startTalk(NULL)) goto L3F;
            mIsReadable = true;
            goto L3F;
        }
        if (!startTalk(&sMojSignboardBackLabel)) goto L3F;
    L17:;
        mIsReadable = false;
    L3F:;
        mIsTalkRequested = false;
    }
}

// Places the models, the body, the shape for reading and the shadow.
void MojSignboard::updateModels()
{
    sead::Vector3f position;
    f32 x;
    position = mPosition;
    for (s32 i = 0; i < 2; i++) {
        s32 v = (s32)((u8*)this + i * 4);
        s32 v2 = field<s32>(v, 0x7B0);
        field<s32>(v2, 0x164) |= 0x40000000;
        makeMatrixY((sead::Matrix34f*)(v2 + 128), mAngle, &position);
        ((ActorModel*)field<s32>(v, 0x7B0))->updateMatrix();
    }
    CollisionShape* interactShape = mInteractShape;
    f32 x9 = position.y + mInteractHeight;
    f32 x10 = position.z - mInteractDistance;
    interactShape->mPosition.x = position.x;
    interactShape->mPosition.y = x9;
    interactShape->mPosition.z = x10;
    interactShape->update();
    f32 x15 = mPosition.y + 0.6f;
    sead::Vector3f* vector3f = &mShape->mPosition;
    f32 x16 = mPosition.z - 0.3f;
    vector3f->x = mPosition.x;
    vector3f->y = x15;
    vector3f->z = x16;
    mShape->update();
    mShadow->followActor();
}

bool MojSignboard::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}

void MojSignboard::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

// The lower part tips over; the upper part flies off and bounces while both fade.
void MojSignboard::executeCut()
{
    s32 b130[57];
    s32 z;
    f32 y;
    f32 newSpeed;
    f32 x;
    s32 restAngle;
    f32 alpha;
    bool isFaded;
    f32 shadowScale;
    u16 cutDelay = mCutDelay;
    if (cutDelay != 0) {
        mCutDelay = cutDelay - 1;
    } else {
        field<s32>(b130, 0xBC) = (s32)&mParamProfile;
        field<s32>(b130, 0xC0) = (s32)&mPartAngleX[1];
        field<s32>(b130, 0xC4) = (s32)&mLowerSmokeEffect;
        field<s32>(b130, 0xDC) = (s32)&mWobbleAngle;
        field<s32>(b130, 0xD0) = (s32)&mWobbleVelocity;
        field<s32>(b130, 0xC8) = (s32)&mUpperSpeed;
        field<s32>(b130, 0xCC) = (s32)&mUpperSmokeEffect;
        s32 i = 0;
        field<s32>(b130, 0xD4) = field<s32>(b130, 0xBC) + 0x80C;
        field<s32>(b130, 0xD8) = field<s32>(b130, 0xBC) + 0x824;
    L32:;
        for (;;) {
            if (field<u8>(field<s32>(b130, 0xC8), 0x4E) == 0) {
                s32 wobbleVelocity = mWobbleVelocity;
                if (wobbleVelocity != 0) {
                    s32 wobbleAngle = mWobbleAngle;
                    s32 v = wobbleVelocity + toInt((f32)-wobbleAngle * 0.3f);
                    field<s32>(field<s32>(b130, 0xD0), 0x0) = v;
                    x = (f32)v * 0.72f;
                    s32 newVelocity = toInt(x);
                    if ((f32)newVelocity != x && !(0.0f <= x)) newVelocity--;
                    mWobbleVelocity = newVelocity;
                    field<s32>(field<s32>(b130, 0xDC), 0x0) = wobbleAngle + newVelocity;
                }
                s32 v3 = (s32)((u8*)this + i * 4);
                s32 lastAngleX = field<s32>(v3, 0x814);
                chaseRate((s32*)(v3 + 0x814), mWobbleAngle, 0xECA863, 0x71C71C7, 0.1f);
                field<s32>(v3, 0x80C) = field<s32>(v3, 0x814) - lastAngleX;
                s32 v7 = absAngle((s32*)(v3 + 0x80C));
                if ((u32)v7 <= 0xECA863 && (u32)absAngle((s32*)field<s32>(b130, 0xD0)) <= 0x2D82D82) {
                    mIsWobbleEnded = true;
                    field<s32>(v3, 0x80C) = absAngle((s32*)(v3 + 0x80C));
                }
            } else {
                s32 v8 = (s32)((u8*)this + i * 4);
                if ((u32)(field<s32>(v8, 0x82C) + 0x3FFFFFFF) >= 0x7FFFFFFF) {
                    chase((s32*)(v8 + 0x80C), 0xAAAAAAA, 0x5B05B0);
                    s32 v11 = field<s32>(v8, 0x814) - field<s32>(v8, 0x80C);
                    field<s32>(v8, 0x814) = v11;
                    if (v11 >= (s32)(s32)0xC0000000) goto L1A1;
                    restAngle = (s32)(s32)0xC0000000;
                } else {
                    chase((s32*)(v8 + 0x80C), 0xAAAAAAA, 0x5B05B0);
                    s32 v15 = field<s32>(v8, 0x80C) + field<s32>(v8, 0x814);
                    field<s32>(v8, 0x814) = v15;
                    if (v15 <= 0x40000000) goto L1A1;
                    restAngle = 0x40000000;
                }
                field<s32>(v8, 0x814) = restAngle;
                if (field<u8>(field<s32>(b130, 0xC8), 0x4F) == 0) {
                    s32 v16 = field<s32>(b130, 0xC4);
                    mHasFallenOver = true;
                    if (!mEventPlayer.mEffects) {
                        field<s32>(v16, 0x0) = 0;
                        field<s32>(v16, 0x4) = 0;
                    } else {
                        xlink::EventELink* eventELink = (xlink::EventELink*)field<s32>(v16, 0x0);
                        if (eventELink && eventELink->mId == field<s32>(v16, 0x4)) eventELink->fade();
                        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b130 + 0x38), mEventPlayer.mEffects, "CutSmoke");
                        copy<2>((void*)v16, (void*)((s32)b130 + 0x38));
                    }
                    s32 v20 = (s32)((u8*)this + i * 12);
                    s32 v21 = field<s32>(v20, 0x834);
                    s32 v22 = field<s32>(v20, 0x838);
                    field<s32>(b130, 0x84) = field<s32>(v20, 0x83C);
                    field<s32>(b130, 0x7C) = v21;
                    field<s32>(b130, 0x80) = v22;
                    nn::math::MTX34Copy((sead::Matrix34f*)((s32)b130 + 0x48), (sead::Matrix34f*)(field<s32>(v8, 0x7B0) + 128));
                    field<f32>(b130, 0x88) = 1.0f;
                    field<f32>(b130, 0x8C) = 0.0f;
                    field<f32>(b130, 0x90) = 0.0f;
                    field<f32>(b130, 0x98) = 0.0f;
                    field<f32>(b130, 0x9C) = 1.0f;
                    field<f32>(b130, 0xA0) = 0.0f;
                    field<f32>(b130, 0xA8) = 0.0f;
                    field<f32>(b130, 0xAC) = 0.0f;
                    field<f32>(b130, 0xB0) = 1.0f;
                    field<f32>(b130, 0x94) = 0.0f;
                    field<f32>(b130, 0xA4) = 0.6f;
                    field<f32>(b130, 0xB4) = 0.0f;
                    multiplyMatrix((sead::Matrix34f*)((s32)b130 + 0x48), (sead::Matrix34f*)((s32)b130 + 0x48), (sead::Matrix34f*)((s32)b130 + 0x88));
                    field<s32>(b130, 0x7C) = field<s32>(b130, 0x54);
                    field<s32>(b130, 0x80) = field<s32>(b130, 0x64);
                    field<s32>(b130, 0x84) = field<s32>(b130, 0x74);
                    s32 v25 = field<s32>(b130, 0xC4);
                    field<s32>(b130, 0x80) = bits(mPosition.y);
                    xlink::EventELink* eventELink2 = (xlink::EventELink*)field<s32>(v25, 0x0);
                    if (eventELink2 && eventELink2->mId == field<s32>(v25, 0x4)) eventELink2->setPosition((sead::Vector3f*)((s32)b130 + 0x7C));
                }
            }
        L1A1:;
            for (;;) {
                s32 v28 = (s32)((u8*)this + i * 4);
                ActorModel* actorModel = (ActorModel*)field<s32>(v28, 0x7B0);
                actorModel->mTiltBackRate = 0.0f;
                actorModel->mFlags |= 0x40000000;
                makeMatrixY(&actorModel->mMatrix, field<s32>(v28, 0x81C), &mPartPositions[i]);
                f32* pivotHeight = &sMojSignboardPivotHeights[i];
                f32 p2 = *pivotHeight;
                field<f32>(b130, 0x0) = 1.0f;
                field<f32>(b130, 0x4) = 0.0f;
                field<f32>(b130, 0x8) = 0.0f;
                field<f32>(b130, 0x10) = 0.0f;
                field<f32>(b130, 0x14) = 1.0f;
                field<f32>(b130, 0x18) = 0.0f;
                field<f32>(b130, 0x20) = 0.0f;
                field<f32>(b130, 0x24) = 0.0f;
                field<f32>(b130, 0x28) = 1.0f;
                field<f32>(b130, 0xC) = 0.0f;
                field<f32>(b130, 0x1C) = p2;
                field<f32>(b130, 0x2C) = 0.0f;
                multiplyMatrix(&actorModel->mMatrix, &actorModel->mMatrix, (sead::Matrix34f*)b130);
                makeRotation((sead::Matrix34f*)b130, field<s32>(v28, 0x814), 0, 0);
                multiplyMatrix(&actorModel->mMatrix, &actorModel->mMatrix, (sead::Matrix34f*)b130);
                makeRotation((sead::Matrix34f*)b130, 0, 0, field<s32>(v28, 0x824));
                multiplyMatrix(&actorModel->mMatrix, &actorModel->mMatrix, (sead::Matrix34f*)b130);
                f32 p3 = *pivotHeight;
                field<f32>(b130, 0x0) = 1.0f;
                field<f32>(b130, 0x4) = 0.0f;
                field<f32>(b130, 0x8) = 0.0f;
                field<f32>(b130, 0x10) = 0.0f;
                field<f32>(b130, 0x14) = 1.0f;
                field<f32>(b130, 0x18) = 0.0f;
                field<f32>(b130, 0x20) = 0.0f;
                field<f32>(b130, 0x24) = 0.0f;
                field<f32>(b130, 0x28) = 1.0f;
                field<f32>(b130, 0xC) = 0.0f;
                field<f32>(b130, 0x1C) = -p3;
                field<f32>(b130, 0x2C) = 0.0f;
                multiplyMatrix(&actorModel->mMatrix, &actorModel->mMatrix, (sead::Matrix34f*)b130);
                actorModel->mAlpha = mAlpha;
                actorModel->updateMatrix();
                i++;
                if (i >= 2) break;
                if (i != 1) goto L32;
                f32 velocityY = mUpperVelocityY + -0.06f;
                mUpperVelocityY = velocityY;
                if (velocityY <= -0.1f) velocityY = -0.1f;
                mUpperVelocityY = velocityY;
                mPartPositions[1].y += velocityY;
                field<s32>(field<s32>(b130, 0xD8), 0x0) += 0xB60B6;
                chase((s32*)field<s32>(b130, 0xD4), 0, 0xB60B60);
                f32 floorY = mPosition.y - 1.0f;
                if (mPartPositions[1].y < floorY) {
                    mPartPositions[1].y = floorY;
                    if (bits(mBounceSpeed) == 0x3E8A3D71) {
                        s32 v41 = field<s32>(b130, 0xD4);
                        s32 actorId = getActorId();
                        field<s32>(v41, 0x0) = actorId == cActorId_MojSignboardRental ? 0x2222222 : 0x93E93E9;
                        s32 v42 = field<s32>(b130, 0xCC);
                        if (!mEventPlayer.mEffects) {
                            field<s32>(v42, 0x0) = 0;
                            field<s32>(v42, 0x4) = 0;
                        } else {
                            xlink::EventELink* eventELink3 = (xlink::EventELink*)field<s32>(v42, 0x0);
                            if (eventELink3 && eventELink3->mId == field<s32>(v42, 0x4)) eventELink3->fade();
                            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b130 + 0x38), mEventPlayer.mEffects, "CutSmoke");
                            copy<2>((void*)v42, (void*)((s32)b130 + 0x38));
                        }
                        z = bits(mPartPositions[1].z);
                        y = mPosition.y;
                        field<f32>(b130, 0x48) = mPartPositions[1].x;
                        field<f32>(b130, 0x4C) = y;
                        s32 v46 = field<s32>(b130, 0xCC);
                        field<s32>(b130, 0x50) = z;
                        xlink::EventELink* eventELink4 = (xlink::EventELink*)field<s32>(v46, 0x0);
                        if (eventELink4 && eventELink4->mId == field<s32>(v46, 0x4)) eventELink4->setPosition((sead::Vector3f*)((s32)b130 + 0x48));
                    }
                    f32 bounceSpeed = mBounceSpeed;
                    mUpperVelocityY = bounceSpeed;
                    mBounceSpeed = bounceSpeed * 0.5f;
                }
                f32 targetSpeed = field<s32>(field<s32>(b130, 0xBC), 0x80C) == 0 ? 0.0f : 0.001f;
                f32 upperSpeed = mUpperSpeed;
                f32 speedStep = (targetSpeed - upperSpeed) * 0.1f;
                if (!(speedStep > 0.0f)) speedStep = -speedStep;
                if (speedStep < 0.005f) {
                    speedStep = 0.005f;
                } else if (speedStep > 3.40282347e38f) {
                    speedStep = 3.40282347e38f;
                }
                if (!(upperSpeed < targetSpeed)) {
                    if (!(upperSpeed > targetSpeed)) goto LE4;
                    newSpeed = upperSpeed - speedStep;
                    if (!(newSpeed <= targetSpeed) && !(newSpeed > upperSpeed)) goto LE3;
                } else {
                    newSpeed = upperSpeed + speedStep;
                    if (!(targetSpeed <= newSpeed) && !(upperSpeed > newSpeed)) goto LE3;
                }
                mUpperSpeed = targetSpeed;
                goto LE4;
            LE3:;
                mUpperSpeed = newSpeed;
            LE4:;
                s32 direction = field<s32>(field<s32>(b130, 0xBC), 0x82C);
                f32 speed = field<f32>(field<s32>(b130, 0xC8), 0x0);
                f32* p4 = &sSinCosTable[((u32)direction >> 0x18) * 4];
                mPartPositions[1].x = mPartPositions[1].x + (*p4 + p4[1] * ((f32)(u32)(direction & 0xFFFFFF) * 5.9604645e-8f)) * speed;
                mPartPositions[1].z = mPartPositions[1].z + (p4[2] + p4[3] * ((f32)(u32)(direction & 0xFFFFFF) * 5.9604645e-8f)) * speed;
                s32 angleX = field<s32>(field<s32>(b130, 0xC0), 0x0);
                s32 angularVelocity = field<s32>(field<s32>(b130, 0xBC), 0x80C);
                field<s32>(field<s32>(b130, 0xC0), 0x0) = (u32)(direction + 0x3FFFFFFF) < 0x7FFFFFFF ? angleX + angularVelocity : angleX - angularVelocity;
            }
            alpha = mAlpha;
            shadowScale = alpha * 0.5f * alpha;
            field<f32>(b130, 0x4) = shadowScale;
            field<f32>(b130, 0x8) = shadowScale;
            field<f32>(b130, 0xC) = shadowScale;
            mShadow->setScale((sead::Vector3f*)((s32)b130 + 4));
            chase(&mAlphaStep, 0.04f, 0.001f);
            isFaded = chase(&mAlpha, 0.0f, mAlphaStep);
            if (!isFaded) return;
        L213:;
            mStateMachine.change(cState_Delete);
            return;
        }
        alpha = mAlpha;
        shadowScale = alpha * 0.5f * alpha;
        field<f32>(b130, 0x4) = shadowScale;
        field<f32>(b130, 0x8) = shadowScale;
        field<f32>(b130, 0xC) = shadowScale;
        mShadow->setScale((sead::Vector3f*)((s32)b130 + 4));
        chase(&mAlphaStep, 0.04f, 0.001f);
        isFaded = chase(&mAlpha, 0.0f, mAlphaStep);
        if (isFaded) goto L213;
    }
}

void MojSignboard::onSpeakStart()
{
    if (!mIsReadable) {
        mTalkEvent.mFlowPlayer.setSpeakerKind(cSpeakerKind_Default);
    } else {
        s32 actorId = getActorId();
        if (actorId != cActorId_MojSignboardRental) {
            mTalkEvent.mFlowPlayer.setSpeakerKind(cSpeakerKind_Signboard);
        } else {
            mTalkEvent.mFlowPlayer.setSpeakerKind(cSpeakerKind_SignboardRental);
        }
    }
    TalkActor::onSpeakStart();
}

void MojSignboard::executeFire()
{
    sead::Vector3f scale;
    f32 alpha = mAlpha;
    f32 shadowScale = alpha * 0.5f * alpha;
    scale.x = shadowScale;
    scale.y = shadowScale;
    scale.z = shadowScale;
    mShadow->setScale(&scale);
    s32 isFaded = chase(&mAlpha, 0.0f, 0.01f);
    mModels[0]->mAlpha = mAlpha;
    mModels[1]->mAlpha = mAlpha;
    if (isFaded != 0) mStateMachine.change(cState_Delete);
}

// The states: 0 normal, 1 cut, 2 burning, 3 broken, 4 gone.
MojSignboard::MojSignboard(ActorParam* param)
    : TalkActor(param, 0xC)
{
    s32 b40;
    f32 x;
    MojSignboard* mojSignboard;
    f32 y;
    mStateMachine.mOwner = NULL;
    mModelResource = NULL;
    mModels[0] = NULL;
    mModels[1] = NULL;
    mShape = createShape(1);
    mCollisionBody = new CollisionBody();
    mShadow = createShadow(0);
    mHitInfo = new HitInfo();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D838);
    mHitDelegate.mOwner = this;
    mShadowScale.x = 0.0f;
    mShadowScale.y = 0.0f;
    mShadowScale.z = 0.0f;
    mInteractHeight = 0.5f;
    mInteractDistance = 0.4f;
    mCutDelay = 0;
    mAlpha = 1.0f;
    mAlphaStep = 1.0f;
    mBounceSpeed = 0.0f;
    mUpperVelocityY = 0.0f;
    mUpperSpeed = 0.0f;
    mWobbleVelocity = 0;
    mWobbleAngle = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPartAngularVelocity, (void*)&initAngle, 4, 2);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPartAngleX, (void*)&initAngle, 4, 2);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPartAngleY, (void*)&initAngle, 4, 2);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPartAngleZ, (void*)&initAngle, 4, 2);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPartDirections, (void*)&initAngle, 4, 2);
    mHitCooldown = 0;
    mIsWobbleEnded = false;
    mHasFallenOver = false;
    mIsPlayerScaled = false;
    mIsReadable = false;
    mUpperSmokeEffect.mEvent = NULL;
    mLowerSmokeEffect.mEvent = NULL;
    s32 isDeleted = deleteUnlessFlagged();
    if (isDeleted != 0) {
        mojSignboard = this;
    } else {
        mAngle = 0;
        createInteractShape(0);
        s32 i = 0;
        mModelResource = mProfile->mModelResources[0];
        do {
            ActorModel* actorModel = createModel(0, 0, mModelResource->findModelIndex(sMojSignboardModelNames[i]), i == 0 ? 1 : 0, 0, 0);
            s32 v17 = (s32)((u8*)this + i * 4);
            i++;
            field<s32>(v17, 0x7B0) = (s32)actorModel;
        } while (i < 2);
        updateModels();
        CollisionShape* shape = mShape;
        CollisionBody* collisionBody7 = mCollisionBody;
        collisionBody7->mShape = shape;
        shape->mAttribute = 0x64;
        b40 = mId;
        collisionBody7->setOwner(&b40);
        collisionBody7->mRoom = (u16)mRoom;
        sCollisionMgr->addStaticBody(collisionBody7, 2);
        registerInteractCollider();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 5;
        mStateMachine.initialize(this, 5);
        mStateMachine.registerState(cState_Normal, "cState_Normal", &MojSignboard::enterNormal, &MojSignboard::executeNormal, NULL);
        mStateMachine.registerState(cState_Cut, "cState_Cut", &MojSignboard::enterCut, &MojSignboard::executeCut, NULL);
        mStateMachine.registerState(cState_Fire, "cState_Fire", &MojSignboard::enterFire, &MojSignboard::executeFire, NULL);
        mStateMachine.registerState(cState_Broken, "cState_Broken", &MojSignboard::enterBroken, &MojSignboard::executeBroken, NULL);
        mStateMachine.registerState(cState_Delete, "cState_Delete", &MojSignboard::enterDelete, &MojSignboard::executeDelete, NULL);
        mStateMachine.change(cState_Normal);
        Shadow* shadow = mShadow;
        f32 x65 = shadow->mScale.x;
        y = shadow->mScale.y;
        mShadowScale.z = shadow->mScale.z;
        mShadowScale.x = x65;
        mShadowScale.y = y;
        mojSignboard = this;
    }
}

MojSignboard::~MojSignboard()
{

}

void ActorModel::setGroundMaterial(s32 material)
{
    f32 x = (f32)material;
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 25.0f) {
        x = 25.0f;
    }
    mGroundColors->mColors[0].mNextColor = (s16)toInt(x);
}

void ActorModel::setMaterialFlag400(s32 a1, s32 material)
{
    s32 v = material * 0x11;
    s32 v2 = material * 0x11;
    H3dMaterialState* states = mMaterialStates->mStates;
    u16 flags = field<u16>(states, v * 20);
    field<u16>(states, v2 * 20) = a1 != 0 ? flags | 0x400 : flags & ~0x400;
}

void MojSignboard::initModelMaterial()
{
    Actor::initModelMaterial();
    s32 groundMaterial = mModels[0]->getGroundMaterial();
    mModels[1]->setGroundMaterial(groundMaterial);
    s32 groundKind = mModels[0]->getGroundKind();
    mModels[1]->setGroundKind(groundKind);
}

s32 MojSignboard::getAction(ActionInfo* info)
{
    s32 action = TalkActor::getAction(info);
    if (action != 0) action = (u8)mStateMachine.mState == cState_Normal ? 0xC : 0;
    return action;
}

s32 MojSignboard::getTalkPosition(sead::Vector3f* out)
{
    MojSignboard* self = this;
    if (out) {
        out->x = self->mPosition.x;
        f32 y = self->mPosition.y;
        out->y = y;
        self = (MojSignboard*)bits(self->mPosition.z);
        out->z = flt((s32)self);
        out->y = y + 0.5f;
    }
    return (s32)self;
}
