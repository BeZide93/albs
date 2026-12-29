#include "Actor/Object/MassYukaByun.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassYukaByunState.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/PrintfState.hpp"
#include "Actor/S_007A912C.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/ModelTextureInit.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

void func_00301834();
extern f32 data_0069E8B0;
extern f32 data_0069E8B4;
extern f32 data_0069E8B8;
extern f32 data_0069E8BC;
extern u8 data_007A9140[];

void MassYukaByun::init()
{
    AnimRequest request;
    s32 animName[3];
    const char* p3;
    Animator* animator;
    s32 i = 0;
    s32 v = i;
    ActorProfile* profile = mProfile;
    do {
        void* p = operator new(0xA8);
        void* p2 = p;
        if (p2) {
            if (!profile) {
                p3 = "animator";
            } else {
                p3 = sEmptyString.cstr();
            }
            new (((sead::SafeString*)animName)) sead::SafeString(p3);
            new (p2) Animator(1, p3, 1);
            p = p2;
        }
        s32 v3 = (s32)((u8*)this + i * 4);
        field<s32>(v3, 0x630) = (s32)p;
        ModelResource* modelResources = profile->mModelResources[0];
        ((void (*)(s32, s32))field<s32>(field<s32>(this, 0x0), 0x6C))((s32)((sead::SafeString*)animName), (s32)this);
        ((Animator*)field<s32>(v3, 0x630))->loadResource(0, (*(sead::SafeString*)animName), modelResources);
        ((Animator*)field<s32>(v3, 0x630))->createBuffers(-1, -1, NULL);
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
        ((Animator*)field<s32>(v3, 0x630))->play(&request);
        i++;
    } while (i < 4);
    createUnits();
}

u8** __rt_ctype_table()
{
    return (u8**)&__rt_locale()->unk4;
}

void MassYukaByun::updateUnit(MassYukaByunUnit* unit)
{
    s32 ownerId[2];
    f32 scale;
    f32 y;
    MassYukaByunState state = unit->mState;
    if (state == cMassYukaByunState_Wait) {
        s32 v = (s16)((u16)unit->mTimer - 1);
        unit->mTimer = v;
        if (v <= 0) {
            unit->mState = cMassYukaByunState_Rise;
            unit->mVelocity.x = 0.0f;
            unit->mVelocity.y = 0.1f;
            unit->mVelocity.z = 0.0f;
            unit->mTimer = 0x1E;
            unit->mShadow->setVisible(true);
        }
    } else {
        s32 sMassYukaByunTurnSpeed2 = sMassYukaByunTurnSpeed;
        if (state == cMassYukaByunState_Rise) {
            unit->mAngle = sMassYukaByunTurnSpeed2 + unit->mAngle;
            s32 v4 = (s16)((u16)unit->mTimer - 1);
            unit->mTimer = v4;
            if (v4 <= 0) {
                unit->mState = cMassYukaByunState_Aim;
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                y = playerPosition->y;
                f32 y2 = unit->mPosition.y;
                unit->mVelocity.x = 0.0f;
                unit->mVelocity.y = (y - y2 + 0.75f) * 0.025f;
                unit->mVelocity.z = 0.0f;
                unit->mTimer = 0x28;
                goto L15;
            }
            scale = unit->mScale + 0.005f;
        } else {
            if (state != cMassYukaByunState_Aim) {
                if (state != cMassYukaByunState_Fly) return;
                flyUnit(unit);
                goto L15;
            }
            unit->mAngle = sMassYukaByunTurnSpeed2 + unit->mAngle;
            s32 v5 = (s16)((u16)unit->mTimer - 1);
            unit->mTimer = v5;
            if (v5 <= 0) {
                field<s32>(ownerId, 0x0) = mId;
                initCollider(&unit->mCollider, unit->mShape, mHitAttr, (s32*)ownerId, mRoom, (ContactDelegate*)&unit->mAttackDelegate, 0xFFFF);
                unit->mState = cMassYukaByunState_Fly;
                unit->mVelocity.setSub(*sPlayerMgr->mPlayerPosition, unit->mPosition);
                unit->mVelocity.y = 0.0f;
                unit->mVelocity.normalize();
                unit->mVelocity.setMul(unit->mVelocity, 0.2f);
                goto L15;
            }
            scale = unit->mScale - 0.005f;
        }
        unit->mScale = scale;
    }
L15:;
    updateUnitModel(unit);
}

s32* __aeabi_errno_addr()
{
    return (s32*)data_007A9140;
}

void MassYukaByun::updateUnitModel(MassYukaByunUnit* unit)
{
    sead::Matrix33f rotation;
    f32 x;
    ActorModel* model = unit->mModel;
    model->mFlags |= 0x40000000;
    makeRotationZXY(&model->mMatrix, 0, unit->mAngle, 0);
    f32 scale = unit->mScale;
    u32 flags = model->mFlags;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
    model->mFlags = flags | 0x40000000;
    model->mMatrix.m[0][3] = unit->mPosition.x;
    model->mMatrix.m[1][3] = unit->mPosition.y;
    model->mMatrix.m[2][3] = unit->mPosition.z;
    model->updateMatrix();
    CollisionShape* shape = unit->mShape;
    shape->mPosition = unit->mPosition;
    field<f32>(shape, 0x58) = mUnitRadius * unit->mScale;
    shape->update();
    unit->mPrevPosition = unit->mPosition;
    unit->mPosition.setAdd(unit->mPosition, unit->mVelocity);
    if (unit->mShadow->isVisible()) {
        unit->mShadow->setPosition(&unit->mPosition);
        unit->mShadow->updateScale();
        makeRotationZXY(&rotation, 0, unit->mAngle, 0);
        unit->mShadow->setRotation(&rotation);
    }
}

void MassYukaByun::createUnits()
{
    MassYukaByunUnit* buffer5;
    MassYukaByunUnit* buffer6;
    MassYukaByunUnit* buffer7;
    MassYukaByunUnit* buffer8;
    MassYukaByunUnit* buffer9;
    MassYukaByunUnit* buffer10;
    MassYukaByunUnit* buffer11;
    MassYukaByunUnit* buffer12;
    MassYukaByunUnit* buffer;
    MassYukaByunUnit* buffer2;
    f32 x;
    MassYukaByunUnit* buffer4;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        s32 v = ptrNum * 0x11;
        void* p = operator new[](v * 0xC + 8, NULL, 4);
        if (p) {
            field<s32>(p, 0x0) = 0xCC;
            field<s32>(p, 0x4) = ptrNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x8, (void*)&func_00301834, 0xCC, ptrNum);
            p = (u8*)p + 0x8;
        }
        if (p) {
            mUnits.mBuffer = (MassYukaByunUnit*)p;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** block = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** end = &block[mBlocks.mPtrNum];
    while (block != end) {
        CollisionShape* collisionShape = createShape(0);
        MassBlock* blockParam = *block;
        collisionShape->mPosition = blockParam->mPosition;
        collisionShape->update();
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer = mUnits.mBuffer;
        } else {
            s32 v7 = i * 0x11;
            buffer = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v7 * 12);
        }
        buffer->mShape = collisionShape;
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer2 = mUnits.mBuffer;
        } else {
            s32 v8 = i * 0x11;
            buffer2 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v8 * 12);
        }
        buffer2->mModel = mModels.at(i);
        MassYukaByunUnit* buffer3 = mUnits.mBuffer;
        if ((u32)mUnits.mSize > (u32)i) {
            s32 v9 = i * 0x11;
            buffer3 = (MassYukaByunUnit*)((u8*)buffer3 + v9 * 12);
        }
        buffer3->mTimer = (*block)->mArgs[0] * 0xF << 2;
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer4 = mUnits.mBuffer;
        } else {
            s32 v10 = i * 0x11;
            buffer4 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v10 * 12);
        }
        MassBlock* p33 = *block;
        buffer4->mPosition = p33->mPosition;
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer5 = mUnits.mBuffer;
        } else {
            s32 v11 = i * 0x11;
            buffer5 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v11 * 12);
        }
        buffer5->mVelocity.x = 0.0f;
        buffer5->mVelocity.y = 0.0f;
        buffer5->mVelocity.z = 0.0f;
        HitInfo* hit = new HitInfo();
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer6 = mUnits.mBuffer;
        } else {
            s32 v13 = i * 0x11;
            buffer6 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v13 * 12);
        }
        buffer6->mHit = hit;
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer7 = mUnits.mBuffer;
        } else {
            s32 v14 = i * 0x11;
            buffer7 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v14 * 12);
        }
        buffer7->mHitAttr = mHitAttr;
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer8 = mUnits.mBuffer;
        } else {
            s32 v15 = i * 0x11;
            buffer8 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v15 * 12);
        }
        ActorModel* model = buffer8->mModel;
        model->setPriority(0x24);
        Shadow* shadow = createShadow(0);
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer9 = mUnits.mBuffer;
        } else {
            s32 v19 = i * 0x11;
            buffer9 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v19 * 12);
        }
        buffer9->mShadow = shadow;
        shadow->setVisible(false);
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer10 = mUnits.mBuffer;
        } else {
            s32 v22 = i * 0x11;
            buffer10 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v22 * 12);
        }
        buffer10->mIndex = i;
        s32 animIndex = (s16)(*block)->mArgs[1];
        if (animIndex < 0) {
            animIndex = 0;
        } else if (animIndex > 4) {
            animIndex = 4;
        }
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer11 = mUnits.mBuffer;
        } else {
            s32 v23 = i * 0x11;
            buffer11 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v23 * 12);
        }
        s32 v24 = (s32)((u8*)this + animIndex * 4);
        ((Animator*)field<s32>(v24, 0x630))->markAnimatedMaterials(buffer11->mModel);
        if ((u32)mUnits.mSize <= (u32)i) {
            buffer12 = mUnits.mBuffer;
        } else {
            s32 v27 = i * 0x11;
            buffer12 = (MassYukaByunUnit*)((u8*)mUnits.mBuffer + v27 * 12);
        }
        ((Animator*)field<s32>(v24, 0x630))->apply(buffer12->mModel, 1);
        block = &block[1];
        i++;
    }
}

void MassYukaByun::flyUnit(MassYukaByunUnit* unit)
{
    sead::Vector3f vector;
    s32 baseQuery[11];
    s32 query[15];
    unit->mAngle = sMassYukaByunTurnSpeed + unit->mAngle;
    f32 x = unit->mPosition.x;
    f32* roomBounds = &mMapRoom->mMinX;
    if (*roomBounds <= x && x <= roomBounds[3]) {
        f32 y = unit->mPosition.y;
        if (roomBounds[1] <= y && y <= roomBounds[4]) {
            f32 z = unit->mPosition.z;
            if (roomBounds[2] <= z && z <= roomBounds[5] && !unit->mHasTouched) {
                unit->mHit->clear();
                checkHitInRoom(unit->mShape, (ContactDelegate*)&unit->mHitDelegate, 0x200, NULL, NULL);
                if (unit->mHit->mKindMask == 0) {
                    field<s32>(baseQuery, 0x0) = 0;
                    field<s32>(baseQuery, 0x4) = 0;
                    field<s32>(baseQuery, 0x8) = 0;
                    field<s16>(baseQuery, 0x10) = -1;
                    field<s32>(baseQuery, 0xC) = 0;
                    field<s32>(baseQuery, 0x14) = 0xFF;
                    field<s32>(baseQuery, 0x18) = 0;
                    field<s32>(baseQuery, 0x1C) = 0;
                    field<s32>(baseQuery, 0x20) = 0;
                    field<f32>(baseQuery, 0x24) = 0.0f;
                    field<u8>(baseQuery, 0x28) = 0;
                    field<u8>(baseQuery, 0x29) = 1;
                    memcpy(query, baseQuery, 0x2A);
                    field<f32>(query, 0x2C) = 0.0f;
                    vector = *&sead::Vector3f::zero;
                    field<s32>(query, 0x1C) = (s32)&unit->mPosition;
                    field<s32>(query, 0x20) = (s32)&unit->mPrevPosition;
                    field<f32>(query, 0x2C) = mUnitRadius * unit->mScale;
                    field<s32>(query, 0xC) = mId;
                    field<s32>(query, 0x14) = 0xDDF;
                    s32 unitRadius = bits(mUnitRadius);
                    field<f32>(query, 0x30) = 0.0f;
                    field<s32>(query, 0x34) = unitRadius;
                    field<f32>(query, 0x38) = 0.0f;
                    if (sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f)) breakUnit(unit);
                    playSENum("SE_YukaByun_FLY", &unit->mPosition, unit->mIndex, NULL);
                    return;
                }
            }
        }
    }
    breakUnit(unit);
}

void MassYukaByun::breakUnit(MassYukaByunUnit* unit)
{
    sCollisionMgr->removeCollider(&unit->mCollider);
    mBrokenNum++;
    unit->mModel->setVisible(false);
    unit->mShadow->setVisible(false);
    unit->mState = cMassYukaByunState_Broken;
    u8 index = unit->mIndex;
    void* blockEvent = (u32)mBlockEvents.mPtrNum > index ? mBlockEvents.mPtrs[index] : NULL;
    vcall<void>(blockEvent, 0x30);
    playSEAt("SE_YukaByun_BREAK", &unit->mPosition, NULL);
}

bool MassYukaByunUnit::onAttackContact(ContactInfo* contact)
{
    mHasTouched = true;
    return true;
}

MassYukaByunUnit::MassYukaByunUnit()
{
    mState = cMassYukaByunState_Wait;
    mAngle = 0;
    mTimer = 0;
    mIndex = 0;
    mHasTouched = false;
    mScale = 1.0f;
    mModel = NULL;
    mShadow = NULL;
    mShape = NULL;
    mHit = NULL;
    mHitAttr = NULL;
    f32 x = data_0069E8B0;
    f32 x2 = data_0069E8B4;
    mHitDelegate.mOwner = this;
    (f32&)mHitDelegate.mFunction[0] = x;
    (f32&)mHitDelegate.mFunction[1] = x2;
    f32 x3 = data_0069E8B8;
    f32 x4 = data_0069E8BC;
    mAttackDelegate.mOwner = this;
    (f32&)mAttackDelegate.mFunction[0] = x3;
    (f32&)mAttackDelegate.mFunction[1] = x4;
}

void MassYukaByun::calc()
{
    if (isFlagOn(0)) {
        s32 size = mUnits.mSize;
        MassYukaByunUnit* buffer = mUnits.mBuffer;
        for (s32 i = 0; i != size; i++) {
            s32 v2 = i * 0x11;
            updateUnit((MassYukaByunUnit*)((u8*)buffer + v2 * 12));
        }
        if (mBrokenNum == mUnits.mSize) {
            setFlag(1, true);
            ((ActorParam*)&mParamProfile)->markRemoved();
            mIsDead = true;
        }
    }
}

MassYukaByun::MassYukaByun(ActorParam* param)
    : MassBase(param)
{
    mUnits.mSize = 0;
    mUnits.mBuffer = NULL;
    mUnitRadius = getShapeHalfSize(0, 1);
    mBrokenNum = 0;
    mMapRoom = NULL;
    mMapRoom = sMapMgr->getRoom(param->mRoom);
    createModels(param, 1, 0, 0);
}

bool MassYukaByunUnit::onHit(ContactInfo* contact)
{
    return mHit->add(mHitAttr, contact);
}

bool HitInfo::add(HitAttr* attr, ContactInfo* contact)
{
    s32 v2;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        s32 v = 0;
        if (attr) {
            HitKind hitKind = otherAttr->mHitKind;
            if ((u32)hitKind >= 0x13) {
                v = 1;
            } else {
                v = (u8)(u16)attr->mDamages[safeIndex(hitKind, 0x12)];
                if (v == 0) {
                    v2 = 0;
                    return v2;
                }
            }
        }
        mKindMask |= lsl(1, otherAttr->mHitKind);
        if (otherAttr->mHitKind <= mKind) {
            mAttackerId = contact->mOtherId;
            mDirection = contact->mNormal;
            mPosition = contact->mPosition;
            mLayer = otherAttr->mLayer;
            mKind = otherAttr->mHitKind;
            unk22 = (u8)otherAttr->mDamageKind;
            mElement = otherAttr->mElement;
            mAttackDirection = otherAttr->mAttackDirection;
            mDamage = otherAttr->mDamage;
            unk32 = otherAttr->unk12;
            unk34 = otherAttr->unk14;
            mSwordBits = contact->mOtherUserData;
            unk3C = contact->mOtherPosition.x;
            unk40 = contact->mOtherPosition.y;
            unk44 = contact->mOtherPosition.z;
            if (v == 1) mDamage = 0;
        }
    }
    v2 = 1;
    return v2;
}

HitInfo* HitInfo::reset()
{
    clear();
    return this;
}

void HitInfo::clear()
{
    mAttackerId = 0;
    mDirection.x = 0.0f;
    mDirection.y = 0.0f;
    mDirection.z = 0.0f;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mLayer = 0;
    mKind = (HitKind)31;
    unk22 = 0xFF;
    mElement = 0;
    mAttackDirection.x = 0.0f;
    mAttackDirection.y = 0.0f;
    mAttackDirection.z = 0.0f;
    mDamage = 0;
    unk32 = -1;
    unk34 = 1.0f;
    mKindMask = 0;
    mSwordBits = 0;
    unk3C = 0.0f;
    unk40 = 0.0f;
    unk44 = 0.0f;
}

HitInfo::HitInfo()
{
    mKindMask = 0;
    mAttackerId = 0;
    mLayer = 0xF;
    mKind = (HitKind)-1;
    unk22 = -1;
    mDamage = 0;
    unk32 = 1;
    unk34 = 1.0f;
    clear();
}

s32 _printf_input_wchar(PrintfState* state)
{
    const char16* format = (const char16*)state->mFormat;
    state->mFormat = (void*)(format + 1);
    return *format;
}

s32 _printf_wchar_common(const char16* format, void* out, va_list args, const void* put)
{
    PrintfState state;
    state.mPut = (void*)put;
    state.mOut = out;
    state.mGet = (void*)_printf_input_wchar;
    state.mFormat = (void*)format;
    state.mIsWide = true;
    return __printf(&state, args);
}

void _snputwc(s32 character, char16** out)
{
    if (out[0] < out[1]) *out[0]++ = character;                              // where the next one goes, and the end
}

s32 _mbrtowc(char16* character, u8 byte, s32* state)
{
    const u8* table = *__rt_ctype_table();
    if (table[0x101] == 1) {                                                 // a character set with more than one byte for some
        const s32* entry = (const s32*)(table + 0x103);                      // how far its function is from the entry itself
        return ((s32 (*)(char16*, u8, s32*))((s32)entry + *entry))(character, byte, state);
    }
    if (table[byte] == 0) return -1;
    *character = byte;
    return 1;
}
