#include "Actor/Object/MassTileIce.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassFire.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassTileIceState.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/KclResource.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void func_0016F8C4();
s32 func_004EDB1C(void*, s32);
extern f32 data_0069E854;
extern f32 data_0069E858;
extern s32 data_0069E85C;
extern s32 data_0069E860;
extern u8 data_006F0F40[];

void MassTileIce::updateGone(MassTileIceUnit* unit)
{
    s32 effect[2];
    u8 timer = unit->mTimer;
    if (timer == 0) {
        unit->mState = cMassTileIceState_Whole;
        unit->mTimer = 0x3C;
        unit->mModel->setVisible(true);
        sCollisionMgr->addStaticBody(unit->mBody, 2);
        AnimTrack* track = unit->mAnimator->mTracks;
        if (track->mFrame != 0.0f) {
            track->mFrame = 0.0f;
            track->mIsFrameSet = true;
        }
        unit->mAnimator->apply(unit->mModel, 0);
    } else {
        s32 newTimer = (u8)(timer - 1);
        unit->mTimer = newTimer;
        if (newTimer == 7) {
            u8 index = unit->mIndex;
            xlink::UserInstanceELink* effects = (xlink::UserInstanceELink*)field<s32>((u32)mBlockEvents.mPtrNum > index ? mBlockEvents.mPtrs[index] : NULL, 0x24);
            if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Revival");
            u8 index2 = unit->mIndex;
            playSEAt("SE_TileIce_GROW", &((u32)mBlocks.mPtrNum > index2 ? mBlocks.unsafeAt(index2) : NULL)->mPosition, NULL);
        }
    }
    unit->mIsSteppedOn = false;
}

void MassTileIce::updateWhole(MassTileIceUnit* unit)
{
    s32 effect[2];
    if (!unit->mIsSteppedOn) {
        bool hidesBelowPlayer = unit->mHidesBelowPlayer;
        unit->mTimer = 0x3C;
        if (hidesBelowPlayer && sPlayerMgr->mPlayerPosition->y - unit->mHeight > 10.0f) {
            unit->mState = cMassTileIceState_Hidden;
            unit->mModel->setVisible(false);
            sCollisionMgr->removeBody(unit->mBody);
        }
    } else {
        u8 timer = unit->mTimer;
        if (timer != 0) {
            unit->mTimer = timer - 1;
        } else {
            unit->mState = cMassTileIceState_Cracked;
            unit->mTimer = 0x3C;
            u8 index = unit->mIndex;
            xlink::UserInstanceELink* effects = (xlink::UserInstanceELink*)field<s32>((u32)mBlockEvents.mPtrNum > index ? mBlockEvents.mPtrs[index] : NULL, 0x24);
            if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Crack");
            u8 index2 = unit->mIndex;
            playSEAt("SE_TileIce_CRACK", &((u32)mBlocks.mPtrNum > index2 ? mBlocks.unsafeAt(index2) : NULL)->mPosition, NULL);
        }
    }
    unit->mIsSteppedOn = false;
}

void MassTileIce::updateCracked(MassTileIceUnit* unit)
{
    Animator* animator = unit->mAnimator;
    AnimTrack* track = animator->mTracks;
    if (!track->mIsLoop) {
        if (!(track->mSpeed >= 0.0f)) {
            if (track->mFrame <= 0.0f) goto L1E;
        } else if (track->mFrame == track->mEndFrame) {
            goto L1E;
        }
    }
    animator->update();
    unit->mAnimator->apply(unit->mModel, 0);
L1E:;
    if (!unit->mIsSteppedOn) {
        bool hidesBelowPlayer = unit->mHidesBelowPlayer;
        unit->mTimer = 0x3C;
        if (hidesBelowPlayer && sPlayerMgr->mPlayerPosition->y - unit->mHeight > 10.0f) {
            unit->mState = cMassTileIceState_Hidden;
            unit->mModel->setVisible(false);
            sCollisionMgr->removeBody(unit->mBody);
        }
    } else {
        u8 timer = unit->mTimer;
        if (timer != 0) {
            unit->mTimer = timer - 1;
        } else {
            destroyUnit(unit, true);
        }
    }
    unit->mIsSteppedOn = false;
}

bool MassTileIceUnit::onContact(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Ice) {
            mIsFrozen = true;
        } else {
            if (hitKind != cHitKind_Hammer && hitKind != cHitKind_Bomb) return false;
            mIsBroken = true;
        }
        return true;
    }
    return false;
}

void MassTileIceUnit::onTouch(s32* actorId, bool isTouching)
{
    s32 playerId = sPlayerMgr->getPlayerId();
    s32 touchedId = *actorId;
    if (touchedId != playerId) {
        Actor* actor = sActorMgr->mTable.findById(touchedId);
        if (!actor) return;
        s32 kind = actor->getActorId();
        if (kind == cActorId_ObjFirePillar || kind == cActorId_ObjFireBall) mIsMelted = true;
        if (kind != cActorId_EnemyShadowLink) return;
    } else if (sPlayerMgr->isPlayerScaled()) {
        return;
    }
    mIsSteppedOn = true;
}

// Broken by weight, or else melted.
void MassTileIce::destroyUnit(MassTileIceUnit* unit, bool isBroken)
{
    s32 effect2[2];
    s32 soundName[2];
    s32 effect[2];
    u8 index2;
    sead::SafeString* sound;
    MassBlock* block;
    unit->mIsMelted = false;
    unit->mState = cMassTileIceState_Gone;
    unit->mTimer = 0xB4;
    unit->mModel->setVisible(false);
    sCollisionMgr->removeBody(unit->mBody);
    u8 index = unit->mIndex;
    s32 ptrNum = mBlockEvents.mPtrNum;
    if (!isBroken) {
        xlink::UserInstanceELink* effects = (xlink::UserInstanceELink*)field<s32>((u32)ptrNum > index ? mBlockEvents.mPtrs[index] : NULL, 0x24);
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Melt");
        new (((sead::SafeString*)soundName)) sead::SafeString("SE_TileIce_MELT");
        index2 = unit->mIndex;
        sound = ((sead::SafeString*)soundName);
        if ((u32)mBlocks.mPtrNum <= index2) goto L46;
    } else {
        xlink::UserInstanceELink* effects2 = (xlink::UserInstanceELink*)field<s32>((u32)ptrNum > index ? mBlockEvents.mPtrs[index] : NULL, 0x24);
        if (effects2) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect2), effects2, "Break");
        new (((sead::SafeString*)soundName)) sead::SafeString("SE_TileIce_BREAK");
        index2 = unit->mIndex;
        sound = ((sead::SafeString*)soundName);
        if ((u32)mBlocks.mPtrNum <= index2) goto L46;
    }
    block = mBlocks.unsafeAt(index2);
    goto L2B;
L46:;
    block = NULL;
L2B:;
    playSEAt(*sound, &block->mPosition, NULL);
}

void MassTileIce::calc()
{
    s32 size = mUnits.mSize;
    MassTileIceUnit* buffer = mUnits.mBuffer;
    for (s32 i = 0; i != size; i++) {
        MassTileIceUnit* unit = &buffer[i];
        if (unit->mIsMelted && unit->mState != cMassTileIceState_Gone) destroyUnit(unit, false);
        if (unit->mIsBroken && unit->mState != cMassTileIceState_Gone) destroyUnit(unit, true);
        if (unit->mIsFrozen && unit->mState == cMassTileIceState_Cracked) {
            unit->mState = cMassTileIceState_Whole;
            unit->mTimer = 0x3C;
            AnimTrack* track = unit->mAnimator->mTracks;
            if (track->mFrame != 0.0f) {
                track->mFrame = 0.0f;
                track->mIsFrameSet = true;
            }
            unit->mAnimator->apply(unit->mModel, 0);
        }
        if (unit->mIsSteppedOn && unit->mState != cMassTileIceState_Gone && mPlayerGroundHeight - unit->mHeight > 10.0f) destroyUnit(unit, true);
        MassTileIceState state = unit->mState;
        if (state == cMassTileIceState_Whole) {
            updateWhole(unit);
        } else if (state == cMassTileIceState_Cracked) {
            updateCracked(unit);
        } else if (state == cMassTileIceState_Gone) {
            updateGone(unit);
        } else if (state == cMassTileIceState_Hidden) {
            f32 playerHeight = sPlayerMgr->mPlayerPosition->y - unit->mHeight;
            if (playerHeight <= 10.0f && playerHeight >= -10.0f) {
                unit->mState = cMassTileIceState_Whole;
                unit->mTimer = 0x3C;
                unit->mModel->setVisible(true);
                sCollisionMgr->addStaticBody(unit->mBody, 2);
            }
        }
        MassTileIceState newState = unit->mState;
        unit->mIsBroken = false;
        unit->mIsFrozen = false;
        if (newState == cMassTileIceState_Whole || newState == cMassTileIceState_Cracked) checkHitInRoom(unit->mShape, (ContactDelegate*)&unit->mContactDelegate, 0x1408, NULL, NULL);
    }
    if (sPlayerMgr->isOnGround()) mPlayerGroundHeight = sPlayerMgr->mPlayerPosition->y;
}

MassTileIce::MassTileIce(ActorParam* param)
    : MassBase(param)
{
    AnimRequest request;
    s32 actorId;
    s32 r9;
    f32 x;
    s32 unitSize;
    Animator* animator_;
    mUnits.mSize = 0;
    mUnits.mBuffer = NULL;
    mPlayerGroundHeight = 0.0f;
    ActorProfile* actorProfile = mProfile;
    createModels(param, 1, 0, 0);
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* unitMemory = operator new[](ptrNum * 0xF << 2, NULL, 4);
        if (unitMemory) __aeabi_vec_ctor_nocookie_nodtor(unitMemory, (void*)&func_0016F8C4, 0x3C, ptrNum);
        if (unitMemory) {
            mUnits.mBuffer = (MassTileIceUnit*)unitMemory;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** block = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** blockEnd = &block[mBlocks.mPtrNum];
    while (block != blockEnd) {
        ActorModel* model = mModels.at(i);
        model->setPriority(0x24);
        MassTileIceUnit* unit = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) unit = &unit[i];
        unit->mModel = model;
        void* body = new CollisionBody();
        sead::FormatFixedSafeString<64> path("Actor/TileIce.kcl");
        ((CollisionBody*)body)->loadKcl(path);
        ((CollisionBody*)body)->setKclPosition(&(*block)->mPosition);
        ((CollisionBody*)body)->update();
        actorId = mId;
        ((CollisionBody*)body)->setOwner(&actorId);
        MassTileIceUnit* function = (MassTileIceUnit*)func_004EDB1C(body, (u16)i);
        field<u16>(body, 0x2C) = (u16)mRoom;
        s32 size = mUnits.mSize;
        MassTileIceUnit* owner = mUnits.mBuffer;
        s32 v16 = size;
        s32 v17 = i;
        if ((u32)v16 > (u32)v17) {
            function = mUnits.mBuffer;
            size = i * 0xF;
            owner = &owner[i];
        }
        s32 bodyUnit = (s32)((u32)v16 > (u32)v17 ? (u8*)function + size * 4 : (u8*)mUnits.mBuffer);
        f32 touchFunction = data_0069E854;
        f32 touchAdjust = data_0069E858;
        field<s32>(bodyUnit, 0x4) = (s32)owner;
        field<f32>(bodyUnit, 0x8) = touchFunction;
        field<f32>(bodyUnit, 0xC) = touchAdjust;
        field<s32>(body, 0x28) = (s32)((u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i]);
        sCollisionMgr->addStaticBody((CollisionBody*)body, 2);
        MassTileIceUnit* unit2 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) unit2 = &unit2[i];
        unit2->mBody = (CollisionBody*)body;
        CollisionShape* shape = createShape(0);
        MassBlock* blockData = *block;
        f32 z = blockData->mPosition.z;
        f32 y = blockData->mPosition.y + 0.25f;
        shape->mPosition.x = blockData->mPosition.x;
        shape->mPosition.y = y;
        shape->mPosition.z = z;
        field<f32>(shape, 0x60) = 2.0f;
        field<f32>(shape, 0x58) = 2.0f;
        shape->update();
        shape->mAttribute = 0x220;
        MassTileIceUnit* contactUnit = (MassTileIceUnit*)mUnits.mSize;
        MassTileIceUnit* unit3 = mUnits.mBuffer;
        if ((u32)(s32)contactUnit > (u32)i) {
            contactUnit = (MassTileIceUnit*)(i * 0xF);
            unit3 = (MassTileIceUnit*)((u8*)unit3 + (s32)contactUnit * 4);
        }
        unit3->mShape = shape;
        s32 unitNum3 = mUnits.mSize;
        s32 index2 = i;
        if ((u32)unitNum3 > (u32)index2) {
            unitSize = i * 0xF;
            contactUnit = &mUnits.mBuffer[i];
        }
        MassTileIceUnit* contactOwner = mUnits.mBuffer;
        if ((u32)unitNum3 <= (u32)index2) {
            contactUnit = mUnits.mBuffer;
        } else {
            contactOwner = (MassTileIceUnit*)((u8*)contactOwner + unitSize * 4);
        }
        s32 contactFunction = data_0069E85C;
        contactUnit->mContactDelegate.mFunction[1] = data_0069E860;
        contactUnit->mContactDelegate.mOwner = contactOwner;
        contactUnit->mContactDelegate.mFunction[0] = contactFunction;
        MassTileIceUnit* unit4 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) unit4 = &unit4[i];
        unit4->mHeight = (*block)->mPosition.y;
        animator_ = new Animator(1, sEmptyString.cstr(), 1);
        (animator_)->loadResource(0, "crack", actorProfile->mModelResources[0]);
        (animator_)->createBuffers(-1, -1, NULL);
        request.mTrackNum = 0;
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackNum = 1;
        r9 |= 0xFF;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&request, 0x20) = r9;
        (animator_)->play(&request);
        MassTileIceUnit* unit5 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) unit5 = &unit5[i];
        unit5->mAnimator = animator_;
        ((u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i])->mState = cMassTileIceState_Whole;
        ((u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i])->mTimer = 0x3C;
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mIndex = i;
        ((u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i])->mIsSteppedOn = false;
        MassTileIceUnit* unit6 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) unit6 = &unit6[i];
        unit6->mIsMelted = false;
        if ((*block)->mArgs[3] == 1) {
            MassTileIceUnit* unit7 = mUnits.mBuffer;
            if ((u32)mUnits.mSize > (u32)i) unit7 = &unit7[i];
            unit7->mHidesBelowPlayer = true;
            MassTileIceUnit* hiddenUnit = (u32)mUnits.mSize <= (u32)i ? mUnits.mBuffer : &mUnits.mBuffer[i];
            hiddenUnit->mState = cMassTileIceState_Hidden;
            hiddenUnit->mModel->setVisible(false);
            sCollisionMgr->removeBody(hiddenUnit->mBody);
        } else {
            MassTileIceUnit* unit8 = mUnits.mBuffer;
            if ((u32)mUnits.mSize > (u32)i) unit8 = &unit8[i];
            unit8->mHidesBelowPlayer = false;
        }
        block = &block[1];
        i++;
    }
}

MassTileIce::~MassTileIce()
{

}

KclResource* loadKclResource(const sead::SafeString& path)
{
    s32 argument[15];
    field<s32>(argument, 0x8) = 0;
    new (argument) sead::SafeString((const char*)data_006C57E0);
    field<s32>(argument, 0xC) = 0;
    field<s32>(argument, 0x10) = 32;
    field<s32>(argument, 0x14) = 0;
    field<s32>(argument, 0x18) = 0;
    field<s32>(argument, 0x1C) = 0;
    field<s32>(argument, 0x20) = 0;
    field<s32>(argument, 0x24) = 0;
    field<s32>(argument, 0x28) = 0;
    new ((void*)((s32)argument + 0x2C)) sead::SafeString("World");
    field<u8>(argument, 0x34) = 7;
    field<u8>(argument, 0x35) = 4;
    field<u8>(argument, 0x36) = 0;
    field<u8>(argument, 0x37) = 0;
    field<u8>(argument, 0x38) = 0;
    field<s32>(argument, 0x4) = (s32)path.mStringTop;
    return loadKclResourceByArg((ModelLoadArg*)argument);
}

void CollisionBody::update()
{
    KclShape* kcl = mKclShape;
    if (kcl) ((CollisionShape*)kcl)->update();
    CollisionShape* shape = mShape;
    if (!shape) return;
    shape->update();
}

// Only when the KCL's box comes near enough to the sphere around the sweeps.
void CollisionBody::checkKclSweep(SweepQuery* queries, s32 queryNum, CollisionShape* range, s32 a4)
{
    KclShape* kcl = mKclShape;
    if (kcl) {
        f32 reach = field<f32>(range, 0x58) + queries->mLength;
        f32 x = range->mPosition.x;
        if (kcl->mMin.x <= x + reach) {
            f32 z = range->mPosition.z;
            if (kcl->mMin.z <= z + reach && kcl->mMax.x >= x - reach && kcl->mMax.z >= z - reach) {
                f32 y = range->mPosition.y;
                if (kcl->mMin.y <= y + reach && kcl->mMax.y >= y - reach) kcl->cachePolygons((SphereSweepQuery*)queries, queryNum);
            }
        }
    }
}

void CollisionBody::setKclPosition(sead::Vector3f* position)
{
    KclShape* kcl = mKclShape;
    kcl->mPosition.x = position->x;
    kcl->mPosition.y = position->y;
    kcl->mPosition.z = position->z;
}

void CollisionBody::setOwner(s32* actorId)
{
    mOwnerId = *actorId;
    KclShape* kcl = mKclShape;
    if (kcl) kcl->mOwnerId = *actorId;
    Actor* actor = sActorMgr->mTable.findById(*actorId);
    if (actor) mRoom = (u16)actor->mRoom;
}

void CollisionBody::setKclUserIndex(u16 index)
{
    mKclShape->mUserIndex = index;
}

void CollisionBody::loadModel(const sead::SafeString& path)
{
    f32 x;
    void* shape;
    KclResource* resource = loadKclResource(path);
    void* memory = operator new(0x550);
    if (!memory) {
        shape = NULL;
    } else {
        new (memory) KclShape();
        shape = memory;
        field<s32>(shape, 0x0) = (s32)data_006F0F40;
        field<s32>(shape, 0x4A4) = (s32)shape;
        field<u8>(shape, 0x54C) = 0;
        f32 quadHeight = flt((s32)data_007A9258);
        f32 quadDepth = flt((s32)data_007A925C);
        field<f32>(shape, 0x4A8) = sead::Vector3f::ones.x;
        field<f32>(shape, 0x4AC) = quadHeight;
        field<f32>(shape, 0x4B0) = quadDepth;
        field<f32>(shape, 0x4B4) = 1.0f;
        field<f32>(shape, 0x4BC) = 1.0f;
        field<f32>(shape, 0x4C0) = 0.0f;
        field<f32>(shape, 0x4C4) = 0.0f;
        field<f32>(shape, 0x4C8) = 0.0f;
        field<f32>(shape, 0x4CC) = 1.0f;
        field<f32>(shape, 0x4D0) = 0.0f;
        field<f32>(shape, 0x4D4) = 0.0f;
        field<f32>(shape, 0x4D8) = 0.0f;
        field<f32>(shape, 0x4DC) = 1.0f;
        field<f32>(shape, 0x4E0) = 1.0f;
        field<f32>(shape, 0x4E4) = 0.0f;
        field<f32>(shape, 0x4E8) = 0.0f;
        field<f32>(shape, 0x4EC) = 0.0f;
        field<f32>(shape, 0x4F0) = 1.0f;
        field<f32>(shape, 0x4F4) = 0.0f;
        field<f32>(shape, 0x4F8) = 0.0f;
        field<f32>(shape, 0x4FC) = 0.0f;
        field<f32>(shape, 0x500) = 1.0f;
        field<f32>(shape, 0x504) = 1.0f;
        field<f32>(shape, 0x508) = 0.0f;
        field<f32>(shape, 0x50C) = 0.0f;
        field<f32>(shape, 0x510) = 0.0f;
        field<f32>(shape, 0x514) = 1.0f;
        field<f32>(shape, 0x518) = 0.0f;
        field<f32>(shape, 0x51C) = 0.0f;
        field<f32>(shape, 0x520) = 0.0f;
        field<f32>(shape, 0x524) = 1.0f;
        field<f32>(shape, 0x528) = 1.0f;
        field<f32>(shape, 0x52C) = 0.0f;
        field<f32>(shape, 0x530) = 0.0f;
        field<f32>(shape, 0x534) = 0.0f;
        field<f32>(shape, 0x538) = 1.0f;
        field<f32>(shape, 0x53C) = 0.0f;
        field<f32>(shape, 0x540) = 0.0f;
        field<f32>(shape, 0x544) = 0.0f;
        field<f32>(shape, 0x548) = 1.0f;
    }
    mKclShape = (KclShape*)shape;
    mModel = (CollisionModel*)((u8*)shape + 0x4A4);
    ((KclShape*)shape)->setResource(resource);
}

void CollisionBody::loadKcl(const sead::SafeString& path)
{
    KclResource* resource = loadKclResource(path);
    KclShape* memory = new KclShape();
    mKclShape = memory;
    mModel = NULL;
    (memory)->setResource(resource);
}
