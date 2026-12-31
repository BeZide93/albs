#include "Actor/Enemy/EnemyCreepeeStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyCreepee.hpp"
#include "Actor/Object/ObjCreepeeBomb.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Cutscene/DemoAnimList.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/CompareText.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// The index of the animation, which is added if it is new; also loads the model that the animations belong to.
s32 DemoAnimList::add(const sead::SafeString& name, sead::SafeString* modelName)
{
    s32 b78[21];
    s32 index;
    if (modelName) {
        ModelResource* resource = mResource;
        if (!resource) {
            const char* stringTop = modelName->mStringTop;
            char stringTop2 = *stringTop;
            if (stringTop2 != 0) {
                new (b78) sead::SafeString((const char*)data_006C57E0);
                field<s32>(b78, 0x8) = 0;
                field<s32>(b78, 0xC) = 0;
                field<s32>(b78, 0x10) = 32;
                field<s32>(b78, 0x14) = 0;
                field<s32>(b78, 0x18) = 0;
                field<s32>(b78, 0x1C) = 0;
                field<s32>(b78, 0x20) = 0;
                field<s32>(b78, 0x24) = 0;
                field<s32>(b78, 0x28) = 0;
                new ((void*)((s32)b78 + 0x2C)) sead::SafeString("World");
                field<u8>(b78, 0x34) = 7;
                field<u8>(b78, 0x36) = 0;
                field<u8>(b78, 0x37) = 0;
                field<u8>(b78, 0x38) = 0;
                new ((void*)((s32)b78 + 0x3C)) sead::SafeString("");
                field<s32>(b78, 0x44) = 0;
                field<s32>(b78, 0x48) = 0;
                field<u8>(b78, 0x4C) = 1;
                field<u8>(b78, 0x35) = -1;
                const char* stringTop3 = modelName->mStringTop;
                field<s32>(b78, 0x40) = (s32)stringTop3;
                GameResourceMgr* sGameResourceMgr2 = sGameResourceMgr;
                sead::FileDevice* fileDevice = sGameResourceMgr2->findWorldFileDevice(*modelName, -1);
                field<s32>(b78, 0x48) = (s32)fileDevice;
                if (!fileDevice) {
                    index = -1;
                    return index;
                }
                ModelResourceMgr* sModelResourceMgr2 = sModelResourceMgr;
                mResource = sModelResourceMgr2->load((ModelLoadArg*)b78);
            }
        }
    }
    s32 num = mNum;
    s32 i = 0;
    if (num > 0) {
    L43:;
        for (;;) {
            sead::FixedSafeString<30>* fixedSafeString = &mNames[i];
            while (!name.isEqual(*fixedSafeString)) {
                s32 num2 = mNum;
                i++;
                if (num2 <= i) goto L65;
                fixedSafeString = &mNames[0];
                if ((u32)i < 32) goto L43;
            }
            index = i;
            if (i >= 0) return index;
            goto L65;
        }
        index = i;
        if (i >= 0) return index;
    }
L65:;
    s32 newIndex = mNum;
    DemoAnimList* demoAnimList = this;
    if ((u32)newIndex < 32) demoAnimList = (DemoAnimList*)&mNames[newIndex];
    ((sead::BufferedSafeString*)demoAnimList)->copy(name);
    s32 num4 = mNum;
    mNum = num4 + 1;
    index = newIndex;
    return index;
}

DemoAnimList::DemoAnimList()
    : mNum(0), mResource(NULL)
{
    sead::FixedSafeString<30> empty("");
    for (s32 i = 0; i < 32; i++) mNames[i].copy(empty);
}

DemoAnimList::~DemoAnimList()
{
    __aeabi_vec_dtor(this, (void*)&func_00491184, 0x2C, 32);
}

void EnemyCreepee::executeChase()
{
    f32 b20;
    f32 b1c;
    f32 x;
    s32 isTimeOver;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    turnTo(playerPosition, 0x38E38E3, 0.1f);
    s32 speedPhase = mSpeedPhase;
    s32 isNewSwing = speedPhase + 0x1111112 < speedPhase ? 1 : 0;
    mSpeedPhase = speedPhase + 0x1111112;
    s32 circleAngle = getCircleAngle(&b1c, isNewSwing);
    s32 speedPhase2 = mSpeedPhase;
    f32* p = &sSinCosTable[((u32)speedPhase2 >> 0x18) * 4];
    f32 speed = (*p + p[1] * ((f32)(u32)(speedPhase2 & 0xFFFFFF) * 5.9604645e-8f)) * mSpeed;
    f32* p2 = &sSinCosTable[((u32)circleAngle >> 0x18) * 4];
    f32 p22 = p2[2];
    f32 p23 = p2[3];
    mVelocity.x = (*p2 + p2[1] * ((f32)(u32)(circleAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    mVelocity.y = 0.0f;
    mVelocity.z = (p22 + p23 * ((f32)(u32)(circleAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    b20 = mPosition.y;
    chaseRate(&b20, playerPosition->y + 5.0f, 0.1f, 0.005f, 0.02f);
    mVelocity.y = b20 - mPosition.y;
    f32 heightDifference = playerPosition->y - mStartPosition.y;
    if (!(heightDifference > 0.0f)) heightDifference = -heightDifference;
    if (heightDifference < 3.0f && b1c < 10.0f && !sPlayerMgr->isFallingIntoHole()) {
        u32 time = mChaseTimer.mTime;
        u32 duration = mChaseTimer.mDuration;
        u32 v5 = duration;
        if (time < v5) {
            duration = (s32)time + 1;
            isTimeOver = 0;
        } else {
            isTimeOver = 1;
        }
        s32 isAttackWanted = isTimeOver & isNewSwing;
        if ((time >= v5) == 0) mChaseTimer.mTime = duration;
        if (isAttackWanted != 0) mStateMachine.change(cState_AttackSt);
    } else {
        mStateMachine.change(cState_GoHome);
    }
}

s32 EnemyCreepee::getCircleAngle(f32* outDistance, bool isNewSwing)
{
    sead::Vector3f nextPosition;
    sead::Vector3f fromPlayer;
    f32 z;
    f32 x;
    f32 wantedDistance;
    fromPlayer.setSub(mPosition, *Actor::getPlayerPosition());
    fromPlayer.z *= 1.6f;
    s32 angleFromPlayer = angleOf(fromPlayer);
    f32 x8 = fromPlayer.x;
    z = fromPlayer.z;
    s32 v3 = angleFromPlayer;
    f32 distance = __builtin_sqrtf(x8 * x8 + z * z);
    *outDistance = distance;
    if (isNewSwing) {
        mSpeedPhase = 0;
        f32 speed = 0.05f;
        f32 x11 = getRandom()->getF32() * 1.0f;
        if (!(x11 <= 0.0f)) speed = x11 >= 1.0f ? 0.075f : speed + 0.025000002f * x11;
        mSpeed = speed;
        if ((v3 & 0x20000000) == 0) {
            mIsClockwise = true;
        } else {
            mIsClockwise = false;
        }
    }
    if (distance < 4.75f) {
        wantedDistance = 4.95f;
    } else {
        f32 x13 = getRandom()->getF32();
        s32 v4 = toInt(x13 * 1.0f * 47721856.0f) + mDistancePhase;
        mDistancePhase = v4;
        f32* p = &sSinCosTable[((u32)v4 >> 0x18) * 4];
        wantedDistance = 4.75f;
        f32 distanceRate = (*p + p[1] * ((f32)(u32)(v4 & 0xFFFFFF) * 5.9604645e-8f) + 1.0f) * 0.5f;
        if (!(distanceRate <= 0.0f)) wantedDistance = distanceRate >= 1.0f ? 6.75f : wantedDistance + 2.0f * distanceRate;
    }
    bool isClockwise = mIsClockwise;
    nextPosition.x = 0.0f;
    nextPosition.y = 0.0f;
    nextPosition.z = wantedDistance;
    rotateY(&nextPosition, isClockwise ? v3 + (s32)(s32)0xFE93E93F : v3 + 0x16C16C1);
    nextPosition.z *= 0.625f;
    fromPlayer.z *= 0.625f;
    nextPosition.setSub(nextPosition, fromPlayer);
    return angleOf(nextPosition);
}

void EnemyCreepee::executeAttack()
{
    s32 b1030;
    sead::Vector3f mouthPosition;
    f32 b30;
    f32 b24;
    f32 x;
    bool v = sPlayerMgr->isFallingIntoHole();
    if (!v) {
        turnTo(Actor::getPlayerPosition(), 0x38E38E3, 0.1f);
        b30 = mSpeed;
        s32 attackAngle = getAttackAngle(&b30, NULL, NULL);
        s32 speedPhase = mSpeedPhase;
        f32* p = &sSinCosTable[((u32)speedPhase >> 0x18) * 4];
        f32* p2 = &sSinCosTable[((u32)attackAngle >> 0x18) * 4];
        f32 speed = (*p + p[1] * ((f32)(u32)(speedPhase & 0xFFFFFF) * 5.9604645e-8f)) * b30;
        f32 p22 = p2[1];
        f32 p23 = *p2;
        b24 = mPosition.y;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        chaseRate(&b24, playerPosition->y + 1.25f, 0.15f, 0.01f, 3.40282347e38f);
        f32 stepY = b24 - mPosition.y;
        f32 x9 = p2[2] + p2[3] * ((f32)(u32)(attackAngle & 0xFFFFFF) * 5.9604645e-8f);
        mVelocity.x = (p23 + p22 * ((f32)(u32)(attackAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        mVelocity.y = stepY;
        mVelocity.z = x9 * speed;
    }
    bool isDropFrame = isAnimFrame(10.0f);
    if (!isDropFrame) {
        bool isOver = isAnimEnd();
        if (isOver) mStateMachine.change(cState_AttackWait);
    } else {
        s32 mouthJoint = mMouthJoint;
        sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[mouthJoint];
        mouthPosition.x = matrix34f->m[0][3];
        mouthPosition.y = matrix34f->m[1][3];
        mouthPosition.z = matrix34f->m[2][3];
        s32 actorId = getActorId();
        s32 isIce = actorId == cActorId_EnemyIceCreepee ? 1 : 0;
        b1030 = mAngle;
        spawnCreepeeBomb(&mouthPosition, &b1030, mId, isIce);
    }
}

void EnemyCreepee::executeGoHome()
{
    sead::Vector3f home;
    f32 x;
    f32 y = mStartPosition.y;
    f32 z = mStartPosition.z;
    home.x = mStartPosition.x;
    home.y = y;
    home.z = z;
    chaseRate(&mPosition.y, y + 5.0f, 0.1f, 0.3f, 0.3f);
    home.y = mPosition.y;
    walkTo(&home, 0x38E38E3, 0.05f, 0.1f);
    f32 x7 = home.x - mPosition.x;
    f32 x8 = home.z - mPosition.z;
    if (x7 * x7 + x8 * x8 >= 0.010000001f) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 heightDifference = playerPosition->y - mStartPosition.y;
        if (!(0.0f < heightDifference)) heightDifference = -heightDifference;
        if (heightDifference < 3.0f) {
            f32 x10 = playerPosition->x - mPosition.x;
            f32 x11 = playerPosition->z - mPosition.z;
            if (x10 * x10 + x11 * x11 <= 42.25f) mStateMachine.change(cState_Chase);
        }
    } else {
        mStateMachine.change(cState_Wait);
    }
}

void EnemyCreepee::enterDie()
{
    die(-1);
}

void EnemyCreepee::executeAttackSt()
{
    f32 b40;
    s32 b3c[3];
    s32 b30[1];
    f32 b2c;
    f32 x;
    turnTo(Actor::getPlayerPosition(), 0x38E38E3, 0.1f);
    s32 nextPhase = mSpeedPhase + 0x1111112;
    mSpeedPhase = nextPhase;
    if ((u32)nextPhase >= 0x40000000) mSpeedPhase = 0x40000000;
    field<u8>(b30, 0x0) = 0;
    field<u8>(b3c, 0x0) = 0;
    b40 = mSpeed;
    s32 attackAngle = getAttackAngle(&b40, (bool*)b3c, (bool*)b30);
    s32 speedPhase = mSpeedPhase;
    f32* p = &sSinCosTable[((u32)speedPhase >> 0x18) * 4];
    f32* p2 = &sSinCosTable[((u32)attackAngle >> 0x18) * 4];
    f32 speed = (*p + p[1] * ((f32)(u32)(speedPhase & 0xFFFFFF) * 5.9604645e-8f)) * b40;
    f32 p22 = p2[1];
    f32 p23 = *p2;
    b2c = mPosition.y;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    bool isAtHeight = chaseRate(&b2c, playerPosition->y + 1.25f, 0.15f, 0.01f, 3.40282347e38f);
    f32 stepY = b2c - mPosition.y;
    f32 x9 = p2[2] + p2[3] * ((f32)(u32)(attackAngle & 0xFFFFFF) * 5.9604645e-8f);
    mVelocity.x = (p23 + p22 * ((f32)(u32)(attackAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    mVelocity.y = stepY;
    mVelocity.z = x9 * speed;
    s32 isInPlace = isAtHeight & field<s8>(b3c, 0x0);
    field<u8>(b3c, 0x0) = isInPlace;
    if (isInPlace == 0) {
        if (field<u8>(b30, 0x0) != 0 || (s32)mStateMachine.mTimer >= 0x5A || sPlayerMgr->isFallingIntoHole()) mStateMachine.change(cState_Hovering);
    } else {
        mStateMachine.change(cState_Attack);
    }
}

void EnemyCreepee::executeHovering()
{
    f32 b10;
    b10 = mPosition.y;
    mVelocity.y = 0.0f;
    s32 isAtHeight = chaseRate(&b10, Actor::getPlayerPosition()->y + 5.0f, 0.1f, 0.3f, 0.3f);
    mVelocity.y = b10 - mPosition.y;
    if (isAtHeight != 0) mStateMachine.change(cState_Chase);
}

void EnemyCreepee::enterWait()
{
    changeAnim(0, -1, 0);
}

void EnemyCreepee::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 8 : 1);
}

void EnemyCreepee::enterChase()
{
    f32 b18;
    changeAnim(0, -1, 0);
    getCircleAngle(&b18, true);
    f32 x5 = getRandom()->getF32() * 1.0f;
    f32 frames = 30.0f;
    if (!(x5 <= 0.0f)) frames = x5 >= 1.0f ? 60.0f : frames + frames * x5;
    s32 chaseFrames = toUInt(frames);
    mChaseTimer.mDuration = chaseFrames;
    if (chaseFrames == 0) {
        mChaseTimer.mRate = 0.0f;
    } else {
        mChaseTimer.mRate = 1.0f / (f32)(u32)chaseFrames;
    }
    mChaseTimer.mTime = 0;
}

void EnemyCreepee::executeAttackWait()
{
    if (isAnimEnd()) mStateMachine.change(cState_Hovering);
}

void EnemyCreepee::enterAttack()
{
    changeAnim(1, -1, 0);
    mSpeed = 0.05f;
}

void EnemyCreepee::enterGoHome()
{
    f32 x;
    changeAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

// The angle to the spot 4.25 away from the player on the nearest of the four sides.
s32 EnemyCreepee::getAttackAngle(f32* speed, bool* outIsNear, bool* outIsFar)
{
    sead::Vector3f fromPlayer;
    sead::Vector3f offset;
    f32 z;
    f32 x;
    s32 isFar;
    sead::Vector3f* vector3f = Actor::getPlayerPosition();
    fromPlayer.setSub(mPosition, *vector3f);
    fromPlayer.z *= 1.6f;
    s32 angleFromPlayer = angleOf(fromPlayer);
    f32 x8 = fromPlayer.x;
    z = fromPlayer.z;
    f32 distanceSq = x8 * x8 + z * z;
    if (distanceSq <= 23.5225f && outIsNear) *outIsNear = true;
    f32 newSpeed = 0.0f;
    if (outIsFar) {
        if (!(45.5625f <= distanceSq)) {
            f32 heightDifference = vector3f->y - mStartPosition.y;
            if (!(heightDifference > newSpeed)) heightDifference = -heightDifference;
            if (heightDifference < 3.0f) {
                isFar = 0;
                goto L31;
            }
        }
        isFar = 1;
    L31:;
        *outIsFar = isFar;
    }
    offset.x = newSpeed;
    offset.y = newSpeed;
    f32 x12 = 4.25f;
    s32 side = (u32)(angleFromPlayer + 0x20000000) >> 0x1E;
    offset.z = newSpeed;
    if (side != 0) {
        if (side != 1) {
            x12 = -4.25f;
            if (side == 2) goto L41;
            if (side != 3) goto L44;
        }
        offset.x = x12;
        goto L44;
    }
L41:;
    offset.z = x12;
L44:;
    fromPlayer.setSub(fromPlayer, offset);
    f32 x17 = fromPlayer.x;
    f32 z2 = fromPlayer.z;
    f32 leftSq = x17 * x17 + z2 * z2;
    if (leftSq >= 0.010000001f) {
        if (leftSq >= 1.0f) goto L5C;
        f32 speed2 = *speed;
        if (!(leftSq <= newSpeed)) newSpeed = leftSq < 1.0f ? newSpeed + speed2 * leftSq : speed2;
    }
    *speed = newSpeed;
L5C:;
    fromPlayer.z *= 0.625f;
    return angleOf(fromPlayer) + (s32)(s32)0x80000000;
}

void EnemyCreepee::exitHovering(s32 next)
{
    setAnimSpeed(1.0f);
}

void EnemyCreepee::enterAttackSt()
{
    changeAnim(0, -1, 0);
    mSpeedPhase = 0;
    mSpeed = 0.3f;
}

void EnemyCreepee::enterHovering()
{
    f32 x;
    if (getAnim() == 2) {
        changeAnim(0, 0, 0);
    } else {
        changeAnim(0, -1, 0);
    }
    setAnimSpeed(2.0f);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyCreepee::enterReaction()
{

}

void EnemyCreepee::enterAttackWait()
{
    f32 x;
    changeAnim(2, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}
