#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerApple.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Field/Course.hpp"
#include "Gfx/Color4u8.hpp"
#include "Math/Vector.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

bool PlayerObject::eatApple(s32 life, bool isRed, bool a3)
{
    u8 life2 = mLife.mLife;
    if (life2 == 0 || mIsLifeLocked) return false;
    if (life < 0) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
            s32 damage = -life;
            if (damage > life2) damage = life2;
            if (damage > 0) {
                ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
                if (sShadowLinkMgr2) sShadowLinkMgr2->addPlayerDamage((u16)damage);
            }
        }
    }
    mLife.add(life);
    mStateMgr->startEatingApple(isRed);
    (sead::DynamicCast<PlayerApple>(mParts[(mStateMgr->mIsAppleRed ? 0x15 : 0x16)]))->startEating();
    ShadowLinkMgr* sShadowLinkMgr3 = sShadowLinkMgr;
    if (sShadowLinkMgr3) {
        sShadowLinkMgr3->setMedalCondition(0x23);
        if (!isRed) sShadowLinkMgr->setMedalCondition(0x24);
    }
    return true;
}

void PlayerObject::setGlowEnabled(bool isEnabled)
{
    mModel->setGlowEnabled(isEnabled);
    for (s32 i = 0; i < 0x19; i++) {
        mParts[i]->setGlowEnabled(isEnabled);
    }
}

void PlayerObject::setColor(s32 index, sead::Color4u8* color)
{
    mModel->setColor(index, color);
    for (s32 i = 0; i < 0x19; i++) {
        PlayerPart* parts = mParts[i];
        parts->setColor(index, color);
    }
}

void PlayerObject::restoreColor(s32 index)
{
    mModel->restoreColor(index);
    for (s32 i = 0; i < 0x19; i++) {
        PlayerPart* parts = mParts[i];
        parts->restoreColor(index);
    }
}

void PlayerMgr::setPosition(sead::Vector3f* position, s32 angle)
{
    mPlayer->setPosition(position, angle);
}
