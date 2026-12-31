#include "Actor/Object/MassYukaPera.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassFire.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassYukaPeraState.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void func_0030200C();

void MassYukaPera::createAnimators()
{
    AnimRequest request;
    s32 animName[3];
    s32 i = 0;
    s32 v = i;
    ActorProfile* profile = mProfile;
    do {
        void* p = operator new(0xA8);
        void* p2 = p;
        if (p2) {
            const char* p3 = sEmptyString.cstr();
            new (((sead::SafeString*)animName)) sead::SafeString(p3);
            new (p2) Animator(1, p3, 1);
            p = p2;
        }
        s32 v3 = (s32)((u8*)this + i * 4);
        field<s32>(v3, 0x624) = (s32)p;
        ModelResource* modelResources = profile->mModelResources[0];
        ((void (*)(s32, s32))field<s32>(field<s32>(this, 0x0), 0x6C))((s32)((sead::SafeString*)animName), (s32)this);
        ((Animator*)field<s32>(v3, 0x624))->loadResource(0, (*(sead::SafeString*)animName), modelResources);
        ((Animator*)field<s32>(v3, 0x624))->createBuffers(-1, -1, NULL);
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mTrackNum = 1;
        request.mKeepsPrevMoving = v;
        request.mTrackBuffer[0].mAnim = v;
        request.mTrackBuffer[0].mStartFrame = (f32)i;
        request.mTrackBuffer[0].mSpeed = 0.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        request.mBlendFrames = v;
        ((Animator*)field<s32>(v3, 0x624))->play(&request);
        i++;
    } while (i < 4);
}

void MassYukaPera::fallUnit(MassYukaPeraUnit* unit)
{
    sead::Vector3f position;
    s32 effect[2];
    f32 y;
    f32 z;
    f32 x;
    ActorModel* model = unit->mModel;
    s32 timer = unit->mTimer + 1;
    unit->mTimer = timer;
    if ((u32)timer >= 0x28) {
        unit->mState = cMassYukaPeraState_Gone;
        model->setVisible(false);
        u8 index = unit->mIndex;
        xlink::UserInstanceELink* userInstanceELink = (xlink::UserInstanceELink*)field<s32>(index < (u32)mBlockEvents.mPtrNum ? mBlockEvents.mPtrs[index] : NULL, 0x24);
        if (userInstanceELink) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), userInstanceELink, "Valley");
        return;
    }
    model->mFlags |= 0x40000000;
    f32 rate = (f32)(u32)timer * 0.025f;
    f32 scale = 1.0f - rate * rate;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
    y = unit->mPosition.y;
    z = unit->mPosition.z;
    position.x = unit->mPosition.x;
    position.y = y;
    position.z = z;
    position.y = y - rate * rate * 2.0f;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, toInt(rate * rate * -2028178944.0f * 1.7f), unit->mAngle, &position);
    model->updateMatrix();
}

void MassYukaPera::init()
{
    createAnimators();
    createUnits();
}

void MassYukaPera::createUnits()
{
    s32 b3c[4];
    CollisionBody* body;
    f32 x;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* p = operator new[](ptrNum * 0x28, NULL, 4);
        if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_0030200C, 0x28, ptrNum);
        if (p) {
            mUnits.mBuffer = (MassYukaPeraUnit*)p;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** block = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** end = &block[mBlocks.mPtrNum];
    while (block != end) {
        CollisionShape* collisionShape = createShape(0);
        MassBlock* blockParam = *block;
        f32 z = blockParam->mPosition.z;
        f32 height = blockParam->mPosition.y - 0.25f;
        collisionShape->mPosition.x = blockParam->mPosition.x;
        collisionShape->mPosition.y = height;
        collisionShape->mPosition.z = z;
        collisionShape->update();
        collisionShape->mAttribute = 1;
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mShape = collisionShape;
        body = new CollisionBody();
        field<s32>(body, 0x18) = (s32)collisionShape;
        (body)->update();
        field<s32>(b3c, 0x0) = mId;
        (body)->setOwner((s32*)b3c);
        field<u16>(body, 0x2C) = (u16)mRoom;
        sCollisionMgr->addStaticBody(body, 2);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mBody = body;
        MassYukaPeraUnit* size = (MassYukaPeraUnit*)mUnits.mSize;
        MassYukaPeraUnit* massYukaPeraUnit = size;
        s32 v13 = i;
        if ((u32)(s32)massYukaPeraUnit > (u32)v13) size = &mUnits.mBuffer[i];
        if ((u32)(s32)massYukaPeraUnit <= (u32)v13) size = mUnits.mBuffer;
        size->mModel = mModels.at(i);
        ActorModel* model = ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mModel;
        model->setPriority(0x24);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mState = cMassYukaPeraState_Wait;
        MassYukaPeraUnit* buffer = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) buffer = &buffer[i];
        s32 args = (s16)(*block)->mArgs[0];
        buffer->mTimer = args * 0x14;
        MassYukaPeraUnit* buffer2 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) buffer2 = &buffer2[i];
        buffer2->mFlagNum = (*block)->mFlagNums[0];
        MassYukaPeraUnit* buffer3 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) buffer3 = &buffer3[i];
        buffer3->mFlagKind = (*block)->mFlagKinds[0];
        MassYukaPeraUnit* size2 = (MassYukaPeraUnit*)mUnits.mSize;
        MassYukaPeraUnit* massYukaPeraUnit2 = size2;
        s32 v16 = i;
        if ((u32)(s32)massYukaPeraUnit2 > (u32)v16) size2 = &mUnits.mBuffer[i];
        MassBlock* p33 = *block;
        if ((u32)(s32)massYukaPeraUnit2 <= (u32)v16) size2 = mUnits.mBuffer;
        size2->mPosition = p33->mPosition;
        MassYukaPeraUnit* size3 = (MassYukaPeraUnit*)mUnits.mSize;
        MassYukaPeraUnit* massYukaPeraUnit3 = size3;
        s32 v17 = i;
        if ((u32)(s32)massYukaPeraUnit3 > (u32)v17) size3 = &mUnits.mBuffer[i];
        MassBlock* p34 = *block;
        if ((u32)(s32)massYukaPeraUnit3 <= (u32)v17) size3 = mUnits.mBuffer;
        size3->mAngle = p34->mAngleY;
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mIndex = i;
        s32 animIndex = (s16)(*block)->mArgs[1];
        if (animIndex < 0) {
            animIndex = 0;
        } else if (animIndex > 4) {
            animIndex = 4;
        }
        s32 v18 = (s32)((u8*)this + animIndex * 4);
        ((Animator*)field<s32>(v18, 0x624))->markAnimatedMaterials(((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mModel);
        ((Animator*)field<s32>(v18, 0x624))->apply(((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mModel, 1);
        block = &block[1];
        i++;
    }
}

MassYukaPeraUnit::MassYukaPeraUnit()
{
    mModel = NULL;
    mShape = NULL;
    mBody = NULL;
    mAngle = 0;
}

void MassYukaPera::calc()
{
    s32 size = mUnits.mSize;
    MassYukaPeraUnit* buffer = mUnits.mBuffer;
    for (s32 i = 0; i != size; i++) {
        MassYukaPeraUnit* unit = &buffer[i];
        MassYukaPeraState state = unit->mState;
        if (state == cMassYukaPeraState_Wait) {
            if (sMapMgr->isFlagOn(unit->mFlagNum, unit->mFlagKind)) unit->mState = cMassYukaPeraState_Delay;
        } else if (state == cMassYukaPeraState_Delay) {
            s32 timer = unit->mTimer;
            if (timer != 0) {
                unit->mTimer = timer - 1;
            } else {
                unit->mState = cMassYukaPeraState_Fall;
                sCollisionMgr->removeBody(unit->mBody);
                playSEAt("SE_YukaPera_FALL_START", &unit->mPosition, NULL);
            }
        } else if (state == cMassYukaPeraState_Fall) {
            fallUnit(unit);
        }
    }
}
