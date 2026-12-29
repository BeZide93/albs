#include "Actor/Object/MojBossSandThrough.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/VectorMath.hpp"
#include "System/Heap.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojBossSandThrough::postCalc(s32 result)
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
    Actor::postCalc(result);
}

bool MojBossSandThrough::isInRange()
{
    s32 inRange = Actor::isInRange();
    ActorModel* model = mModel;
    if (model) model->setVisible(inRange);
    return inRange;
}

MojBossSandThrough::MojBossSandThrough(ActorParam* param)
    : Actor(param)
{
    AnimRequest request;
    sead::Matrix33f rotation;
    s32 ownerId;
    mModel = NULL;
    mAnimator = NULL;
    mCollisionBody = new CollisionBody();
    ActorModel* actorModel = createActorModel(mProfile, 1, 0, 0, 0, 0);
    mModel = actorModel;
    actorModel->setPriority(0x24);
    makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, &rotation, &param->mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = param->mScale;
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x90000;
    mModel->updateMatrix();
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "BossSandThrough", mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, mModel);
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mCollisionBody->loadKcl("Actor/BossSandThrough.kcl");
    mCollisionBody->mRoom = (u16)param->mRoom;
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->setKclPosition(&mPosition);
    mCollisionBody->update();
    sCollisionMgr->addBody(mCollisionBody, 0);
}

MojBossSandThrough::~MojBossSandThrough()
{

}
