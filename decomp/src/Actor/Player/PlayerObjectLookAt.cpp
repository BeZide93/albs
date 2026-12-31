#include "Actor/Player/PlayerObjectLookAt.hpp"

#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerItemsCountRupees.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerMgr::setFightStance(bool isOn)
{
    mPlayer->setFightStance(isOn);
}

void PlayerObject::setFightStance(bool isOn)
{
    mIsInFightStance = isOn;
}

bool PlayerMgr::fillBottle(s32 kind)
{
    return mPlayer->fillBottle(kind);
}

// Fills the first empty bottle on the item buttons with what was caught or bought.
bool PlayerObject::fillBottle(s32 kind)
{
    s32 content = 0xE;
    switch (kind - 0x12) {
    case 0:
        content = 5;
        break;
    case 1:
        content = 6;
        break;
    case 2:
        content = 7;
        break;
    case 5:
        content = 8;
        break;
    case 6:
        content = 9;
        break;
    case 7:
        content = 0xA;
        break;
    case 3: case 4: default:
        if (content == 0xE) return false;
        break;
    }
    ItemId bottle = toBottleItem(mItemSlots[1].mItem);
    if (mItems.getBottleContent(bottle) == cBottleContent_Empty) {
        mItems.setBottleContent(bottle, (BottleContent)content);
        return true;
    }
    ItemId bottle2 = toBottleItem(mItemSlots[2].mItem);
    if (mItems.getBottleContent(bottle2) == cBottleContent_Empty) {
        mItems.setBottleContent(bottle2, (BottleContent)content);
        return true;
    }
    return false;
}

void PlayerMgr::requestLookAt(sead::Vector3f* position, s32 kind, f32 rate)
{
    mPlayer->requestLookAt(position, kind, rate);
}

// The nearest of several places wins. Kind 1 only counts while the player stands still, kind 2 also while walking.
bool PlayerObject::requestLookAt(sead::Vector3f* position, s32 kind, f32 rate)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x = position->x;
    if (x == x) {
        f32 y = position->y;
        if (y == y) {
            f32 z = position->z;
            if (z == z) {
                PlayerStateMgr* stateMgr = mStateMgr;
                s16 state = stateMgr->mState;
                if (state != 2 && state != 7) {
                    s32 v = state != 0 && state != 0x31 && state != 0x32 ? 0 : 1;
                    if (kind != 0) {
                        if (kind == 1) {
                            if (v == 0 || (u32)stateMgr->mStateTimer <= 0xF) return false;
                            u8 lifeMax = mLife.mLifeMax;
                            u8 life = mLife.mLife;
                            s32 v2 = 0xC;
                            if (lifeMax != 0x18) {
                                if (lifeMax <= 0x18) {
                                    if (lifeMax == 0xC) {
                                        v2 = 4;
                                        goto L3D;
                                    }
                                    if (lifeMax != 16 && lifeMax != 0x14) goto L3D;
                                    v2 = 6;
                                    goto L3D;
                                }
                                if (lifeMax != 0x1C) {
                                    if (lifeMax != 32 && lifeMax != 0x24) goto L3D;
                                    v2 = 0xA;
                                    goto L3D;
                                }
                            }
                            v2 = 8;
                        L3D:;
                            if (life <= (u32)v2 && state == 0) return false;
                        } else if (kind == 2) {
                            if (v == 0 && state != 1) return false;
                            u8 lifeMax2 = mLife.mLifeMax;
                            u8 life2 = mLife.mLife;
                            s32 v3 = 0xC;
                            if (lifeMax2 != 0x18) {
                                if (lifeMax2 <= 0x18) {
                                    if (lifeMax2 == 0xC) {
                                        v3 = 4;
                                        goto L59;
                                    }
                                    if (lifeMax2 != 16 && lifeMax2 != 0x14) goto L59;
                                    v3 = 6;
                                    goto L59;
                                }
                                if (lifeMax2 != 0x1C) {
                                    if (lifeMax2 != 32 && lifeMax2 != 0x24) goto L59;
                                    v3 = 0xA;
                                    goto L59;
                                }
                            }
                            v3 = 8;
                        L59:;
                            if (life2 <= (u32)v3 && state == 0) return false;
                        }
                        bool hasLookAt = mHasLookAt;
                        makeVector(&vector3, mAngle, 1.0f);
                        vector.setSub(*position, mPosition);
                        vector2 = vector;
                        vector2.normalize();
                        if ((u32)(s32)(s32)0xBDB27EB6 > (u32)bits(vector3.x * vector2.x + 0.0f * vector2.y + vector3.z * vector2.z)) {
                            mHasLookAt = true;
                            if (!hasLookAt) {
                                mLookAtPosition.x = position->x;
                                mLookAtPosition.y = position->y;
                                mLookAtPosition.z = position->z;
                                mLookAtRate = rate;
                            } else {
                                f32 x14 = mPosition.x;
                                f32 z2 = mPosition.z;
                                f32 x15 = mLookAtPosition.x - x14;
                                f32 x16 = position->x;
                                f32 x17 = mLookAtPosition.z - z2;
                                f32 x18 = position->z - z2;
                                if (__builtin_sqrtf(x15 * x15 + x17 * x17) > __builtin_sqrtf((x16 - x14) * (x16 - x14) + x18 * x18)) {
                                    mLookAtPosition.x = x16;
                                    mLookAtPosition.y = position->y;
                                    mLookAtPosition.z = position->z;
                                    mLookAtRate = rate;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
