#include "Actor/Object/MojDoorHyrule.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/LockedDoorBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/MessageEvent.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

MojDoorHyrule::MojDoorHyrule(ActorParam* a1)
    : LockedDoorBase(a1)
{
    s32 be0[2];
    s32 bd8[29];
    s32 b64;
    sead::Matrix33f matrix;
    if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        updateModelMatrix();
        CollisionBody* p = new CollisionBody();
        mCollisionBody = p;
        if (p) {
            field<s32>(bd8, 0x4) = (s32)bd8 + 0xC;
            field<s32>(bd8, 0x8) = 64;
            field<u8>(bd8, 0x4B) = 0;
            field<u8>(bd8, 0xC) = 0;
            field<s32>(bd8, 0x0) = (s32)data_006F5C98;
            ((sead::BufferedSafeString*)bd8)->copy("Actor/DoorHyruleLarge.kcl");
            mCollisionBody->loadModel(*(sead::SafeString*)bd8);
            field<f32>(bd8, 0x4C) = 1.0f;
            field<f32>(bd8, 0x50) = 0.0f;
            field<f32>(bd8, 0x54) = 0.0f;
            field<f32>(bd8, 0x58) = 0.0f;
            field<f32>(bd8, 0x5C) = 1.0f;
            field<f32>(bd8, 0x60) = 0.0f;
            field<f32>(bd8, 0x64) = 0.0f;
            field<f32>(bd8, 0x68) = 0.0f;
            field<f32>(bd8, 0x6C) = 1.0f;
            makeRotationXYZ(&matrix, 0, mAngle, 0);
            multiplyMatrix((sead::Matrix33f*)((s32)bd8 + 0x4C), (sead::Matrix33f*)((s32)bd8 + 0x4C), &matrix);
            mCollisionBody->mModel->setRotation((sead::Matrix33f*)((s32)bd8 + 0x4C));
            mCollisionBody->mModel->setPosition(&mPosition);
            mCollisionBody->mModel->setScale(&a1->mScale);
            b64 = mId;
            mCollisionBody->setOwner(&b64);
            mCollisionBody->mRoom = (u16)mRoom;
            mCollisionBody->update();
            sCollisionMgr->addStaticBody(mCollisionBody, 0);
        }
        void* p2 = operator new(0x2CC);
        if (p2) {
            field<s32>(be0, 0x0) = 1;
            new (p2) MessageEvent("\203\156\203\103\203\211\203\213\217\351\202\314\224\340\201\151\221\345\201\152\203\201\203\142\203\132\201\133\203\127" /* ハイラル城の扉（大）メッセージ */, 0, 0, field<s32>(be0, 0x0));
        }
        mMessageEvent = (MessageEvent*)p2;
        mMessageLabel.mStringTop = "DoorHyrule_LockKey_00";
        initAnimator(1);
        setAnimResource(0, sMojDoorChurchAnimNames[0]);
        startAnimator();
        playAnim(0);
        setAnimSpeed(0.0f);
        mStateMachine.change(cState_CloseStay);
    }
}

MojDoorHyrule::~MojDoorHyrule()
{

}
