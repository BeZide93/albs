#pragma once

#include "Actor/Enemy/ShadowLinkBomb.hpp"
#include "Actor/Enemy/ShadowLinkBoomerang.hpp"
#include "Actor/Enemy/ShadowLinkBottle.hpp"
#include "Actor/Enemy/ShadowLinkBow.hpp"
#include "Actor/Enemy/ShadowLinkFireRod.hpp"
#include "Actor/Enemy/ShadowLinkFruit.hpp"
#include "Actor/Enemy/ShadowLinkHammer.hpp"
#include "Actor/Enemy/ShadowLinkHintGlasses.hpp"
#include "Actor/Enemy/ShadowLinkHookShot.hpp"
#include "Actor/Enemy/ShadowLinkIceRod.hpp"
#include "Actor/Enemy/ShadowLinkInsectNet.hpp"
#include "Actor/Enemy/ShadowLinkKandelaar.hpp"
#include "Actor/Enemy/ShadowLinkSandRod.hpp"
#include "Actor/Enemy/ShadowLinkShield.hpp"
#include "Actor/Enemy/ShadowLinkSword.hpp"
#include "Actor/Enemy/ShadowLinkTornadeRod.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Types.hpp"

class EnemyShadowLink;
class ShadowLinkWeapon;

// All weapons and items of the shadow Link and the two it has chosen; the shield is held together with the sword.
// 0x8c8 bytes, as far as is known
class ShadowLinkWeapons
{
public:
    ShadowLinkWeapons(EnemyShadowLink* owner); // 003A37D4
    void hideModels(); // 00383484
    void removeItem(ShadowLinkItem item); // 003A3418
    void loadModels(); // 003A2ABC
    void updateModelVisibility(); // 003A3584
    void updateModels(); // 003A2BC8
    bool hasWeapon(ShadowLinkWeaponKind weapon); // 003A2C34
    void emptyBottle(ShadowLinkItem item); // 003A2F68
    void setLevelX(s8 level); // 003A2F8C
    void setLevelY(s8 level); // 003A2FB0
    void changeWeapon(ShadowLinkWeaponKind weapon); // 003A2FD4
    ShadowLinkWeapon* getWeapon(ShadowLinkItem item); // 003A3304
    void update(); // 003A343C
    void setVisible(bool isVisible); // 003A34A8
    void useFairy(); // 003A34E4
    void use(s16 action); // 003A3568
    bool isCloseItem(ShadowLinkItem item); // 0055DC60
    bool isMidItem(ShadowLinkItem item); // 0055DC98
    bool isAreaItem(ShadowLinkItem item); // 0055DCC4
    bool isHealItem(ShadowLinkItem item); // 0055DD50
    bool isSupportItem(ShadowLinkItem item); // 0055DD88
    bool isFarItem(ShadowLinkItem item); // 0055DDB4
    bool isBomb(ShadowLinkItem item); // 0055DE50
    bool isToolItem(ShadowLinkItem item); // 0055DE60
    bool isSandRod(ShadowLinkItem item); // 0055DE80

    ShadowLinkWeaponKind mCurrentWeapon; // 0
    u8 unk1[0x3];
    ShadowLinkWeapon* mMainWeapon; // 4
    ShadowLinkWeapon* mSubWeapon; // 8
    ShadowLinkSword mSword; // C
    ShadowLinkShield mShield; // 1F0
    ShadowLinkBow mBow; // 2CC
    ShadowLinkBoomerang mBoomerang; // 30C
    ShadowLinkFireRod mFireRod; // 358
    ShadowLinkIceRod mIceRod; // 394
    ShadowLinkTornadeRod mTornadeRod; // 3D4
    ShadowLinkSandRod mSandRod; // 414
    ShadowLinkHammer mHammer; // 454
    ShadowLinkHookShot mHookShot; // 554
    ShadowLinkBottle mBottle; // 598
    ShadowLinkInsectNet mInsectNet; // 5E8
    ShadowLinkKandelaar mKandelaar; // 6F8
    ShadowLinkHintGlasses mHintGlasses; // 834
    ShadowLinkFruit mFruit; // 870
    ShadowLinkBomb mBomb; // 8B0
    ShadowLinkItem mItemX; // 8C0
    ShadowLinkItem mItemY; // 8C1
    s8 mItemLevelX; // 8C2
    s8 mItemLevelY; // 8C3
    EnemyShadowLink* mOwner; // 8C4
};
