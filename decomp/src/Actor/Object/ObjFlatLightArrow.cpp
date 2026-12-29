#include "Actor/Object/ObjFlatLightArrow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/S_00709C78_8.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Collision/WallTracerWork.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "Types.hpp"

extern s32 data_006A13E8;
extern s32 data_006A13EC;

void ObjFlatLightArrow::executeDelete()
{
    mVelocity.y = 0.0f;
    mVelocity.x = 0.0f;
}

void ObjFlatLightArrow::executeBalance()
{
    if (mLocusEffect.isAlive()) placeEffect(&mLocusEffect, 5.5f);
    if (!mGuardEffect.isAlive()) return;
    placeEffect(&mGuardEffect, 6.0f);
}

void ObjFlatLightArrow::exitHit(s32 next)
{

}

void ObjFlatLightArrow::enterHit()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mFlags |= 2;
}

void ObjFlatLightArrow::executePreShot()
{
    if (mStateTimer.mTime >= mStateTimer.mDuration) {
        mStateMachine.change(cState_Delete);
        return;
    }
    if (mIsOnWall) mStateMachine.change(cState_Shot);
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) mStateTimer.mTime = (s32)time + 1;
    playSE2(sead::SafeString("SE_LightArrow_FLY"), NULL);
}

void ObjFlatLightArrow::executeReflect()
{
    if ((s32)mStateMachine.mTimer < 0) {
        mIsReflected = false;
    } else {
        if (mIsReflected) {
            s32 spinSpeed = mSpinSpeed;
            s32 spinAngle = mSpinAngle;
            mSpinAngle = !(mVelocity.x > 0.0f) ? spinSpeed + spinAngle : spinAngle - spinSpeed;
            if (mModel) {
                s32 j = 0;
                f32 rotation = (f32)(u32)mSpinAngle * 1.4629181e-9f;
                for (;;) {
                    H3dMaterialStates* materialStates2 = mModel->mMaterialStates;
                    if (materialStates2->mNum <= j) break;
                    s32 v3 = j * 0x11;
                    j++;
                    s32 v4 = v3 * 5;
                    field<f32>(materialStates2->mStates, v4 * 4 + 0xF4) = rotation;
                    field<f32>(mModel->mMaterialStates->mStates, v4 * 4 + 0x10C) = rotation;
                    field<f32>(mModel->mMaterialStates->mStates, v4 * 4 + 0x124) = rotation;
                }
            }
            u32 time = mStateTimer.mTime;
            if (time >= mStateTimer.mDuration) {
                mStateMachine.change(cState_Delete);
                return;
            }
            mVelocity.y -= 0.03f;
            mStateTimer.mTime = (s32)time + 1;
            return;
        }
        mIsReflected = true;
        mStateTimer.mDuration = 0x14;
        mStateTimer.mRate = 0.05f;
        mStateTimer.mTime = 0;
        ActorModel* model = mModel;
        f32 speedX = mDirection.x > 0.0f ? 0.2f : -0.2f;
        mVelocity.y = 0.4f;
        mVelocity.x = speedX * -0.5f;
        if (model) {
            s32 i = 0;
            for (;;) {
                H3dMaterialStates* materialStates = mModel->mMaterialStates;
                if (materialStates->mNum <= i) break;
                s32 v = i * 0x11;
                i++;
                s32 materialState = (s32)((u8*)materialStates->mStates + v * 20);
                field<u16>(materialState, 0x0) |= 0x7000;
            }
        }
        mSpinSpeed = 0xE38E380;
    }
}

void ObjFlatLightArrow::exitShot(s32 next)
{
    if (next == 3) return;
    if (mLocusEffect.isAlive()) {
        xlink::EventELink* event = mLocusEffect.mEvent;
        if (event && event->mId == mLocusEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
    }
}

void ObjFlatLightArrow::enterShot()
{
    s32 bb8[37];
    xlink::EventELink* shotEventId;
    f32 x;
    mVelocity.x = mDirection.x > 0.0f ? 0.2f : -0.2f;
    mVelocity.y = 0.02f;
    mRiseTimer.mDuration = 0x3C;
    mRiseTimer.mRate = 0.016666668f;
    mRiseTimer.mTime = 0;
    getWallPoint((sead::Vector3f*)((s32)bb8 + 64), (sead::Vector3f*)bb8, (sead::Vector3f*)((s32)bb8 + 0x88));
    xlink::UserInstanceELink* user = mEventPlayer.mEffects;
    xlink::EventELink* shotEvent = NULL;
    if (!user) {
        shotEventId = shotEvent;
    } else {
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)bb8 + 16), user, "Shot");
        shotEventId = (xlink::EventELink*)field<s32>(bb8, 0x14);
        shotEvent = (xlink::EventELink*)field<s32>(bb8, 0x10);
    }
    if (shotEvent && (u32)shotEvent->mId == (u32)(s32)shotEventId) {
        field<f32>(bb8, 0x70) = 0.0f;
        field<f32>(bb8, 0x74) = 1.0f;
        field<f32>(bb8, 0x78) = 0.0f;
        f32 dot = field<f32>(bb8, 0x0) * 0.0f + field<f32>(bb8, 0x4) * 1.0f + field<f32>(bb8, 0x8) * 0.0f;
        if (!(dot > 0.0f)) dot = -dot;
        if (dot > 0.999f) {
            field<f32>(bb8, 0x70) = 1.0f;
            field<f32>(bb8, 0x74) = 0.0f;
        }
        crossProduct((sead::Vector3f*)((s32)bb8 + 0x7C), (sead::Vector3f*)((s32)bb8 + 0x70), (sead::Vector3f*)bb8);
        copy<3>((void*)((s32)bb8 + 0x58), (void*)((s32)bb8 + 0x7C));
        ((sead::Vector3f*)((s32)bb8 + 0x58))->normalize();
        crossProduct((sead::Vector3f*)((s32)bb8 + 0x7C), (sead::Vector3f*)bb8, (sead::Vector3f*)((s32)bb8 + 0x58));
        copy<3>((void*)((s32)bb8 + 0x4C), (void*)((s32)bb8 + 0x7C));
        ((sead::Vector3f*)((s32)bb8 + 0x4C))->normalize();
        field<s32>(bb8, 0x10) = field<s32>(bb8, 0x58);
        field<s32>(bb8, 0x20) = field<s32>(bb8, 0x5C);
        field<s32>(bb8, 0x30) = field<s32>(bb8, 0x60);
        field<s32>(bb8, 0x14) = field<s32>(bb8, 0x4C);
        field<s32>(bb8, 0x24) = field<s32>(bb8, 0x50);
        field<s32>(bb8, 0x34) = field<s32>(bb8, 0x54);
        field<s32>(bb8, 0x18) = field<s32>(bb8, 0x0);
        field<s32>(bb8, 0x28) = field<s32>(bb8, 0x4);
        field<s32>(bb8, 0x38) = field<s32>(bb8, 0x8);
        field<s32>(bb8, 0x1C) = field<s32>(bb8, 0x40);
        field<s32>(bb8, 0x2C) = field<s32>(bb8, 0x44);
        field<s32>(bb8, 0x3C) = field<s32>(bb8, 0x48);
        shotEvent->setMatrix((sead::Matrix34f*)((s32)bb8 + 16), 1.0f);
    }
    if (!mEventPlayer.mEffects) {
        mLocusEffect.mEvent = NULL;
        mLocusEffect.mId = 0;
    } else {
        xlink::EventELink* event = mLocusEffect.mEvent;
        if (event && event->mId == mLocusEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)bb8 + 8), mEventPlayer.mEffects, "Locus");
        copy<2>(&mLocusEffect, (void*)((s32)bb8 + 8));
    }
    bool isAlive = mLocusEffect.isAlive();
    if (isAlive) placeEffect(&mLocusEffect, 5.5f);
    if ((s32)(mStateTimer.mDuration - mStateTimer.mTime) < 0xB4) {
        mStateTimer.mDuration = 0xB4;
        mStateTimer.mRate = 0.0055555557f;
        mStateTimer.mTime = 0;
    }
}

void ObjFlatLightArrow::exitDelete(s32 next)
{

}

void ObjFlatLightArrow::enterDelete()
{
    mIsDead = true;
    mVelocity.y = 0.0f;
    mVelocity.x = 0.0f;
}

void ObjFlatLightArrow::exitBalance(s32 next)
{
    if (mLocusEffect.isAlive()) {
        xlink::EventELink* event = mLocusEffect.mEvent;
        if (event && event->mId == mLocusEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
    }
    if (mGuardEffect.isAlive()) {
        xlink::EventELink* event2 = mGuardEffect.mEvent;
        if (event2 && event2->mId == mGuardEffect.mId) {
            nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
            if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
            event2->mFlags = event2->mFlags & ~4 | 8;
        }
    }
}

void ObjFlatLightArrow::exitPreShot(s32 next)
{

}

void ObjFlatLightArrow::exitReflect(s32 next)
{
    mIsReflected = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void ObjFlatLightArrow::enterBalance()
{
    s32 effect[2];
    if (!mEventPlayer.mEffects) {
        mGuardEffect.mEvent = NULL;
        mGuardEffect.mId = 0;
    } else {
        xlink::EventELink* event = mGuardEffect.mEvent;
        if (event && event->mId == mGuardEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "GanonGuard");
        mGuardEffect = (*(xlink::HandleELink*)effect);
    }
    if (!mGuardEffect.isAlive()) return;
    placeEffect(&mGuardEffect, 6.0f);
}

void ObjFlatLightArrow::enterPreShot()
{
    f32 x;
    mIsStarted = true;
    mIsOnWall = false;
    mVelocity.x = mDirection.x;
    mVelocity.y = mDirection.y;
    mStateTimer.mDuration = 0x3C;
    mStateTimer.mRate = 0.016666668f;
    mStateTimer.mTime = 0;
    playSE(sead::SafeString("SE_LightArrow_SHOT"), NULL);
    sSoundMgr->stopSound(sead::SafeString("SE_LightArrow_SET"), 3);
}

void ObjFlatLightArrow::enterReflect()
{
    mIsReflected = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void ObjFlatLightArrow::moveOnWall()
{
    WallTraceArg arg;
    f32 z;
    f32 x;
    f32 y;
    f32 x3;
    f32 y2;
    f32 z2;
    f32 balanceSpeed;
    f32 balanceSpeedY;
    f32 speedX;
    if (!mIsStarted) {
        mIsOnWall = false;
        z = mPosition.z;
        x = mPosition.x;
        y = mStartPosition.y;
        mPrevWallPosition.z = z;
        mPrevWallPosition.x = x;
        mPrevWallPosition.y = y;
        mWallPosition.z = z;
        mWallPosition.x = x;
        mWallPosition.y = y;
        mJittersTrace = false;
        ActorModel* model = mModel;
        if (model) {
            model->mFlags |= 1;
            mModel->setVisible(false);
        }
    } else {
        f32 directionX = mDirection.x;
        if ((u8)mStateMachine.mState == cState_Balance) {
            balanceSpeed = mBalanceSpeed;
            balanceSpeedY = mBalanceSpeedY;
        } else {
            balanceSpeed = mVelocity.x;
            balanceSpeedY = mVelocity.y;
        }
        bool isOnWall = mIsOnWall;
        field<f32>(&arg, 0x48) = 0.0f;
        arg.mRightTexture = 1.0f;
        arg.mLeftTexture = 1.0f;
        arg.mRangeRate = 1.0f;
        arg.unk64 = 0;
        arg.mModel = NULL;
        arg.mSteepness = 1.0f;
        arg.mIgnoresObstacles = false;
        arg.mIgnoredActors = &arg.mIgnoredActorBuffer[0];
        arg.mKeepsMesh = false;
        arg.mIgnoredActorMax = 4;
        arg.mIgnoredActorNum = 0;
        arg.mIsOnWall = false;
        arg.mAreaWalls = NULL;
        arg.mIsCacheUsed = false;
        arg.mApproach = NULL;
        arg.mActorId = NULL;
        arg.mPolygonIndex = NULL;
        arg.mMove.x = balanceSpeed;
        arg.mMove.y = balanceSpeedY;
        arg.mOffset.x = sead::Vector3f::zero.x;
        arg.mOffset.y = sead::Vector3f::zero.y;
        s32 isMovingRight = directionX > 0.0f ? 1 : 0;
        arg.mOffset.z = sead::Vector3f::zero.z;
        arg.mRangeRate = 1.5f;
        arg.mHeight = 1.2f;
        arg.mRightWidth = 0.6f;
        arg.mLeftWidth = 0.6f;
        arg.mExitRadius = 2.0f;
        arg.mReach = 1.5f;
        if (!isOnWall) {
            x3 = mPosition.x;
            y2 = mPosition.y;
            z2 = mPosition.z;
            arg.mPosition.x = x3;
            arg.mPosition.y = y2;
            arg.mPosition.z = z2;
            arg.mAxes.m[0][0] = 1.0f;
            arg.mAxes.m[0][1] = 0.0f;
            arg.mAxes.m[0][2] = 0.0f;
            arg.mAxes.m[1][0] = 0.0f;
            arg.mAxes.m[1][1] = 1.0f;
            arg.mAxes.m[1][2] = 0.0f;
            arg.mAxes.m[2][0] = 0.0f;
            arg.mAxes.m[2][1] = 0.0f;
            arg.mAxes.m[2][2] = 1.0f;
        } else {
            arg.mModel = mModel;
            sead::Matrix33f* axes = &mWallTracer->mAxes;
            arg.mAxes.m[0][0] = axes->m[0][0];
            arg.mAxes.m[0][1] = axes->m[0][1];
            arg.mAxes.m[0][2] = axes->m[0][2];
            arg.mAxes.m[1][0] = axes->m[1][0];
            arg.mAxes.m[1][1] = axes->m[1][1];
            arg.mAxes.m[1][2] = axes->m[1][2];
            arg.mAxes.m[2][0] = axes->m[2][0];
            arg.mAxes.m[2][1] = axes->m[2][1];
            arg.mAxes.m[2][2] = axes->m[2][2];
            arg.mActorId = &mWallTracer->mActorId;
            arg.mPolygonIndex = &mWallTracer->mPolygonIndex;
            sead::Vector3f* tracerPosition = &mWallTracer->mPosition;
            x3 = tracerPosition->x;
            y2 = tracerPosition->y;
            z2 = tracerPosition->z;
        }
        f32 x4 = -1.0f;
        if (mJittersTrace) {
            mJittersTrace = false;
            x3 = x3 + (sPadMgr->mRandom.getF32() * 2.0f + x4) * 0.1f;
            z2 = z2 + (sPadMgr->mRandom.getF32() * 2.0f + x4) * 0.1f;
        }
        arg.mPosition.x = x3;
        arg.mPosition.y = y2;
        arg.mPosition.z = z2;
        ActorModel* model2 = mModel;
        if (model2) {
            if (isMovingRight == 0) x4 = 1.0f;
            model2->setTextureScaleU(x4);
            mModel->setTextureOffsetU(isMovingRight == 0 ? 0.0f : 1.0f);
            ActorModel* model3 = mModel;
            model3->mFlags &= ~1;
            mModel->setVisible(true);
            Animator* lineAnimator = mLineAnimator;
            if (lineAnimator) {
                lineAnimator->update();
                mLineAnimator->apply(mModel, 0);
            }
            mModel->updateMatrix();
        }
        mWallTracer->trace(&arg);
        WallTracer* wallTracer = mWallTracer;
        s32 i = 0;
        WallTracerWork* tracerWork = sWallTracerWork;
        if (tracerWork->mPolygons.mPtrNum > 0) {
            do {
                WallPolygon* polygon = tracerWork->mPolygons.unsafeAt(i);
                i++;
                (f32&)polygon->mOwnerId = flt((s32)tracerWork->mFreePolygons);
                tracerWork->mFreePolygons = polygon;
            } while (tracerWork->mPolygons.mPtrNum > i);
        }
        tracerWork->mPolygons.mPtrNum = 0;
        s32 j = 0;
        if (tracerWork->mBodyPolygons.mPtrNum > 0) {
            do {
                WallPolygon* bodyPolygon = tracerWork->mBodyPolygons.unsafeAt(j);
                j++;
                (f32&)bodyPolygon->mOwnerId = flt((s32)tracerWork->mFreeBodyPolygons);
                tracerWork->mFreeBodyPolygons = bodyPolygon;
            } while (tracerWork->mBodyPolygons.mPtrNum > j);
        }
        tracerWork->mBodyPolygons.mPtrNum = 0;
        tracerWork->mClipTriangleNum = 0;
        ((sead::ListImpl*)&wallTracer->mSidePolygons)->clear();
        ((sead::ListImpl*)&wallTracer->mUpPolygons)->clear();
        u8 result = mWallTracer->mResult;
        if (result == 0) {
            mJittersTrace = true;
            mIsOnWall = false;
            if (!isOnWall) {
                f32 x21 = mPosition.x;
                f32 y3 = mPosition.y;
                f32 z3 = mPosition.z;
                mPrevWallPosition.x = x21;
                mPrevWallPosition.y = y3;
                mPrevWallPosition.z = z3;
                mWallPosition.x = x21;
                mWallPosition.y = y3;
                mWallPosition.z = z3;
            }
        } else if (result == 2) {
            mJittersTrace = true;
        } else {
            f32 prevX = mWallPosition.x;
            f32 prevZ = mWallPosition.z;
            mIsOnWall = true;
            f32 x23 = mWallPosition.x;
            if (isOnWall) speedX = balanceSpeed;
            mPrevWallPosition.x = x23;
            mPrevWallPosition.y = mWallPosition.y;
            mPrevWallPosition.z = mWallPosition.z;
            sead::Vector3f* newPosition = &mWallTracer->mPosition;
            mWallPosition.x = newPosition->x;
            mWallPosition.y = newPosition->y;
            f32 z5 = newPosition->z;
            if (isOnWall) {
                mWallPosition.z = z5;
                if (speedX == 0.0f) return;
            } else {
                mWallPosition.z = z5;
                if (!isOnWall) return;
            }
            f32 dx = prevX - mWallPosition.x;
            f32 dz = prevZ - z5;
            if (__builtin_sqrtf(dx * dx + dz * dz) < 0.01f) unk460 = 0.5f;
        }
    }
}

void ObjFlatLightArrow::placeEffect(xlink::HandleELink* effect, f32 degreesAhead)
{
    sead::Matrix34f matrix;
    sead::Vector3f position;
    sead::Matrix34f rotation;
    sead::Vector3f direction;
    sead::Vector3f normal;
    f32 x;
    getRingPoint(&position, &normal, &direction, degreesAhead);
    s32 isMovingRight = mVelocity.x > 0.0f ? 1 : 0;
    makeRotationZXY(&rotation, 0, angleOf(direction), (s32)(isMovingRight != 0 ? (void*)(s32)0xF8E38E40 : (void*)0x71C71C0));
    matrix.m[0][0] = 1.0f;
    matrix.m[0][1] = 0.0f;
    matrix.m[0][2] = 0.0f;
    matrix.m[1][0] = 0.0f;
    matrix.m[1][1] = 1.0f;
    matrix.m[1][2] = 0.0f;
    matrix.m[2][0] = 0.0f;
    matrix.m[2][1] = 0.0f;
    matrix.m[2][2] = 1.0f;
    matrix.m[0][3] = position.x;
    matrix.m[1][3] = position.y;
    matrix.m[2][3] = position.z;
    multiplyMatrix(&matrix, &matrix, &rotation);
    xlink::EventELink* event = effect->mEvent;
    if (event && event->mId == effect->mId) event->setMatrix(&matrix);
}

void ObjFlatLightArrow::createModels()
{
    s32 createArg[15];
    AnimRequest request;
    s32 loadArg[20];
    f32 x;
    sead::Heap* prevHeap;
    sead::Heap* prevHeap2;
    mModelHeap.create(false);
    sead::Heap* heap = mModelHeap.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    new (loadArg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(loadArg, 0x8) = 0;
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x20) = 0;
    new ((void*)((s32)loadArg + 0x2C)) sead::SafeString("World");
    field<u8>(loadArg, 0x34) = 7;
    field<s32>(loadArg, 0x24) = 0;
    field<s32>(loadArg, 0x28) = 0;
    field<u8>(loadArg, 0x36) = 0;
    field<u8>(loadArg, 0x37) = 0;
    field<u8>(loadArg, 0x38) = 0;
    new ((void*)((s32)loadArg + 0x3C)) sead::SafeString("Actor/FrescoArrow.bch");
    field<s32>(loadArg, 0x44) = 0;
    field<s32>(loadArg, 0x48) = 0;
    field<u8>(loadArg, 0x4C) = 0;
    field<u8>(loadArg, 0x35) = 2;
    ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)loadArg);
    ModelResource* ptrNum = (ModelResource*)modelResource->mModels.mPtrNum;
    ModelResource* modelResource2 = ptrNum;
    if (modelResource2) ptrNum = *modelResource->mModels.ptrs();
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    if (!modelResource2) ptrNum = NULL;
    ((ModelCreateArg*)createArg)->mModelData = (ModelData*)ptrNum;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mModelKind = 2;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ((ModelCreateArg*)createArg)->unk1D = 1;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    ActorModel* actorModel2 = actorModel;
    if (!sead::IsDerivedFrom<DynamicMeshModel>(actorModel)) actorModel2 = NULL;
    mModel = actorModel2;
    actorModel2->setMeshLayer(0);
    ActorModel* model = mModel;
    model->setPriority(0xEF);
    s32 slot3Index = sLightMgr->getSlot3Index();
    mModel->setLightSet((u16)slot3Index, false, false);
    ActorModel* model2 = mModel;
    model2->mFlags |= 1;
    mModel->setVisible(false);
    void* p = operator new(0xA8);
    void* p2 = p;
    if (p2) {
        new (p2) Animator(1, "\214\365\202\314\226\356\227\240\225\140\211\346\203\175\203\145\203\212\203\101\203\213" /* 光の矢裏描画マテリアル */, 1);
        p = p2;
    }
    mLineAnimator = (Animator*)p;
    mLineAnimator->loadResource(0, "FrescoArrow_linevibrate", modelResource);
    mLineAnimator->bind(0, mModel);
    mLineAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mLineAnimator->play(&request);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    mTracerHeap.create(false);
    sead::Heap* heap5 = mTracerHeap.mHeap;
    if (!heap5) {
        prevHeap2 = (sead::Heap*)1;
    } else {
        prevHeap2 = sHeapMgr->setCurrentHeap(heap5);
    }
    WallTracer* wallTracer_ = new WallTracer();
    mWallTracer = wallTracer_;
    (wallTracer_)->clearActor();
    mIsOnWall = false;
    f32 z = mPosition.z;
    f32 x41 = mPosition.x;
    f32 y = mStartPosition.y;
    mPrevWallPosition.z = z;
    mPrevWallPosition.x = x41;
    mPrevWallPosition.y = y;
    mWallPosition.z = z;
    mWallPosition.x = x41;
    mWallPosition.y = y;
    sead::Heap* heap7 = prevHeap2;
    if ((u32)(s32)prevHeap2 == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap7);
}

// Lets it go on during the event in which it hits Yuga Ganon in the wall.
bool ObjFlatLightArrow::startEvent()
{
    mFlags |= 2;
    mStateTimer.mDuration = 0x258;
    mStateTimer.mRate = 0.0016666667f;
    mStateTimer.mTime = 0;
    return true;
}

void ObjFlatLightArrow::calc()
{
    sead::Vector3f sum;
    sead::Vector3f backSum;
    sead::Vector3f move3;
    sead::Vector3f frontSum;
    sead::Vector3f backOffset;
    sead::Vector3f move2;
    sead::Vector3f frontOffset;
    sead::Vector3f back;
    sead::Vector3f front;
    sead::Vector3f direction;
    sead::Vector3f move;
    f32 x;
    s32 hasRisen;
    f32 y;
    f32 z;
    u32 time = mRiseTimer.mTime;
    u32 duration = mRiseTimer.mDuration;
    if (time < duration) {
        hasRisen = 0;
        mRiseTimer.mTime = (s32)time + 1;
    } else {
        hasRisen = 1;
    }
    if (hasRisen == 0 && mRiseTimer.mTime >= duration) mVelocity.y = 0.0f;
    mStateMachine.execute();
    moveOnWall();
    mPosition = mWallPosition;
    mCollider.mIsEnabled = false;
    if (mShape && mIsOnWall) {
        s32 isSame = mWallPosition.x == mPrevWallPosition.x && mWallPosition.y == mPrevWallPosition.y && mWallPosition.z == mPrevWallPosition.z ? 1 : 0;
        if ((isSame ^ 1) != 0) {
            mCollider.mIsEnabled = true;
            move.setSub(mWallPosition, mPrevWallPosition);
            z = move.z;
            direction.x = move.x;
            direction.z = z;
            direction.y = 0.0f;
            direction.normalize();
            move2.setMul(direction, 0.5f);
            frontOffset = move2;
            frontSum.setAdd(mWallPosition, frontOffset);
            front = frontSum;
            move3.setMul(direction, 0.5f);
            backOffset = move3;
            backSum.setSub(mWallPosition, backOffset);
            f32 z2 = backSum.z;
            y = backSum.y;
            back.x = backSum.x;
            back.z = z2;
            front.y += 0.5f;
            back.y = y + 0.5f;
            sum.setAdd(front, back);
            f32 y2 = sum.y;
            CollisionShape* shape = mShape;
            f32 centerX = sum.x * 0.5f;
            f32 centerZ = sum.z * 0.5f;
            shape->mLastPosition = shape->mPosition;
            shape->mPrevPosition = shape->mPosition;
            shape->mPosition.x = centerX;
            shape->mPosition.y = y2;
            shape->mPosition.z = centerZ;
            f32 y3 = front.y;
            s32 capsule = (s32)((u8*)mShape + 0x58);
            f32 x38 = back.x;
            f32 y4 = back.y;
            f32 z3 = front.z;
            f32 z4 = back.z;
            field<f32>(capsule, 0x0) = front.x;
            field<f32>(capsule, 0x4) = y3;
            field<f32>(capsule, 0x8) = z3;
            field<f32>(capsule, 0xC) = x38;
            field<f32>(capsule, 0x10) = y4;
            field<f32>(capsule, 0x14) = z4;
            field<f32>(capsule, 0x18) = 0.2f;
            mShape->update();
        }
    }
}

void ObjFlatLightArrow::executeHit()
{
    if ((s32)mStateMachine.mTimer > 0x1E) mStateMachine.change(cState_Delete);
}

bool ObjFlatLightArrow::filterHit(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        actor = actorId == cActorId_EnemyMediumGanon ? (Actor*)1 : NULL;
    }
    return (s32)actor;
}

void ObjFlatLightArrow::executeShot()
{
    f32 x;
    u32 riseTime = mRiseTimer.mTime;
    u32 duration = mRiseTimer.mDuration;
    mVelocity.x = mDirection.x > 0.0f ? 0.2f : -0.2f;
    if (riseTime >= duration) {
        mVelocity.y = 0.0f;
    } else {
        mRiseTimer.mTime = (s32)riseTime + 1;
    }
    bool isAlive = mLocusEffect.isAlive();
    if (isAlive) placeEffect(&mLocusEffect, 5.5f);
    u32 stateTime = mStateTimer.mTime;
    if (stateTime >= mStateTimer.mDuration) {
        mStateMachine.change(cState_Delete);
        return;
    }
    mStateTimer.mTime = (s32)stateTime + 1;
    playSE2(sead::SafeString("SE_LightArrow_FLY"), NULL);
}

ObjFlatLightArrow::ObjFlatLightArrow(ActorParam* param)
    : Actor(param)
{
    s32 ownerId;
    mStateMachine.mOwner = NULL;
    mModelHeap.mHeap = NULL;
    mTracerHeap.mHeap = NULL;
    mLineAnimator = NULL;
    mModel = NULL;
    mWallTracer = NULL;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    mWallPosition.x = x;
    mWallPosition.y = y;
    mWallPosition.z = z;
    mPrevWallPosition.x = x;
    mPrevWallPosition.y = y;
    mPrevWallPosition.z = z;
    mIsOnWall = false;
    mIsStarted = false;
    unk460 = 0.0f;
    mDirection = *&sead::Vector3f::zero;
    mJittersTrace = false;
    mStateTimer.mDuration = 0xFFFF;
    mStateTimer.mRate = 0.000015259022f;
    mStateTimer.mTime = 0;
    mShape = NULL;
    s32 v = data_006A13E8;
    s32 v2 = data_006A13EC;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v;
    mHitDelegate.mFunction[1] = v2;
    mBossId = 0;
    mLocusEffect.mEvent = NULL;
    mGuardEffect.mEvent = NULL;
    mSpinAngle = 0;
    mSpinSpeed = 0;
    mIsReflected = false;
    mRiseTimer.mTime = 0;
    mRiseTimer.mDuration = 0;
    mRiseTimer.mRate = 1.0f;
    mDirection.x = (f32)mArgs[0] * 0.1f;
    mDirection.y = (f32)mArgs[1] * 0.1f - 0.2f;
    mDirection.z = 0.0f;
    createModels();
    CollisionShape* collisionShape = createShape(0);
    CollisionShape* capsuleShape = sead::IsDerivedFrom<CollisionShapeCapsule>(collisionShape) ? collisionShape : NULL;
    mShape = capsuleShape;
    if (capsuleShape) {
        capsuleShape->mAttribute = 0xE0;
        ownerId = mId;
        initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
        CollisionShape* shape = mShape;
        shape->mLastPosition = shape->mPosition;
        shape->mPrevPosition = shape->mPosition;
        shape->mPosition = mWallPosition;
        s32 x11 = bits(mWallPosition.x);
        s32 y2 = bits(mWallPosition.y);
        s32 z2 = bits(mWallPosition.z);
        s32 capsule = (s32)((u8*)mShape + 0x58);
        field<s32>(capsule, 0x0) = x11;
        field<s32>(capsule, 0x4) = y2;
        field<s32>(capsule, 0x8) = z2;
        field<s32>(capsule, 0xC) = x11;
        field<s32>(capsule, 0x10) = y2;
        field<s32>(capsule, 0x14) = z2;
        field<f32>(capsule, 0x18) = 0.2f;
        mShape->update();
        mCollider.mIsEnabled = false;
    }
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** found = actorMgr->findNextActor(cActorId_EnemyMediumGanon, actorMgr->mTable.mActors);
    ActorBase* boss = *found;
    if (boss) mBossId = boss->mId;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_PreShot, "cState_PreShot", &ObjFlatLightArrow::enterPreShot, &ObjFlatLightArrow::executePreShot, &ObjFlatLightArrow::exitPreShot);
    mStateMachine.registerState(cState_Shot, "cState_Shot", &ObjFlatLightArrow::enterShot, &ObjFlatLightArrow::executeShot, &ObjFlatLightArrow::exitShot);
    mStateMachine.registerState(cState_Hit, "cState_Hit", &ObjFlatLightArrow::enterHit, &ObjFlatLightArrow::executeHit, &ObjFlatLightArrow::exitHit);
    mStateMachine.registerState(cState_Balance, "cState_Balance", &ObjFlatLightArrow::enterBalance, &ObjFlatLightArrow::executeBalance, &ObjFlatLightArrow::exitBalance);
    mStateMachine.registerState(cState_Reflect, "cState_Reflect", &ObjFlatLightArrow::enterReflect, &ObjFlatLightArrow::executeReflect, &ObjFlatLightArrow::exitReflect);
    mStateMachine.registerState(cState_Delete, "cState_Delete", &ObjFlatLightArrow::enterDelete, &ObjFlatLightArrow::executeDelete, &ObjFlatLightArrow::exitDelete);
    mStateMachine.change(cState_PreShot);
}

ObjFlatLightArrow::~ObjFlatLightArrow()
{

}

void ObjFlatLightArrow::getWallPoint(sead::Vector3f* outPosition, sead::Vector3f* outNormal, sead::Vector3f* outDirection)
{
    sead::Vector3f normal;
    sead::Vector3f move;
    sead::Vector3f difference;
    f32 x;
    f32 y;
    f32 z;
    difference.setSub(mWallPosition, mPrevWallPosition);
    move = difference;
    s32 angle = angleOf(move);
    makeVector(&normal, (s32)(mVelocity.x > 0.0f ? (void*)(s32)0xC0000000 : (void*)0x40000000) + angle, 1.0f);
    if (outPosition) {
        y = mWallPosition.y;
        z = mWallPosition.z;
        outPosition->x = mWallPosition.x;
        outPosition->y = y + 0.6f;
        outPosition->z = z;
    }
    if (outNormal) {
        outNormal->x = normal.x;
        outNormal->y = 0.0f;
        outNormal->z = normal.z;
    }
    if (outDirection) {
        outDirection->x = move.x;
        outDirection->y = move.y;
        outDirection->z = move.z;
        outDirection->y = 0.0f;
    }
}

// The point on the ring of walls of the boss's room that lies ahead of the arrow by an angle.
void ObjFlatLightArrow::getRingPoint(sead::Vector3f* outPosition, sead::Vector3f* outNormal, sead::Vector3f* outDirection, f32 degreesAhead)
{
    s32 segment[3];
    sead::Vector3f center;
    sead::Vector3f fromCenter;
    sead::Vector3f difference;
    f32 x;
    f32 z;
    F3 q1;
    Actor* actor = sActorMgr->mTable.findById(mBossId);
    if (actor) {
        EnemyMediumGanon* boss = sead::DynamicCast<EnemyMediumGanon>(actor);
        if (boss && &boss->mWallRing) {
            x = mVelocity.x;
            center = boss->mWallRing.mCenter;
            center.y = mWallPosition.y;
            s32 isMovingRight = x > 0.0f ? 1 : 0;
            difference.setSub(mWallPosition, center);
            z = difference.z;
            fromCenter.x = difference.x;
            fromCenter.z = z;
            fromCenter.y = 0.0f;
            fromCenter.normalize();
            if (isMovingRight == 0) {
                rotateY(&fromCenter, toInt(degreesAhead * 11930464.0f));
            } else {
                rotateY(&fromCenter, toInt(degreesAhead * -11930464.0f));
            }
            s32 angle = angleOf(fromCenter);
            field<s32>(segment, 0x0) = 0;
            q1 = boss->mWallRing.castRayFromCenter(angle, (s32*)segment);
            f32 hitX = q1.v[0];
            f32 hitY = q1.v[1];
            f32 hitZ = q1.v[2];
            if (outPosition) {
                outPosition->x = hitX;
                outPosition->y = hitY;
                outPosition->z = hitZ;
                outPosition->y = mWallPosition.y + 0.7f;
            }
            if (outNormal) {
                sead::Vector3f* normal = boss->mWallRing.getNormal(field<s32>(segment, 0x0));
                outNormal->x = normal->x;
                outNormal->y = normal->y;
                outNormal->z = normal->z;
            }
            if (!outDirection) return;
            sead::Vector3f* normal2_ = boss->mWallRing.getNormal(field<s32>(segment, 0x0));
            outDirection->x = normal2_->x;
            outDirection->y = normal2_->y;
            outDirection->z = normal2_->z;
            if (isMovingRight == 0) {
                rotateY(outDirection, (s32)(s32)0xC0000000);
                return;
            }
            rotateY(outDirection, 0x40000000);
            return;
        }
    }
    if (outPosition) {
        outPosition->x = mWallPosition.x;
        outPosition->y = mWallPosition.y;
        outPosition->z = mWallPosition.z;
    }
    if (outNormal) {
        outNormal->x = 0.0f;
        outNormal->y = 0.0f;
        outNormal->z = 1.0f;
    }
    if (outDirection) {
        outDirection->x = 1.0f;
        outDirection->y = 0.0f;
        outDirection->z = 0.0f;
    }
}
