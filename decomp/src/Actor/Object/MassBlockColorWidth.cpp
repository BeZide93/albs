#include "Actor/Object/MassBlockColorWidth.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MassBlockColorWidthState.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Math/SinCos.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_003ACBA4();

void MassBlockColorWidth::postCalc(s32 result)
{
    updateUnits();
    Actor::postCalc(result);
}

void MassBlockColorWidth::updateUnits()
{
    s32 frames;
    s32 i = 0;
    MassBlockColorWidthState state = mState;
    void** state2 = &mBlockBuffer[95];
    if (state != cMassBlockColorWidthState_Out) {
        f32 alpha = 1.0f;
        if (state == cMassBlockColorWidthState_SlideIn) {
            mOffset = -((f32)mMoveFrames * mMoveSpeed);
            frames = mMoveFrames + 1;
            mMoveFrames = frames;
            if (frames >= 0xF) {
                alpha = 0.0f;
                mState = cMassBlockColorWidthState_In;
                goto L40;
            }
        } else {
            if (state == cMassBlockColorWidthState_In) {
                mOffset = -2.9f;
                mMoveFrames = 0xF;
                if (field<u8>(state2, 0x40) == 0) {
                    bool isOn = isFlagOn(0);
                    state2 = (void**)mState;
                    if (!isOn) {
                        if (!state2) goto L54;
                        goto L64;
                    }
                    if ((u32)(s32)state2 != (u32)2) goto L64;
                    goto L58;
                }
                bool isOn2 = isFlagOn(0);
                state2 = (void**)mState;
                if (!isOn2) {
                    if ((u32)(s32)state2 != (u32)2) goto L64;
                    goto L58;
                }
                if (state2) goto L64;
                goto L54;
            }
            if (state != cMassBlockColorWidthState_SlideOut) goto L64;
            mOffset = -((f32)mMoveFrames * mMoveSpeed);
            frames = mMoveFrames - 1;
            mMoveFrames = frames;
            if (frames < 0) {
                mState = (MassBlockColorWidthState)i;
                goto L40;
            }
        }
        alpha = alpha - (f32)frames * mAlphaRate;
    L40:;
        setAlpha(alpha);
        goto L64;
    }
    mOffset = 0.0f;
    mMoveFrames = i;
    if (field<u8>(state2, 0x40) == 0) {
        bool isOn3 = isFlagOn(0);
        state2 = (void**)mState;
        if (!isOn3) {
            if (state2) goto L64;
            goto L54;
        }
        if ((u32)(s32)state2 != (u32)2) goto L64;
    } else {
        bool isOn4 = isFlagOn(0);
        state2 = (void**)mState;
        if (isOn4) {
            if (state2) goto L64;
            goto L54;
        }
        if ((u32)(s32)state2 != (u32)2) goto L64;
    }
L58:;
    mState = cMassBlockColorWidthState_SlideOut;
    goto L64;
L54:;
    mState = cMassBlockColorWidthState_SlideIn;
L64:;
    s32 size = mUnits.mSize;
    MassBlockColorWidthUnit* buffer = mUnits.mBuffer;
    if (size != 0) {
        ContactDelegate* contactDelegate = (ContactDelegate*)i;
        do {
            MassBlockColorWidthUnit* unit = &buffer[i];
            f32 x6 = -1.5f - mOffset;
            CollisionShape* shape = unit->mShape;
            f32 shapeX = unit->mPosition.x + x6 * unit->mSin;
            f32 shapeY = unit->mPosition.y + mHalfHeight;
            shape->mPosition.z = unit->mPosition.z + x6 * unit->mCos;
            shape->mPosition.x = shapeX;
            shape->mPosition.y = shapeY;
            shape->update();
            if (mState == cMassBlockColorWidthState_Out) {
                shape->mAttribute = 3;
            } else {
                shape->mAttribute = 4;
            }
            ActorModel* model = unit->mModel;
            if (mState == cMassBlockColorWidthState_In) {
                unit->mCollisionBody->mIsEnabled = (s32)contactDelegate;
            } else {
                unit->mCollisionBody->mIsEnabled = true;
            }
            f32 offset = mOffset;
            f32 modelY = unit->mPosition.y;
            f32 modelX = unit->mPosition.x - offset * unit->mSin;
            f32 modelZ = unit->mPosition.z - offset * unit->mCos;
            model->mFlags |= 0x40000000;
            model->mMatrix.m[0][3] = modelX;
            model->mMatrix.m[1][3] = modelY;
            model->mMatrix.m[2][3] = modelZ;
            model->updateMatrix();
            unit->mCollisionBody->update();
            state2 = (void**)mState;
            if ((u32)(s32)state2 == (u32)1) {
                state2 = (void**)checkHitInRoom(shape, NULL, 0x100, contactDelegate, (HitAttr*)contactDelegate);
                if (state2) {
                    state2 = (void**)Actor::isPlayerScaled();
                    if (state2) sPlayerMgr->requestWallOut(true);
                }
            }
            i++;
        } while (i != size);
    }
}

void MassBlockColorWidth::createUnits()
{
    f32 sin;
    f32 cos[6];
    s32 ownerId[5];
    CollisionBody* body;
    f32 x;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* units = operator new[](ptrNum << 5, NULL, 4);
        if (units) __aeabi_vec_ctor_nocookie_nodtor(units, (void*)&func_003ACBA4, 32, ptrNum);
        if (units) {
            mUnits.mBuffer = (MassBlockColorWidthUnit*)units;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** end = &p3[mBlocks.mPtrNum];
    cos[1] = flt((s32)end);
    if (p3 != end) {
        do {
            sinCos(&sin, (f32*)cos, (*p3)->mAngleY);
            CollisionShape* shape = createShape(0);
            MassBlock* block = *p3;
            f32 shapeOffset = -1.5f - mOffset;
            f32 shapeY = block->mPosition.y + mHalfHeight;
            f32 shapeZ = block->mPosition.z + shapeOffset * cos[0];
            shape->mPosition.x = block->mPosition.x + shapeOffset * sin;
            shape->mPosition.y = shapeY;
            shape->mPosition.z = shapeZ;
            shape->update();
            shape->mAttribute = 3;
            ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mShape = shape;
            body = new CollisionBody();
            field<s32>(body, 0x18) = (s32)shape;
            (body)->update();
            field<s32>(ownerId, 0x0) = mId;
            (body)->setOwner((s32*)ownerId);
            field<u16>(body, 0x2C) = (u16)mRoom;
            sCollisionMgr->addStaticBody(body, 2);
            ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollisionBody = body;
            ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mModel = mModels.at(i);
            MassBlockColorWidthUnit* unit = (u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer;
            MassBlock* block2 = *p3;
            p3 = &p3[1];
            unit->mPosition = block2->mPosition;
            ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mSin = sin;
            MassBlockColorWidthUnit* sameUnit = (u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer;
            i++;
            sameUnit->mCos = cos[0];
        } while ((u32)(s32)p3 != (u32)bits(cos[1]));
    }
}

void MassBlockColorWidth::setAlpha(f32 alpha)
{
    s32 color[1];
    ActorModel** r1;
    s32 i = 0;
    s32 ptrNum = mModels.mPtrNum;
    if (ptrNum > 0) {
        do {
            s32 v = ptrNum;
            s32 v2 = i;
            if ((u32)v > (u32)v2) r1 = mModels.ptrs();
            u32* constantColor = ((u32)v > (u32)v2 ? r1[i] : NULL)->getConstantColor(mMaterial, 3);
            field<s32>(color, 0x0) = *constantColor;
            field<u8>(color, 0x3) = toUInt(alpha * 255.0f);
            (mModels.at(i))->setConstantColor(mMaterial, 3, (u32*)color);
            ActorModel* model = mModels.at(i);
            i++;
            s32 material = mMaterial;
            r1 = (ActorModel**)model->mMaterialStates->mStates;
            s32 materialOffset = material * 0x11;
            (f32&)r1[materialOffset * 5 + 69] = (1.0f - alpha) * 0.5f;
            ptrNum = mModels.mPtrNum;
        } while (ptrNum > i);
    }
}

MassBlockColorWidthUnit::MassBlockColorWidthUnit()
{
    mModel = NULL;
    mShape = NULL;
    mCollisionBody = NULL;
}
