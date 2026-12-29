#include "Actor/Object/MojWindowSunlight.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyGhini.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojWindowSunlight::enterWait()
{
    s32 color[2];
    showMeshes(0);
    mFadeTimer.mDuration = 0x2D;
    mFadeTimer.mRate = 0.022222223f;
    s32 i = 0;
    mFadeTimer.mTime = 0;
    for (;;) {
        ActorModel* model = mModel;
        if (model->mMaterialStates->mNum <= i) break;
        u32* constantColor = model->getConstantColor(i, 1);
        field<s32>(color, 0x0) = *constantColor;
        field<u8>(color, 0x3) = toInt(0.0f * 255.0f);
        mModel->setConstantColor(i, 1, (u32*)color);
        i++;
    }
}

void MojWindowSunlight::enterBroken()
{
    s32 color[2];
    showMeshes((u8)(mArgs[1] + 1));
    s32 i = 0;
    for (;;) {
        ActorModel* model = mModel;
        if (model->mMaterialStates->mNum <= i) break;
        u32* constantColor = model->getConstantColor(i, 1);
        field<s32>(color, 0x0) = *constantColor;
        field<u8>(color, 0x3) = toInt(1.0f * 255.0f);
        mModel->setConstantColor(i, 1, (u32*)color);
        i++;
    }
}

// 0 shows the closed window, 1 the broken one and 2 the open one.
void MojWindowSunlight::showMeshes(s32 state)
{
    if (mModel) {
        if (state == 0) {
            s32 window = mModel->findMesh("Window");
            mModel->setMeshVisible(true, window);
            s32 closed = mModel->findMesh("WindowClose");
            mModel->setMeshVisible(true, closed);
            s32 broken = mModel->findMesh("WindowBroken");
            mModel->setMeshVisible(false, broken);
            s32 open = mModel->findMesh("WindowOpen");
            mModel->setMeshVisible(false, open);
            mLightCollider.mIsEnabled = false;
            return;
        }
        ActorModel* model = mModel;
        if (state == 1) {
            s32 window2 = model->findMesh("Window");
            mModel->setMeshVisible(true, window2);
            s32 closed2 = mModel->findMesh("WindowClose");
            mModel->setMeshVisible(false, closed2);
            s32 broken2 = mModel->findMesh("WindowBroken");
            mModel->setMeshVisible(true, broken2);
            s32 open2 = mModel->findMesh("WindowOpen");
            mModel->setMeshVisible(false, open2);
            mLightCollider.mIsEnabled = true;
            return;
        }
        s32 window3 = model->findMesh("Window");
        mModel->setMeshVisible(true, window3);
        s32 closed3 = mModel->findMesh("WindowClose");
        mModel->setMeshVisible(false, closed3);
        s32 broken3 = mModel->findMesh("WindowBroken");
        mModel->setMeshVisible(false, broken3);
        s32 open3 = mModel->findMesh("WindowOpen");
        mModel->setMeshVisible(true, open3);
        mLightCollider.mIsEnabled = true;
    }
}

void MojWindowSunlight::enterBreaking()
{
    s32 effect[3];
    showMeshes((u8)((u16)mArgs[1] + 1));
    mFadeTimer.mDuration = 0x2D;
    mFadeTimer.mRate = 0.022222223f;
    mFadeTimer.mTime = 0;
    setFlag(0, true);
    playSE(sead::SafeString("SE_WindowSunlight_BREAK"), NULL);
    if (mLightsFloorBelow) {
        xlink::UserInstanceELink* user = mEventPlayer.mEffects;
        if (user) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), user, "Switch");
        playSE(sead::SafeString("SE_WindowSunlight_SHINE_UNDER"), NULL);
    }
}

void MojWindowSunlight::calc()
{
    f32 x;
    if ((u8)mStateMachine.mState == cState_Wait) checkHitInRoom(mWindowShape, (ContactDelegate*)&mHitDelegate, 0x1008, NULL, NULL);
    mStateMachine.execute();
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

// Only Ghinis feel the light.
bool MojWindowSunlight::filterLightContact(ContactInfo* contact)
{
    s32 isGhini;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        EnemyGhini* enemyGhini = sead::DynamicCast<EnemyGhini>(actor);
        if (enemyGhini) {
            isGhini = 1;
            return isGhini;
        }
    }
    isGhini = 0;
    return isGhini;
}

bool MojWindowSunlight::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Bomb || hitKind == cHitKind_ShockWave || hitKind == cHitKind_Fire) mStateMachine.change(cState_Breaking);
    }
    return false;
}

void MojWindowSunlight::executeWait()
{

}

MojWindowSunlight::MojWindowSunlight(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mAnimator(NULL),
      mWindowShape(createShape(0)),
      mLightShape(createShape(1)),
      mHitDelegate(this, &MojWindowSunlight::onHit),
      mLightDelegate(this, &MojWindowSunlight::filterLightContact),
      mLightsFloorBelow(false)
{

    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "Sunlight", mProfile->mModelResources[0]);
    mAnimator->bind(0, mModel);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);

    sead::Vector3f center;
    makeVector(&center, mAngle, 0.0f);
    center.y = 0.0f;
    center.y += getShapeHalfSize(0, 1);
    center.setAdd(center, mPosition);
    mWindowShape->mPosition = center;
    mWindowShape->update();

    // The light lies in front of the window.
    makeVector(&center, mAngle, getShapeHalfSize(1, 2));
    center.y = 0.0f;
    center.setAdd(center, mPosition);
    mLightShape->mPosition = center;
    mLightShape->update();

    for (s32 i = 0; i < mModel->mMaterialStates->mNum; i++) {
        H3dMaterialState* state = &mModel->mMaterialStates->mStates[i];
        if (state != NULL) state->mFlags |= 0x400;
    }
    s32 ownerId = mId;
    initCollider(&mLightCollider, mLightShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mLightDelegate, 0xFFFF);

    mStateMachine.initialize(this, 3);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojWindowSunlight::enterWait, &MojWindowSunlight::executeWait, NULL);
    mStateMachine.registerState(cState_Breaking, "cState_Breaking", &MojWindowSunlight::enterBreaking, &MojWindowSunlight::executeBreaking, NULL);
    mStateMachine.registerState(cState_Broken, "cState_Broken", &MojWindowSunlight::enterBroken, &MojWindowSunlight::executeBroken, NULL);
    if (mArgs[0] == 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Broken);
    }

    mModel->mFlags |= 0x40000000;
    makeRotation(&mModel->mMatrix, 0, mAngle, 0);
    mModel->mFlags |= 0x40000000;
    mModel->mMatrix.m[0][3] = mPosition.x;
    mModel->mMatrix.m[1][3] = mPosition.y;
    mModel->mMatrix.m[2][3] = mPosition.z;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();

    // The second flag may be the one that this window sets itself.
    bool isOwnFlag = mFlagNums[1] == mFlagNums[0] && mFlagKinds[1] == mFlagKinds[0];
    mLightsFloorBelow = mFlagNums[1] != 0 && (isOwnFlag || ((ActorParam*)&mParamProfile)->isFlagOn(1));
}

MojWindowSunlight::~MojWindowSunlight()
{

}
