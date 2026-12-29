#include "Actor/Object/ObjDemonBaseStates.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemStopVelocity.hpp"
#include "Actor/Object/DemonAppearKind.hpp"
#include "Actor/Object/ObjDemonBase.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjDemonBase::executeShrink()
{
    if (mFallMotion.updateFall()) mIsDead = true;
}

void ObjDemonBase::executeGetDemo()
{
    if (!sPlayerMgr->isGetDemoRunning()) {
        if (mFlagNums[0] == 0) {
            ((ActorParam*)&mParamProfile)->markRemoved();
        } else {
            setFlag(0, true);
        }
        mIsDead = true;
    }
}

void ObjDemonBase::enterBlow()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.3f;
    mVelocity.z = 0.0f;
}

void ObjDemonBase::enterFall()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = -0.175f;
    mCollisionKind = 0;
}

void ObjDemonBase::enterLava()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mIsDead = true;
}

void ObjDemonBase::enterStop()
{
    sead::Vector3f* itemStopVelocity = getItemStopVelocity();
    f32 x = itemStopVelocity->x;
    f32 y = itemStopVelocity->y;
    mVelocity.z = itemStopVelocity->z;
    mVelocity.x = x;
    mVelocity.y = y;
    if (mAppearKind == cDemonAppearKind_Placed) return;
    startVanish(-1);
}

void ObjDemonBase::enterCarry()
{

}

void ObjDemonBase::enterErase()
{
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mIsDead = true;
}

// Whether the player has never picked up one of this kind.
bool ObjDemonBase::isFirst()
{
    s32 v2;
    if (sEventMgr->isFlagOn(sDemonGetFlags[mKind])) {
        v2 = 0;
    } else {
        v2 = 1;
    }
    return v2;
}

void ObjDemonBase::enterShrink()
{
    mShadow->setVisible(false);
    mFallMotion.startFall();
}

void ObjDemonBase::executeWaterFloat()
{

}

void ObjDemonBase::onGetDemoStart()
{
    sEventMgr->setFlag(sDemonGetFlags[mKind], true);
    mModel->setVisible(false);
    mShadow->setVisible(false);
    mStateMachine.change(cState_GetDemo);
}

void ObjDemonBase::enterGetDemo()
{

}
