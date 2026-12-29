#include "Actor/Object/ObjEventStoneBeautyStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MojCaveZoraSpring.hpp"
#include "Actor/Object/ObjEventStoneBeauty.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Angle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ObjEventStoneBeauty::executeThrow()
{
    s32 b70[20];
    f32 y;
    f32 x;
    u32 timer = mStateMachine.mTimer;
    copy<3>(b70, &mPosition);
    if (timer >= 0x3C) {
        if (timer <= 0x46) {
            ((sead::Vector3f*)b70)->setAdd(*(sead::Vector3f*)b70, mVelocity);
            mStateMachine.change(cState_Wait);
        } else {
            ((sead::Vector3f*)b70)->setAdd(*(sead::Vector3f*)b70, mVelocity);
        }
    } else {
        f32 throwHeight = mThrowHeight;
        f32 rate = (f32)(u32)timer * 0.016666668f;
        f32 height = throwHeight + (mStartPosition.y - throwHeight) * rate;
        s32 angle = degToAngle(0.0f + 180.0f * rate);
        s32 framesLeft = 0x3C - timer;
        if (framesLeft <= 1) framesLeft = 1;
        y = mStartPosition.y;
        f32 z = mStartPosition.z;
        field<f32>(b70, 0x30) = mStartPosition.x;
        field<f32>(b70, 0x34) = y;
        field<f32>(b70, 0x38) = z;
        ((sead::Vector3f*)((s32)b70 + 0x3C))->setSub(*(sead::Vector3f*)((s32)b70 + 0x30), *(sead::Vector3f*)b70);
        copy<3>((void*)((s32)b70 + 0x1C), (void*)((s32)b70 + 0x3C));
        ((sead::Vector3f*)((s32)b70 + 0x3C))->setMul(*(sead::Vector3f*)((s32)b70 + 0x1C), 1.0f / (f32)framesLeft);
        copy<3>((void*)((s32)b70 + 16), (void*)((s32)b70 + 0x3C));
        ((sead::Vector3f*)b70)->setAdd(*(sead::Vector3f*)b70, *(sead::Vector3f*)((s32)b70 + 16));
        f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
        field<f32>(b70, 0x4) = height + (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 5.0f;
        mVelocity.setSub(*(sead::Vector3f*)b70, mPosition);
    }
    copy<3>(&mPrevPosition, b70);
    copy<3>(&mPosition, b70);
    makeRotationY((sead::Matrix33f*)((s32)b70 + 0xC), sObjEventStoneBeautyShadowAngle + mAngle);
    mShadow->setRotation((sead::Matrix33f*)((s32)b70 + 0xC));
    mShadow->setScale((sead::Vector3f*)&data_00785AB8);
    mShadow->followActor();
}

void ObjEventStoneBeauty::enterWait()
{
    sead::Matrix33f rotation;
    mModel->setVisible(false);
    makeRotationY(&rotation, sObjEventStoneBeautyShadowAngle + mAngle);
    mShadow->setRotation(&rotation);
    mShadow->setScale((sead::Vector3f*)&data_00785AB8);
    mShadow->followActor();
    MojCaveZoraSpring::startFirstFade();
}

void ObjEventStoneBeauty::enterThrow()
{
    sead::Vector3f position;
    f32 x;
    position.x = 0.0f;
    position.y = 0.5f;
    position.z = 0.5f;
    rotateY(&position, *sPlayerMgr->mPlayerAngle);
    position.setAdd(position, *Actor::getPlayerPosition());
    mPrevPosition = position;
    mPosition = position;
    mModel->setVisible(true);
    mThrowHeight = position.y;
    mShadow->setVisible(true);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}
