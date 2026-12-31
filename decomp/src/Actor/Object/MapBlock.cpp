#include "Actor/Object/MapBlock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Object/MassBlockColorState.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_0069DFEC;
extern s32 data_0069DFF0;
extern u8 data_0069DFF4[];

f32 getColorBlockHeight()
{
    return 2.45f;
}

void MapBlock::postCalc(s32 result)
{
    updateBlock();
    Actor::postCalc(result);
}

void MapBlock::updateBlock()
{
    s32 carryAngle[3];
    sead::Vector3f carryMove;
    s32 frames;
    MassBlockColorState state = mState;
    if (state != cMassBlockColorState_Up) {
        f32 alpha = 1.0f;
        if (state == cMassBlockColorState_Sink) {
            mOffsetY = -((f32)mMoveFrames * mMoveSpeed);
            frames = mMoveFrames + 1;
            mMoveFrames = frames;
            if (frames >= mMoveFrameNum) {
                alpha = 0.0f;
                mState = cMassBlockColorState_Down;
                goto L40;
            }
        } else {
            if (state == cMassBlockColorState_Down) {
                mOffsetY = -mHeight;
                mMoveFrames = mMoveFrameNum;
                if (!mIsInverted) {
                    bool v6 = isFlagOn(0);
                    MassBlockColorState state4 = mState;
                    if (!v6) {
                        if (state4 == cMassBlockColorState_Up) goto L55;
                        goto L65;
                    }
                    if (state4 != cMassBlockColorState_Down) goto L65;
                    goto L59;
                }
                bool v8 = isFlagOn(0);
                MassBlockColorState state5 = mState;
                if (!v8) {
                    if (state5 != cMassBlockColorState_Down) goto L65;
                    goto L59;
                }
                if (state5 != cMassBlockColorState_Up) goto L65;
                goto L55;
            }
            if (state != cMassBlockColorState_Rise) goto L65;
            mOffsetY = -((f32)mMoveFrames * mMoveSpeed);
            frames = mMoveFrames - 1;
            mMoveFrames = frames;
            if (frames < 0) {
                mState = cMassBlockColorState_Up;
                goto L40;
            }
        }
        alpha = alpha - (f32)frames * mRatePerFrame;
    L40:;
        setColorRate(alpha);
        goto L65;
    }
    mOffsetY = 0.0f;
    mMoveFrames = 0;
    if (!mIsInverted) {
        bool v = isFlagOn(0);
        MassBlockColorState state2 = mState;
        if (!v) {
            if (state2 != cMassBlockColorState_Up) goto L65;
            goto L55;
        }
        if (state2 != cMassBlockColorState_Down) goto L65;
    } else {
        bool v3 = isFlagOn(0);
        MassBlockColorState state3 = mState;
        if (v3) {
            if (state3 != cMassBlockColorState_Up) goto L65;
            goto L55;
        }
        if (state3 != cMassBlockColorState_Down) goto L65;
    }
L59:;
    mState = cMassBlockColorState_Rise;
    goto L65;
L55:;
    mState = cMassBlockColorState_Sink;
L65:;
    updatePosition();
    if (mIsLiftingPlayer) {
        carryMove.z = 0.0f;
        carryMove.x = 0.0f;
        f32 moveSpeed = mMoveSpeed;
        field<s32>(carryAngle, 0x0) = 0;
        carryMove.y = moveSpeed;
        sPlayerMgr->addCarryMove(&carryMove, (s32*)carryAngle);
        mIsLiftingPlayer = false;
    }
}

void MapBlock::onTouch(s32* actorId, bool isTouching)
{
    if (isPlayerId(actorId)) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2->mWallInfo->mActorId == mId) {
            MassBlockColorState state = mState;
            if (state == cMassBlockColorState_Sink) {
                if (sPlayerMgr2->isEnteringWall() || Actor::isPlayerScaled()) sPlayerMgr->requestWallOut(true);
            } else if (state == cMassBlockColorState_Rise && !Actor::isPlayerScaled()) {
                mIsLiftingPlayer = true;
            }
        }
    }
}

void MapBlock::updatePosition()
{
    f32 x;
    mPosition = mStartPosition;
    mPosition.y += mOffsetY;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][0] = 1.0f;
    model->mMatrix.m[0][1] = 0.0f;
    model->mMatrix.m[0][2] = 0.0f;
    model->mMatrix.m[1][0] = 0.0f;
    model->mMatrix.m[1][1] = 1.0f;
    model->mMatrix.m[1][2] = 0.0f;
    model->mMatrix.m[2][0] = 0.0f;
    model->mMatrix.m[2][1] = 0.0f;
    model->mMatrix.m[2][2] = 1.0f;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    s32 isEnabled = 0;
    CollisionBody* collisionBody = mCollisionBody;
    if (mState != cMassBlockColorState_Down) isEnabled = 1;
    collisionBody->mIsEnabled = isEnabled;
    mCollisionBody->setKclPosition(&mPosition);
    MassBlockColorState state = mState;
    MassBlockColorState v6 = state;
    s32 v7 = 0;
    if (v6 != v7) {
        v6 = state;
        v7 = 1;
    }
    KclShape* kclShape = mCollisionBody->mKclShape;
    if (v6 == v7) {
        kclShape->mAttributeOverride = 0xBF;
    } else {
        kclShape->mAttributeOverride = 0xA4;
    }
    mCollisionBody->update();
}

void MapBlock::setColorRate(f32 rate)
{
    s32 color[2];
    u32* constantColor = mModel->getConstantColor(mColorMaterial, 3);
    field<s32>(color, 0x0) = *constantColor;
    field<u8>(color, 0x3) = toUInt(rate * 255.0f);
    mModel->setConstantColor(mColorMaterial, 3, (u32*)color);
    s32 colorMaterial = mColorMaterial;
    s32 v2 = colorMaterial * 0x11;
    s32 materialState = (s32)((u8*)mModel->mMaterialStates->mStates + v2 * 20);
    field<s32>(materialState, 0x110) = field<s32>(materialState, 0x110);
    field<f32>(materialState, 0x114) = (1.0f - rate) * 0.5f;
}

MapBlock::MapBlock(ActorParam* param)
    : InteractActor(param)
{
    s32 createArg[15];
    s32 ownerId;
    mOffsetY = 0.0f;
    mMoveFrameNum = 0xF;
    f32 colorBlockHeight = getColorBlockHeight();
    mHeight = colorBlockHeight;
    s32 frameNum = mMoveFrameNum;
    mMoveSpeed = colorBlockHeight / (f32)frameNum;
    mRatePerFrame = 1.0f / (f32)frameNum;
    mMoveFrames = 0;
    mColorMaterial = 0;
    mState = cMassBlockColorState_Up;
    mIsInverted = false;
    mIsLiftingPlayer = false;
    mTouchDelegate.mOwner = NULL;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069DFF4);
    sead::FormatFixedSafeString<64> modelPath("MapActor/%s.bch", param->mModelName->cstr());
    sead::FormatFixedSafeString<64> kclPath("MapActor/%s.kcl", param->mModelName->cstr());
    ModelResource* modelResource = sModelResourceMgr->find(modelPath, -1);
    ModelResource* modelResource2 = modelResource->mModels.at(0);
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mModelData = (ModelData*)modelResource2;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->mModelKind = 0;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    mModel = actorModel;
    actorModel->setPriority(0x24);
    s32 material = mModel->findMaterial("mtBlockColor_Red");
    mColorMaterial = material;
    if (material - 0xFF00 == 0xFF) {
        mIsInverted = true;
        material = mModel->findMaterial("mtBlockColor_Blue");
        mColorMaterial = material;
    }
    s32 v11 = material * 0x11;
    s32 materialState = (s32)((u8*)mModel->mMaterialStates->mStates + v11 * 20);
    field<u16>(materialState, 0x0) |= 0x2400;
    CollisionBody* body = new CollisionBody();
    mCollisionBody = body;
    (body)->loadKcl(kclPath);
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
    s32 v18 = data_0069DFEC;
    s32 v19 = data_0069DFF0;
    mTouchDelegate.mOwner = this;
    mTouchDelegate.mFunction[0] = v18;
    mTouchDelegate.mFunction[1] = v19;
    mCollisionBody->mRoom = (u16)param->mRoom;
    sCollisionMgr->addBody(mCollisionBody, 1);
    mCollisionBody->update();
    param->mModelName->cstr();
}

MapBlock::~MapBlock()
{

}
