#include "Actor/Object/MassGrassHole.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassGrassBreakKind.hpp"
#include "Actor/Object/MassGrassState.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/CameraActivate.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

void func_00235DC8();

s32 MassGrassHole::startAction(ActionInfo* info)
{
    s32 param[178];
    s32 index = info ? info->mIndex : 0;
    s32 size = mUnits.mSize;
    MassGrassUnit* massGrassUnit = (u32)size > (u32)index ? &mUnits.mBuffer[index] : mUnits.mBuffer;
    if (massGrassUnit->mState == cMassGrassState_Frozen) {
        breakUnit(index, cMassGrassBreakKind_BreakIce);
        return 0;
    }
    ((u32)size > (u32)index ? &mUnits.mBuffer[index] : mUnits.mBuffer)->mState = cMassGrassState_Lifted;
    breakUnit(index, cMassGrassBreakKind_Lift);
    CollisionShape* shape = ((u32)mUnits.mSize > (u32)index ? &mUnits.mBuffer[index] : mUnits.mBuffer)->mCollider.mShape;
    if (shape) {
        mPosition = shape->mPosition;
        mPosition.y -= mShapeOffsetY;
    }
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjGrassLiftDark);
    ((ActorParam*)param)->mScale = mStartScale;
    ((ActorParam*)param)->mPosition = mPosition;
    MassGrassUnit* buffer = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer = &buffer[index];
    ((ActorParam*)param)->mArgs[1] = buffer->mVariation;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
    if (actorBase && info) {
        info->mActorHandle = actorBase->mId;
        InteractActor* interactActor = sead::DynamicCast<InteractActor>(actorBase);
        if (interactActor) return interactActor->startAction(info);
    }
    return 0;
}

void MassGrassHole::postCalc(s32 result)
{
    Actor::postCalc(result);
    if (result == 0 || isPreloading()) {
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(sEventMgr->mCurrent);
        if (roomChangeEvent || isPreloading()) {
            MassBlock** p = mBlocks.ptrs();
            s32 i = -1;
            MassBlock** p2 = &p[mBlocks.mPtrNum];
            while (p != p2) {
                i++;
                Animator** animatorSlot = &mHoleAnimators[safeIndex(i, 0xA)];
                if (*animatorSlot && (u32)mHoleModels.mPtrNum > (u32)i) {
                    ActorModel* holeModel = mHoleModels.unsafeAt(i);
                    if (holeModel) mHoleAnimators[safeIndex(i, 0xA)]->apply(holeModel, 1);
                }
                p = &p[1];
            }
        }
    }
}

void MassGrassHole::createHoleModels()
{
    AnimRequest request;
    sead::Heap* heap3;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum <= 0) return;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mHoleModels, ptrNum, NULL, 4);
    sead::Heap* heap = sead::Heap::getCurrent();
    mHoleHeap.create(false);
    sead::Heap* heap2 = mHoleHeap.mHeap;
    if (!heap2) {
        heap3 = (sead::Heap*)1;
    } else {
        heap3 = sHeapMgr->setCurrentHeap(heap2);
    }
    MassBlock** p2 = mBlocks.ptrs();
    s32 i = -1;
    MassBlock** blocksEnd = &p2[mBlocks.mPtrNum];
    while (p2 != blocksEnd) {
        i++;
        u32 maxAllocatableSize = heap->getMaxAllocatableSize(4);
        if (maxAllocatableSize < 0x400) break;
        ActorModel* actorModel = createActorModel(mProfile, 1, 1, 0, 0, 0);
        if (actorModel) {
            MassBlock* block = *p2;
            actorModel->mFlags |= 0x40000000;
            makeMatrix(&actorModel->mMatrix, block->mAngleX, block->mAngleY, &block->mPosition);
            MassBlock* block2 = *p2;
            actorModel->mFlags |= 0x40000000;
            actorModel->mScale = block2->mScale;
            actorModel->updateMatrix();
            actorModel->setPriority(0x24);
            ModelResource* modelResource = mProfile->mModelResources[1];
            mHoleAnimators[safeIndex(i, 0xA)] = createAnimator(1, false);
            s32 blockArg = (s16)(*p2)->mArgs[3];
            if (blockArg >= 2) blockArg = 0;
            mHoleAnimators[safeIndex(i, 0xA)]->loadResource(0, "GrassHole", modelResource);
            mHoleAnimators[safeIndex(i, 0xA)]->createBuffers(-1, -1, NULL);
            request.mTrackNumMax = 3;
            request.mTracks = &request.mTrackBuffer[0];
            request.mBlendFrames = 0xA;
            request.mTrackBuffer[0].mAnim = 0;
            request.mKeepsPrevMoving = false;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            mHoleAnimators[safeIndex(i, 0xA)]->play(&request);
            f32 frame = (f32)blockArg;
            AnimTrack* tracks = mHoleAnimators[safeIndex(i, 0xA)]->mTracks;
            if (tracks->mFrame != (f32)blockArg) {
                tracks->mFrame = frame;
                tracks->mIsFrameSet = true;
            }
            mHoleAnimators[safeIndex(i, 0xA)]->apply(actorModel, 0);
            mHoleModels.pushBack(actorModel);
        }
        p2 = &p2[1];
    }
    sead::Heap* heap4 = heap3;
    if ((u32)(s32)heap4 == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap4);
}

void MassGrassHole::createUnits()
{
    s32 b1030;
    s32 b30;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* p = operator new[](ptrNum * 0x104 + 8, NULL, 4);
        if (p) {
            field<s32>(p, 0x0) = 0x104;
            field<s32>(p, 0x4) = ptrNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x8, (void*)&func_00235DC8, 0x104, ptrNum);
            p = (u8*)p + 0x8;
        }
        if (p) {
            mUnits.mBuffer = (MassGrassUnit*)p;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = -1;
    MassBlock** blocksEnd = &p3[mBlocks.mPtrNum];
    while (p3 != blocksEnd) {
        i++;
        initUnitModel(i);
        LightMgr* sLightMgr2 = sLightMgr;
        if (sLightMgr2) {
            s32 mainSlotIndex = sLightMgr2->getMainSlotIndex();
            (((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mModel)->setLightSet((u16)mainSlotIndex, false, false);
        }
        CollisionShape* collisionShape = createShape(0);
        collisionShape->mAttribute = 0x84;
        initUnitShape(i, &(*p3)->mPosition, collisionShape);
        sead::Buffer<MassGrassUnit>* unit = &mUnits;
        s32 v8 = mUnits.mSize;
        s32 v9 = i;
        if ((u32)v8 > (u32)v9) unit = (sead::Buffer<MassGrassUnit>*)&unit->mBuffer[i];
        if ((u32)v8 <= (u32)v9) unit = (sead::Buffer<MassGrassUnit>*)unit->mBuffer;
        field<s32>(unit, 0xC) = (s32)(mHoleModels.at(i));
        (((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mHoleModel)->setMeshVisible(true, 0);
        (((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mHoleModel)->setMeshVisible(false, 1);
        ActorModel* holeModel = ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mHoleModel;
        holeModel->mFlags |= 0x90000;
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mShape = collisionShape;
        CollisionBody* p5 = new CollisionBody();
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody = p5;
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody->mShape = collisionShape;
        b30 = mId;
        (((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody)->setOwner(&b30);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody->mRoom = (u16)mRoom;
        s32 v17 = mUnits.mSize;
        ((u32)v17 > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody->mTouchDelegate = (TouchDelegate*)&((u32)v17 > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mTouchDelegate;
        sCollisionMgr->addStaticBody(((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody, 2);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider.mShape = collisionShape;
        b1030 = mId;
        (&((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider)->setOwner(&b1030);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider.mUserData = i;
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider.mRoom = (u16)mRoom;
        MassGrassUnit* massGrassUnit = (u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer;
        massGrassUnit->mCollider.mAttr.mHitKind = cHitKind_Object;
        massGrassUnit->mCollider.mAttr.mDamageKind = 0;
        massGrassUnit->mCollider.mAttr.mDamage = 0;
        sCollisionMgr->addCollider(&((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider, 0xD);
        p3 = &p3[1];
    }
}

void MassGrassHole::onUnitBreak(s32 index)
{
    s32 unitOffset = index * 0x41;
    MassGrassUnit* buffer = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer = (MassGrassUnit*)((u8*)buffer + unitOffset * 4);
    ActorModel* model = buffer->mModel;
    if (model) {
        model->setMeshVisible(false, 0);
        model->setMeshVisible(false, 1);
    }
    MassGrassUnit* buffer2 = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer2 = (MassGrassUnit*)((u8*)buffer2 + unitOffset * 4);
    ActorModel* holeModel = buffer2->mHoleModel;
    if (holeModel) {
        holeModel->setMeshVisible(false, 0);
        holeModel->setMeshVisible(true, 1);
    }
    MassGrassUnit* buffer3 = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer3 = (MassGrassUnit*)((u8*)buffer3 + unitOffset * 4);
    sCollisionMgr->removeBody(buffer3->mBody);
    MassGrassUnit* buffer4 = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer4 = (MassGrassUnit*)((u8*)buffer4 + unitOffset * 4);
    sCollisionMgr->removeCollider(&buffer4->mCollider);
    s32 ptrNum = mBlocks.mPtrNum;
    MassBlock* block = (MassBlock*)(mBlocks.at(index))->mFlagNums[0];
    if (!block) return;
    if ((u32)ptrNum > (u32)index) block = mBlocks.unsafeAt(index);
    if ((u32)ptrNum <= (u32)index) block = NULL;
    block->setFlag(0, true);
}

MassGrassHole::~MassGrassHole()
{

}

s32 MassGrassHole::getAction(ActionInfo* info)
{
    s32 v;
    if (!info) {
        v = 0;
    } else {
        s32 index = info->mIndex;
        CollisionShape* shape = ((u32)mUnits.mSize > (u32)index ? &mUnits.mBuffer[index] : mUnits.mBuffer)->mCollider.mShape;
        info->mPosition = shape->mPosition;
        v = 4;
        info->mPosition.y -= mShapeOffsetY;
    }
    return v;
}

s32 MassGrassHole::getLightSlotIndex(ActorModel* model)
{
    s16 placedRoom = mPlacedRoom;
    ModelData* modelData = model->mModelData;
    if (placedRoom < 0) placedRoom = mRoom;
    LightMgr* sLightMgr2 = sLightMgr;
    if (modelData != mUnits.mBuffer->mModel->mModelData) return sLightMgr2->getSlot3Index(placedRoom);
    return sLightMgr2->getMainSlotIndex(placedRoom);
}
