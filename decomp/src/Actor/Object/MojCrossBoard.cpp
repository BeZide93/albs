#include "Actor/Object/MojCrossBoard.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Layout/ArrowIcon.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SRCSignBoard.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkRewardRank.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays3.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 sMojCrossBoardPlacements[100];

void MojCrossBoard::enterHide()
{
    hideNewMark();
}

// The mark is drawn with the fourth constant color, which gets transparent.
void MojCrossBoard::hideNewMark()
{
    s32 color[1];
    if (mIsNew) {
        ActorModel* model = mModel;
        s32 num = model->mMaterialStates->mNum;
        for (s32 i = 0; num > i; i++) {
            u32* oldColor = model->getConstantColor(i, 3);
            field<s32>(color, 0x0) = *oldColor;
            field<u8>(color, 0x3) = 0;
            model->setConstantColor(i, 3, (u32*)color);
        }
        mIsNew = false;
    }
}

s32 MojCrossBoard::startAction(ActionInfo* info)
{
    sead::Vector3f toPlayer;
    s32 angleDiff;
    if ((u8)mStateMachine.mState == cState_Wait) {
        angleDiff = mAngle - (*sPlayerMgr->mPlayerAngle + (s32)(s32)0x80000000);
        if ((u32)absAngle(&angleDiff) <= 0x471C71C7) {
            toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
            rotateY(&toPlayer, -mAngle);
            if (toPlayer.z >= -0.2f && TalkActor::getAction(info) == 0xC && TalkActor::startAction(info) == 0xC) {
                mStateMachine.change(cState_Read);
                return 0xC;
            }
        }
    }
    return 0;
}

bool MojCrossBoard::updateTalkAction(s32 action)
{
    if (action == 0) {
        if (!mIsRemoveRequested) {
            if ((u8)mStateMachine.mState != cState_Wait) {
                SRCSignBoard* signBoard = mSignBoard;
                if (signBoard) signBoard->closeWithAnim();
                mStateMachine.change(cState_Wait);
            }
        } else if ((u8)mStateMachine.mState != cState_Disappear) {
            mStateMachine.change(cState_Disappear);
        }
        ShadowLinkMgr* shadowLinkMgr = sShadowLinkMgr;
        if (shadowLinkMgr) shadowLinkMgr->mOpponent = NULL;
    } else if (action == 1) {
        mIsRemoveRequested = action;
    }
    return true;
}

s32 MojCrossBoard::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 result;
    if (branch == 0) {
        SRCSignBoard* signBoard = mSignBoard;
        if (signBoard && ((u8)signBoard->mState != 0 || (u8)signBoard->mNextState != 0)) {
            if (signBoard->isAskingLeave()) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
    return 0;
}

void MojCrossBoard::executeAppear()
{
    mStateMachine.change(cState_Wait);
}

void MojCrossBoard::showNewMark()
{
    AnimRequest request;
    ShadowLinkList* list = getShadowLinkList();
    if (list) {
        s16 index = mArgs[0];
        bool isNew = list->mEntries[safeIndex(index, 0x14)].mIsNew;
        mIsNew = isNew;
        if (isNew) {
            request.mTrackNum = 0;
            request.mTrackNumMax = 3;
            request.mTracks = &request.mTrackBuffer[0];
            request.mKeepsPrevMoving = false;
            request.mBlendFrames = 0xA;
            request.mTrackBuffer[0].mAnim = 0;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            mNewMarkAnimator->play(&request);
            mNewMarkAnimator->mTracks->mIsLoop = true;
            mNewMarkAnimator->mTracks->mSpeed = 1.0f;
            Animator* newMarkAnimator = mNewMarkAnimator;
            u32 startFrame = sGlobalRandom->getU32(toUInt(newMarkAnimator->mTracks->mEndFrame));
            AnimTrack* tracks = newMarkAnimator->mTracks;
            f32 frame = (f32)(u32)startFrame;
            if (tracks->mFrame != frame) {
                tracks->mFrame = frame;
                tracks->mIsFrameSet = true;
            }
        }
    }
}

void MojCrossBoard::enterRead()
{
    hideNewMark();
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) sShadowLinkMgr2->setOpponentByIndex(mArgs[0]);
    SRCSignBoard* signBoard = sMenuMgr->mShadowLinkMenu->mSignBoard;
    mSignBoard = signBoard;
    if (signBoard) signBoard->mNextState = 1;
}

void MojCrossBoard::enterWait()
{

}

void MojCrossBoard::executeDisappear()
{
    SRCSignBoard* signBoard = mSignBoard;
    if (!signBoard) return;
    if ((u8)signBoard->mState != 0) return;
    if ((u8)signBoard->mNextState != 0) return;
    mStateMachine.change(cState_Hide);
}

void MojCrossBoard::enterAppear()
{
    ActorModel** models = &mModels[0];
    for (s32 i = 0; i < 4; i++) {
        models[safeIndex(i, 4)]->setVisible(false);
    }
    s32 reward_ = 0x32;
    ShadowLinkList* list = getShadowLinkList();
    if (list) {
        s16 index = mArgs[0];
        reward_ = list->mEntries[safeIndex(index, 0x14)].getReward();
    }
    s32 rank = getShadowLinkRewardRank(reward_);
    if ((u32)rank < 4) models = &models[rank];
    ActorModel* model = *models;
    mModel = model;
    ((EventPlayerHost&)*this).changeModel(model, NULL, NULL);
    showNewMark();
    mBoardBody->mIsEnabled = true;
    mModel->setVisible(true);
    mShadow->setVisible(true);
    sCollisionMgr->addStaticBody(mBoardBody, 2);
    registerInteractCollider();
    playSE(sead::SafeString("SE_CrossBoard_APPEAR"), NULL);
}

// The signs of one place lean and stand a little differently, by their number.
void MojCrossBoard::updatePlacement()
{
    s32 buffer[37];
    f32 x;
    s32 axisX;
    s32 axisY;
    s32 axisZ;
    s32 axis;
    f32 targetZ;
    sead::Vector3f* target;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    s32 y;
    s32 z;
    s16 index = mArgs[0];
    mPosition = mStartPosition;
    s32* placement = &sMojCrossBoardPlacements[index * 5];
    mPosition.x += flt(*placement);
    mPosition.z += flt(placement[1]);
    s32 angleY = placement[3] + mStartAngleY;
    mAngle = angleY;
    makeRotationZXY((sead::Matrix33f*)((s32)buffer + 0xC), placement[2], angleY, placement[4]);
    for (s32 i = 0; i < 4; i++) {
        ActorModel* model = mModels[safeIndex(i, 4)];
        model->mFlags |= 0x40000000;
        makeMatrix(&model->mMatrix, (sead::Matrix33f*)((s32)buffer + 0xC), &mPosition);
        mModels[safeIndex(i, 4)]->updateMatrix();
    }
    mShadow->followActor();
    mShadow->setRotation((sead::Matrix33f*)((s32)buffer + 0xC));
    f32 halfHeight = getShapeHalfSize(0, 1);
    field<f32>(buffer, 0x68) = 0.0f;
    field<f32>(buffer, 0x6C) = halfHeight;
    field<f32>(buffer, 0x70) = -0.4f;
    transformVector((sead::Vector3f*)buffer, (sead::Matrix33f*)((s32)buffer + 0xC), (sead::Vector3f*)((s32)buffer + 0x68));
    ((sead::Vector3f*)buffer)->setAdd(*(sead::Vector3f*)buffer, mPosition);
    CollisionShape* shape = mShape;
    switch (shape->mType) {
    case cCollisionShapeType_Point:
        target = &shape->mPosition;
        shape->mPosition.x = field<f32>(buffer, 0x0);
        shape->mPosition.y = field<f32>(buffer, 0x4);
        targetZ = field<f32>(buffer, 0x8);
        goto L90;
    case cCollisionShapeType_Plane:
        axisX = field<s32>(buffer, 0x10);
        axisY = field<s32>(buffer, 0x1C);
        axisZ = field<s32>(buffer, 0x28);
        axis = (s32)((u8*)shape + 0x58);
        break;
    case cCollisionShapeType_Sphere:
        shape->mPosition.x = field<f32>(buffer, 0x0);
        shape->mPosition.y = field<f32>(buffer, 0x4);
        shape->mPosition.z = field<f32>(buffer, 0x8);
        field<f32>(shape, 0x58) *= 0.5f;
        goto LB9;
    case cCollisionShapeType_Cylinder:
        axis = (s32)((u8*)shape + 0x58);
        shape->mPosition.x = field<f32>(buffer, 0x0);
        shape->mPosition.y = field<f32>(buffer, 0x4);
        shape->mPosition.z = field<f32>(buffer, 0x8);
        axisX = field<s32>(shape, 0x58);
        axisY = field<s32>(shape, 0x5C);
        axisZ = field<s32>(shape, 0x60);
        break;
    case cCollisionShapeType_Box:
        shape->mPosition.x = field<f32>(buffer, 0x0);
        shape->mPosition.y = field<f32>(buffer, 0x4);
        shape->mPosition.z = field<f32>(buffer, 0x8);
        copyMatrix((sead::Matrix33f*)((u8*)shape + 0x64), (sead::Matrix33f*)((s32)buffer + 0xC));
        target = (sead::Vector3f*)((u8*)shape + 0x58);
        field<s32>(shape, 0x58) = field<s32>(shape, 0x58);
        field<s32>(shape, 0x5C) = field<s32>(shape, 0x5C);
        targetZ = field<f32>(shape, 0x60);
        goto L90;
    case cCollisionShapeType_Capsule:
        field<s32>(buffer, 0x78) = field<s32>(buffer, 0x10);
        field<s32>(buffer, 0x7C) = field<s32>(buffer, 0x1C);
        field<s32>(buffer, 0x80) = field<s32>(buffer, 0x28);
        ((sead::Vector3f*)((s32)buffer + 0x84))->setMul(*(sead::Vector3f*)((s32)buffer + 0x78), field<f32>(shape, 0x5C));
        copy<3>((void*)((s32)buffer + 0x54), (void*)((s32)buffer + 0x84));
        ((sead::Vector3f*)((s32)buffer + 0x84))->setAdd(*(sead::Vector3f*)buffer, *(sead::Vector3f*)((s32)buffer + 0x54));
        startX = field<f32>(buffer, 0x84);
        startY = field<f32>(buffer, 0x88);
        startZ = field<f32>(buffer, 0x8C);
        ((sead::Vector3f*)((s32)buffer + 0x84))->setMul(*(sead::Vector3f*)((s32)buffer + 0x78), field<f32>(shape, 0x5C));
        copy<3>((void*)((s32)buffer + 0x48), (void*)((s32)buffer + 0x84));
        ((sead::Vector3f*)((s32)buffer + 0x84))->setSub(*(sead::Vector3f*)buffer, *(sead::Vector3f*)((s32)buffer + 0x48));
        endX = field<f32>(buffer, 0x84);
        endY = field<f32>(buffer, 0x88);
        endZ = field<f32>(buffer, 0x8C);
        field<f32>(shape, 0x58) = startX;
        field<f32>(shape, 0x5C) = startY;
        field<f32>(shape, 0x60) = startZ;
        field<f32>(shape, 0x64) = endX;
        field<f32>(shape, 0x68) = endY;
        field<f32>(shape, 0x6C) = endZ;
        field<f32>(shape, 0x70) = field<f32>(shape, 0x58) * 0.5f;
        goto LB9;
    case 0: case 2: case 3: case 4: default:
        goto LB9;
    }
    field<s32>(axis, 0x0) = axisX;
    field<s32>(axis, 0x4) = axisY;
    field<s32>(axis, 0x8) = axisZ;
    goto LB9;
L90:;
    target->z = targetZ;
LB9:;
    shape->update();
    f32 interactHalfHeight = getShapeHalfSize(1, 1);
    y = bits(mPosition.y);
    z = bits(mPosition.z);
    field<s32>(buffer, 0x0) = bits(mPosition.x);
    field<s32>(buffer, 0x4) = y;
    field<s32>(buffer, 0x8) = z;
    field<f32>(buffer, 0x4) = flt(y) + interactHalfHeight;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mPosition.x = field<f32>(buffer, 0x0);
    interactShape->mPosition.y = field<f32>(buffer, 0x4);
    interactShape->mPosition.z = field<f32>(buffer, 0x8);
    mInteractShape->update();
}

// Its shadow Link goes away, too.
void MojCrossBoard::enterDisappear()
{
    mIsRemoveRequested = false;
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) sShadowLinkMgr2->removeOpponent();
    mBoardBody->mIsEnabled = false;
    mModel->setVisible(false);
    mShadow->setVisible(false);
    sCollisionMgr->removeBody(mBoardBody);
    removeInteractCollider();
    SRCSignBoard* signBoard = mSignBoard;
    if (signBoard) signBoard->close();
    playSE(sead::SafeString("SE_CrossBoard_DISAPPEAR"), NULL);
}

bool MojCrossBoard::isInRange()
{
    s32 isInRange = InteractActor::isInRange();
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 4) {
        mBoardBody->mIsEnabled = isInRange;
        mModel->setVisible(isInRange);
        mShadow->setVisible(isInRange);
    }
    return isInRange;
}

void MojCrossBoard::initModelMaterial()
{
    Actor::initModelMaterial();
    for (s32 i = 0; i < 4; i++) {
        ActorModel** otherModel = &mModels[safeIndex(i, 4)];
        ActorModel* model = mModel;
        if (*otherModel != model) {
            s32 groundMaterial = model->getGroundMaterial();
            mModels[safeIndex(i, 4)]->setGroundMaterial(groundMaterial);
            s32 groundKind = mModel->getGroundKind();
            mModels[safeIndex(i, 4)]->setGroundKind(groundKind);
        }
    }
}

void MojCrossBoard::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    if (!mIsNew) return;
    mNewMarkAnimator->update();
    mNewMarkAnimator->apply(mModel, 0);
}

void MojCrossBoard::executeHide()
{
    ShadowLinkList* shadowLinkList = getShadowLinkList();
    if (shadowLinkList) {
        s16 args = mArgs[0];
        ShadowLinkEntry* shadowLinkEntry = &shadowLinkList->mEntries[safeIndex(args, 0x14)];
        if (shadowLinkEntry->mRoom >= 0) {
            WorldRenderer* sWorldRenderer2 = sWorldRenderer;
            if (sWorldRenderer2 && isSphereInView(sWorldRenderer2, &mPosition, -1.0f)) mStateMachine.change(cState_Appear);
        }
    }
}

void MojCrossBoard::executeRead()
{

}

void MojCrossBoard::executeWait()
{

}

MojCrossBoard::MojCrossBoard(ActorParam* param)
    : TalkActor(param, 0xC)
{
    s32 b68[1];
    s32 b50[3];
    s32 b44;
    void* p4;
    mStateMachine.mOwner = NULL;
    mShape = NULL;
    mBoardBody = NULL;
    mModel = NULL;
    mNewMarkAnimator = NULL;
    mShadow = NULL;
    mIsRemoveRequested = false;
    mIsNew = false;
    mSignBoard = NULL;
    ShadowLinkList* shadowLinkList = getShadowLinkList();
    field<s32>(b50, 0x8) = (s32)shadowLinkList;
    if (!shadowLinkList) {
        mIsDead = true;
        return;
    }
    CollisionShape* collisionShape = createShape(0);
    mShape = sead::DynamicCast<CollisionShapeOrientedBox>(collisionShape);
    mBoardBody = new CollisionBody();
    mNewMarkAnimator = new Animator(1, sEmptyString, 1);
    mShadow = createShadow(0);
    mModels[0] = NULL;
    mModels[1] = NULL;
    mModels[2] = NULL;
    mModels[3] = NULL;
    void* p3 = operator new(0xC);
    if (!p3) {
        p4 = NULL;
    } else {
        const char* stringTop = sMojCrossBoardModelName.mStringTop;
        s32 v6 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(stringTop))->calcLength() + 1;
        void* p5 = operator new[](v6, NULL, 4);
        if (p5) memset(p5, 0, v6);
        void* p6 = p5;
        s32 v9 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(stringTop))->calcLength();
        field<s32>(p3, 0x8) = v9 + 1;
        field<s32>(p3, 0x0) = (s32)data_006F7088;
        field<s32>(p3, 0x4) = (s32)p6;
        if (v9 + 1 > 0) {
            field<u8>(p6, v9) = 0;
        } else {
            field<s32>(p3, 0x4) = 0;
            field<s32>(p3, 0x8) = 0;
        }
        p4 = p3;
        field<s32>(p3, 0x0) = (s32)data_006F6AD8;
        void* p7 = (void*)field<s32>(p3, 0x4);
        s32 v10 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(stringTop))->calcLength();
        s32 v11 = field<s32>(p4, 0x8);
        if (v11 <= v10) v10 = v11 - 1;
        memcpy(p7, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(stringTop))->cstr(), v10);
        field<u8>(p7, v10) = 0;
    }
    mModelName = (sead::SafeString*)p4;
    createInteractShape(1);
    ActorModel** p8 = &mModels[0];
    ModelResource* modelResource = mProfile->mModelResources[0];
    for (s32 i = 0; i < 4; i++) {
        p8[safeIndex(i, 4)] = createModel(1, 0, modelResource->findModelIndex(sMojCrossBoardModelNames[i]), true, 0, 0);
        p8[safeIndex(i, 4)]->setVisible(false);
    }
    s32 v20 = 0x32;
    ShadowLinkList* shadowLinkList2 = getShadowLinkList();
    if (shadowLinkList2) {
        s16 args = mArgs[0];
        v20 = shadowLinkList2->mEntries[safeIndex(args, 0x14)].getReward();
    }
    s32 shadowLinkRewardRank = getShadowLinkRewardRank(v20);
    if ((u32)shadowLinkRewardRank < 4) p8 = &p8[shadowLinkRewardRank];
    ActorModel* p82 = *p8;
    mModel = p82;
    p82->setVisible(true);
    mEventPlayer.mModel = mModel;
    mNewMarkAnimator->loadResource(0, "new", mProfile->mModelResources[0]);
    mNewMarkAnimator->createBuffers(-1, -1, NULL);
    for (s32 j = 0; j < 4; j++) {
        ActorModel* models = mModels[safeIndex(j, 4)];
        s32 k = 0;
        s32 num = models->mMaterialStates->mNum;
        if (num > 0) {
            do {
                s32 v27 = k * 0x11;
                k++;
                s32 v28 = (s32)((u8*)models->mMaterialStates->mStates + v27 * 20);
                field<u16>(v28, 0x0) |= 0x400;
            } while (num > k);
        }
    }
    for (s32 m = 0; m < 4; m++) {
        ActorModel* models2 = mModels[safeIndex(m, 4)];
        s32 num2 = models2->mMaterialStates->mNum;
        for (s32 n = 0; num2 > n; n++) {
            u32* constantColor = models2->getConstantColor(n, 3);
            field<s32>(b68, 0x0) = *constantColor;
            field<u8>(b68, 0x3) = 0;
            models2->setConstantColor(n, 3, (u32*)b68);
        }
    }
    mShape->mAttribute = 0xE4;
    mBoardBody->mShape = mShape;
    b44 = mId;
    mBoardBody->setOwner(&b44);
    mBoardBody->mRoom = (u16)mRoom;
    updatePlacement();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &MojCrossBoard::enterHide, &MojCrossBoard::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojCrossBoard::enterAppear, &MojCrossBoard::executeAppear, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojCrossBoard::enterWait, &MojCrossBoard::executeWait, NULL);
    mStateMachine.registerState(cState_Read, "cState_Read", &MojCrossBoard::enterRead, &MojCrossBoard::executeRead, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &MojCrossBoard::enterDisappear, &MojCrossBoard::executeDisappear, NULL);
    s16 args2 = mArgs[0];
    s32 v34 = field<s32>(b50, 0x8) + 4;
    if ((u32)args2 < 0x14) v34 = v34 + (args2 << 6);
    if (field<s8>(v34, 0x6) < 0) {
        mBoardBody->mIsEnabled = false;
        mModel->setVisible(false);
        mShadow->setVisible(false);
        mStateMachine.change(cState_Hide);
    } else {
        sCollisionMgr->addStaticBody(mBoardBody, 2);
        registerInteractCollider();
        showNewMark();
        mStateMachine.change(cState_Wait);
    }
}

MojCrossBoard::~MojCrossBoard()
{

}

void EventPlayerHost::changeModel(ActorModel* model, Animator* animator, StateMachineBase* stateMachine)
{
    EventPlayerTarget root;
    new (&root) xlink::RootParam();
    root.mAnimator = NULL;
    root.mStateMachine = NULL;
    root.mAnimator = animator;
    root.mStateMachine = stateMachine;
    field<s32>(this, 0x2C) = (s32)model;
    root.mRoot.mMatrix = (sead::Matrix34f*)getMatrix();
    root.mRoot.mScale = getScale();
    ((EventPlayer*)((u8*)this + 0x4))->changeTarget(&root);
}

void EventPlayer::changeTarget(EventPlayerTarget* target)
{
    s32 root[3];
    if (!mEffects) return;
    if (target->mAnimator) {
        Animator* oldAnimator = mAnimator;
        if (oldAnimator) oldAnimator->mEventPlayer = NULL;
        Animator* animator2 = target->mAnimator;
        mAnimator = animator2;
        unk34 = animator2->mResourceNum;
        animator2->mEventPlayer = this;
    }
    if (target->mStateMachine) {
        StateMachineBase* oldStateMachine = mStateMachine;
        if (oldStateMachine) oldStateMachine->mEvents = NULL;
        StateMachineBase* newStateMachine = target->mStateMachine;
        mStateMachine = newStateMachine;
        mStateNum = target->mStateMachine->mStateNum;
        newStateMachine->mEvents = this;
    }
    sead::Vector3f* scale = target->mRoot.mScale;
    copy<2>(((xlink::RootParam*)root), target);
    ((xlink::RootParam*)root)->mScale = scale;
    mEffects->changeRoot(((xlink::RootParam*)root));
}

void SRCSignBoard::closeWithAnim()
{
    if ((u8)mState == 3 && (u8)mNextState == 3) {
        mWindowAnim.mLayout = mLayout;
        mWindowAnim.mIndex = 3;
        mWindowAnim.mMode = 0;
        mWindowAnim.play(1.0f);
        requestOut();
        ArrowIcon* arrowIcon = mArrowIcon;
        if ((u8)arrowIcon->mState == 3 && (u8)arrowIcon->mNextState == 3) arrowIcon->requestOut();
        playSE(sead::SafeString("SE_S_CROSS_BOARD_DISAPPEAR"), NULL);
    }
}

xlink::RootParam::RootParam()
{
    mMatrix = NULL;
    mPosition = NULL;
    mScale = NULL;
}

void xlink::UserInstanceELink::changeRoot(xlink::RootParam* root)
{
    mRootMatrix = root->mMatrix;
    mGivenRootMatrix = root->mMatrix;
    mRootTranslation = root->mPosition;
    sead::Vector3f* scale = root->mScale;
    mRootScale = scale;
    if (!scale) mRootScale = &sead::Vector3f::ones;
    setUpBones();
}

// Its place in the list gets free.
void ShadowLinkMgr::removeOpponent()
{
    if (mOpponent) {
        ActorMgr* actorMgr = sActorMgr;
        if (actorMgr) {
            ActorBase** slot = actorMgr->findNextActor(cActorId_NpcShadowLink, actorMgr->mTable.mActors);
            while (sActorMgr->mTable.mEnd != slot) {
                ActorBase* shadowLink = *slot;
                if (shadowLink->mArgs[3] == mOpponent->mRoom) shadowLink->mIsDead = true;
                slot = sActorMgr->findNextActor(cActorId_NpcShadowLink, &slot[1]);
            }
        }
        mOpponent->mRoom = 0xFF;
        mOpponent->mIsNew = false;
        mOpponent = NULL;
    }
}

void ShadowLinkMgr::setOpponentByIndex(s32 index)
{
    ShadowLinkEntry* entry = &mEntries[safeIndex(index, 0x14)];
    entry->mIsNew = false;
    mOpponent = entry;
}

s32 MojCrossBoard::getAction(ActionInfo* info)
{
    sead::Vector3f toPlayer;
    s32 angleDiff;
    if ((u8)mStateMachine.mState == cState_Wait) {
        angleDiff = mAngle - (*sPlayerMgr->mPlayerAngle + (s32)(s32)0x80000000);
        if ((u32)absAngle(&angleDiff) <= 0x471C71C7) {
            toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
            rotateY(&toPlayer, -mAngle);
            if (toPlayer.z >= -0.2f) return TalkActor::getAction(info);
        }
    }
    return 0;
}

bool SRCSignBoard::isAskingLeave()
{
    s32 result;
    if ((u8)mStateMachine.mState == cState_AskLeave && !mPosAnim.isPlaying()) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
