#include "Actor/Object/MojSunlight.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyGhini.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojSunlight::enterHide()
{
    mModel->setVisible(false);
}

void MojSunlight::enterWait()
{
    mModel->setVisible(true);
    updateMeshes((u8)(u16)mArgs[1], false);
}

void MojSunlight::enterLong()
{
    mModel->setVisible(true);
    updateMeshes((u8)(u16)mArgs[1], true);
}

void MojSunlight::updateMeshes(u8 kind, bool isLong)
{
    s32 isLastVisible;
    ActorModel* model;
    s32 lastMesh;
    if (mModel) {
        s32 spotA = mModel->findMesh("SunlightSpotA");
        s32 spotB = mModel->findMesh("SunlightSpotB");
        s32 pass = mModel->findMesh("SunlightPass");
        if (kind == 0) {
            mModel->setMeshVisible(false, spotA);
            mModel->setMeshVisible(true, pass);
            model = mModel;
            lastMesh = spotB;
            isLastVisible = 0;
        } else {
            if (kind == 3) {
                mModel->setMeshVisible(true, spotA);
                mModel->setMeshVisible(false, pass);
                mModel->setMeshVisible(false, spotB);
                goto L33;
            }
            if (kind != 4) {
                ActorModel* model2 = mModel;
                if (kind == 1) {
                    model2->setMeshVisible(isLong ^ 1, spotA);
                    mModel->setMeshVisible(isLong, pass);
                    mModel->setMeshVisible(false, spotB);
                    goto L33;
                }
                model2->setMeshVisible(isLong ^ 1, spotB);
                mModel->setMeshVisible(isLong, spotA);
                mModel->setMeshVisible(false, pass);
                goto L33;
            }
            mModel->setMeshVisible(false, spotA);
            mModel->setMeshVisible(isLong, pass);
            model = mModel;
            isLastVisible = isLong ^ 1;
            lastMesh = spotB;
        }
        model->setMeshVisible(isLastVisible, lastMesh);
    }
L33:;
    mCollider.mIsEnabled = isLong;
}

void MojSunlight::enterToLong()
{
    mModel->setVisible(true);
    updateMeshes((u8)(u16)mArgs[1], true);
}

void MojSunlight::calc()
{
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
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

bool MojSunlight::filterContact(ContactInfo* contact)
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

void MojSunlight::executeHide()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Wait);
}

void MojSunlight::executeLong()
{

}

void MojSunlight::executeWait()
{
    if (isFlagOn(1)) mStateMachine.change(cState_ToLong);
}

MojSunlight::MojSunlight(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mAnimator(NULL),
      mShape(createShape(0)),
      mContactFilter(this, &MojSunlight::filterContact)
{

    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "Sunlight", mProfile->mModelResources[0]);
    mAnimator->bind(0, mModel);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);

    // The light lies in front of where it comes in.
    sead::Vector3f center;
    makeVector(&center, mAngle, getShapeHalfSize(0, 2));
    center.y = 0.0f;
    center.setAdd(center, mPosition);
    mShape->mPosition = center;
    mShape->update();
    s32 ownerId = mId;
    initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mContactFilter, 0xFFFF);

    mStateMachine.initialize(this, 4);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.registerState(cState_Hide, "cState_Hide", &MojSunlight::enterHide, &MojSunlight::executeHide, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSunlight::enterWait, &MojSunlight::executeWait, NULL);
    mStateMachine.registerState(cState_Long, "cState_Long", &MojSunlight::enterLong, &MojSunlight::executeLong, NULL);
    mStateMachine.registerState(cState_ToLong, "cState_ToLong", &MojSunlight::enterToLong, &MojSunlight::executeToLong, NULL);
    if (mArgs[0] == 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_Hide);
    } else if (!isFlagOn(1)) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Long);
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
}

MojSunlight::~MojSunlight()
{

}
