#include "Actor/Object/MassHammerStop.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/HammerStopState.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_0027BF34();

// Whether the player is within 2 units of a position and looks at it, give or take 40 degrees.
bool MassHammerStop::isPlayerFacing(sead::Vector3f* position)
{
    sead::Vector3f origin;
    sead::Vector3f toPosition;
    s32 angleDiff[2];
    s32 isFacing;
    s32 angle;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    f32 z = playerPosition->z;
    origin.z = z;
    origin.x = x;
    origin.y = y;
    f32 x2 = position->x - x;
    f32 x3 = position->z - z;
    if (x2 * x2 + x3 * x3 < 4.0f) {
        toPosition.setSub(*position, origin);
        f32 toZ = toPosition.z;
        f32 toX = toPosition.x;
        if (toZ == 0.0f && toX == 0.0f) {
            angle = 0;
        } else if (!(toZ >= 0.0f)) {
            if (!(toX >= 0.0f)) {
                if (!(toZ <= toX)) {
                    angle = (s32)(s32)0xC0000000 - atanTable(toZ / toX);
                } else {
                    angle = atanTable(toX / toZ) + (s32)(s32)0x80000000;
                }
            } else if (!(-toZ >= toX)) {
                angle = atanTable(-toZ / toX) + 0x40000000;
            } else {
                angle = (s32)(s32)0x80000000 - atanTable(toX / -toZ);
            }
        } else if (!(toX >= 0.0f)) {
            if (!(toZ >= -toX)) {
                angle = atanTable(toZ / -toX) + (s32)(s32)0xC0000000;
            } else {
                angle = -atanTable(-toX / toZ);
            }
        } else if (!(toZ >= toX)) {
            angle = 0x40000000 - atanTable(toZ / toX);
        } else {
            angle = atanTable(toX / toZ);
        }
        field<s32>(angleDiff, 0x0) = angle - *sPlayerMgr->mPlayerAngle;
        if ((u32)absAngle((s32*)angleDiff) < 0x1C71C71C) {
            isFacing = 1;
            return isFacing;
        }
    }
    isFacing = 0;
    return isFacing;
}

void MassHammerStop::restoreStops()
{
    s32 actorId = getActorId();
    s32 stopNum = mStopNum;
    HammerStop* stops = mStops;
    s32 j = -1;
    CourseWork* courseWork = sActorMgr->mCourseWork;
    for (s32 i = 0; i != stopNum; i++) {
        j++;
        MassBlock** ptrNum = (MassBlock**)mBlocks.mPtrNum;
        MassBlock** p = ptrNum;
        s32 v2 = j;
        HammerStop* stop = &stops[i];
        if ((u32)(s32)p > (u32)v2) ptrNum = mBlocks.ptrs();
        ActorModel* model = stop->mModel;
        MassBlock* block = (u32)(s32)p > (u32)v2 ? ptrNum[j] : NULL;
        f32 blockX = block->mPosition.x;
        f32 blockY = block->mPosition.y;
        f32 blockZ = block->mPosition.z;
        bool isRemoved = courseWork->mHammerStopFlags.isRemoved(j);
        if (isRemoved) {
            if (actorId == cActorId_MassHammerStopLight) {
                blockY -= 0.975f;
            } else {
                model->setMeshVisible(false, 0);
                model->setMeshVisible(true, 1);
            }
            model->mTiltBackRate = 0.0f;
            sCollisionMgr->removeBody(stops[i].mCollisionBody);
            stops[i].mState = cHammerStopState_Down;
        }
        model->setPriority(0x24);
        model->mFlags |= 0x40000000;
        makeRotation(&model->mMatrix, 0, block->mAngleY, 0);
        model->mFlags |= 0x40000000;
        model->mMatrix.m[0][3] = blockX;
        model->mMatrix.m[1][3] = blockY;
        model->mMatrix.m[2][3] = blockZ;
        model->updateMatrix();
    }
}

void MassHammerStop::createStops()
{
    s32 b38[5];
    f32 x;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* newStops = operator new[](ptrNum * 0x28, NULL, 4);
        if (newStops) __aeabi_vec_ctor_nocookie_nodtor(newStops, (void*)&func_0027BF34, 0x28, ptrNum);
        if (newStops) {
            mStops = (HammerStop*)newStops;
            mStopNum = ptrNum;
        }
    }
    MassBlock** p3 = mBlocks.ptrs();
    MassBlock** blocksEnd = &p3[mBlocks.mPtrNum];
    field<s32>(b38, 0x4) = (s32)blocksEnd;
    s32 actorId = getActorId();
    s32 i = 0;
    if (p3 != blocksEnd) {
        field<s32>(b38, 0x8) = (s32)&mSoundSources.mCount;
        do {
            CollisionShape* collisionShape = createShape(0);
            s32 attribute = 0x7E0 & (actorId == cActorId_MassHammerStopDark ? 7 : 3) << 5 | 4;
            field<u16>(b38, 0xC) = attribute;
            collisionShape->mAttribute = attribute;
            collisionShape->mFlags |= 0x2000002;
            MassBlock* block = *p3;
            f32 z = block->mPosition.z;
            f32 shapeY = block->mPosition.y + field<f32>(field<s32>(b38, 0x8), 0x21C);
            collisionShape->mPosition.x = block->mPosition.x;
            collisionShape->mPosition.y = shapeY;
            collisionShape->mPosition.z = z;
            collisionShape->update();
            HammerStop* stops = mStops;
            if ((u32)mStopNum > (u32)i) stops = &stops[i];
            stops->mModel = mModels.at(i);
            if (actorId == cActorId_MassHammerStopDark) {
                (((u32)mStopNum > (u32)i ? &mStops[i] : mStops)->mModel)->setMeshVisible(true, 0);
                (((u32)mStopNum > (u32)i ? &mStops[i] : mStops)->mModel)->setMeshVisible(false, 1);
            }
            HitInfo* hitInfo_ = new HitInfo();
            HammerStop* stops2 = mStops;
            if ((u32)mStopNum > (u32)i) stops2 = &stops2[i];
            stops2->mHitInfo = hitInfo_;
            ((u32)mStopNum > (u32)i ? &mStops[i] : mStops)->mShape = collisionShape;
            CollisionBody* collisionBody_ = new CollisionBody();
            ((u32)mStopNum > (u32)i ? &mStops[i] : mStops)->mCollisionBody = collisionBody_;
            ((u32)mStopNum > (u32)i ? &mStops[i] : mStops)->mCollisionBody->mShape = collisionShape;
            field<s32>(b38, 0x0) = mId;
            (((u32)mStopNum > (u32)i ? &mStops[i] : mStops)->mCollisionBody)->setOwner((s32*)b38);
            ((u32)mStopNum > (u32)i ? &mStops[i] : mStops)->mCollisionBody->mRoom = (u16)mRoom;
            sCollisionMgr->addStaticBody(((u32)mStopNum > (u32)i ? &mStops[i] : mStops)->mCollisionBody, 2);
            p3 = &p3[1];
            i++;
        } while ((u32)(s32)p3 != (u32)field<s32>(b38, 0x4));
    }
}

void MassHammerStop::calc()
{
    f32 x16;
    s32 isDown;
    f32 x;
    s32 i = -1;
    s32 stopNum = mStopNum;
    HammerStop* stops = mStops;
    CourseWork* courseWork = sActorMgr->mCourseWork;
    for (s32 v = 0; v != stopNum; v++) {
        s32 v2 = v * 5;
        i++;
        s32 stop = (s32)((u8*)stops + v2 * 8);
        u8 state = field<u8>(stop, 0x0);
        if (state == 0) {
            ((HitInfo*)field<s32>(stop, 0xC))->reset();
            s32 v6 = v * 5;
            checkHitInRoom((CollisionShape*)field<s32>(stops, v6 * 8 + 0x8), (ContactDelegate*)((u8*)stops + v6 * 8 + 0x14), 0x400, NULL, NULL);
            if (stops[v].mHitInfo->mKind == cHitKind_Hammer) {
                MassBlock* block = mBlocks.at(i);
                bool isFacing = isPlayerFacing(&block->mPosition);
                if (isFacing) {
                    stops[v].mState = cHammerStopState_Sinking;
                    playSEAt("SE_HammerStop_DOWN", &block->mPosition, NULL);
                }
            }
        } else if (state == 1) {
            ActorModel* actorModel = (ActorModel*)field<s32>(stops, v2 * 8 + 0x4);
            s32 actorId = getActorId();
            if (actorId != cActorId_MassHammerStopLight) {
                actorModel->setMeshVisible(false, 0);
                actorModel->setMeshVisible(true, 1);
            } else {
                f32* depth = &stops[v].mDepth;
                f32 oldDepth = *depth;
                f32 step = (0.975f - oldDepth) * 0.2f;
                if (!(step > 0.0f)) step = -step;
                if (step < 0.1f) {
                    step = 0.1f;
                } else if (step > 3.40282347e38f) {
                    step = 3.40282347e38f;
                }
                if (!(oldDepth < 0.975f)) {
                    if (!(oldDepth > 0.975f)) {
                        isDown = 1;
                        goto L86;
                    }
                    x16 = oldDepth - step;
                    if (!(x16 <= 0.975f) && !(x16 > oldDepth)) goto L84;
                } else {
                    x16 = oldDepth + step;
                    if (!(0.975f <= x16) && !(oldDepth > x16)) goto L84;
                }
                isDown = 1;
                *depth = 0.975f;
                goto L86;
            L84:;
                isDown = 0;
                *depth = x16;
            L86:;
                s32 v18 = isDown;
                MassBlock* downBlock = mBlocks.at(i);
                f32 z = downBlock->mPosition.z;
                f32 x17 = downBlock->mPosition.x;
                f32 x18 = downBlock->mPosition.y - stops[v].mDepth;
                actorModel->mFlags |= 0x40000000;
                actorModel->mMatrix.m[0][3] = x17;
                actorModel->mMatrix.m[1][3] = x18;
                actorModel->mMatrix.m[2][3] = z;
                actorModel->updateMatrix();
                f32 tiltRate = 1.0f - stops[v].mDepth * 1.025641f;
                if (tiltRate < 0.0f) {
                    tiltRate = 0.0f;
                } else if (tiltRate > 1.0f) {
                    tiltRate = 1.0f;
                }
                actorModel->mTiltBackRate = mTiltBackRate * tiltRate;
                if (v18 == 0) goto LC4;
            }
            actorModel->mTiltBackRate = 0.0f;
            sCollisionMgr->removeBody(stops[v].mCollisionBody);
            stops[v].mState = cHammerStopState_Down;
            courseWork->mHammerStopFlags.setRemoved(i);
        }
    LC4:;
    }
}

MassHammerStop::~MassHammerStop()
{

}
