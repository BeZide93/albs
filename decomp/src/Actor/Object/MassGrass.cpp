#include "Actor/Object/MassGrass.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcGuardMan.hpp"
#include "Actor/Object/MassGrassBreakKind.hpp"
#include "Actor/Object/MassGrassState.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MassGrassUnitInit.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/TextureHook.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

void func_00235DC8();

s32 MassGrass::startAction(ActionInfo* info)
{
    s32 spawnParam[178];
    s32 index = info ? info->mIndex : 0;
    s32 size = mUnits.mSize;
    MassGrassUnit* unit = (u32)size > (u32)index ? &mUnits.mBuffer[index] : mUnits.mBuffer;
    if (unit->mState == cMassGrassState_Frozen) {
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
    ((ActorParam*)spawnParam)->mAngleY = 0;
    ((ActorParam*)spawnParam)->mAngleZ = 0;
    ((ActorParam*)spawnParam)->mAngleX = 0;
    ((ActorParam*)spawnParam)->mPlacementType = 0;
    ((ActorParam*)spawnParam)->mParentId = 0;
    field<s32>(((ActorParam*)spawnParam), 0x2C0) = 0;
    ((ActorParam*)spawnParam)->reset();
    s32 actorId = getActorId();
    if (actorId != cActorId_MassGrass) {
        s32 actorId2 = getActorId();
        if (actorId2 == cActorId_MassGrassDark) ((ActorParam*)spawnParam)->mProfile = ActorProfile::get(cActorId_ObjGrassLiftDark);
    } else {
        ((ActorParam*)spawnParam)->mProfile = ActorProfile::get(cActorId_ObjGrassLift);
    }
    ((ActorParam*)spawnParam)->mScale = mStartScale;
    ((ActorParam*)spawnParam)->mPosition = mPosition;
    MassGrassUnit* buffer = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer = &buffer[index];
    ((ActorParam*)spawnParam)->mArgs[1] = buffer->mVariation;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)spawnParam), 0);
    if (actorBase && info) {
        info->mActorHandle = actorBase->mId;
        InteractActor* interactActor = sead::DynamicCast<InteractActor>(actorBase);
        if (interactActor) return interactActor->startAction(info);
    }
    return 0;
}

void MassGrass::createUnits()
{
    s32 b1038;
    s32 b38;
    s32 prevHeap;
    CollisionBody* p6;
    s32 actorId = getActorId();
    mUnitHeap.create(false);
    sead::Heap* heap = mUnitHeap.mHeap;
    if (!heap) {
        prevHeap = 1;
    } else {
        prevHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    s32 unitNumToMake = mBlocks.mPtrNum;
    if (unitNumToMake > 0) {
        void* unitBuffer = operator new[](unitNumToMake * 0x104 + 8, NULL, 4);
        if (unitBuffer) {
            field<s32>(unitBuffer, 0x0) = 0x104;
            field<s32>(unitBuffer, 0x4) = unitNumToMake;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)unitBuffer + 0x8, (void*)&func_00235DC8, 0x104, unitNumToMake);
            unitBuffer = (u8*)unitBuffer + 0x8;
        }
        if (unitBuffer) {
            mUnits.mBuffer = (MassGrassUnit*)unitBuffer;
            mUnits.mSize = unitNumToMake;
        }
    }
    if (prevHeap != 1) sHeapMgr->setCurrentHeap((sead::Heap*)prevHeap);
    MassBlock** blocks = mBlocks.ptrs();
    s32 i = -1;
    MassBlock** blocksEnd = &blocks[mBlocks.mPtrNum];
    while (blocks != blocksEnd) {
        i++;
        initUnitModel(i);
        CollisionShape* collisionShape = createShape(0);
        collisionShape->mAttribute = 0x84;
        initUnitShape(i, &(*blocks)->mPosition, collisionShape);
        MassGrassUnit* buffer = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) buffer = &buffer[i];
        buffer->mShape = collisionShape;
        p6 = new CollisionBody();
        MassGrassUnit* buffer2 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) buffer2 = &buffer2[i];
        buffer2->mBody = p6;
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody->mShape = collisionShape;
        b38 = mId;
        (((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody)->setOwner(&b38);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody->mRoom = (u16)mRoom;
        s32 v17 = mUnits.mSize;
        ((u32)v17 > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody->mTouchDelegate = (TouchDelegate*)&((u32)v17 > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mTouchDelegate;
        sCollisionMgr->addStaticBody(((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody, 2);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider.mShape = collisionShape;
        b1038 = mId;
        (&((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider)->setOwner(&b1038);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider.mUserData = i;
        MassGrassUnit* buffer3 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) buffer3 = &buffer3[i];
        buffer3->mCollider.mRoom = (u16)mRoom;
        MassGrassUnit* massGrassUnit = (u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer;
        massGrassUnit->mCollider.mAttr.mHitKind = cHitKind_Object;
        massGrassUnit->mCollider.mAttr.mDamageKind = 0;
        massGrassUnit->mCollider.mAttr.mDamage = 0;
        sCollisionMgr->addCollider(&((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollider, 0xD);
        if (actorId == cActorId_MassGrass || actorId == cActorId_MassGrassDark) {
            ((u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i])->mVariation = (*blocks)->mArgs[1];
            s32 size = mUnits.mSize;
            MassGrassUnit* buffer4 = mUnits.mBuffer;
            if ((u32)size > (u32)i) buffer4 = &buffer4[i];
            if (buffer4->mVariation >= 2) ((u32)size > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mVariation = 0;
            u8 variation = ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mVariation;
            void* textureHook = operator new(0x44);
            if (textureHook) {
                new (textureHook) sead::IDisposer();
                void* p9 = textureHook;
                field<s32>(textureHook, 0x10) = 0;
                field<s32>(textureHook, 0x14) = 0;
                field<s32>(textureHook, 0x18) = (s32)p9;
                field<s32>(textureHook, 0x1C) = 0;
                textureHook = p9;
                field<s32>(p9, 0x20) = 0;
                field<u8>(p9, 0x38) = 0;
                field<s32>(textureHook, 0x0) = (s32)data_006E83AC;
                s32 v26 = data_0069E73C;
                f32 x41 = flt(data_0069E740);
                s32 v27 = (s32)((u8*)textureHook + 0x24);
                if ((s32)((u8*)textureHook + 0x24) != 0) {
                    field<s32>(v27, 0x4) = (s32)textureHook;
                    field<s32>(v27, 0x8) = v26;
                    field<f32>(v27, 0xC) = x41;
                    field<s32>(v27, 0x0) = (s32)data_006F7B6C;
                }
                field<s32>(textureHook, 0x20) = v27;
                field<s32>(textureHook, 0x0) = (s32)data_006E16C8;
                field<s32>(textureHook, 0x3C) = 0;
                field<s32>(textureHook, 0x40) = 0;
            }
            MassGrassUnit* buffer5 = mUnits.mBuffer;
            if ((u32)mUnits.mSize > (u32)i) buffer5 = &buffer5[i];
            buffer5->mTextureHook = (TextureHook*)textureHook;
            void* frozenTextureHook = operator new(0x44);
            if (frozenTextureHook) {
                new (frozenTextureHook) sead::IDisposer();
                void* p12 = frozenTextureHook;
                field<s32>(frozenTextureHook, 0x10) = 0;
                field<s32>(frozenTextureHook, 0x14) = 0;
                field<s32>(frozenTextureHook, 0x18) = (s32)p12;
                field<s32>(frozenTextureHook, 0x1C) = 0;
                frozenTextureHook = p12;
                field<s32>(p12, 0x20) = 0;
                field<u8>(p12, 0x38) = 0;
                field<s32>(frozenTextureHook, 0x0) = (s32)data_006E83AC;
                s32 v30 = data_0069E740;
                f32 x50 = (f32&)data_0069E73C;
                s32 v31 = (s32)((u8*)frozenTextureHook + 0x24);
                if ((s32)((u8*)frozenTextureHook + 0x24) != 0) {
                    field<s32>(v31, 0x4) = (s32)frozenTextureHook;
                    field<f32>(v31, 0x8) = x50;
                    field<s32>(v31, 0xC) = v30;
                    field<s32>(v31, 0x0) = (s32)data_006F7B6C;
                }
                field<s32>(frozenTextureHook, 0x20) = v31;
                field<s32>(frozenTextureHook, 0x0) = (s32)data_006E16C8;
                field<s32>(frozenTextureHook, 0x3C) = 0;
                field<s32>(frozenTextureHook, 0x40) = 0;
            }
            MassGrassUnit* buffer6 = mUnits.mBuffer;
            if ((u32)mUnits.mSize > (u32)i) buffer6 = &buffer6[i];
            buffer6->mFrozenTextureHook = (TextureHook*)frozenTextureHook;
            s32 v32 = mUnits.mSize;
            ActorModel* model = ((u32)v32 > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mModel;
            MassGrassUnit* buffer7 = mUnits.mBuffer;
            H3dResource* h3dResource = model->mModelData->mH3dResource;
            if ((u32)v32 > (u32)i) buffer7 = &buffer7[i];
            H3dTexture** p13 = &buffer7->mTextureHook->mTexture;
            *p13 = h3dResource->mContents->mTextures[variation];
            p13[1] = NULL;
            MassGrassUnit* buffer8 = mUnits.mBuffer;
            H3dTexture** textures = h3dResource->mContents->mTextures;
            if ((u32)mUnits.mSize > (u32)i) buffer8 = &buffer8[i];
            H3dTexture** p14 = &buffer8->mFrozenTextureHook->mTexture;
            *p14 = textures[variation];
            p14[1] = NULL;
            attachMaterialHook(model, 0, (MaterialHook*)((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mTextureHook);
            attachMaterialHook(model, 1, (MaterialHook*)((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mFrozenTextureHook);
            model->setPriority((u8)(variation + 0x24));
        }
        blocks = &blocks[1];
    }
}

void MassGrass::onUnitBreak(s32 index)
{
    s32 v = index * 0x41;
    MassGrassUnit* buffer = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer = (MassGrassUnit*)((u8*)buffer + v * 4);
    ActorModel* model = buffer->mModel;
    if (model) {
        model->setMeshVisible(true, 0);
        model->setMeshVisible(false, 1);
    }
    MassGrassUnit* buffer2 = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer2 = (MassGrassUnit*)((u8*)buffer2 + v * 4);
    sCollisionMgr->removeBody(buffer2->mBody);
    MassGrassUnit* buffer3 = mUnits.mBuffer;
    if ((u32)mUnits.mSize > (u32)index) buffer3 = (MassGrassUnit*)((u8*)buffer3 + v * 4);
    sCollisionMgr->removeCollider(&buffer3->mCollider);
    dropContents(index);
}

MassGrass::~MassGrass()
{

}

s32 MassGrass::getAction(ActionInfo* info)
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
