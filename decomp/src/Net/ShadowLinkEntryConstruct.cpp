#include "Net/ShadowLinkEntryConstruct.hpp"

#include "Actor/Enemy/EnemyHockBock.hpp"
#include "Actor/Enemy/EnemyHockBockBullet.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "Net/ShadowLinkSaveData.hpp"
#include "Raw.hpp"
#include "Types.hpp"

ShadowLinkEntry::ShadowLinkEntry(ShadowLinkPacket* packet)
{
    setProfile((ShadowLinkSaveData*)packet);
    mHasBadgeBee = (u32)packet->mVersionFlags >> 0x1F;
    mHasGanbariPowerUp = (u32)(packet->mVersionFlags & 0x40000000) >> 0x1E;
    mHasPowerUpSword = (u32)(packet->mVersionFlags & 0x20000000) >> 0x1D;
}

ShadowLinkEntry::ShadowLinkEntry()
{
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    field<s32>(this, 0x14) = 0;
    field<s32>(this, 0x18) = 0;
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    field<s32>(this, 0x30) = 0;
    field<s32>(this, 0x34) = 0;
    field<s32>(this, 0x38) = 0;
    field<s32>(this, 0x3C) = 0;
    mRoom = -1;
    mItemLevelX = 1;
    mItemLevelY = 1;
    mItemX = cShadowLinkItem_None;
    mItemY = cShadowLinkItem_None;
}

void EnemyHockBockBullet::enterDie()
{
    die(-1);
    EnemyHockBock* parent = mParent;
    parent->mBulletNum--;
}
