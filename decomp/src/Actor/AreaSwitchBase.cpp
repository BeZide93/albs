#include "Actor/AreaSwitchBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_006944C8;
extern s32 data_006944CC;
extern u8 data_006944D0[];

bool AreaSwitchBase::onPlayerTouch()
{
    s32 flagNums = mFlagNums[0];
    mIsPlayerInside = true;
    if (flagNums > 0) {
        MapMgr* sMapMgr2 = sMapMgr;
        s32 endFlagNum = mOnFlagNum + flagNums;
        while (endFlagNum > flagNums) {
            sMapMgr2->setFlag(flagNums, mFlagKinds[0], true);
            flagNums++;
        }
    }
    s32 flagNums2 = mFlagNums[1];
    if (flagNums2 > 0) {
        MapMgr* sMapMgr3 = sMapMgr;
        s32 endFlagNum2 = mOffFlagNum + flagNums2;
        while (endFlagNum2 > flagNums2) {
            sMapMgr3->setFlag(flagNums2, mFlagKinds[1], false);
            flagNums2++;
        }
    }
    if (!mIsReusable) mIsDead = true;
    return false;
}

void AreaSwitchBase::calc()
{
    mIsPlayerInside = false;
    checkHitInRoom(mShape, (ContactDelegate*)&mOwnContactDelegate, 0x100, NULL, NULL);
}

void AreaSwitchBase::onContact(ContactInfo* contact)
{
    onPlayerTouch();
}

AreaSwitchBase::AreaSwitchBase(ActorParam* param)
    : Actor(param)
{
    mShape = createShape(0);
    mOwnContactDelegate.mOwner = NULL;
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_006944D0);
    mOnFlagNum = (u16)param->mArgs[0];
    mOffFlagNum = (u16)param->mArgs[1];
    s32 args = (u16)param->mArgs[2];
    if (args != 1) args = 0;
    mIsReusable = args;
    mIsPlayerInside = false;
    mShape->update();
    s32 onFlagNum = mOnFlagNum;
    if (onFlagNum <= 0) onFlagNum = 1;
    mOnFlagNum = onFlagNum;
    s32 offFlagNum = mOffFlagNum;
    if (offFlagNum <= 0) offFlagNum = 1;
    mOffFlagNum = offFlagNum;
    s32 contactFunction = data_006944C8;
    s32 contactAdjust = data_006944CC;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = contactFunction;
    mOwnContactDelegate.mFunction[1] = contactAdjust;
    mFlags |= 2;
}

sead::SafeString* AreaSwitchBase::getEventPlayerName()
{
    return &sEmptyString;
}
