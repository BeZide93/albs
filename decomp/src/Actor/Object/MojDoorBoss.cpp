#include "Actor/Object/MojDoorBoss.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays10.hpp"
#include "Types.hpp"

s32 MojDoorBoss::startAction(ActionInfo* info)
{
    setFlag(1, true);
    mOpenStep = 1;
    mCollisionBody->mIsEnabled = false;
    mOpenBody->mIsEnabled = true;
    removeInteractCollider();
    mIsEventRequested = true;
    playAnim(0);
    playSE(sead::SafeString("SE_DoorBoss_OPEN"), NULL);
    sPlayerMgr->useBossKey();
    return 2;
}

void MojDoorBoss::onEventCalc(Event* event)
{
    if (mIsEventRequested && ((SwitchDoorBase*)this)->requestEvent(0x64)) mIsEventRequested = false;
}

void MojDoorBoss::calc()
{
    u8 openStep = mOpenStep;
    if (openStep != 0) {
        if (openStep == 1) {
            updateAnim();
            mModel->updateMatrix();
            u32 time = mOpenTimer.mTime;
            if (time >= mOpenTimer.mDuration) {
                mFlags |= 2;
                mIsOpened = true;
                requestEventEnd();
                mOpenStep = 2;
                return;
            }
            mOpenTimer.mTime = (s32)time + 1;
        } else if (openStep == 2) {
            updateAnim();
            mModel->updateMatrix();
            s32 currentRoom = sMapMgr->getCurrentRoom();
            if (mDoorRoom != currentRoom) {
                u32 time2 = mEraseTimer.mTime;
                if (time2 < mEraseTimer.mDuration) {
                    mEraseTimer.mTime = (s32)time2 + 1;
                } else {
                    mIsDead = true;
                }
            }
        }
    }
}

MojDoorBoss::MojDoorBoss(ActorParam* param)
    : DoorBase(param)
{
    sead::Matrix33f rotation2;
    s32 ownId;
    sead::Matrix33f turn;
    sead::Matrix33f rotation;
    sead::Matrix33f turn22;
    s32 ownId2;
    s32 eraseFrames;
    f32 eraseRate;
    mOpenStep = 0;
    mOpenBody = NULL;
    mOpenTimer.mDuration = 0x64;
    mOpenTimer.mTime = 0;
    mOpenTimer.mRate = 1.0f;
    mEraseTimer.mTime = 0;
    mEraseTimer.mDuration = 0;
    mEraseTimer.mRate = 1.0f;
    mDoorRoom = 0;
    mIsEventRequested = false;
    if (isFlagOn(1)) {
        mIsDead = true;
    } else {
        createInteractShape(0);
        registerInteractCollider();
        mModel = createModel(1, 0, 0, true, 0, 0);
        mDoorRoom = sMapMgr->getRoomAt(&mPosition);
        updateModelMatrix();
        CollisionBody* newBody = new CollisionBody();
        mCollisionBody = newBody;
        if (newBody) {
            sead::FixedSafeString<64> fullPath;
            fullPath.copy("Actor/DoorBoss.kcl");
            mCollisionBody->loadModel(fullPath);
            rotation.m[0][0] = 1.0f;
            rotation.m[0][1] = 0.0f;
            rotation.m[0][2] = 0.0f;
            rotation.m[1][0] = 0.0f;
            rotation.m[1][1] = 1.0f;
            rotation.m[1][2] = 0.0f;
            rotation.m[2][0] = 0.0f;
            rotation.m[2][1] = 0.0f;
            rotation.m[2][2] = 1.0f;
            makeRotationXYZ(&turn, 0, mAngle, 0);
            multiplyMatrix(&rotation, &rotation, &turn);
            mCollisionBody->mModel->setRotation(&rotation);
            mCollisionBody->mModel->setPosition(&mPosition);
            mCollisionBody->mModel->setScale(&param->mScale);
            ownId = mId;
            mCollisionBody->setOwner(&ownId);
            mCollisionBody->mRoom = (u16)mRoom;
            mCollisionBody->update();
            sCollisionMgr->addStaticBody(mCollisionBody, 0);
        }
        CollisionBody* newOpenBody = new CollisionBody();
        mOpenBody = newOpenBody;
        if (newOpenBody) {
            sead::FixedSafeString<64> fullPath;
            fullPath.copy("Actor/DoorBoss_open.kcl");
            mOpenBody->loadModel(fullPath);
            rotation2.m[0][0] = 1.0f;
            rotation2.m[0][1] = 0.0f;
            rotation2.m[0][2] = 0.0f;
            rotation2.m[1][0] = 0.0f;
            rotation2.m[1][1] = 1.0f;
            rotation2.m[1][2] = 0.0f;
            rotation2.m[2][0] = 0.0f;
            rotation2.m[2][1] = 0.0f;
            rotation2.m[2][2] = 1.0f;
            makeRotationXYZ(&turn22, 0, mAngle, 0);
            multiplyMatrix(&rotation2, &rotation2, &turn22);
            mOpenBody->mModel->setRotation(&rotation2);
            mOpenBody->mModel->setPosition(&mPosition);
            mOpenBody->mModel->setScale(&param->mScale);
            ownId2 = mId;
            mOpenBody->setOwner(&ownId2);
            mOpenBody->mRoom = (u16)mRoom;
            mOpenBody->update();
            sCollisionMgr->addStaticBody(mOpenBody, 0);
            mOpenBody->mIsEnabled = false;
        }
        initAnimator(1);
        setAnimResource(0, sMojDoorBossAnimNames[0]);
        startAnimator();
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2) {
            if (sStageMgr2->mLocation.mCourse == cCourse_DungeonHera) {
                eraseFrames = 6;
                eraseRate = 0.16666667f;
            } else {
                eraseFrames = 0x1E;
                eraseRate = 0.033333335f;
            }
            mEraseTimer.mDuration = eraseFrames;
            mEraseTimer.mRate = eraseRate;
            mEraseTimer.mTime = 0;
        }
        registerEventReceiver();
    }
}

MojDoorBoss::~MojDoorBoss()
{

}

void PlayerMgr::useBossKey()
{
    PlayerItems* playerItems = &mPlayer->mItems;
    u8 bossKeyNum = playerItems->mBossKeyNum;
    if (bossKeyNum != 0) playerItems->mBossKeyNum = bossKeyNum - 1;
}

s32 MojDoorBoss::getAction(ActionInfo* info)
{
    s32 action;
    if (!mIsOpened) {
        if (sPlayerMgr->getBossKeyNum() <= 0) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 diffX = mPosition.x - playerPosition->x;
            f32 diffY = mPosition.y - playerPosition->y;
            f32 diffZ = mPosition.z - playerPosition->z;
            if (diffX * diffX + diffY * diffY + diffZ * diffZ < 3.0f) {
                action = 3;
                return action;
            }
        } else {
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 diffX2 = mPosition.x - playerPosition2->x;
            f32 diffY2 = mPosition.y - playerPosition2->y;
            f32 diffZ2 = mPosition.z - playerPosition2->z;
            if (diffX2 * diffX2 + diffY2 * diffY2 + diffZ2 * diffZ2 < 3.0f) {
                action = 2;
                return action;
            }
        }
    }
    action = 0;
    return action;
}
