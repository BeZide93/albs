#include "Actor/Boss/ObjMediumGanonTrident.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TridentAttack.hpp"
#include "Camera/CameraLimitRail.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SegmentDistance.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006A21C0[];
extern u8 data_006A21C8[];
extern u8 data_006A21D0[];
extern s32 data_006A21D8;
extern s32 data_006A21DC;
extern u8 data_006F4BFC[];

ActorModel* Actor::createModelByName(const sead::SafeString& name, s32 a2, s32 a3, bool isEventModel, u8 a5, u8 a6)
{
    s32 v = mProfile->mModelResources[a3]->findModelIndex(name);
    ActorModel* actorModel = createActorModel(mProfile, a2, a3, v, a5, a6);
    if (isEventModel) mEventPlayer.mModel = actorModel;
    return actorModel;
}

void ObjMediumGanonTrident::updateModel()
{
    sead::Vector3f offset;
    sead::Matrix34f rotation;
    sead::Vector3f position;
    f32 y;
    f32 z;
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if ((u8)mStateMachine.mState == cState_Parent) {
        if (actor) {
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            s32 handJoint = field<s32>(actor, 0xB80);
            copyMatrix(&model->mMatrix, (sead::Matrix34f*)(field<s32>(field<s32>(field<s32>(actor, 0x40C), 0x24), 0x14) + handJoint * 0x30));
            ActorModel* model2 = mModel;
            model2->mFlags |= 0x40000000;
            mPosition.x = model2->mMatrix.m[0][3];
            mPosition.y = model2->mMatrix.m[1][3];
            mPosition.z = model2->mMatrix.m[2][3];
        }
        ActorModel* model3 = mModel;
        f32 modelScale = *mProfile->mBaseScale;
        s32 v2 = model3->mFlags | 0x40000000;
        model3->mScale.x = modelScale;
        model3->mFlags = v2;
        model3->mScale.y = modelScale;
        model3->mScale.z = modelScale;
    } else {
        makeRotation(&rotation, &mRotation);
        ActorModel* model4 = mModel;
        model4->mFlags |= 0x40000000;
        copyMatrix(&model4->mMatrix, &rotation);
        offset.x = rotation.m[0][2];
        offset.y = rotation.m[1][2];
        offset.z = rotation.m[2][2];
        setLength(&offset, -1.2f);
        ActorModel* model5 = mModel;
        position.setAdd(mPosition, offset);
        f32 x21 = position.x;
        y = position.y;
        z = position.z;
        model5->mFlags |= 0x40000000;
        model5->mMatrix.m[0][3] = x21;
        model5->mMatrix.m[1][3] = y;
        model5->mMatrix.m[2][3] = z;
        if (actor) {
            ActorModel* model6 = mModel;
            f32 modelScale2 = *actor->mProfile->mBaseScale;
            s32 v5 = model6->mFlags | 0x40000000;
            model6->mScale.x = modelScale2;
            model6->mFlags = v5;
            model6->mScale.y = modelScale2;
            model6->mScale.z = modelScale2;
        }
    }
    mModel->updateMatrix();
}

void ObjMediumGanonTrident::executeThrowAttack()
{
    sead::Vector3f handPosition;
    sead::Vector3f handDirection;
    f32 returnRate;
    f32 throwRate;
    f32 y;
    f32 z;
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    f32 turnRate = 1.0f;
    handPosition = mPosition;
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer < 0x14) turnRate = 1.0f / (f32)(s32)(0x14 - timer);
    if (actor) {
        s32 handJoint = field<s32>(actor, 0xB80);
        s32 handMatrix = field<s32>(field<s32>(field<s32>(actor, 0x40C), 0x24), 0x14) + handJoint * 0x30;
        handPosition.x = field<f32>(handMatrix, 0xC);
        handPosition.y = field<f32>(handMatrix, 0x1C);
        handPosition.z = field<f32>(handMatrix, 0x2C);
        handDirection.x = field<f32>(handMatrix, 0x8);
        handDirection.y = field<f32>(handMatrix, 0x18);
        handDirection.z = field<f32>(handMatrix, 0x28);
        setLength(&handDirection, 1.2f);
        handPosition.setAdd(handPosition, handDirection);
    }
    s32 throwPhase = mThrowPhase;
    if (throwPhase == 0) {
        s32 angle = mAngle + sTridentSpin;
        mAngle = angle;
        makeQuat(&mTargetRotation, 0, angle, 0);
        u32 duration = mStateTimer.mDuration;
        u32 time = mStateTimer.mTime;
        if (time < duration) mStateTimer.mTime = (s32)time + 1;
        if ((s32)duration != 0) {
            u32 time2 = mStateTimer.mTime;
            if ((s32)time2 != 0) {
                throwRate = duration <= time2 ? 1.0f : (f32)(u32)time2 * mStateTimer.mRate;
                goto L60;
            }
        }
        throwRate = 0.0f;
    L60:;
        f32 x15 = throwRate * throwRate - throwRate;
        f32 x16 = throwRate * throwRate - x15 * throwRate * 2.0f;
        f32 x17 = mThrowStart.x;
        f32 easedThrowRate = 0.0f - x16 * 0.0f + x16 * 1.0f + (x15 * throwRate - x15) * 3.0f + x15 * throwRate * 0.0f;
        mPosition.x = x17 + (mThrowTarget.x - x17) * easedThrowRate;
        y = mThrowStart.y;
        mPosition.y = y + (mThrowTarget.y - y) * easedThrowRate;
        z = mThrowStart.z;
        mPosition.z = z + (mThrowTarget.z - z) * easedThrowRate;
        if (mStateTimer.mTime >= duration) {
            setAttack(cTridentAttack_Throw, 0x14);
            mStateTimer.mDuration = 0x14;
            mStateTimer.mRate = 0.05f;
            mStateTimer.mTime = 0;
            mThrowPhase++;
        }
    } else if (throwPhase == 1) {
        s32 angle2 = mAngle + sTridentSpin;
        mAngle = angle2;
        makeQuat(&mTargetRotation, 0, angle2, 0);
        u32 duration2 = mStateTimer.mDuration;
        u32 time3 = mStateTimer.mTime;
        if (time3 < duration2) {
            time3 = (s32)time3 + 1;
            mStateTimer.mTime = time3;
        }
        if (time3 >= duration2) {
            setAttack(cTridentAttack_Throw, 0x50);
            mStateTimer.mDuration = 0x50;
            mStateTimer.mRate = 0.0125f;
            mStateTimer.mTime = 0;
            mThrowStart = handPosition;
            mThrowPhase++;
        }
    } else if (throwPhase == 2) {
        s32 angle3 = mAngle + sTridentSpin;
        mAngle = angle3;
        makeQuat(&mTargetRotation, 0, angle3, 0);
        u32 time4 = mStateTimer.mTime;
        u32 duration3 = mStateTimer.mDuration;
        if (time4 < duration3) mStateTimer.mTime = (s32)time4 + 1;
        if ((s32)duration3 != 0) {
            u32 time5 = mStateTimer.mTime;
            if ((s32)time5 != 0) {
                returnRate = duration3 <= time5 ? 1.0f : (f32)(u32)time5 * mStateTimer.mRate;
                goto LC8;
            }
        }
        returnRate = 0.0f;
    LC8:;
        f32 x34 = returnRate * returnRate - returnRate;
        f32 x35 = returnRate * returnRate - x34 * returnRate * 2.0f;
        f32 easedReturnRate = 0.0f - x35 * 0.0f + x35 * 1.0f + (x34 * returnRate - x34) * 0.0f + x34 * returnRate * 0.0f;
        chaseRate(&mThrowStart, handPosition, 0.2f, 0.01f, 0.1f);
        f32 x41 = mThrowTarget.x;
        mPosition.x = x41 + (mThrowStart.x - x41) * easedReturnRate;
        f32 y2 = mThrowTarget.y;
        mPosition.y = y2 + (mThrowStart.y - y2) * easedReturnRate;
        f32 z2 = mThrowTarget.z;
        mPosition.z = z2 + (mThrowStart.z - z2) * easedReturnRate;
    } else if (throwPhase == 3) {
        if (actor) {
            s32 handJoint2 = field<s32>(actor, 0xB80);
            sead::Matrix34f* handMatrix2 = (sead::Matrix34f*)(field<s32>(field<s32>(field<s32>(actor, 0x40C), 0x24), 0x14) + handJoint2 * 0x30);
            u32 time6 = mStateTimer.mTime;
            u32 duration4 = mStateTimer.mDuration;
            if (time6 < duration4) {
                time6 = (s32)time6 + 1;
                mStateTimer.mTime = time6;
            }
            s32 framesLeft = duration4 - time6;
            if (framesLeft > 0) {
                turnRate = 1.0f / (f32)framesLeft;
                makeQuat(&mTargetRotation, handMatrix2);
                f32 x46 = mThrowStart.x;
                mPosition.x = x46 + (handPosition.x - x46) * turnRate;
                f32 y3 = mThrowStart.y;
                mPosition.y = y3 + (handPosition.y - y3) * turnRate;
                f32 z3 = mThrowStart.z;
                mPosition.z = z3 + (handPosition.z - z3) * turnRate;
            }
        }
        if (mStateTimer.mTime >= mStateTimer.mDuration) {
            setAttack(cTridentAttack_None, 0);
            mStateMachine.change(cState_Parent);
        }
    }
    slerp(&mRotation, &mRotation, &mTargetRotation, turnRate);
}

void ObjMediumGanonTrident::setAttack(TridentAttack attack, s32 frames)
{
    Collider* collider = mCollider;
    if (attack == cTridentAttack_None) {
        collider->mIsEnabled = false;
    } else {
        collider->mIsEnabled = true;
        mAttackTimer.mDuration = frames;
        if (frames == 0) {
            mAttackTimer.mRate = 0.0f;
        } else {
            mAttackTimer.mRate = 1.0f / (f32)(u32)frames;
        }
        mAttackTimer.mTime = 0;
    }
    mAttack = attack;
}

void ObjMediumGanonTrident::exitFadeHide(s32 next)
{
    mModel->setVisible(true);
}

void ObjMediumGanonTrident::enterFadeHide()
{
    mStateTimer.mDuration = 0x3C;
    mStateTimer.mRate = 0.016666668f;
    mStateTimer.mTime = 0;
}

void ObjMediumGanonTrident::enterThrowAttack()
{
    sead::Vector3f forward;
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (actor) {
        s32 handJoint = field<s32>(actor, 0xB80);
        sead::Matrix34f* handMatrix = (sead::Matrix34f*)(field<s32>(field<s32>(field<s32>(actor, 0x40C), 0x24), 0x14) + handJoint * 0x30);
        makeQuat(&mRotation, handMatrix);
        forward.x = handMatrix->m[0][2];
        forward.y = handMatrix->m[1][2];
        forward.z = handMatrix->m[2][2];
        s32 forwardAngle = angleOf(forward);
        mAngle = forwardAngle;
        makeQuat(&mTargetRotation, 0.0f, (f32)forwardAngle, 0.0f);
        setLength(&forward, 1.2f);
        mPosition.setAdd(mPosition, forward);
    }
    mStateTimer.mDuration = 0x50;
    mStateTimer.mRate = 0.0125f;
    mStateTimer.mTime = 0;
    mThrowStart = mPosition;
    mThrowPhase = 0;
    setAttack(cTridentAttack_Throw, 0x50);
}

void ObjMediumGanonTrident::calc()
{
    u32 time = mRecoilTimer.mTime;
    if (time < mRecoilTimer.mDuration) mRecoilTimer.mTime = (s32)time + 1;
    u32 time2 = mGuardTimer.mTime;
    if (time2 < mGuardTimer.mDuration) mGuardTimer.mTime = (s32)time2 + 1;
    s8 state = mStateMachine.mState;
    StateMachine<ObjMediumGanonTrident>::Execute* execute = mStateMachine.mExecute;
    StateMachine<ObjMediumGanonTrident>::Execute* p = &execute[state];
    s32 v = field<s32>(execute, state * 8 + 0x4);
    s32 v2 = (s32)((u8*)mStateMachine.mOwner + (v >> 1));
    ((void (*)(s32))((v & 1) == 0 ? field<s32>(p, 0x0) : field<s32>(field<s32>(p, 0x0), field<s32>(v2, 0x0))))(v2);
    EventPlayer* events = mStateMachine.mEvents;
    s32 v5 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v5;
    if (events) events->update(true, (f32)(u32)v5);
    mPosition.setAdd(mPosition, mVelocity);
    updateModel();
    u32 time3 = mAttackTimer.mTime;
    if (time3 < mAttackTimer.mDuration) {
        mAttackTimer.mTime = (s32)time3 + 1;
    } else {
        mCollider->mIsEnabled = false;
    }
    updateCollision();
    s32 v12 = 0x410;
    s8 v13 = field<s8>(this, v12);
    if (v13 != 0) {
        v12 = (s32)this;
        if (v13 != 2 && field<u8>(v12, 0x508) != 0) ((Actor*)v12)->checkHitInRoom((CollisionShape*)field<s32>(v12, 0x434), (ContactDelegate*)(v12 + 0x4B4), 0x1F00, (ContactDelegate*)(v12 + 0x4A4), NULL);
    }
}

bool ObjMediumGanonTrident::tryCatch()
{
    sead::Vector3f handDirection;
    s32 angleDifference;
    sead::Vector3f handPosition;
    f32 x;
    if ((u8)mStateMachine.mState == cState_ThrowAttack && mThrowPhase == 2) {
        Actor* actor = sActorMgr->mTable.findById(mParentId);
        if (actor) {
            s32 handJoint = field<s32>(actor, 0xB80);
            s32 handMatrix = field<s32>(field<s32>(field<s32>(actor, 0x40C), 0x24), 0x14) + handJoint * 0x30;
            handDirection.x = field<f32>(handMatrix, 0x8);
            handDirection.y = field<f32>(handMatrix, 0x18);
            handDirection.z = field<f32>(handMatrix, 0x28);
            handPosition.x = field<f32>(handMatrix, 0xC);
            handPosition.y = field<f32>(handMatrix, 0x1C);
            handPosition.z = field<f32>(handMatrix, 0x2C);
            s32 handAngle = angleOf(handDirection);
            setLength(&handDirection, 1.2f);
            handPosition.setAdd(handPosition, handDirection);
            s32 sTridentSpin2 = sTridentSpin;
            angleDifference = handAngle - (mAngle + sTridentSpin2 * 0xA);
            s32 distanceAngle = absAngle(&angleDifference);
            if ((u32)distanceAngle < (u32)(absAngle(&sTridentSpin) << 1)) {
                f32 x12 = mPosition.x;
                f32 distanceX = x12 - handPosition.x;
                f32 distanceZ = mPosition.z - handPosition.z;
                if (distanceX * distanceX + distanceZ * distanceZ < 0.25f) {
                    mThrowStart.x = x12;
                    mThrowStart.y = mPosition.y;
                    mThrowStart.z = mPosition.z;
                    mStateTimer.mDuration = 0xA;
                    mStateTimer.mRate = 0.1f;
                    mThrowPhase = 3;
                    mStateTimer.mTime = 0;
                    return true;
                }
            }
        }
    }
    return false;
}

bool ObjMediumGanonTrident::onAttackContact(ContactInfo* contact)
{
    if (contact->mOtherId != mParentId) {
        s32 playerId = sPlayerMgr->getPlayerId();
        HitAttr* queryAttr = contact->mQueryAttr;
        s32 isPlayer = contact->mOtherId == playerId ? 1 : 0;
        s32 v2 = queryAttr && (u16)queryAttr->mWeapon == 4 ? 1 : 0;
        sead::Vector3f* vector3f = &mCollider->mAttr.mAttackDirection;
        if (isPlayer != 0) {
            if (mGuardTimer.mDuration > mGuardTimer.mTime || v2 != 0) return false;
            bool isGuarded = sPlayerMgr->isGuarded(vector3f, &contact->mPosition, mShape->mFlags, NULL);
            if (isGuarded) {
                mGuardTimer.mDuration = 5;
                mGuardTimer.mRate = 0.2f;
                mGuardTimer.mTime = 0;
            }
        }
        return true;
    }
    return false;
}

void ObjMediumGanonTrident::executeHide()
{

}

void ObjMediumGanonTrident::updateCollision()
{
    Segment3f segment3f;
    sead::Vector3f vector;
    sead::Vector3f direction2;
    sead::Matrix33f matrix;
    s32 middle2[11];
    sead::Vector3f tip;
    sead::Vector3f direction;
    sead::Vector3f shadowScale;
    sead::Vector3f end;
    s32 bc0[15];
    sead::Vector3f center;
    sead::Vector3f middle;
    sead::Vector3f forward;
    s32 b40[3];
    f32 x;
    CollisionShape* shape;
    s32 shapeFlags;
    f32 z;
    f32 y;
    Shadow* shadow2;
    s32 isShadowVisible;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    forward.x = model->mMatrix.m[0][2];
    forward.y = model->mMatrix.m[1][2];
    forward.z = model->mMatrix.m[2][2];
    transformPoint(&tip, &model->mMatrix, &sTridentTip);
    transformPoint(&end, &model->mMatrix, &sTridentEnd);
    center = tip;
    Shadow* shadow = mShadow;
    f32 alpha = mModel->mAlpha;
    if (!shadow || !(alpha > 0.0f) || (u8)mStateMachine.mState == cState_Hide) {
        isShadowVisible = 0;
        shadow2 = shadow;
    } else {
        ((sead::Vector3f*)((s32)bc0 + 0x28))->setSub(tip, end);
        middle.setAdd(tip, end);
        middle.setMul(middle, 0.5f);
        f32 x20 = field<f32>(bc0, 0x28);
        f32 x21 = field<f32>(bc0, 0x30);
        shadowScale.x = 1.0f;
        shadowScale.y = 6.0f;
        shadowScale.z = __builtin_sqrtf(x20 * x20 + x21 * x21) + 1.0f;
        shadowScale.setMul(shadowScale, alpha);
        makeRotationXYZ(&matrix, 0, angleOf(forward), 0);
        mShadow->setScale(&shadowScale);
        mShadow->setRotation(&matrix);
        mShadow->setPosition(&middle);
        shadow2 = mShadow;
        isShadowVisible = 1;
    }
    shadow2->setVisible(isShadowVisible);
    switch (mAttack) {
    case cTridentAttack_Thrust: case cTridentAttack_Swing:
        mCollider->mAttr.mDamage = mHitAttr->mAttack;
        break;
    case cTridentAttack_SecondThrust:
        mCollider->mAttr.mDamage = 0x14;
        goto L7C;
    case cTridentAttack_Throw:
        mCollider->mAttr.mDamage = 16;
        goto L7C;
    case cTridentAttack_None: default:
        if (1 == 0) goto L7C;
        break;
    }
    shape = mShape;
    shapeFlags = 0x160008;
    goto L7E;
L7C:;
    shape = mShape;
    shapeFlags = 0x108000;
L7E:;
    shape->mFlags = shapeFlags;
    TridentAttack attack = mAttack;
    if (attack == cTridentAttack_Throw) {
        transformPoint(&tip, &model->mMatrix, &sTridentThrowTip);
        transformPoint(&end, &model->mMatrix, &sTridentThrowEnd);
    } else if (attack == cTridentAttack_Swing) {
        transformPoint(&tip, &model->mMatrix, &sTridentSwingTip);
        transformPoint(&end, &model->mMatrix, &sTridentSwingEnd);
    } else if (attack == cTridentAttack_None) {
        transformPoint(&tip, &model->mMatrix, &sTridentHeldTip);
        transformPoint(&end, &model->mMatrix, &sTridentHeldEnd);
    }
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (!actor) actor = NULL;
    Actor* ganon = actor;
    TridentAttack attack2 = mAttack;
    f32 radius = 0.7f;
    if (attack2 == cTridentAttack_Swing) {
        radius = 0.9f;
    } else if (attack2 == cTridentAttack_SecondThrust) {
        radius = 1.8f;
    }
    f32 halfRadius = radius * 0.5f;
    if (ganon) {
        f32 height = ganon->mPosition.y + halfRadius;
        tip.y = height;
        end.y = height;
        center.y = ganon->mPosition.y + 1.0f;
        direction.setSub(center, mArenaCenter);
        direction.y = 0.0f;
        f32 x75 = direction.x;
        z = direction.z;
        if (__builtin_sqrtf(x75 * x75 + z * z) > 9.2f) {
            setLength(&direction, 9.2f);
            center.setAdd(direction, mArenaCenter);
        }
    }
    TridentAttack v14 = mAttack;
    CollisionShape* shape2 = mShape;
    shape2->mPosition = mPosition;
    if (v14 == cTridentAttack_Swing) {
        segment3f.mStart = tip;
        segment3f.mEnd = end;
        calcSegmentDistanceSq(Actor::getPlayerPosition(), &segment3f, (f32*)((s32)bc0 + 0x30));
        f32 x88 = segment3f.mStart.x;
        f32 segmentRate = field<f32>(bc0, 0x30);
        tip.x = x88 + (segment3f.mEnd.x - x88) * segmentRate;
        y = segment3f.mStart.y;
        tip.y = y + (segment3f.mEnd.y - y) * segmentRate;
        f32 z2 = segment3f.mStart.z;
        tip.z = z2 + (segment3f.mEnd.z - z2) * segmentRate;
        s32 x90 = bits(mPrevTipPosition.x);
        s32 y2 = bits(mPrevTipPosition.y);
        s32 z3 = bits(mPrevTipPosition.z);
        s32 capsule = (s32)((u8*)mShape + 0x58);
        f32 y3 = tip.y;
        f32 z4 = tip.z;
        field<f32>(capsule, 0x0) = tip.x;
        field<f32>(capsule, 0x4) = y3;
        field<f32>(capsule, 0x8) = z4;
        field<s32>(capsule, 0xC) = x90;
        field<s32>(capsule, 0x10) = y2;
        field<s32>(capsule, 0x14) = z3;
        field<f32>(capsule, 0x18) = radius;
        direction2.setSub(tip, mPrevTipPosition);
        direction2.y = 0.0f;
        direction2.normalize();
        if (ganon) {
            vector.setSub(tip, ganon->mPosition);
            vector.normalize();
            direction2.setAdd(direction2, vector);
            direction2.normalize();
        }
    } else {
        f32 y4 = tip.y;
        s32 capsule2 = (s32)((u8*)mShape + 0x58);
        f32 z5 = tip.z;
        f32 x115 = end.x;
        f32 y5 = end.y;
        f32 z6 = end.z;
        field<f32>(capsule2, 0x0) = tip.x;
        field<f32>(capsule2, 0x4) = y4;
        field<f32>(capsule2, 0x8) = z5;
        field<f32>(capsule2, 0xC) = x115;
        field<f32>(capsule2, 0x10) = y5;
        field<f32>(capsule2, 0x14) = z6;
        field<f32>(capsule2, 0x18) = radius;
        TridentAttack attack3 = mAttack;
        if (attack3 != cTridentAttack_Thrust && attack3 != cTridentAttack_SecondThrust) {
            Collider* collider = mCollider;
            collider->mAttr.mAttackDirection.x = 0.0f;
            collider->mAttr.mAttackDirection.y = 0.0f;
            collider->mAttr.mAttackDirection.z = 0.0f;
            mCollider->mAttr.unk14 = 2.5f;
            goto L114;
        }
        direction2.setSub(tip, end);
        direction2.normalize();
    }
    mCollider->mAttr.mAttackDirection = direction2;
    mCollider->mAttr.unk14 = 4.5f;
L114:;
    mShape->update();
    mModel->updateMatrix();
    TridentAttack attack4 = mAttack;
    s32 isTouchingWall = 0;
    TridentAttack v24 = attack4;
    s32 v25 = 1;
    if (v24 != v25) {
        v24 = attack4;
        v25 = 2;
        if (v24 != v25) {
            v24 = attack4;
            v25 = 3;
        }
    }
    if (v24 == v25) {
        mHasHit = false;
        mWallCorrection.x = 0.0f;
        mWallCorrection.y = 0.0f;
        mWallCorrection.z = 0.0f;
        field<s16>(middle2, 0x10) = -1;
        field<s32>(middle2, 0x0) = 0;
        field<s32>(middle2, 0x4) = 0;
        field<s32>(middle2, 0x8) = 0;
        field<s32>(middle2, 0xC) = 0;
        field<s32>(middle2, 0x14) = 0xFF;
        field<s32>(middle2, 0x18) = 0;
        field<s32>(middle2, 0x1C) = 0;
        field<s32>(middle2, 0x20) = 0;
        field<f32>(middle2, 0x24) = 0.0f;
        field<u8>(middle2, 0x28) = 0;
        field<u8>(middle2, 0x29) = 1;
        memcpy(bc0, middle2, 0x2A);
        field<f32>(bc0, 0x2C) = 0.0f;
        copy<3>((void*)((s32)bc0 + 0x30), (void*)&sead::Vector3f::zero);
        s32 x132 = bits(mPrevCenter.x);
        s32 y6 = bits(mPrevCenter.y);
        s32 z7 = bits(mPrevCenter.z);
        field<s32>(bc0, 0x4) = (s32)&mWallDelegate;
        field<s32>(b40, 0x0) = x132;
        field<s32>(b40, 0x4) = y6;
        field<s32>(b40, 0x8) = z7;
        field<s32>(bc0, 0x20) = (s32)b40;
        field<s32>(bc0, 0x1C) = (s32)&center;
        field<s32>(bc0, 0x0) = (s32)&mWallCorrection;
        field<f32>(bc0, 0x2C) = 0.75f;
        field<f32>(bc0, 0x30) = 0.0f;
        field<f32>(bc0, 0x34) = 0.0f;
        field<f32>(bc0, 0x38) = 0.0f;
        field<s32>(bc0, 0xC) = mId;
        field<s32>(bc0, 0x14) = 0xDDF;
        field<u16>(bc0, 0x10) = (u16)mRoom;
        clearContacts();
        if (sCollisionMgr->checkSphere((SphereSweepQuery*)bc0, 3, 2.0f, 4.0f)) isTouchingWall = 1;
    }
    mPrevCenter = center;
    if (isTouchingWall != 0) mPrevCenter.setAdd(mPrevCenter, mWallCorrection);
    mPrevTipPosition = tip;
}

ObjMediumGanonTrident::ObjMediumGanonTrident(ActorParam* param)
    : Actor(param)
{
    s32 b34;
    s32 b28;
    f32 x;
    mStateMachine.mOwner = NULL;
    mCollider = NULL;
    mShape = NULL;
    mShadow = NULL;
    mPrevTipPosition = *&sead::Vector3f::zero;
    mPrevCenter = *&sead::Vector3f::zero;
    mThrowStart = *&sead::Vector3f::zero;
    mThrowTarget = *&sead::Vector3f::zero;
    mAttack = cTridentAttack_None;
    copy<2>((void*)mFilterDelegate.mFunction, (void*)data_006A21C0);
    field<s32>(this, 0x4A4) = (s32)data_006F4BFC;
    mFilterDelegate.mOwner = this;
    copy<2>((void*)mSwordDelegate.mFunction, (void*)data_006A21C8);
    field<s32>(this, 0x4B4) = (s32)data_006F4BFC;
    mSwordDelegate.mOwner = this;
    copy<2>((void*)mAttackDelegate.mFunction, (void*)data_006A21D0);
    field<s32>(this, 0x4C4) = (s32)data_006F4BFC;
    mAttackDelegate.mOwner = this;
    mModel = NULL;
    mRecoilTimer.mTime = 0;
    mRecoilTimer.mDuration = 0;
    mRecoilTimer.mRate = 1.0f;
    mAttackTimer.mTime = 0;
    mAttackTimer.mDuration = 0;
    mAttackTimer.mRate = 1.0f;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mGuardTimer.mTime = 0;
    mGuardTimer.mDuration = 0;
    mGuardTimer.mRate = 1.0f;
    mChecksContacts = true;
    mHasHit = false;
    s32 v2 = data_006A21D8;
    s32 v = data_006A21DC;
    field<s32>(this, 0x50C) = (s32)data_006F4BFC;
    mWallDelegate.mOwner = this;
    mWallDelegate.mFunction[0] = v2;
    mWallDelegate.mFunction[1] = v;
    ActorModel* actorModel = createModelByName("Mediumganon_Trident", 1, 0, true, 0, 0);
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    updateModel();
    b34 = 9;
    CollisionShape* capsule = createCollisionShape(&b34);
    mShape = capsule;
    capsule->mFlags = 0x60008;
    mShape->mAttribute = 0xE0;
    mCollider = new Collider();
    Shadow* p2 = new Shadow(this, 0);
    mShadow = p2;
    field<s32>(p2, 0x10) = bits(sead::Vector3f::ones.x);
    field<s32>(p2, 0x14) = (s32)data_007A9258;
    field<s32>(p2, 0x18) = (s32)data_007A925C;
    (p2)->updateScale2();
    Shadow* shadow7 = mShadow;
    shadow7->mOffset = sead::Vector3f::zero;
    b28 = mId;
    initCollider(mCollider, mShape, mHitAttr, &b28, mRoom, &mAttackDelegate, 0xFFFF);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Parent, "cState_Parent", &ObjMediumGanonTrident::enterParent, &ObjMediumGanonTrident::executeParent, &ObjMediumGanonTrident::exitParent);
    mStateMachine.registerState(cState_ThrowAttack, "cState_ThrowAttack", &ObjMediumGanonTrident::enterThrowAttack, &ObjMediumGanonTrident::executeThrowAttack, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &ObjMediumGanonTrident::enterHide, &ObjMediumGanonTrident::executeHide, &ObjMediumGanonTrident::exitHide);
    mStateMachine.registerState(cState_FadeHide, "cState_FadeHide", &ObjMediumGanonTrident::enterFadeHide, &ObjMediumGanonTrident::executeFadeHide, &ObjMediumGanonTrident::exitFadeHide);
    mStateMachine.change(cState_Parent);
    setAttack(cTridentAttack_None, 0);
    Actor* ganon = sActorMgr->mTable.findById(mParentId);
    if (ganon) {
        field<s32>(ganon, 0xC90) = mId;
        f32 x33 = field<f32>(ganon, 0xE30);
        f32 x34 = field<f32>(ganon, 0xE34);
        mArenaCenter.z = field<f32>(ganon, 0xE38);
        mArenaCenter.x = x33;
        mArenaCenter.y = x34;
    }
    updateModel();
    updateCollision();
}

ObjMediumGanonTrident::~ObjMediumGanonTrident()
{

}

// The angle between both comes from atanTable, its sine from sSinCosTable (sine, its slope, cosine, its slope for each 256th of a turn).
void slerp(sead::Quatf* out, sead::Quatf* from, sead::Quatf* to, f32 rate)
{
    s32 isNegated;
    s32 angle;
    f32 fromRate;
    f32 toRate = rate;
    f32 x2 = from->x * to->x + from->y * to->y + from->z * to->z + from->w * to->w;
    if (x2 > 1.0f) {
        x2 = 1.0f;
    } else if (x2 < -1.0f) {
        x2 = -1.0f;
    }
    if (x2 < 0.0f) {
        x2 = -x2;
        isNegated = 1;
    } else {
        isNegated = 0;
    }
    if (!(x2 >= 0.0f)) {
        if (x2 >= -0.70710677f) {
            angle = atanTable(-x2 / __builtin_sqrtf(1.0f - x2 * x2)) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(-__builtin_sqrtf(1.0f - x2 * x2) / x2);
        }
    } else {
        f32 sinAngle = __builtin_sqrtf(1.0f - x2 * x2);
        if (x2 <= 0.70710677f) {
            angle = 0x40000000 - atanTable(x2 / sinAngle);
        } else {
            angle = atanTable(sinAngle / x2);
        }
    }
    f32* entry = &sSinCosTable[((u32)angle >> 0x18) * 4];
    f32 sine = *entry + entry[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f);
    f32 x17 = sine;
    if (!(sine > 0.0f)) x17 = -x17;
    if (x17 < 1.1920929e-7f) {
        fromRate = 1.0f - toRate;
    } else {
        f32 inverseSine = 1.0f / sine;
        s32 toAngle = toInt(toRate * (f32)(u32)angle);
        f32* fromEntry = &sSinCosTable[((u32)(angle - toAngle) >> 0x18) * 4];
        fromRate = (*fromEntry + fromEntry[1] * ((f32)(u32)(angle - toAngle & 0xFFFFFF) * 5.9604645e-8f)) * inverseSine;
        f32* toEntry = &sSinCosTable[((u32)toAngle >> 0x18) * 4];
        toRate = (*toEntry + toEntry[1] * ((f32)(u32)(toAngle & 0xFFFFFF) * 5.9604645e-8f)) * inverseSine;
    }
    f32 x20 = from->x * fromRate;
    f32 x21 = from->y * fromRate;
    f32 x22 = from->z * fromRate;
    f32 x23 = from->w * fromRate;
    if (isNegated != 0) toRate = -toRate;
    f32 x24 = x21 + toRate * to->y;
    f32 x25 = x22 + toRate * to->z;
    f32 x26 = x23 + toRate * to->w;
    out->x = x20 + toRate * to->x;
    out->y = x24;
    out->z = x25;
    out->w = x26;
}

void makeQuat(sead::Quatf* out, sead::Vector3f* axis, f32 angle)
{
    f32 halfAngle = angle * 0.5f;
    f32 cosHalf = cosF(halfAngle);
    f32 sinHalf = sinF(halfAngle);
    f32 x10 = axis->x;
    f32 y = axis->y;
    f32 z = axis->z;
    out->w = cosHalf;
    out->z = z * sinHalf;
    out->x = x10 * sinHalf;
    out->y = y * sinHalf;
}

void makeQuat(sead::Quatf* out, sead::Vector3f* axis, s32 angle)
{
    f32 sinHalf;
    s32 cosHalf[2];
    f32 x;
    sinCos(&sinHalf, (f32*)cosHalf, (u32)angle >> 1);
    f32 sinHalf2 = sinHalf;
    f32 x5 = axis->x * sinHalf2;
    f32 x6 = axis->y * sinHalf2;
    f32 x7 = axis->z * sinHalf2;
    out->w = field<f32>(cosHalf, 0x0);
    out->z = x7;
    out->x = x5;
    out->y = x6;
}

void multiplyQuat(sead::Quatf* out, sead::Quatf* a, sead::Quatf* b)
{
    f32 x = b->x;
    f32 y = b->y;
    f32 z = b->z;
    f32 w = a->w;
    f32 w2 = b->w;
    f32 z2 = a->z;
    f32 x2 = a->x;
    f32 y2 = a->y;
    out->x = w * x + x2 * w2 + y2 * z - z2 * y;
    out->y = w * y - x2 * z + y2 * w2 + z2 * x;
    out->z = w * z + x2 * y - y2 * x + z2 * w2;
    out->w = w * w2 - x2 * x - y2 * y - z2 * z;
}

void makeQuat(sead::Quatf* out, f32 angleX, f32 angleY, f32 angleZ)
{
    f32 halfZ = angleZ * 0.5f;
    f32 halfY = angleY * 0.5f;
    f32 cosZ = cosF(halfZ);
    f32 halfX = angleX * 0.5f;
    f32 cosY = cosF(halfY);
    f32 cosX = cosF(halfX);
    f32 sinZ = sinF(halfZ);
    f32 sinY = sinF(halfY);
    f32 sinX = sinF(halfX);
    out->z = sinZ * cosY * cosX - cosZ * sinY * sinX;
    out->w = cosZ * cosY * cosX + sinZ * sinY * sinX;
    out->x = cosZ * cosY * sinX - sinZ * sinY * cosX;
    out->y = cosZ * sinY * cosX + sinZ * cosY * sinX;
}

void makeQuat(sead::Quatf* out, s32 angleX, s32 angleY, s32 angleZ)
{
    f32 cosZ;
    f32 cosY;
    f32 sinZ;
    f32 sinY;
    f32 sinX;
    f32 cosX;
    f32 x;
    sinCos(&sinZ, &cosZ, (u32)angleZ >> 1);
    sinCos(&sinY, &cosY, (u32)angleY >> 1);
    sinCos(&sinX, &cosX, (u32)angleX >> 1);
    f32 cosZ2 = cosZ;
    f32 cosY2 = cosY;
    f32 sinY2 = sinY;
    f32 sinZ2 = sinZ;
    f32 sinX2 = sinX;
    f32 cosX2 = cosX;
    out->x = cosZ2 * cosY2 * sinX2 - sinZ2 * sinY2 * cosX2;
    out->y = cosZ2 * sinY2 * cosX2 + sinZ2 * cosY2 * sinX2;
    out->z = sinZ2 * cosY2 * cosX2 - cosZ2 * sinY2 * sinX2;
    out->w = cosZ2 * cosY2 * cosX2 + sinZ2 * sinY2 * sinX2;
}
