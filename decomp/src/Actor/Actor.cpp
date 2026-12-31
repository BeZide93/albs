#include "Actor/Actor.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorShapeTableGet.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/ContactQuery.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyOctorok.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/ObjFairyKind.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MojQuicksand.hpp"
#include "Actor/Object/MojTrapFloat.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjDemonBase.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjMedusa.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/RotationTrackerTypes.hpp"
#include "Actor/TagCameraFocus.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraMgrDistance.hpp"
#include "Camera/MainCameraParam.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/Material.hpp"
#include "Collision/MaterialTable.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays9.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

s64 func_0014F0F8(void*, void*, void*);
s64 func_002DF0B0(void*, void*, s32);
s32 func_004C43E0(void*, void*);
s64 func_00527794(void*, void*);
s64 func_0058791C(void*, void*);
s64 func_00587FCC(void*, void*);
s64 func_00588354(void*, void*);
extern s32 data_00693008;
extern s32 data_0069300C;
extern u8 data_00693010[];
extern u8 data_00694068[];
extern f32 data_00706E38;
extern f32 data_00706E3C;
extern s32 data_00706E40;
extern u8 data_00727A10[];

void Actor::recordContact(ContactFlags* flags, ContactInfo* contact)
{
    s32 y;
    s32 isWall = 0;
    u16 attribute = contact->mAttribute;
    s32 isGround = isWall;
    if ((attribute & 0x1F) == 0) {
        y = bits(contact->mNormal.y);
        if (y >= 0x3DCCCCCD) {
            if (0x3F34FDF4 >= y) goto L4D;
            flags->mFlags |= 2;
            goto L32;
        }
        flags->mFlags |= 8;
    } else {
        flags->mFlags = flags->mFlags | lsl(1, attribute & 0x1F);
        if (isGroundContact(&contact->mAttribute, &contact->mNormal, false)) {
            isGround = 1;
            flags->mFlags |= 2;
        }
        s32 codeBit = lsl(1, contact->mAttribute & 0x1F);
        if ((codeBit & 7) != 0) goto L32;
        if ((codeBit & 0x78) != 0) isWall = 1;
        if (isGround != 0) goto L32;
        if (isWall == 0) goto L4D;
    }
    if (!(contact->mDepth > data_00706E3C)) goto L4D;
    mWallMaterial = (u32)(contact->mAttribute & 0x7E0) >> 5;
    goto L4D;
L32:;
    if (contact->mDepth > data_00706E38) {
        mGroundMaterial = (u32)(contact->mAttribute & 0x7E0) >> 5;
        s32 groundKind = (u32)(contact->mAttribute & 0xB000) >> 0xC;
        if ((u32)groundKind >= 4) groundKind = 0;
        mGroundKind = groundKind;
    }
L4D:;
    u16 attribute2 = contact->mAttribute;
    if ((lsl(1, attribute2 & 0x1F) & 0xC00) != 0 || (s32)((u32)(attribute2 & 0x7E0) >> 5) == 16) mTouchesValley = true;
    if ((contact->mAttribute & 0x7E0) == 0x180) {
        mTouchesWater = true;
        if ((contact->mAttribute & 0x1F) == 7 && (unk3CE == 0 || contact->mNormal.y > 0.9f)) mIsInWater = true;
    }
    u16 attribute3 = contact->mAttribute;
    if (((attribute3 & 0x1F) == 4 && (s32)((u32)(attribute3 & 0x7E0) >> 5) == 0x12) || ((attribute3 & 0x1F) == 6 && (s32)((u32)(attribute3 & 0x7E0) >> 5) == 0x18)) unk390 = 1;
    u16 attribute4 = contact->mAttribute;
    if ((attribute4 & 0x1F) == 7 && (attribute4 & 0x7E0) == 0x160) mTouchesLava = true;
    mTouchedCodes = mTouchedCodes | lsl(1, contact->mAttribute & 0x1F);
}

// Every call uses a sound source of its own.
s32 Actor::playSEAt(const sead::SafeString& name, sead::Vector3f* position, SoundHandle* handle)
{
    s32 b78[21];
    s64 q1;
    field<s32>(b78, 0x4) = (s32)b78 + 0xC;
    field<s32>(b78, 0x8) = 64;
    field<u8>(b78, 0x4B) = 0;
    field<s32>(b78, 0x0) = (s32)data_006F6C44;
    ((sead::BufferedSafeString*)b78)->copy(name);
    field<s32>(b78, 0x0) = (s32)data_006F5C98;
    field<u8>(b78, 0x4C) = 0;
    q1 = func_0014F0F8(this, b78, (void*)((s32)b78 + 0x4C));
    s32 v = (s32)q1;
    sead::ListNode* listNode = (sead::ListNode*)(s32)(q1 >> 32);
    if (v != 0) {
        s32 v2 = 0;
        SoundSource* freeSource = sSoundMgr->getFreeSource(this);
        if (freeSource) {
            freeSource->setPosition(*position);
            SndObj* sndObj = freeSource->play(*(sead::SafeString*)b78);
            if (!sndObj) {
                sSoundMgr->freeSource(freeSource);
            } else {
                listNode = (sead::ListNode*)((u8*)freeSource + mSoundSourcesOffset);
                mSoundSources.mStartEnd.insertFront(listNode);
                mSoundSources.mCount++;
                if (field<u8>(b78, 0x4C) != 0) sndObj->setBaseSound(name);
                if (handle) handle->set(sndObj);
                v2 = 1;
            }
        }
        v = v2;
    }
    return v;
}

void Actor::resumeSounds()
{
    if (mSoundSources.mCount == 0) return;
    s32 soundSourcesOffset = mSoundSourcesOffset;
    SoundSource* soundSource = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset);
    s32 v = (s32)((u8*)this + -mSoundSourcesOffset + 0x3F8);
    while ((u32)(s32)soundSource != (u32)v) {
        soundSource->resume();
        soundSource = (SoundSource*)(field<s32>(soundSource, soundSourcesOffset + 0x4) - soundSourcesOffset);
    }
}

bool Actor::preCalc()
{
    s32 v2 = isInRange();
    if (!ActorBase::preCalc()) {
        if (unk3CC == 0) return false;
    } else {
        if (v2 != 0) {
            mPrevPosition = mPosition;
            return true;
        }
        if (!mCalcsOutOfRange || !calcOutOfRange()) return false;
    }
    mPrevPosition = mPosition;
    return false;
}

ActorModel* createActorModel(ActorProfile* profile, s32 type, s32 resourceKind, s32 index, u8 a5, u8 a6)
{
    s32 modelCreateArg[15];
    ModelResource* modelResources = profile->mModelResources[resourceKind];
    ModelResource* modelResource = modelResources->mModels.at(index);
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)modelResource;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk1D = a5;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mFlags = type;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = a6;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    if (profile) {
        s32 i = 0;
        for (;;) {
            bool v2 = profile->mShapeTable.hasShadow(i);
            if (v2) {
                ActorShadowParam* shadow = profile->mShapeTable.getShadow(i);
                if (shadow->mIsValid && shadow->unk3 != 0) break;
            }
            i++;
            if (i >= 4) return actorModel;
        }
        actorModel->mFlags |= 0x100000;
    }
    return actorModel;
}

void Actor::postCalc(s32 result)
{
    mIsSoundPaused = result == 0 ? 1 : 0;
    s32 next = mSoundSourcesOffset;
    SoundSource* soundSource = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -next);
    s32 end = field<s32>(soundSource, next + 0x4);
    s32 v2 = (s32)((u8*)this + -next + 0x3F8);
    while ((u32)(s32)soundSource != (u32)v2) {
        bool v3 = soundSource->hasSounds();
        if (!v3) {
            if (!soundSource->mIsUsed && !soundSource->hasSounds()) {
                soundSource->stopAll();
                ((sead::ListNode*)((u8*)soundSource + mSoundSourcesOffset))->erase();
                mSoundSources.mCount--;
            }
        } else {
            SoundSource* soundSource2 = soundSource;
            if (!mIsSoundPaused) {
                soundSource2->resume();
            } else {
                soundSource2->pause();
            }
        }
        soundSource = (SoundSource*)(end - next);
        end = field<s32>(end, 0x4);
    }
    SoundSource* frameSoundSource = mFrameSoundSource;
    if (frameSoundSource) {
        frameSoundSource->setPosition(mPosition);
        mFrameSoundSource = NULL;
    }
    SoundSource* soundSource3 = mSoundSource;
    if (soundSource3) {
        if (!soundSource3->mIsUsed && !soundSource3->hasSounds()) {
            mSoundSource = NULL;
        } else {
            mSoundSource->setPosition(mPosition);
        }
    }
    if (result == 2) {
        u8 reflectCooldown = mReflectCooldown;
        if (reflectCooldown != 0) mReflectCooldown = reflectCooldown - 1;
        u8 shieldCooldown = mShieldCooldown;
        if (shieldCooldown != 0) mShieldCooldown = shieldCooldown - 1;
    }
    ActorBase::postCalc(result);
}

bool Actor::checkHitInRoom(CollisionShape* shape, ContactDelegate* onContact, s32 layerMask, ContactDelegate* filter, HitAttr* hitAttr)
{
    HitQuery hitQuery;
    HitAttr* hitAttr2 = hitAttr;
    ContactQuery contactQuery;
    f32 filterDelegate = flt((s32)contactQuery.mFilterDelegate);
    f32 ownerId = flt(contactQuery.mOwnerId);
    f32 x = field<f32>(&contactQuery, 0x10);
    f32 codeMask = flt(contactQuery.mCodeMask);
    f32 hitAttr3 = flt((s32)contactQuery.mHitAttr);
    (f32&)hitQuery.mContactDelegate = flt((s32)contactQuery.mContactDelegate);
    (f32&)hitQuery.mFilterDelegate = filterDelegate;
    (f32&)hitQuery.mOwnerId = ownerId;
    field<f32>(&hitQuery, 0x10) = x;
    (f32&)hitQuery.mCodeMask = codeMask;
    (f32&)hitQuery.mHitAttr = hitAttr3;
    hitQuery.mShape = NULL;
    hitQuery.unk20 = 0;
    s32 id = mId;
    hitQuery.mContactDelegate = onContact;
    hitQuery.mOwnerId = id;
    hitQuery.mFilterDelegate = filter;
    hitQuery.mCorrection = NULL;
    hitQuery.mShape = shape;
    hitQuery.mRoom = (u16)mRoom;
    if (!hitAttr2) hitAttr2 = mHitAttr;
    hitQuery.mHitAttr = hitAttr2;
    return sCollisionMgr->checkHitInRoom(&hitQuery, layerMask);
}

ActorModel* Actor::createModel(ModelCreateArg* arg, bool isMain)
{
    ActorProfile* profile = mProfile;
    ActorModel* actorModel = createActorModel(arg);
    if (profile) {
        s32 i = 0;
        for (;;) {
            if (profile->mShapeTable.hasShadow(i)) {
                ActorShadowParam* shadow = profile->mShapeTable.getShadow(i);
                if (shadow->mIsValid && shadow->unk3 != 0) break;
            }
            i++;
            if (i >= 4) goto L20;
        }
        actorModel->mFlags |= 0x100000;
    }
L20:;
    if (isMain) mEventPlayer.mModel = actorModel;
    return actorModel;
}

ActorModel* Actor::createModel(s32 type, s32 resourceKind, s32 index, bool isMain, u8 a5, u8 a6)
{
    ActorModel* actorModel = createActorModel(mProfile, type, resourceKind, index, a5, a6);
    if (isMain) mEventPlayer.mModel = actorModel;
    return actorModel;
}

void Actor::pauseSounds()
{
    if (mSoundSources.mCount == 0) return;
    s32 soundSourcesOffset = mSoundSourcesOffset;
    SoundSource* soundSource = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset);
    s32 v = (s32)((u8*)this + -mSoundSourcesOffset + 0x3F8);
    while ((u32)(s32)soundSource != (u32)v) {
        soundSource->pauseAll();
        soundSource = (SoundSource*)(field<s32>(soundSource, soundSourcesOffset + 0x4) - soundSourcesOffset);
    }
}

// Forward and side are unit vectors on the ground.
void Actor::setDirections(s32 angle)
{
    f32 b10;
    f32 bc;
    f32 x;
    sinCos(&b10, &bc, angle);
    f32 x5 = b10;
    f32 x6 = bc;
    mForward.x = x5;
    mForward.z = x6;
    mForward.y = 0.0f;
    mSide.x = x6;
    mSide.y = 0.0f;
    mSide.z = -x5;
}

// Like playSE, but on the source that moves along with the actor.
bool Actor::playSEFollowing(const sead::SafeString& name, SoundHandle* handle)
{
    s32 b74[21];
    field<s32>(b74, 0x4) = (s32)b74 + 0xC;
    field<s32>(b74, 0x8) = 64;
    field<u8>(b74, 0x4B) = 0;
    field<s32>(b74, 0x0) = (s32)data_006F6C44;
    ((sead::BufferedSafeString*)b74)->copy(name);
    field<s32>(b74, 0x0) = (s32)data_006F5C98;
    field<u8>(b74, 0x4C) = 0;
    bool canPlay = resolveSEName(*(sead::SafeString*)b74, (bool*)((s32)b74 + 0x4C));
    if (canPlay) canPlay = playOnSoundSource(*(sead::SafeString*)b74, name, field<s8>(b74, 0x4C), handle);
    return canPlay;
}

void Actor::onReady()
{
    mIsReady = true;
    if (mIsDead) return;
    createEventPlayer();
    initModelMaterial();
}

bool Actor::playOnSoundSource(const sead::SafeString& name, const sead::SafeString& baseName, bool isChanged, SoundHandle* handle)
{
    SoundSource* freeSource;
    s32 v = 0;
    s32 v2 = v;
    if (!mSoundSource) {
        freeSource = sSoundMgr->getFreeSource(this);
        mSoundSource = freeSource;
        if (!freeSource) return v;
        freeSource->setPosition(mPosition);
        v2 = 1;
        if (!mSoundSource) return v;
    }
    SndObj* sndObj = mSoundSource->play(name);
    if (!sndObj) {
        if (v2 != 0) {
            sSoundMgr->freeSource(mSoundSource);
            mSoundSource = NULL;
        }
    } else {
        if (v2 != 0) {
            mSoundSources.mStartEnd.insertFront((sead::ListNode*)((u8*)mSoundSource + mSoundSourcesOffset));
            mSoundSources.mCount++;
        }
        if (isChanged) sndObj->setBaseSound(baseName);
        if (handle) handle->set(sndObj);
        v = 1;
    }
    return v;
}

s32 func_0014E76C(S_0014E76C* a0, const sead::SafeString& a1, SoundHandle* a2)
{
    s32 v;
    if (a0->unk400 == 0) {
        v = 0;
    } else {
        s32 v2 = a0->unk404;
        s32 v3 = 0;
        SoundSource* soundSource = (SoundSource*)(a0->unk3FC - v2);
        s32 v4 = (s32)((u8*)a0 + -a0->unk404 + 0x3F8);
        while ((u32)(s32)soundSource != (u32)v4) {
            SndObj* sndObj = soundSource->findSound(a1);
            if (sndObj && sndObj->mIsWaiting && sndObj->mIsStartSuspended) {
                v3 |= sndObj->resumeStart();
                if (a2) a2->set(sndObj);
            }
            soundSource = (SoundSource*)(field<s32>(soundSource, v2 + 0x4) - v2);
        }
        v = v3;
    }
    return v;
}

void Actor::setModelMaterial(s32 material, s32 kind)
{
    ActorProfile* profile = mProfile;
    if (profile && profile->mShapeTable.mGroundMaterialMode != 2) {
        ActorModel* model = mEventPlayer.mModel;
        if (model) {
            if (material > 0) model->setGroundMaterial(material);
            if (kind > 0) model->setGroundKind(kind);
        }
    }
}

bool Actor::calcOutOfRange()
{
    return false;
}

Animator* Actor::createAnimator(s32 num, bool isMain)
{
    const char* p3;
    Animator* animator;
    void* p = operator new(0xA8);
    void* p2 = p;
    if (p2) {
        if (!mProfile) {
            p3 = "animator";
        } else {
            p3 = sEmptyString.cstr();
        }
        new (p2) Animator(num, p3, 1);
        p = p2;
    }
    if (isMain) {
        mEventPlayer.mAnimator = (Animator*)p;
        mEventPlayer.unk34 = num;
    }
    return (Animator*)p;
}

// Sound and effect of a weapon that bounces off, at most every 22 frames.
void Actor::reflectWeapon(ContactInfo* contact, s32 hitFlags)
{
    s32 effectArg[8];
    s32 lightKind;
    EffectLight* effectLight;
    if (mReflectCooldown == 0) {
        mReflectCooldown = 0x16;
        s32 swordKind = (u32)(hitFlags & 0xC000000) >> 0x1A;
        s32 seName = 0;
        s32 material = (u32)(contact->mAttribute & 0x7E0) >> 5;
        s32 isMetal = seName;
        switch (material) {
        case 3:
            seName = (s32)"SE_OBJ_REFLECT_SWORD_WOOD";
            break;
        case 5: case 7: case 9:
            seName = (s32)"SE_OBJ_REFLECT_SWORD";
            isMetal = 1;
            break;
        case 0: case 1: case 2: case 4: case 6: case 8: default:
            break;
        }
        if (seName != 0) playSEAt((const char*)seName, &contact->mPosition, NULL);
        if (isMetal != 0) {
            if (swordKind == 0) {
                lightKind = 2;
                effectLight = sLightMgr->mEffectLight;
            } else {
                if (swordKind != 1) goto L3F;
                lightKind = 3;
                effectLight = sLightMgr->mEffectLight;
            }
            effectLight->start((EffectLightKind)lightKind, &contact->mPosition);
        }
    L3F:;
        if ((data_00706E40 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00706E40) != 0) {
        }
        copy<3>((void*)data_00727A10, &contact->mPosition);
        field<s32>(effectArg, 0x14) = 0;
        new (effectArg) sead::SafeString("ReactInvalid");
        field<s32>(effectArg, 0x8) = (s32)data_00727A10;
        field<s32>(effectArg, 0xC) = (s32)&sead::Vector3f::ones;
        field<s32>(effectArg, 0x10) = material;
        sEffectMgr->create((EffectCreateArg*)effectArg);
    }
}

void EnemyOctorok::enterCreateRock()
{
    updateDirections();
}

void Actor::updateDirections()
{
    f32 b10;
    f32 bc;
    f32 x;
    sinCos(&b10, &bc, mAngle);
    f32 x5 = b10;
    f32 x6 = bc;
    mForward.x = x5;
    mForward.z = x6;
    mForward.y = 0.0f;
    mSide.x = x6;
    mSide.y = 0.0f;
    mSide.z = -x5;
}

bool initCollider(Collider* collider, CollisionShape* shape, HitAttr* hitAttr, s32* ownerId, s16 room, ContactDelegate* delegate, u16 a6)
{
    s32 v3;
    collider->mShape = shape;
    collider->setOwner(ownerId);
    collider->mContactDelegate = delegate;
    collider->mAttr.unk12 = a6;
    collider->mRoom = room;
    if (!hitAttr) {
        v3 = 0;
    } else {
        collider->mAttr.set(hitAttr);
        sCollisionMgr->addCollider(collider, (u8)hitAttr->mLayer);
        v3 = 1;
    }
    return v3;
}

// The item is drawn by chance from the drop table.
void Actor::dropItem(sead::Vector3f* position, s32 a2, s32 table)
{
    s32 b14;
    s32 v;
    b14 = a2;
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        v = selectSpecialDrop(getActorId());
    } else {
        v = selectDrop((u16*)(table * 0x1A + (s32)data_00694068));
    }
    s16 room = mRoom;
    switch (v) {
    case 0:
        createHeart(position, room);
        break;
    case 1: case 2: case 3: case 4: case 5: case 6:
        spawnRupee(position, (u8)(v - 1), 1, (sead::Vector3f*)&sead::Vector3f::zero, room);
        return;
    case 7:
        ObjFairy::spawn(position, &b14, cObjFairyKind_Drop, -1);
        return;
    case 8:
        createMagicBottle(position, b14, room);
        return;
    case 9:
        EnemyBee::spawn(position, 0, 0, 0);
        return;
    case 10: case 11: case 12:
        ObjDemonBase::create(position, (u8)(v - 0xA), 1, room);
        return;
    default:
        break;
    }
}

void ObjMedusa::enterStop()
{
    setModelFrozen(mModel);
}

void setModelFrozen(ActorModel* model)
{
    s32 b18[2];
    if (!model) return;
    u8* p = getIceColor();
    u8* iceColor0 = getIceColor0();
    u8 p2 = p[2];
    u8 p3 = p[1];
    u8 p4 = *p;
    field<u8>(b18, 0x0) = p[3];
    field<u8>(b18, 0x1) = p2;
    field<u8>(b18, 0x2) = p3;
    field<u8>(b18, 0x3) = p4;
    u8 iceColor02 = iceColor0[2];
    u8 iceColor03 = iceColor0[1];
    u8 iceColor04 = *iceColor0;
    field<u8>(b18, 0x4) = iceColor0[3];
    field<u8>(b18, 0x5) = iceColor02;
    field<u8>(b18, 0x6) = iceColor03;
    field<u8>(b18, 0x7) = iceColor04;
    model->mFlags |= 0x90000;
    for (s32 i = 0; model->mMaterialStates->mNum > i; i++) {
        s32 v = i * 0x11;
        s32 v2 = v * 5;
        H3dMaterialState* states = model->mMaterialStates->mStates;
        s32 v3 = (s32)((u8*)states + v2 * 4);
        if ((s32)((u8*)states + v2 * 4) != 0) {
            model->setMaterialColor(i, 1, (sead::Color4u8*)b18);
            model->setMaterialColor(i, 0, (sead::Color4u8*)((s32)b18 + 4));
            field<u16>(v3, 0x0) |= 0x400;
        }
    }
}

// Moves from the previous to the current position, stops at what is in the way and corrects the position.
s32 Actor::moveAndCollide(sead::Vector3f* offset, s32 codeMask, f32 radius)
{
    return moveAndCollide(&mPosition, offset, codeMask, radius);
}

s32 Actor::moveAndCollide(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius)
{
    ContactQuery contactQuery;
    SphereSweepQuery query(&contactQuery);
    sead::Vector3f start = mPrevPosition;
    query.mCorrection = position;
    query.mContactDelegate = mContactDelegate;
    query.mEnd = &mPosition;
    query.mStart = &start;
    query.mRadius = radius;
    query.mOrigin = *offset;
    query.mCodeMask = codeMask;
    query.mOwnerId = mId;
    query.mRoom = mRoom;
    query.mHitAttr = mHitAttr;
    clearContacts();
    s32 isHit = sCollisionMgr->checkSphereInSteps(&query, mCollisionMask, 2.0f, 4.0f);

    if ((mContactOptions & 1) != 0 && (mTouchedCodes & 0x80) != 0) {
        if (mTouchesWater) {
            playWaterFall();
        } else if (mTouchesLava) {
            playLavaFall();
        }
        mContactOptions &= ~1;
    }
    if ((mContactOptions & 2) == 0) mEventPlayer.setMaterial((mContactOptions & 4) != 0 ? mWallMaterial : mGroundMaterial);
    if (mProfile && mProfile->mShapeTable.mGroundMaterialMode == 0) {
        ActorModel* model = mEventPlayer.mModel;
        if (model) {
            model->setGroundMaterial(mGroundMaterial);
            model->setGroundKind(mGroundKind);
        }
    }
    return isHit;
}

void Actor::clearContacts()
{
    data_00706E3C = -3.40282347e38f;
    data_00706E38 = -3.40282347e38f;
    mGroundKind = 0;
    mWallMaterial = 0;
    mGroundMaterial = 0;
    mTouchedCodes = 0;
    mContactFlags.mFlags = 0;
    unk390 = 0;
    mTouchesLava = false;
    mIsInWater = false;
    mTouchesWater = false;
    mTouchesValley = false;
}

// Some sounds have variants by the actor's name or by the material of the ground or wall ("%s_%s"); returns 0 if the sound may not start now.
s32 Actor::resolveSEName(const sead::SafeString& name, bool* isChanged)
{
    s32 string[19];
    s32 v18;
    s32 soundId;
    s32 soundSourcesOffset2;
    SoundSource* soundSource2;
    s32 v20;
    s64 q1;
    s64 q2;
    s64 q3;
    s64 q4;
    s64 q5;
    s64 q6;
    s64 q7;
    s32 soundFlags = sSoundMgr->getSoundFlags(name);
    s32 v = (s32)data_006F6C44;
    s32 v2 = soundFlags;
    if ((soundFlags & 0x8000) != 0) {
        field<s32>(((sead::FixedSafeString<64>*)string), 0x0) = v;
        new (((sead::FixedSafeString<64>*)string)) sead::FixedSafeString<64>(name);
        const char* p = getEventPlayerName()->cstr();
        ((sead::FixedSafeString<64>*)string)->format("%s_%s", name.cstr(), p);
        q1 = func_00588354(sSoundMgr, ((sead::FixedSafeString<64>*)string));
        bool v5 = (s32)q1;
        v = (s32)(q1 >> 32);
        if (v5) {
            ((sead::BufferedSafeString*)&name)->format(((sead::FixedSafeString<64>*)string)->cstr());
            v2 = sSoundMgr->getSoundFlags(name);
            *isChanged = true;
        }
    }
    if ((v2 & 0x4000) == 0) {
        if ((v2 & 0x2000) == 0) goto LAA;
        new (((sead::FixedSafeString<64>*)string)) sead::FixedSafeString<64>();
        const char* p2 = getMaterialName((Material)mWallMaterial);
        ((sead::FixedSafeString<64>*)string)->format("%s_%s", name.cstr(), p2);
        q2 = func_00588354(sSoundMgr, ((sead::FixedSafeString<64>*)string));
        bool v10 = (s32)q2;
        v = (s32)(q2 >> 32);
        if (!v10) goto LAA;
    } else {
        new (((sead::FixedSafeString<64>*)string)) sead::FixedSafeString<64>();
        const char* p3 = getMaterialName((Material)mGroundMaterial);
        ((sead::FixedSafeString<64>*)string)->format("%s_%s", name.cstr(), p3);
        q3 = func_00588354(sSoundMgr, ((sead::FixedSafeString<64>*)string));
        bool v13 = (s32)q3;
        v = (s32)(q3 >> 32);
        if (!v13) goto LAA;
    }
    ((sead::BufferedSafeString*)&name)->format(((sead::FixedSafeString<64>*)string)->cstr());
    v2 = sSoundMgr->getSoundFlags(name);
    *isChanged = true;
LAA:;
    s32 soundSourcesOffset = mSoundSourcesOffset;
    SoundSource* soundSource = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset);
    s32 v16 = (s32)((u8*)this + -soundSourcesOffset + 0x3F8);
    if ((u32)(s32)soundSource != (u32)v16) {
        for (;;) {
            q4 = func_00527794(soundSource, (void*)&name);
            bool v17 = (s32)q4;
            v = (s32)(q4 >> 32);
            if (v17) break;
            soundSource = (SoundSource*)(field<s32>(soundSource, soundSourcesOffset + 0x4) - soundSourcesOffset);
            if ((u32)(s32)soundSource == (u32)v16) goto LBE;
        }
        v18 = 1;
        goto LBF;
    }
LBE:;
    v18 = 0;
LBF:;
    if ((v2 & 4) == 0) {
        if ((v2 & 1) == 0) {
            if ((v2 & 8) == 0) goto LD8;
            goto LD1;
        }
        if (v18 == 0) {
            if ((v2 & 8) == 0) goto LD8;
            goto LD1;
        }
    } else {
        q5 = func_0058791C(sSoundMgr, (void*)&name);
        bool v19 = (s32)q5;
        v = (s32)(q5 >> 32);
        if (!v19) {
            if ((v2 & 8) == 0) goto LD8;
            goto LD1;
        }
    }
    return 0;
LD8:;
    if ((v2 & 2) == 0) return 1;
    q6 = func_00587FCC(sSoundMgr, (void*)&name);
    soundId = (s32)q6;
    v = (s32)(q6 >> 32);
    if (soundId == -1 || mSoundSources.mCount == 0) return 1;
    soundSourcesOffset2 = mSoundSourcesOffset;
    soundSource2 = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset2);
    v20 = (s32)((u8*)this + -soundSourcesOffset2 + 0x3F8);
    if ((u32)(s32)soundSource2 == (u32)v20) return 1;
    for (;;) {
        soundSource2->stop(soundId, 0);
        soundSource2 = (SoundSource*)(field<s32>(soundSource2, soundSourcesOffset2 + 0x4) - soundSourcesOffset2);
        if ((u32)(s32)soundSource2 == (u32)v20) return 1;
    }
LD1:;
    q7 = func_002DF0B0(sSoundMgr, (void*)&name, 0);
    v = (s32)(q7 >> 32);
    return 1;
}

void resetModelFrozen(ActorModel* model)
{
    if (model) model->mFlags = ((model->mFlags | 0x4000) & ~0x80000 | 0x4000) & ~0x10000;
}

void Actor::checkHit(CollisionShape* shape, ContactDelegate* onContact, s32 layerMask, ContactDelegate* filter, HitAttr* hitAttr)
{
    HitQuery hitQuery;
    HitAttr* hitAttr2 = hitAttr;
    ContactQuery contactQuery;
    f32 filterDelegate = flt((s32)contactQuery.mFilterDelegate);
    f32 ownerId = flt(contactQuery.mOwnerId);
    f32 x = field<f32>(&contactQuery, 0x10);
    f32 codeMask = flt(contactQuery.mCodeMask);
    f32 hitAttr3 = flt((s32)contactQuery.mHitAttr);
    (f32&)hitQuery.mContactDelegate = flt((s32)contactQuery.mContactDelegate);
    (f32&)hitQuery.mFilterDelegate = filterDelegate;
    (f32&)hitQuery.mOwnerId = ownerId;
    field<f32>(&hitQuery, 0x10) = x;
    (f32&)hitQuery.mCodeMask = codeMask;
    (f32&)hitQuery.mHitAttr = hitAttr3;
    hitQuery.mShape = NULL;
    hitQuery.unk20 = 0;
    s32 id = mId;
    hitQuery.mContactDelegate = onContact;
    hitQuery.mOwnerId = id;
    hitQuery.mFilterDelegate = filter;
    hitQuery.mCorrection = NULL;
    hitQuery.mShape = shape;
    hitQuery.mRoom = (u16)mRoom;
    if (!hitAttr2) hitAttr2 = mHitAttr;
    hitQuery.mHitAttr = hitAttr2;
    sCollisionMgr->checkHit(&hitQuery, layerMask);
}

bool Actor::isInRange()
{
    bool v;
    if (!(mViewDistanceSq < 0.0f)) {
        f32 viewDistanceSq3 = getViewDistanceSq(sCameraMgr->mCamera, &mPosition);
        if (viewDistanceSq3 > mViewDistanceSq) {
            v = false;
            return v;
        }
        v = sMapMgr->isRoomActive(mRoom);
        if (!v) return v;
    }
    v = true;
    return v;
}

bool Actor::checkHitInRoom(sead::Vector3f* correction, CollisionShape* shape, ContactDelegate* onContact, s32 layerMask, ContactDelegate* filter, HitAttr* hitAttr)
{
    HitQuery hitQuery;
    HitAttr* hitAttr2 = hitAttr;
    ContactQuery contactQuery;
    f32 filterDelegate = flt((s32)contactQuery.mFilterDelegate);
    f32 ownerId = flt(contactQuery.mOwnerId);
    f32 x = field<f32>(&contactQuery, 0x10);
    f32 codeMask = flt(contactQuery.mCodeMask);
    f32 hitAttr3 = flt((s32)contactQuery.mHitAttr);
    (f32&)hitQuery.mContactDelegate = flt((s32)contactQuery.mContactDelegate);
    (f32&)hitQuery.mFilterDelegate = filterDelegate;
    (f32&)hitQuery.mOwnerId = ownerId;
    field<f32>(&hitQuery, 0x10) = x;
    (f32&)hitQuery.mCodeMask = codeMask;
    (f32&)hitQuery.mHitAttr = hitAttr3;
    hitQuery.mShape = NULL;
    hitQuery.unk20 = 0;
    s32 id = mId;
    hitQuery.mContactDelegate = onContact;
    hitQuery.mOwnerId = id;
    hitQuery.mFilterDelegate = filter;
    hitQuery.mCorrection = correction;
    hitQuery.mShape = shape;
    hitQuery.mRoom = (u16)mRoom;
    if (!hitAttr2) hitAttr2 = mHitAttr;
    hitQuery.mHitAttr = hitAttr2;
    return sCollisionMgr->checkHitInRoom(&hitQuery, layerMask);
}

void createStampHitLight(sead::Vector3f* position)
{
    sLightMgr->mEffectLight->start(cEffectLightKind_HitStamp, position);
}

void Actor::setVelocity(s32 angle, f32 speed)
{
    f32 b18;
    f32 b14;
    f32 x;
    b18 = 0.0f;
    b14 = 0.0f;
    sinCos(&b14, &b18, angle);
    f32 x5 = speed * b18;
    mVelocity.x = speed * b14;
    mVelocity.y = 0.0f;
    mVelocity.z = x5;
}

// Returns true if the target lies on the side that mSide points to.
bool Actor::turnTo(sead::Vector3f* target, s32 maxTurn, f32 rate)
{
    sead::Vector3f direction;
    f32 b24;
    s32 b20[2];
    f32 x;
    sinCos(&b24, (f32*)b20, mAngle);
    f32 sine = b24;
    f32 cosine = field<f32>(b20, 0x0);
    mForward.x = sine;
    mForward.z = cosine;
    mForward.y = 0.0f;
    mSide.x = cosine;
    mSide.y = 0.0f;
    mSide.z = -sine;
    direction.setSub(*target, mPosition);
    direction.y = 0.0f;
    direction.normalize();
    chaseRate(&mAngle, angleOf(direction), 0, maxTurn, rate);
    return direction.x * mSide.x + direction.y * mSide.y + direction.z * mSide.z > 0.0f ? 1 : 0;
}

void createSwordHitLight(sead::Vector3f* position, s32 variant)
{
    EffectLight** p = &sLightMgr->mEffectLight;
    if (variant == 0) {
        (*p)->start(cEffectLightKind_HitSwordA, position);
        return;
    }
    if (variant != 1) return;
    (*p)->start(cEffectLightKind_HitSwordB, position);
}

void MojTrapFloat::enterStop()
{
    setModelFrozen(mModel);
    setHitAttr(&mCollider);
}

void Actor::setHitAttr(Collider* collider)
{
    f32 x;
    HitAttr* hitAttr = mHitAttr;
    if (collider) {
        if (collider->mList) {
            u8 layer = collider->mAttr.mLayer;
            collider->mAttr.set(hitAttr);
            s32 v2 = (u8)hitAttr->mLayer;
            if (layer != v2) {
                collider->mAttr.mLayer = v2;
                sCollisionMgr->removeCollider(collider);
                sCollisionMgr->addCollider(collider, v2);
            }
        }
        u8 layer2 = collider->mAttr.mLayer;
        u16 v7 = collider->mAttr.unk12;
        collider->mAttr.mHitKind = (HitKind)31;
        collider->mAttr.mDamageKind = 0xFF;
        collider->mAttr.mElement = 0;
        collider->mAttr.mAttackDirection.x = 0.0f;
        collider->mAttr.mAttackDirection.y = 0.0f;
        collider->mAttr.mAttackDirection.z = 0.0f;
        collider->mAttr.mDamage = 0;
        collider->mAttr.unk14 = 1.0f;
        collider->mAttr.mLayer = layer2;
        collider->mAttr.unk12 = v7;
    }
}

void Actor::initModelMaterial()
{
    ActorProfile* profile = mProfile;
    if (!profile || profile->mShapeTable.mGroundMaterialMode != 1) return;
    checkGroundMaterial(mEventPlayer.mModel);
}

void Actor::dropItemAt(sead::Vector3f* offset, s32 a2)
{
    sead::Vector3f position;
    position = mPosition;
    position.setAdd(position, *offset);
    HitAttr* hitAttr = mHitAttr;
    if (hitAttr) dropItem(&position, a2, (s8)(u16)hitAttr->mDropTable);
}

void Actor::checkGroundMaterial(ActorModel* model)
{
    sead::Vector3f vector;
    f32 radius;
    sead::Vector3f center;
    s32 bb0[15];
    s32 b74[3];
    s32 b68[11];
    f32 x;
    u8 contactOptions;
    if (!model) return;
    if ((s32)(model->mFlags & 0x4000000) != 0) {
        center = *&sead::Vector3f::zero;
        radius = 0.0f;
        model->getBoundingSphere(&center, &radius);
        ContactQuery contactQuery;
        new (b68) SweepQuery(&contactQuery);
        memcpy(bb0, b68, 0x2A);
        field<f32>(bb0, 0x2C) = 0.0f;
        vector = *&sead::Vector3f::zero;
        s32 y = bits(center.y);
        s32 z = bits(center.z);
        field<s32>(b74, 0x0) = bits(center.x);
        field<s32>(b74, 0x4) = y;
        field<s32>(b74, 0x8) = z;
        field<f32>(b74, 0x4) = flt(y) + 0.1f;
        ContactDelegate* contactDelegate = mContactDelegate;
        field<s32>(bb0, 0x0) = 0;
        field<s32>(bb0, 0x4) = (s32)contactDelegate;
        field<s32>(bb0, 0x20) = (s32)b74;
        field<s32>(bb0, 0x1C) = (s32)&center;
        field<s32>(bb0, 0x2C) = bits(radius);
        field<f32>(bb0, 0x30) = 0.0f;
        field<f32>(bb0, 0x34) = 0.0f;
        field<f32>(bb0, 0x38) = 0.0f;
        field<s32>(bb0, 0xC) = 0;
        field<s32>(bb0, 0x14) = 7;
        field<u16>(bb0, 0x10) = (u16)mRoom;
        clearContacts();
        sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)bb0, 0xF, 2.0f, 4.0f);
        if ((mContactOptions & 1) == 0) {
            contactOptions = mContactOptions;
            if ((contactOptions & 2) != 0) goto L6D;
        } else if ((mTouchedCodes & 128) == 0) {
            contactOptions = mContactOptions;
            if ((contactOptions & 2) != 0) goto L6D;
        } else {
            if (!mTouchesWater) {
                if (mTouchesLava) ((EventPlayerHost&)*this).playLavaFall();
            } else {
                ((EventPlayerHost&)*this).playWaterFall();
            }
            mContactOptions &= ~1;
            contactOptions = mContactOptions;
            if ((contactOptions & 2) != 0) goto L6D;
        }
        if ((contactOptions & 4) == 0) {
            mEventPlayer.setMaterial(mGroundMaterial);
        } else {
            mEventPlayer.setMaterial(mWallMaterial);
        }
    L6D:;
        ActorProfile* profile = mProfile;
        if (profile && profile->mShapeTable.mGroundMaterialMode == 0) {
            ActorModel* model2 = mEventPlayer.mModel;
            if (model2) {
                model2->setGroundMaterial(mGroundMaterial);
                model2->setGroundKind(mGroundKind);
            }
        }
        model->setGroundMaterial(mGroundMaterial);
        model->setGroundKind(mGroundKind);
    }
}

void Actor::setHitAttr(Collider* collider, HitAttr* hitAttr)
{
    if (!collider) return;
    if (collider->mList) {
        u8 layer = collider->mAttr.mLayer;
        collider->mAttr.set(hitAttr);
        s32 v2 = (u8)hitAttr->mLayer;
        if (layer != v2) {
            collider->mAttr.mLayer = v2;
            sCollisionMgr->removeCollider(collider);
            sCollisionMgr->addCollider(collider, v2);
        }
    }
}

// Default answer to a contact: solid surfaces stop the actor.
bool Actor::onContact(ContactInfo* contact)
{
    recordContact(&mContactFlags, contact);
    s32 v3 = lsl(1, contact->mAttribute & 0x1F) & 0x5F;
    if (v3 != 0) v3 = 1;
    return v3;
}

// Plays on the source that stays with the actor, so the sound follows it.
bool Actor::playSE2(const sead::SafeString& name, SoundHandle* handle)
{
    SoundSource* freeSource;
    s32 v = sSoundMgr->getSoundId(name);
    SoundSource* soundSource = mSoundSource;
    s32 v2 = 0;
    s32 v3 = v2;
    if (!soundSource) {
        freeSource = sSoundMgr->getFreeSource(this);
        mSoundSource = freeSource;
        if (!freeSource) return v2;
        freeSource->setPosition(mPosition);
        soundSource = mSoundSource;
        v3 = 1;
        if (!soundSource) return v2;
    }
    SndObj* sndObj = soundSource->play(v, handle);
    if (!sndObj) {
        if (v3 != 0) {
            sSoundMgr->freeSource(mSoundSource);
            mSoundSource = NULL;
        }
    } else {
        if (v3 != 0) {
            mSoundSources.mStartEnd.insertFront((sead::ListNode*)((u8*)mSoundSource + mSoundSourcesOffset));
            mSoundSources.mCount++;
        }
        if (handle) handle->set(sndObj);
        v2 = 1;
    }
    return v2;
}

bool Actor::playSE2(s32 soundId, SoundHandle* handle)
{
    SoundSource* freeSource;
    s32 v = 0;
    s32 v2 = v;
    if (!mSoundSource) {
        freeSource = sSoundMgr->getFreeSource(this);
        mSoundSource = freeSource;
        if (!freeSource) return v;
        freeSource->setPosition(mPosition);
        v2 = 1;
        if (!mSoundSource) return v;
    }
    SndObj* sndObj = mSoundSource->play(soundId, handle);
    if (!sndObj) {
        if (v2 != 0) {
            sSoundMgr->freeSource(mSoundSource);
            mSoundSource = NULL;
        }
    } else {
        if (v2 != 0) {
            mSoundSources.mStartEnd.insertFront((sead::ListNode*)((u8*)mSoundSource + mSoundSourcesOffset));
            mSoundSources.mCount++;
        }
        if (handle) handle->set(sndObj);
        v = 1;
    }
    return v;
}

void Actor::stopSE(const sead::SafeString& name, s32 fadeFrames)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId != -1 && mSoundSources.mCount != 0) {
        s32 soundSourcesOffset = mSoundSourcesOffset;
        SoundSource* soundSource = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset);
        s32 v = (s32)((u8*)this + -soundSourcesOffset + 0x3F8);
        while ((u32)(s32)soundSource != (u32)v) {
            soundSource->stop(soundId, fadeFrames);
            soundSource = (SoundSource*)(field<s32>(soundSource, soundSourcesOffset + 0x4) - soundSourcesOffset);
        }
    }
}

bool Actor::playSE(const sead::SafeString& name, SoundHandle* handle)
{
    s32 b74[20];
    SoundSource* freeSource;
    field<s32>(b74, 0x4) = (s32)b74 + 0xC;
    field<s32>(b74, 0x8) = 64;
    field<u8>(b74, 0x4B) = 0;
    field<s32>(b74, 0x0) = (s32)data_006F6C44;
    ((sead::BufferedSafeString*)b74)->copy(name);
    field<s32>(b74, 0x0) = (s32)data_006F5C98;
    field<u8>(b74, 0x4C) = 0;
    bool v = resolveSEName(*(sead::SafeString*)b74, (bool*)((s32)b74 + 0x4C));
    if (v) {
        if (!sSoundMgr->hasSoundFlag(*(sead::SafeString*)b74, 0x10000000)) {
            SoundSource* frameSoundSource = mFrameSoundSource;
            s32 isPlayed = 0;
            s32 isNew = isPlayed;
            if (!frameSoundSource) {
                freeSource = sSoundMgr->getFreeSource(this);
                mFrameSoundSource = freeSource;
                if (!freeSource) return isPlayed;
                freeSource->setPosition(mPosition);
                frameSoundSource = mFrameSoundSource;
                isNew = 1;
                if (!frameSoundSource) return isPlayed;
            }
            SndObj* sndObj = frameSoundSource->play(*(sead::SafeString*)b74);
            if (!sndObj) {
                if (isNew != 0) {
                    sSoundMgr->freeSource(mFrameSoundSource);
                    mFrameSoundSource = NULL;
                }
            } else {
                if (isNew != 0) {
                    mSoundSources.mStartEnd.insertFront((sead::ListNode*)((u8*)mFrameSoundSource + mSoundSourcesOffset));
                    mSoundSources.mCount++;
                }
                if (field<u8>(b74, 0x4C) != 0) sndObj->setBaseSound(name);
                if (handle) handle->set(sndObj);
                isPlayed = 1;
            }
            return isPlayed;
        }
        v = playOnSoundSource(*(sead::SafeString*)b74, name, field<s8>(b74, 0x4C), handle);
    }
    return v;
}

bool Actor::playSE(s32 soundId, SoundHandle* handle)
{
    const char* p = sSoundMgr->getSoundName(soundId);
    if (p) p = (const char*)playSE(sead::SafeString(p), handle);
    return (s32)p;
}

bool Actor::playSENum(const sead::SafeString& name, sead::Vector3f* position, s32 num, SoundHandle* handle)
{
    s32 freeSource;
    SoundSource* soundSource = NULL;
    s32 soundSourcesOffset = mSoundSourcesOffset;
    s32 v = (s32)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset);
    s32 v2 = (s32)((u8*)this + -soundSourcesOffset + 0x3F8);
    s32 v3 = (s32)soundSource;
    s32 v4 = (s32)soundSource;
    if (v != v2) {
        do {
            if (field<s32>(v, 0x3C) == num) soundSource = (SoundSource*)v;
            v = field<s32>(v, soundSourcesOffset + 0x4) - soundSourcesOffset;
        } while (v != v2);
        if (soundSource) goto L1A;
    }
    soundSource = sSoundMgr->getFreeSource(this);
    if (!soundSource) return v4;
    v3 = 1;
    soundSource->mNum = num;
L1A:;
    SndObj* sndObj = soundSource->play(name, handle);
    soundSource->setPosition(*position);
    if (!sndObj) {
        if (v3 != 0) sSoundMgr->freeSource(soundSource);
    } else {
        if (v3 != 0) {
            mSoundSources.mStartEnd.insertFront((sead::ListNode*)((u8*)soundSource + mSoundSourcesOffset));
            mSoundSources.mCount++;
        }
        if (handle) handle->set(sndObj);
        v4 = 1;
    }
    return v4;
}

Actor::Actor(ActorParam* param)
    : ActorBase(param)
{
    HitAttr* hitAttr;
    unk364 = this;
    mPrevPosition = param->mPosition;
    mForward = *&sead::Vector3f::ez;
    f32 x = sead::Vector3f::ex.x;
    f32 vector3f = flt((s32)data_007A9234);
    mSide.z = flt((s32)data_007A9238);
    mSide.x = x;
    mSide.y = vector3f;
    mTouchesValley = false;
    mTouchesWater = false;
    mTouchesLava = false;
    unk390 = 0;
    mCalcsOutOfRange = false;
    mGroundMaterial = 0;
    mWallMaterial = 0;
    mGroundKind = 0;
    mReflectCooldown = 0;
    mShieldCooldown = 0;
    mContactOptions = 0;
    mTouchedCodes = 0;
    mContactFlags.mFlags = 0;
    mHitAttr = NULL;
    mDefaultHitAttr = NULL;
    mRotationTracker = NULL;
    mViewDistanceSq = -1.0f;
    mMinHeightDiff = -0.1f;
    mMaxHeightDiff = 2.4f;
    mDefaultContactDelegate.mOwner = NULL;
    mCollisionMask = 0xFF;
    copy<2>((void*)mDefaultContactDelegate.mFunction, (void*)data_00693010);
    unk3CC = 0;
    mIsSoundPaused = false;
    unk3CE = 0;
    mPosition = param->mPosition;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 angleY = param->mAngleY;
    mFrameSoundSource = NULL;
    mSoundSource = NULL;
    mAngle = angleY;
    mContactDelegate = &mDefaultContactDelegate;
    mSoundSources.mCount = 0;
    mSoundSources.mStartEnd.mNext = &mSoundSources.mStartEnd;
    mSoundSourceFactory = NULL;
    mSoundSources.mStartEnd.mPrev = &mSoundSources.mStartEnd;
    mSoundSourcesOffset = -1;
    ActorProfile* profile = mProfile;
    mViewDistanceSq = profile->mShapeTable.mExecutableDistance;
    s32 v = data_00693008;
    s32 v2 = data_0069300C;
    mDefaultContactDelegate.mOwner = this;
    mDefaultContactDelegate.mFunction[1] = v2;
    mDefaultContactDelegate.mFunction[0] = v;
    if (!profile->mShapeTable.hasHitAttr(0)) {
        hitAttr = mHitAttr;
    } else {
        hitAttr = profile->mShapeTable.getHitAttr(0);
        mHitAttr = hitAttr;
    }
    mDefaultHitAttr = hitAttr;
    mSoundSourcesOffset = 32;
    if (!mSoundSourceFactory) {
        xlink::ResourceBuffer* resourceBuffer = sEffectMgr->mSoundLink->mResourceBuffer;
        if (resourceBuffer->searchSoundUser(getEventPlayerName()->cstr())) {
            mSoundSourceFactory = new SoundSourceFactory(&((EventPlayerHost&)*this), this);
        }
    }
}

Actor::~Actor()
{
    s32 soundSourcesOffset = mSoundSourcesOffset;
    SoundSource* soundSource = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset);
    s32 v = (s32)((u8*)this + -soundSourcesOffset + 0x3F8);
    while ((u32)(s32)soundSource != (u32)v) {
        soundSource->stopAll();
        soundSource = (SoundSource*)(field<s32>(soundSource, soundSourcesOffset + 0x4) - soundSourcesOffset);
    }
    mSoundSources.clear();
}

void SoundSource::pauseAll()
{
    s32 sound;
    if (!mIsPaused) {
        if (mSounds.mCount != 0) {
            s32 soundsOffset = mSoundsOffset;
            SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
            s32 v = (s32)((u8*)this + -soundsOffset + 0x28);
            while ((u32)(s32)sndObj != (u32)v) {
                if (sndObj->mIsPaused) {
                    sound = 1;
                } else {
                    sound = (s32)sndObj->mHandle->mSound;
                    if (sound != 0) {
                        if (((nw::snd::internal::BasicSound*)sound)->isPause()) goto L21;
                        goto L1E;
                    }
                }
                if (sound != 0) goto L21;
            L1E:;
                sndObj->pause(1);
            L21:;
                sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
            }
        }
        mIsPaused = true;
    }
}

void SoundSource::stop(s32 soundId, s32 fadeFrames)
{
    if (mSounds.mCount != 0) {
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 v = field<s32>(sndObj, soundsOffset + 0x4);
        s32 v2 = (s32)((u8*)this + -soundsOffset + 0x28);
        while ((u32)(s32)sndObj != (u32)v2) {
            if (sndObj->isPlaying(soundId)) {
                sndObj->stop(fadeFrames);
                if (fadeFrames == 0) {
                    ((sead::ListNode*)((u8*)sndObj + mSoundsOffset))->erase();
                    mSounds.mCount--;
                }
            }
            sndObj = (SndObj*)(v - soundsOffset);
            v = field<s32>(v, 0x4);
        }
    }
}

// Leaves out the sounds that have flag 0x4000000 in the sound table.
void SoundSource::pause()
{
    s32 sound;
    if (!mIsPaused) {
        if (mSounds.mCount != 0) {
            s32 soundsOffset = mSoundsOffset;
            SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
            s32 v = (s32)((u8*)this + -soundsOffset + 0x28);
            while ((u32)(s32)sndObj != (u32)v) {
                if (!sSoundMgr->hasSoundFlag(sndObj->getSoundId(), 0x4000000)) {
                    if (sndObj->mIsPaused) {
                        sound = 1;
                    } else {
                        sound = (s32)sndObj->mHandle->mSound;
                        if (sound != 0) {
                            if (((nw::snd::internal::BasicSound*)sound)->isPause()) goto L2B;
                            goto L28;
                        }
                    }
                    if (sound != 0) goto L2B;
                L28:;
                    sndObj->pause(1);
                }
            L2B:;
                sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
            }
        }
        mIsPaused = true;
    }
}

void SoundSource::stopAll()
{
    if (!mIsPaused) {
        s32 soundsOffset = mSoundsOffset;
        SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
        s32 v = field<s32>(sndObj, soundsOffset + 0x4);
        s32 v2 = (s32)((u8*)this + -soundsOffset + 0x28);
        while ((u32)(s32)sndObj != (u32)v2) {
            if (!sSoundMgr->hasSoundFlag(sndObj->getSoundId(), 0x8000000)) {
                f32* p = &sndObj->mVolume;
                if (!sndObj->mIsWaiting || field<u8>(p, 0xA) == 0) goto L5A;
            }
            sndObj->stop(0);
            ((sead::ListNode*)((u8*)sndObj + mSoundsOffset))->erase();
            mSounds.mCount--;
        L5A:;
            sndObj = (SndObj*)(v - soundsOffset);
            v = field<s32>(v, 0x4);
        }
    } else {
        if (mSounds.mCount != 0) {
            s32 soundsOffset2 = mSoundsOffset;
            s32 v7 = (s32)((u8*)this + -soundsOffset2 + 0x28);
            SndObj* sndObj2 = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset2);
            while ((u32)(s32)sndObj2 != (u32)v7) {
                sndObj2->resume(5);
                sndObj2 = (SndObj*)(field<s32>(sndObj2, soundsOffset2 + 0x4) - soundsOffset2);
            }
        }
        mIsPaused = false;
        if (mSounds.mCount != 0) {
            s32 soundsOffset3 = mSoundsOffset;
            SndObj* sndObj3 = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset3);
            s32 v10 = field<s32>(sndObj3, soundsOffset3 + 0x4);
            s32 v11 = (s32)((u8*)this + -soundsOffset3 + 0x28);
            while ((u32)(s32)sndObj3 != (u32)v11) {
                sndObj3->stop(5);
                if (5 == 0) {
                    ((sead::ListNode*)((u8*)sndObj3 + mSoundsOffset))->erase();
                    mSounds.mCount--;
                }
                sndObj3 = (SndObj*)(v10 - soundsOffset3);
                v10 = field<s32>(v10, 0x4);
            }
        }
    }
    mNum = -1;
    mActorId = 0;
    unk4C = 0;
    mIsUsed = false;
}

void SoundSource::resume()
{
    if (mIsPaused) {
        if (mSounds.mCount != 0) {
            s32 soundsOffset = mSoundsOffset;
            SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
            s32 v = (s32)((u8*)this + -soundsOffset + 0x28);
            while ((u32)(s32)sndObj != (u32)v) {
                sndObj->resume(5);
                sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
            }
        }
        mIsPaused = false;
    }
}

SndObj* SoundSource::play(const sead::SafeString& name, SoundHandle* handle)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    SndObj* sndObj = NULL;
    if (soundId != -1) sndObj = func_00199C7C(soundId, handle, 0, (s32)sndObj);
    return sndObj;
}

SndObj* SoundSource::play(s32 soundId, SoundHandle* handle)
{
    return func_00199C7C(soundId, handle, 0, 0);
}

void MojQuicksand::enterHide()
{
    mModel->setVisible(true);
    CollisionBody* collisionBody = mCollisionBody;
    mIsShown = true;
    if (collisionBody) collisionBody->mIsEnabled = false;
}

void MojQuicksand::executeHide()
{
    bool v = isFlagOn(0);
    if (v && !isFlagOn(1)) {
        s32 actorId = getActorId();
        mStateMachine.change(actorId == cActorId_MojQuicksandBoss ? 2 : 1);
    }
}

bool SndObj::resumeStart()
{
    if (mIsStarted || !mIsStartSuspended) return false;
    mIsStartSuspended = false;
    return true;
}

void SndObj::setBaseSound(const sead::SafeString& name)
{
    if (mIsWaiting || mHandle->isAttachedSound()) {
        s32 soundId = sSoundMgr->getSoundId(name);
        mBaseSoundId = soundId;
        unk10F = soundId != mSoundId ? 1 : 0;
    }
}

void createMagicBottle(sead::Vector3f* position, s32 a2, s16 room)
{
    s32 actorParam[178];
    f32 x;
    ((ActorParam*)actorParam)->mAngleY = 0;
    ((ActorParam*)actorParam)->mAngleZ = 0;
    ((ActorParam*)actorParam)->mAngleX = 0;
    ((ActorParam*)actorParam)->mPlacementType = 0;
    ((ActorParam*)actorParam)->mParentId = 0;
    field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
    ((ActorParam*)actorParam)->reset();
    ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_ObjMagicBottle);
    ((ActorParam*)actorParam)->mRoom = room;
    ((ActorParam*)actorParam)->mArgs[0] = 1;
    ((ActorParam*)actorParam)->mPosition.x = position->x;
    ((ActorParam*)actorParam)->mPosition.y = position->y;
    ((ActorParam*)actorParam)->mPosition.z = position->z;
    ((ActorParam*)actorParam)->mAngleY = a2;
    sActorMgr->requestSpawn(((ActorParam*)actorParam));
}

void SoundMgr::freeSource(SoundSource* source)
{
    mSourceMgr->free(source);
}

// Whether a TagCameraFocus waits for the actor's first flag.
bool Actor::hasCameraFocusOnFlag()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    s32 v = (u8)mFlagNums[0];
    u8 flagKinds = mFlagKinds[0];
    ActorBase** p = sActorMgr2->findNextActor(cActorId_TagCameraFocus, sActorMgr2->mTable.mActors);
    ActorBase** p2 = p;
    s32 v3 = 0;
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (p != end) {
        for (;;) {
            ActorBase* p22 = *p2;
            if (p22->mFlagKinds[0] == flagKinds && p22->mFlagNums[0] == v) {
                if (p22 == this) {
                    v3 = 1;
                } else {
                    if (v3 != 0) break;
                    s32 actorId = getActorId();
                    if (actorId != cActorId_TagCameraFocus) break;
                }
            }
            ActorBase** p3 = sActorMgr->findNextActor(cActorId_TagCameraFocus, &p2[1]);
            p2 = p3;
            if (p3 == end) return false;
        }
        return true;
    }
    return false;
}

void Actor::createReactInvalidEffect(sead::Vector3f* position)
{
    s32 effect[2];
    ((xlink::HandleELink*)effect)->mEvent = NULL;
    mEventPlayer.startEffect(((xlink::HandleELink*)effect), "ReactInvalid");
    xlink::EventELink* event = ((xlink::HandleELink*)effect)->mEvent;
    if (event && event->mId == ((xlink::HandleELink*)effect)->mId) ((xlink::HandleELink*)effect)->mEvent->setPosition(position);
}

// The first constant color of the material of frozen things; getIceColor gives the second.
u8* getIceColor0()
{
    return &sIceColor0.r;
}

u8* getIceColor()
{
    return &sIceColor.r;
}

void Actor::createReactCutEffect_002B1510(sead::Vector3f* position, f32 distance)
{
    createReactCutEffect(position, distance);
}

// The effect appears in front of the position, on the player's side.
void Actor::createReactCutEffect(sead::Vector3f* position, f32 distance)
{
    sead::Vector3f vector4;
    s32 b8c[3];
    s32 effect[2];
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    f32 x;
    f32 y = position->y;
    f32 z = position->z;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    vector4.x = position->x;
    vector4.y = y;
    vector4.z = z;
    vector4.y = y + 1.0f;
    vector.setSub(*playerPosition, vector4);
    f32 z2 = vector.z;
    vector3.x = vector.x;
    vector3.z = z2;
    vector3.y = 0.0f;
    vector3.normalize();
    vector2 = vector3;
    vector2.setMul(vector2, distance);
    vector4.setAdd(vector4, vector2);
    ((xlink::HandleELink*)effect)->mEvent = NULL;
    mEventPlayer.startEffect(((xlink::HandleELink*)effect), "ReactCut");
    s32 angle = getAngle(vector3.x, vector3.z);
    b8c[0] = 0;
    b8c[1] = angle;
    b8c[2] = 0;
    makeMatrixXYZ(&matrix, (s32*)b8c, &vector4);
    xlink::EventELink* event = ((xlink::HandleELink*)effect)->mEvent;
    if (event && event->mId == ((xlink::HandleELink*)effect)->mId) ((xlink::HandleELink*)effect)->mEvent->setMatrix(&matrix);
}

void Shadow::setListKind(s8 kind)
{
    mVolume->setListKind(kind);
}

void Actor::createEventPlayer()
{
    ((EventPlayerHost&)*this).createEventPlayer(this);
}

void RotationTracker::getTurn(s32* angle)
{
    sead::Matrix33f matrix;
    s32 v;
    f32 m;
    if (mIsDirty) {
        if (!mIsOrthonormal) {
            invertMatrix(&matrix, &mPrevRotation);
            multiplyMatrix(&mTurn, &mRotation, &matrix);
        } else {
            m = mPrevRotation.m[0][0];
            f32 m2 = mRotation.m[0][0];
            f32 m3 = mRotation.m[2][0];
            f32 m4 = mPrevRotation.m[0][1];
            f32 m6 = mPrevRotation.m[1][0];
            f32 m5 = mPrevRotation.m[1][1];
            f32 m7 = mPrevRotation.m[2][0];
            f32 m8 = mPrevRotation.m[2][1];
            f32 m9 = mRotation.m[1][0];
            f32 m10 = mRotation.m[1][1];
            f32 m11 = mRotation.m[2][1];
            f32 m12 = mRotation.m[0][1];
            f32 m13 = mPrevRotation.m[2][2];
            f32 m14 = mRotation.m[1][2];
            f32 m15 = mPrevRotation.m[0][2];
            f32 m16 = mRotation.m[2][2];
            f32 m17 = mPrevRotation.m[1][2];
            f32 m18 = mRotation.m[0][2];
            mTurn.m[1][2] = m9 * m7 + m10 * m8 + m14 * m13;
            mTurn.m[2][0] = m3 * m + m11 * m4 + m16 * m15;
            mTurn.m[2][1] = m3 * m6 + m11 * m5 + m16 * m17;
            mTurn.m[2][2] = m3 * m7 + m11 * m8 + m16 * m13;
            mTurn.m[0][0] = m2 * m + m12 * m4 + m18 * m15;
            mTurn.m[0][1] = m2 * m6 + m12 * m5 + m18 * m17;
            mTurn.m[0][2] = m2 * m7 + m12 * m8 + m18 * m13;
            mTurn.m[1][0] = m9 * m + m10 * m4 + m14 * m15;
            mTurn.m[1][1] = m9 * m6 + m10 * m5 + m14 * m17;
        }
        mIsDirty = false;
    }
    f32 m19 = mTurn.m[2][2];
    f32 m20 = mTurn.m[0][2];
    if (m19 == 0.0f && m20 == 0.0f) {
        v = 0;
    } else if (!(m19 >= 0.0f)) {
        if (!(m20 >= 0.0f)) {
            if (!(m19 <= m20)) {
                v = (s32)(s32)0xC0000000 - atanTable(m19 / m20);
            } else {
                v = atanTable(m20 / m19) + (s32)(s32)0x80000000;
            }
        } else if (!(-m19 >= m20)) {
            v = atanTable(-m19 / m20) + 0x40000000;
        } else {
            v = (s32)(s32)0x80000000 - atanTable(m20 / -m19);
        }
    } else if (!(m20 >= 0.0f)) {
        if (!(m19 >= -m20)) {
            v = atanTable(m19 / -m20) + (s32)(s32)0xC0000000;
        } else {
            v = -atanTable(-m20 / m19);
        }
    } else if (!(m19 >= m20)) {
        v = 0x40000000 - atanTable(m19 / m20);
    } else {
        v = atanTable(m20 / m19);
    }
    *angle = v;
}

void EffectMgr::create(EffectCreateArg* arg)
{
    s32 effect[3];
    s32 r8;
    s32 x;
    xlink::EventELink* event;
    if (*arg->mName.mStringTop != 0) {
        sead::Vector3f* position = arg->mPosition;
        if (position) {
            EventPlayerHost* commonPlayer = mCommonPlayer;
            field<s32>(commonPlayer, 0x44) = bits(position->x);
            field<s32>(commonPlayer, 0x48) = bits(position->y);
            field<s32>(commonPlayer, 0x4C) = bits(position->z);
        }
        sead::Vector3f* scale = arg->mScale;
        if (!scale) {
            EventPlayerHost* commonPlayer2 = mCommonPlayer;
            x = bits(sead::Vector3f::ones.x);
            sead::Vector3f* vector3f = data_007A9258;
            field<s32>(commonPlayer2, 0x58) = (s32)data_007A925C;
            field<s32>(commonPlayer2, 0x50) = x;
            field<s32>(commonPlayer2, 0x54) = (s32)vector3f;
        } else {
            EventPlayerHost* commonPlayer3 = mCommonPlayer;
            field<s32>(commonPlayer3, 0x50) = bits(scale->x);
            field<s32>(commonPlayer3, 0x54) = bits(scale->y);
            field<s32>(commonPlayer3, 0x58) = bits(scale->z);
        }
        ((EventPlayer*)((u8*)mCommonPlayer + 0x4))->setMaterial(arg->mMaterial);
        ((EventPlayer*)((u8*)mCommonPlayer + 0x4))->setVariation(arg->mStateNum);
        xlink::EventELink* id = NULL;
        s32 v3 = (s32)((u8*)mCommonPlayer + 0x4);
        const char* p = arg->mName.cstr();
        if (field<s32>(v3, 0x20) == 0) {
            event = id;
        } else {
            if (id && id->mId == r8) id->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), (xlink::UserInstanceELink*)field<s32>(v3, 0x20), p);
            event = ((xlink::HandleELink*)effect)->mEvent;
            id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
        }
        sead::Vector3f* vector3f2 = (sead::Vector3f*)((u8*)mCommonPlayer + 0x44);
        if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(vector3f2);
    }
}

void ActorModel::getBoundingSphere(sead::Vector3f* center, f32* radius)
{
    f32 x;
    if ((s32)(mFlags << 4) >= 0) updateMatrix();
    transformPoint(center, &mViewMatrix, &mBoundCenter);
    f32 boundRadius = mBoundRadius;
    f32 x9 = mScale.x;
    f32 y = mScale.y;
    f32 z = mScale.z;
    if (!(x9 > y)) {
        if (y > z) {
            x9 = y;
            goto L1C;
        }
    } else if (x9 > z) {
        goto L1C;
    }
    x9 = z;
L1C:;
    *radius = boundRadius * x9;
}

void func_004CFFA4(ActorModel* a0, CommandWriter* a1)
{
    bool isVisible = a0->mIsVisible;
    if (isVisible != 1) {
        sead::CriticalSection* criticalSection = &sWorldRenderer->mModelLock;
        criticalSection->lock();
        VisibleModel* visibleModel = a0->mVisibleModel;
        if (visibleModel) {
            visibleModel->mIsRemoved = false;
        } else {
            a0->mVisibleModel = sWorldRenderer->addVisibleModel(a0);
        }
        a0->mIsVisible = true;
        criticalSection->unlock();
    }
    for (s32 i = 0; a0->mDrawables.mPtrNum > i; i++) {
        Drawable* drawable = a0->mDrawables.at(i);
        drawable->draw(7, a1);
    }
    if (a0->mIsVisible == isVisible) return;
    sead::CriticalSection* criticalSection2 = &sWorldRenderer->mModelLock;
    criticalSection2->lock();
    VisibleModel* visibleModel2 = a0->mVisibleModel;
    if (!isVisible) {
        if (visibleModel2 && (s32)(0x3E & ~a0->mFlags) == 0) visibleModel2->mIsRemoved = true;
    } else if (visibleModel2) {
        visibleModel2->mIsRemoved = false;
    } else {
        a0->mVisibleModel = sWorldRenderer->addVisibleModel(a0);
    }
    a0->mIsVisible = isVisible;
    criticalSection2->unlock();
}

// Keeps the alpha.
void ActorModel::setMaterialColor(s32 material, s32 index, sead::Color4u8* color)
{
    s32 v = material * 0x11;
    s32 v2 = (s32)((u8*)mMaterialStates->mStates + v * 20 + index * 4);
    s32 v3 = field<s32>(v2, 0x24);
    field<s32>(v2, 0x24) = field<s32>(color, 0x0) & 0xFFFFFF | (v3 << 0x18 | (u32)v3 >> 8 << 16 | (u32)v3 >> 16 << 8 | (u32)v3 >> 0x18) << 0x18;
}

Actor* createHeart(sead::Vector3f* position, s16 room)
{
    s32 actorParam[178];
    f32 x;
    ((ActorParam*)actorParam)->mAngleY = 0;
    ((ActorParam*)actorParam)->mAngleZ = 0;
    ((ActorParam*)actorParam)->mAngleX = 0;
    ((ActorParam*)actorParam)->mPlacementType = 0;
    ((ActorParam*)actorParam)->mParentId = 0;
    field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
    ((ActorParam*)actorParam)->reset();
    ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_ObjHeart);
    ((ActorParam*)actorParam)->mRoom = room;
    ((ActorParam*)actorParam)->mArgs[1] = 1;
    ((ActorParam*)actorParam)->mPosition.x = position->x;
    ((ActorParam*)actorParam)->mPosition.y = position->y;
    ((ActorParam*)actorParam)->mPosition.z = position->z;
    ((ActorParam*)actorParam)->mAngleY = 0;
    return (Actor*)func_004C43E0(sActorMgr, ((ActorParam*)actorParam));
}

s32 selectSpecialDrop(s32 actorId)
{
    s32 v2;
    u32 v = sPadMgr->mRandom.getU32(0x64);
    if (actorId != cActorId_MassLawnLight) {
        if (v >= 0x14) {
            if (v >= 0x1E) return -1;
            return 7;
        }
    } else if (v >= 0xA) {
        if (v < 0xF) return 7;
        if (v >= 0x17) return -1;
        v2 = 9;
        return v2;
    }
    v2 = 0;
    return v2;
}

bool Actor::touchesWater()
{
    return mTouchesWater;
}

bool Actor::touchesValley()
{
    return mTouchesValley;
}

bool Actor::isPlayingSE(const sead::SafeString& name)
{
    s64 q1;
    s32 soundSourcesOffset = mSoundSourcesOffset;
    SoundSource* soundSource = (SoundSource*)((u8*)mSoundSources.mStartEnd.mNext + -soundSourcesOffset);
    s32 soundSourcesOffset2 = mSoundSourcesOffset;
    s32 v = (s32)((u8*)this + -soundSourcesOffset2 + 0x3F8);
    if ((u32)(s32)soundSource != (u32)v) {
        for (;;) {
            q1 = func_00527794(soundSource, (void*)&name);
            bool v2 = (s32)q1;
            soundSourcesOffset2 = (s32)(q1 >> 32);
            if (v2) break;
            soundSource = (SoundSource*)(field<s32>(soundSource, soundSourcesOffset + 0x4) - soundSourcesOffset);
            if ((u32)(s32)soundSource == (u32)v) return false;
        }
        return true;
    }
    return false;
}

// How far the actor moved in this frame.
void Actor::getMove(sead::Vector3f* out, sead::Vector3f* position)
{
    sead::Vector3f vector;
    f32 x;
    RotationTracker* rotationTracker = mRotationTracker;
    if (rotationTracker) {
        rotationTracker->getMove(out, position);
        return;
    }
    vector.setSub(mPosition, mPrevPosition);
    f32 y = vector.y;
    f32 z = vector.z;
    out->x = vector.x;
    out->y = y;
    out->z = z;
}

void Actor::getTurn(s32* angle)
{
    RotationTracker* rotationTracker = mRotationTracker;
    if (!rotationTracker) {
        *angle = (s32)rotationTracker;
        return;
    }
    rotationTracker->getTurn(angle);
}

bool Actor::isInWater()
{
    return mIsInWater;
}

bool Actor::isRoomActive()
{
    return sMapMgr->isRoomActive(mRoom);
}

bool Actor::isOnWall()
{
    s32 v = mContactFlags.mFlags & 0x78;
    if (v != 0) v = 1;
    return v;
}

sead::SafeString* Actor::getEventPlayerName()
{
    ActorProfile* profile = mProfile;
    return profile ? &profile->mName : &sEmptyString;
}

bool Actor::isOnGround()
{
    s32 v = mContactFlags.mFlags & 7;
    if (v != 0) v = 1;
    return v;
}

bool Actor::touchesLava()
{
    return mTouchesLava;
}

bool Actor::isPlayerId(s32* id)
{
    s32 playerId = sPlayerMgr->getPlayerId();
    return *id == playerId ? 1 : 0;
}

s32 Actor::getAngleToPlayer()
{
    return getAngleTo(&mPosition, sPlayerMgr->mPlayerPosition, mAngle);
}

// Below the bottom of every map.
bool Actor::isFallenOut()
{
    return mPosition.y < -75.0f ? 1 : 0;
}

bool Actor::isPlayerInRange(f32 distance, f32 offsetY)
{
    s32 v;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 x = playerPosition->y - (mPosition.y + offsetY);
    if (mMinHeightDiff < x && mMaxHeightDiff > x) {
        f32 x2 = playerPosition->x - mPosition.x;
        f32 x3 = playerPosition->z - mPosition.z;
        if (x2 * x2 + x3 * x3 < distance * distance) {
            v = 1;
            return v;
        }
    }
    v = 0;
    return v;
}

bool SoundSource::isPlaying(const sead::SafeString& name)
{
    const sead::SafeString* name_ = &name;
    s64 q1;
    if (mSounds.mCount != 0) {
        q1 = func_00587FCC(sSoundMgr, (void*)name_);
        s32 soundId = (s32)q1;
        name_ = (const sead::SafeString*)((s32)(q1 >> 32));
        if (soundId != -1) {
            s32 soundsOffset = mSoundsOffset;
            SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
            s32 v = (s32)((u8*)this + -soundsOffset + 0x28);
            if ((u32)(s32)sndObj != (u32)v) {
                for (;;) {
                    name_ = (sead::SafeString*)soundId;
                    if (sndObj->isPlaying((s32)name_)) break;
                    sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
                    if ((u32)(s32)sndObj == (u32)v) return false;
                }
                return true;
            }
        }
    }
    return false;
}

bool SoundSource::hasSounds()
{
    s32 count = mSounds.mCount;
    if (count != 0) count = 1;
    return count;
}

SndObj* SoundSource::findSound(const sead::SafeString& name)
{
    if (mSounds.mCount != 0) {
        s32 soundId = sSoundMgr->getSoundId(name);
        if (soundId != -1) {
            s32 soundsOffset = mSoundsOffset;
            SndObj* sndObj = (SndObj*)((u8*)mSounds.mStartEnd.mNext + -soundsOffset);
            s32 v = (s32)((u8*)this + -soundsOffset + 0x28);
            if ((u32)(s32)sndObj != (u32)v) {
                while (!sndObj->isPlaying(soundId)) {
                    sndObj = (SndObj*)(field<s32>(sndObj, soundsOffset + 0x4) - soundsOffset);
                    if ((u32)(s32)sndObj == (u32)v) return NULL;
                }
                return sndObj;
            }
        }
    }
    return NULL;
}

Shadow* Actor::createShadow(s32 index)
{
    return mProfile->mShapeTable.createShadow(this, index);
}

Shadow* ActorShapeTable::createShadow(ActorBase* actor, s32 index)
{
    Shadow* p2;
    if ((u32)index < 4) {
        s32 v = (s32)((u8*)this + index * 28);
        if (v + 0x60 != 0 && field<s16>(v, 0x60) >= 0) {
            p2 = new Shadow((Actor*)actor, (u8)field<u16>(v, 0x60));
            field<s32>(p2, 0x10) = field<s32>(v, 0x64);
            field<s32>(p2, 0x14) = field<s32>(v, 0x68);
            field<s32>(p2, 0x18) = field<s32>(v, 0x6C);
            (p2)->updateScale2();
            field<s32>(p2, 0x4) = field<s32>(v, 0x70);
            field<s32>(p2, 0x8) = field<s32>(v, 0x74);
            field<s32>(p2, 0xC) = field<s32>(v, 0x78);
            if (field<u8>(v, 0x63) != 0) (p2)->setListKind(1);
            return p2;
        }
    }
    return NULL;
}

CollisionShape* Actor::createShape(s32 index)
{
    return mProfile->mShapeTable.createShape((ActorParam*)&mParamProfile, index);
}

ActorShadowParam* ActorShapeTable::getShadow(s32 index)
{
    return (u32)index < 4 ? &mShadows[index] : NULL;
}

bool ActorShapeTable::hasShadow(s32 index)
{
    bool isValid;
    if ((u32)index >= 4) {
        isValid = false;
    } else {
        isValid = mShadows[index].mIsValid;
        if (isValid) isValid = true;
    }
    return isValid;
}

HitAttr* Actor::getHitAttr(s32 index)
{
    return mProfile->mShapeTable.getHitAttr(index);
}

HitAttr* ActorShapeTable::getHitAttr(s32 index)
{
    return (u32)index < 4 ? &mHitAttrs[index] : NULL;
}

bool ActorShapeTable::hasHitAttr(s32 index)
{
    s32 isValid;
    if ((u32)index >= 4) {
        isValid = 0;
    } else {
        isValid = mHitAttrs[index].mIsValid;
        if (isValid != 0) isValid = 1;
    }
    return isValid;
}

f32 Actor::getShapeHalfSize(s32 index, s32 axis)
{
    return mProfile->mShapeTable.getShapeHalfSize((ActorParam*)&mParamProfile, index, axis);
}

// The table has the chance of each item in thousandths; -1 is nothing.
s32 selectDrop(u16* rates)
{
    s32 result;
    if (*rates >= 0x3E8) {
        s32 v7 = sPlayerMgr->getLifeMax();
        if (v7 == sPlayerMgr->getLife()) {
            result = 1;
        } else {
            result = 0;
        }
        return result;
    }
    s32 item = -1;
    u32 random = sPadMgr->mRandom.getU32(0x3E8);
    s32 sum = 0;
    s32 i = sum;
    for (;;) {
        sum += rates[i];
        if (random >= (u32)sum) {
            i++;
            if (i < 0xD) continue;
            break;
        }
        item = (s8)i;
        if (item != 0xB) break;
    L2A:;
        if (sEventMgr->isFlagOn(0x1FE)) return item;
    L37:;
        item = -1;
        return item;
    }
    if (item == 0xC) goto L2A;
    if (item != 0xA || sEventMgr->isFlagOn(0x136)) return item;
    goto L37;
}

s32 SoundMgr::getSoundFlags(const sead::SafeString& name)
{
    const char* p = name.cstr();
    s32 v = ((nw::snd::MemorySoundArchive*)mPlayer->mDataMgr->getArchive())->getItemId(p);
    return mPlayer->mDataMgr->getArchive()->getSoundUserParam(v);
}

bool MapMgr::isRoomActive(s32 room)
{
    if (room >= 0) {
        MapRooms* rooms = mRooms;
        if (rooms) {
            if (rooms->mRoomNum == 0) return true;
            s16 currentRoom = rooms->mCurrentRoom;
            MapRoom* mapRoom = currentRoom < 0 ? NULL : &rooms->mRooms[currentRoom];
            MapRoom* mapRoom2 = &rooms->mRooms[room];
            if (mapRoom->mIndex == mapRoom2->mIndex || mapRoom->mParam.mArgs[1] == mapRoom2->mParam.mArgs[1] || mapRoom2->mStateMachine.mState >= 1) return true;
        }
        return false;
    }
    return true;
}

s32 Actor::getActorId()
{
    return mProfile->mId;
}
