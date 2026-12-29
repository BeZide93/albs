#include "Actor/Player/PlayerStateGetDemo.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapleBase.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/GetItemModel.hpp"
#include "Actor/Player/GetItemModelParts.hpp"
#include "Actor/Player/GetItemModelTypes.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerMagicUpdate.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Material.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/GetDemoEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/LiverCounter.hpp"
#include "Hud/RupeeCounter.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

extern const char* sFanfareItemGet;
extern const char* sFanfareItemGetMini;
extern const char* sFanfarePendant;
extern const char* sFanfareKinStaGet;
extern const char* sFanfareRental;
extern const char* sFanfareLightArrow;

void Life::addPiece(bool heals)
{
    s32 pieceNum = (u8)(mPieceNum + 1);
    mPieceNum = pieceNum;
    if (pieceNum == 4) {
        s32 raisedMax = mLifeMax + 4;
        if (raisedMax < 0) {
            raisedMax = 0;
        } else if (raisedMax > 0x50) {
            raisedMax = 0x50;
        }
        s32 lifeMax = (u8)raisedMax;
        mLifeMax = lifeMax;
        if (heals) {
            u8 life = mLife;
            if (lifeMax != life) {
                s32 newLife = lifeMax - life + life;
                if (newLife < 0) {
                    newLife = 0;
                } else if (lifeMax < newLife) {
                    newLife = lifeMax;
                }
                mLife = newLife;
            }
        }
        mPieceNum = 0;
    }
}

bool PlayerObject::addHeartPiece()
{
    mLife.addPiece((mLife.mLife == 0 ? 1 : 0) ^ 1);
    return true;
}

void CounterDisplay::showLivers()
{
    s32 v;
    s32 i;
    RupeeCounter** p2;
    s32 v4;
    s32 j;
    void** ptrs;
    LiverCounter* liverCounter = mLiverCounter;
    if (!liverCounter) return;
    s32 ptrNum = mShownCounters.mPtrNum;
    if (ptrNum <= 0) {
        v = 0;
    } else {
        v = ptrNum & 1;
        i = 0;
        if (v > 0) {
            RupeeCounter** p = mShownCounters.ptrs();
            do {
                if ((s32)p[i] == (s32)liverCounter) goto L21;
                i++;
            } while (v > i);
        }
    }
    i = v;
    if (v >= ptrNum) goto L2B;
    p2 = mShownCounters.ptrs();
    for (;;) {
        if ((s32)p2[i] == (s32)liverCounter) goto L21;
        if ((s32)p2[i + 1] == (s32)liverCounter) break;
        i += 2;
        if (ptrNum <= i) goto L2B;
    }
    i++;
L21:;
    if (i != -1) {
        if (i != 0) return;
        liverCounter->restart();
        return;
    }
L2B:;
    if (ptrNum == 0) liverCounter->mNextState = 1;
    LiverCounter* liverCounter2 = mLiverCounter;
    mShownCounters.pushBack((RupeeCounter*)liverCounter2);
    s32 ptrNum3 = mIdleCounters.mPtrNum;
    LiverCounter* liverCounter3 = mLiverCounter;
    if (ptrNum3 <= 0) {
        v4 = 0;
    } else {
        v4 = ptrNum3 & 1;
        j = 0;
        if (v4 > 0) {
            ptrs = mIdleCounters.mPtrs;
            do {
                if ((s32)ptrs[j] == (s32)liverCounter3) goto L58;
                j++;
            } while (v4 > j);
        }
    }
    j = v4;
    if (v4 < ptrNum3) {
        void** ptrs2 = mIdleCounters.mPtrs;
        for (;;) {
            if ((s32)ptrs2[j] == (s32)liverCounter3) goto L58;
            if ((s32)ptrs2[j + 1] == (s32)liverCounter3) break;
            j += 2;
            if (ptrNum3 <= j) goto L57;
        }
        j++;
        goto L58;
    }
L57:;
    j = -1;
L58:;
    mIdleCounters.erase(j, 1);
}

void CounterDisplay::showRupees()
{
    s32 v;
    s32 i;
    RupeeCounter** p2;
    s32 v3;
    s32 j;
    void** ptrs;
    if (sMiniGameMgr->mKind != cMiniGameKind_GiriGiri) {
        RupeeCounter* rupeeCounter = mRupeeCounter;
        if (rupeeCounter) {
            if ((mFlags & 1) == 0) {
                s32 ptrNum = mShownCounters.mPtrNum;
                if (ptrNum <= 0) {
                    v = 0;
                } else {
                    v = ptrNum & 1;
                    i = 0;
                    if (v > 0) {
                        RupeeCounter** p = mShownCounters.ptrs();
                        do {
                            if (p[i] == rupeeCounter) goto L29;
                            i++;
                        } while (v > i);
                    }
                }
                i = v;
                if (v >= ptrNum) goto L33;
                p2 = mShownCounters.ptrs();
                for (;;) {
                    if (p2[i] == rupeeCounter) goto L29;
                    if (p2[i + 1] == rupeeCounter) break;
                    i += 2;
                    if (ptrNum <= i) goto L33;
                }
                i++;
            L29:;
                if (i != -1) {
                    if (i != 0) return;
                    rupeeCounter->restart();
                    return;
                }
            L33:;
                if (ptrNum == 0) rupeeCounter->mNextState = 1;
                s32 ptrNum2 = mShownCounters.mPtrNum;
                RupeeCounter* rupeeCounter2 = mRupeeCounter;
                if (ptrNum2 < mShownCounters.mPtrNumMax) {
                    mShownCounters.ptrs()[ptrNum2] = rupeeCounter2;
                    mShownCounters.mPtrNum++;
                }
                s32 ptrNum3 = mIdleCounters.mPtrNum;
                RupeeCounter* rupeeCounter3 = mRupeeCounter;
                if (ptrNum3 <= 0) {
                    v3 = 0;
                } else {
                    v3 = ptrNum3 & 1;
                    j = 0;
                    if (v3 > 0) {
                        ptrs = mIdleCounters.mPtrs;
                        do {
                            if ((s32)ptrs[j] == (s32)rupeeCounter3) goto L60;
                            j++;
                        } while (v3 > j);
                    }
                }
                j = v3;
                if (v3 < ptrNum3) {
                    void** ptrs2 = mIdleCounters.mPtrs;
                    for (;;) {
                        if ((s32)ptrs2[j] == (s32)rupeeCounter3) goto L60;
                        if ((s32)ptrs2[j + 1] == (s32)rupeeCounter3) break;
                        j += 2;
                        if (ptrNum3 <= j) goto L5F;
                    }
                    j++;
                    goto L60;
                }
            L5F:;
                j = -1;
            L60:;
                mIdleCounters.erase(j, 1);
            }
        }
    }
}

s32 PlayerItems::addBottle()
{
    s32 slot;
    if (mLevels[18] == 0) {
        mLevels[18] = 2;
        mBottleContents[0] = cBottleContent_Empty;
        return 0;
    }
    if (mLevels[19] == 0) {
        mLevels[19] = 2;
        mBottleContents[1] = cBottleContent_Empty;
        return 1;
    }
    if (mLevels[20] == 0) {
        mLevels[20] = 2;
        mBottleContents[2] = cBottleContent_Empty;
        return 2;
    }
    if (mLevels[21] == 0) {
        mLevels[21] = 2;
        mBottleContents[3] = cBottleContent_Empty;
        return 3;
    }
    if (mLevels[22] == 0) {
        mLevels[22] = 2;
        mBottleContents[4] = cBottleContent_Empty;
        slot = 4;
    } else {
        slot = -1;
    }
    return slot;
}

void PlayerItems::addBossKey()
{
    if (mBossKeyNum == 0) mBossKeyNum = 1;
}

bool PlayerItems::loseShield()
{
    s32 v;
    if (mLevels[1] != 0) {
        mLevels[1] = 0;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void PlayerItems::save(PlayerSaveData* out)
{
    s32 i = 0;
    s32 j = 0x2D;
    s32* p = &mLevels[0];
    do {
        s32 p2 = *p;
        p = &p[1];
        s32 v = (s32)((u8*)out + i);
        j--;
        i++;
        field<u8>(v, 0x8) = p2;
    } while (j != 0);
    s32 k = 32;
    u8* p3 = &mCourseSmallKeyNums[0];
    out->mBottleContents[0] = mBottleContents[0];
    out->mBottleContents[1] = mBottleContents[1];
    out->mBottleContents[2] = mBottleContents[2];
    out->mBottleContents[3] = mBottleContents[3];
    out->mBottleContents[4] = mBottleContents[4];
    out->mRupeeNum = mRupeeNum;
    out->mLiverBlueNum = mLiverBlueNum;
    out->mLiverPurpleNum = mLiverPurpleNum;
    out->mLiverYellowNum = mLiverYellowNum;
    out->mKinStaTotal = mKinStaTotal;
    out->mKinStaNum = mKinStaNum;
    u8* p4 = &out->mCourseSmallKeyNums[0];
    out->mFairyRupeeNum = mFairyRupeeNum;
    out->mGameOverNum = mGameOverNum;
    out->mRupeeTotal = mRupeeTotal;
    s32 m = 0;
    u8* p5 = &out->mCourseBossKeyNums[0];
L30:;
    for (;;) {
        p3 = &p3[m];
        for (;;) {
            *p4 = *p3;
            p4 = &p4[1];
            u8 courseBossKeyNums = mCourseBossKeyNums[safeIndex(m, 64)];
            k--;
            m++;
            *p5 = courseBossKeyNums;
            p5 = &p5[1];
            if (k == 0) break;
            p3 = &mCourseSmallKeyNums[0];
            if ((u32)m < 64) goto L30;
        }
        break;
    }
}

void PlayerMgr::setItemLevel(s32 item, s32 level)
{
    mPlayer->mItems.setLevel((ItemId)item, level);
}

void PlayerItems::setLevel(ItemId item, s32 level)
{
    mLevels[item] = level;
}

void PlayerItems::load(PlayerSaveData* data)
{
    s32 course;
    u8* smallKeyNum;
    u8* bossKeyNum;
    s32 item;
    s32 itemsLeft;
    s32* level;
    s32 zero_;
    s32 i = 0;
    s32 j = 0x2D;
    u8* p = &data->mItemLevels[0];
    do {
        s32 v = (s32)((u8*)this + i * 4);
        u8 p2 = *p;
        p = &p[1];
        j--;
        i++;
        field<s32>(v, 0x28) = p2;
    } while (j != 0);
    u8* p3 = &data->mCourseSmallKeyNums[0];
    mBottleContents[0] = (BottleContent)data->mBottleContents[0];
    s32 k = 32;
    u8* p4 = &mCourseSmallKeyNums[0];
    mBottleContents[1] = (BottleContent)data->mBottleContents[1];
    mBottleContents[2] = (BottleContent)data->mBottleContents[2];
    mBottleContents[3] = (BottleContent)data->mBottleContents[3];
    mBottleContents[4] = (BottleContent)data->mBottleContents[4];
    mRupeeNum = data->mRupeeNum;
    mLiverBlueNum = data->mLiverBlueNum;
    mLiverPurpleNum = data->mLiverPurpleNum;
    mLiverYellowNum = data->mLiverYellowNum;
    mKinStaTotal = data->mKinStaTotal;
    mKinStaNum = data->mKinStaNum;
    mFairyRupeeNum = data->mFairyRupeeNum;
    mGameOverNum = data->mGameOverNum;
    u8* p5 = &data->mCourseBossKeyNums[0];
    mRupeeTotal = data->mRupeeTotal;
    s32 m = 0;
L30:;
    for (;;) {
        p4 = &p4[m];
        for (;;) {
            u8 p32 = *p3;
            p3 = &p3[1];
            *p4 = p32;
            u8 p52 = *p5;
            p5 = &p5[1];
            u8* p6 = &mCourseBossKeyNums[safeIndex(m, 64)];
            k--;
            m++;
            *p6 = p52;
            if (k == 0) break;
            p4 = &mCourseSmallKeyNums[0];
            if ((u32)m < 64) goto L30;
        }
        item = 0;
        itemsLeft = 0x2D;
        level = &mLevels[0];
        zero_ = item;
    L45:;
        for (;;) {
            if ((u32)*level >= 6) *level = zero_;
            for (;;) {
                itemsLeft--;
                level = &level[1];
                item++;
                if (itemsLeft == 0) break;
                if (item != 0x1F) goto L45;
                if ((u32)(*level - 2) >= 3) *level = 2;
            }
            if ((u32)mBottleContents[0] >= 0xE) {
            L4E_1:;
                mBottleContents[0] = (BottleContent)zero_;
            }
            if ((u32)mBottleContents[1] >= 0xE) {
            L51_1:;
                mBottleContents[1] = (BottleContent)zero_;
            }
            if ((u32)mBottleContents[2] >= 0xE) {
            L54_1:;
                mBottleContents[2] = (BottleContent)zero_;
            }
            if ((u32)mBottleContents[3] >= 0xE) {
            L57_1:;
                mBottleContents[3] = (BottleContent)zero_;
            }
            if ((u32)mBottleContents[4] >= 0xE) {
            L5A_1:;
                mBottleContents[4] = (BottleContent)zero_;
            }
            if (mRupeeNum > 0x270F) {
            L5D_1:;
                mRupeeNum = zero_;
            }
            if (mLiverBlueNum > 0x63) {
            L60_1:;
                mLiverBlueNum = zero_;
            }
            if (mLiverPurpleNum > 0x63) {
            L63_1:;
                mLiverPurpleNum = zero_;
            }
            if (mLiverYellowNum > 0x63) {
            L66_1:;
                mLiverYellowNum = zero_;
            }
            if (mKinStaTotal > 0x64) {
            L69_1:;
                mKinStaTotal = zero_;
            }
            if (mKinStaNum > 0x64) {
            L6C_1:;
                mKinStaNum = zero_;
            }
            if (mFairyRupeeNum > 0x157C) {
            L6F_1:;
                mFairyRupeeNum = zero_;
            }
            if ((u32)mGameOverNum > 0x1869F) {
            L73_1:;
                mGameOverNum = zero_;
            }
            course = 0;
            if ((u32)mRupeeTotal > 0x1869F) {
            L77_1:;
                mRupeeTotal = zero_;
            }
            do {
                smallKeyNum = &mCourseSmallKeyNums[safeIndex(course, 64)];
                if (*smallKeyNum > 16) {
                L7E:;
                    mCourseSmallKeyNums[safeIndex(course, 64)] = zero_;
                }
                bossKeyNum = &mCourseBossKeyNums[safeIndex(course, 64)];
                if (*bossKeyNum > 16) {
                L88:;
                    mCourseBossKeyNums[safeIndex(course, 64)] = zero_;
                }
                course++;
            } while (course < 32);
            unk21 = zero_;
            return;
        }
        if ((u32)mBottleContents[0] >= 0xE) goto L4E_1;
        if ((u32)mBottleContents[1] >= 0xE) goto L51_1;
        if ((u32)mBottleContents[2] >= 0xE) goto L54_1;
        if ((u32)mBottleContents[3] >= 0xE) goto L57_1;
        if ((u32)mBottleContents[4] >= 0xE) goto L5A_1;
        if (mRupeeNum > 0x270F) goto L5D_1;
        if (mLiverBlueNum > 0x63) goto L60_1;
        if (mLiverPurpleNum > 0x63) goto L63_1;
        if (mLiverYellowNum > 0x63) goto L66_1;
        if (mKinStaTotal > 0x64) goto L69_1;
        if (mKinStaNum > 0x64) goto L6C_1;
        if (mFairyRupeeNum > 0x157C) goto L6F_1;
        if ((u32)mGameOverNum > 0x1869F) goto L73_1;
        course = 0;
        if ((u32)mRupeeTotal > 0x1869F) goto L77_1;
        do {
            smallKeyNum = &mCourseSmallKeyNums[safeIndex(course, 64)];
            if (*smallKeyNum > 16) goto L7E;
            bossKeyNum = &mCourseBossKeyNums[safeIndex(course, 64)];
            if (*bossKeyNum > 16) goto L88;
            course++;
        } while (course < 32);
        unk21 = zero_;
        return;
    }
    item = 0;
    itemsLeft = 0x2D;
    level = &mLevels[0];
    zero_ = item;
    goto L45;
}

s32 PlayerItems::addBee()
{
    return fillBottle(cBottleContent_Bee);
}

s32 PlayerItems::fillBottle(BottleContent content)
{
    s32 slot;
    if (mLevels[18] == 2 && mBottleContents[0] == cBottleContent_Empty) {
        mBottleContents[0] = content;
        slot = 0;
    } else if (mLevels[19] == 2 && mBottleContents[1] == cBottleContent_Empty) {
        mBottleContents[1] = content;
        slot = 1;
    } else if (mLevels[20] == 2 && mBottleContents[2] == cBottleContent_Empty) {
        mBottleContents[2] = content;
        slot = 2;
    } else if (mLevels[21] == 2 && mBottleContents[3] == cBottleContent_Empty) {
        mBottleContents[3] = content;
        slot = 3;
    } else if (mLevels[22] == 2 && mBottleContents[4] == cBottleContent_Empty) {
        mBottleContents[4] = content;
        slot = 4;
    } else {
        slot = -1;
    }
    return slot;
}

void PlayerItems::addSmallKey()
{
    u8 smallKeyNum = mSmallKeyNum;
    if (smallKeyNum < 8) mSmallKeyNum = smallKeyNum + 1;
}

s32 PlayerItems::addPotionRed()
{
    return fillBottle(cBottleContent_PotionRed);
}

s32 PlayerItems::addPotionBlue()
{
    return fillBottle(cBottleContent_PotionBlue);
}

s32 PlayerItems::addMilk()
{
    return fillBottle(cBottleContent_Milk);
}

s32 PlayerItems::addFairy()
{
    return fillBottle(cBottleContent_Fairy);
}

s32 PlayerItems::addPotionPurple()
{
    return fillBottle(cBottleContent_PotionPurple);
}

s32 PlayerItems::addPotionYellow()
{
    return fillBottle(cBottleContent_PotionYellow);
}

s32 PlayerItems::addMessageBottle()
{
    s32 slot;
    if (mLevels[18] == 0) {
        mLevels[18] = 2;
        slot = 0;
        mBottleContents[0] = cBottleContent_Empty;
    } else if (mLevels[19] == 0) {
        mLevels[19] = 2;
        slot = 1;
        mBottleContents[1] = cBottleContent_Empty;
    } else if (mLevels[20] == 0) {
        mLevels[20] = 2;
        slot = 2;
        mBottleContents[2] = cBottleContent_Empty;
    } else if (mLevels[21] == 0) {
        mLevels[21] = 2;
        slot = 3;
        mBottleContents[3] = cBottleContent_Empty;
    } else if (mLevels[22] == 0) {
        mLevels[22] = 2;
        slot = 4;
        mBottleContents[4] = cBottleContent_Empty;
    } else {
        slot = -1;
    }
    mBottleContents[slot] = cBottleContent_Message;
    return slot;
}

bool PlayerItems::addKinSta()
{
    s32 v = mKinStaNum + 1;
    mKinStaTotal++;
    mKinStaNum = v;
    return true;
}

s32 PlayerItems::changeMessageToMilk()
{
    s32 slot;
    if (mLevels[18] == 2 && mBottleContents[0] == cBottleContent_Message) {
        mBottleContents[0] = cBottleContent_MilkMatured;
        slot = 0;
    } else if (mLevels[19] == 2 && mBottleContents[1] == cBottleContent_Message) {
        mBottleContents[1] = cBottleContent_MilkMatured;
        slot = 1;
    } else if (mLevels[20] == 2 && mBottleContents[2] == cBottleContent_Message) {
        mBottleContents[2] = cBottleContent_MilkMatured;
        slot = 2;
    } else if (mLevels[21] == 2 && mBottleContents[3] == cBottleContent_Message) {
        mBottleContents[3] = cBottleContent_MilkMatured;
        slot = 3;
    } else if (mLevels[22] == 2 && mBottleContents[4] == cBottleContent_Message) {
        mBottleContents[4] = cBottleContent_MilkMatured;
        slot = 4;
    } else {
        slot = -1;
    }
    return slot;
}

s32 PlayerItems::addGoldenBee()
{
    return fillBottle(cBottleContent_GoldenBee);
}

bool PlayerItems::addRupees(s32 num)
{
    if (num != 0) {
        sMenuMgr->mCounterDisplay->showRupees();
        if (num >= 0) {
            u16 rupeeNum = mRupeeNum;
            s32 rupeeTotal = 0x1869F;
            if ((u32)(rupeeNum + num) < 0x270F) {
                s32 newTotal = mRupeeTotal + num;
                if ((u32)rupeeTotal >= (u32)newTotal) rupeeTotal = newTotal;
                mRupeeTotal = newTotal;
                mRupeeTotal = rupeeTotal;
                mRupeeNum = rupeeNum + num;
            } else {
                s32 cappedTotal = 0x270F - rupeeNum + mRupeeTotal;
                if ((u32)cappedTotal <= (u32)rupeeTotal) rupeeTotal = cappedTotal;
                mRupeeTotal = cappedTotal;
                mRupeeTotal = rupeeTotal;
                mRupeeNum = 0x270F;
            }
        } else {
            s32 rupeesLeft = mRupeeNum + num;
            if (rupeesLeft <= 0) rupeesLeft = 0;
            mRupeeNum = rupeesLeft;
        }
        if (mIsCountingRupees) mCountedRupees += num;
    }
    return true;
}

bool PlayerItems::addLiverBlue()
{
    sMenuMgr->mCounterDisplay->showLivers();
    u8 liverBlueNum = mLiverBlueNum;
    if (liverBlueNum < 0x63) mLiverBlueNum = liverBlueNum + 1;
    return true;
}

bool PlayerItems::addLiverPurple()
{
    sMenuMgr->mCounterDisplay->showLivers();
    u8 liverPurpleNum = mLiverPurpleNum;
    if (liverPurpleNum < 0x63) mLiverPurpleNum = liverPurpleNum + 1;
    return true;
}

bool PlayerItems::addLiverYellow()
{
    sMenuMgr->mCounterDisplay->showLivers();
    u8 liverYellowNum = mLiverYellowNum;
    if (liverYellowNum < 0x63) mLiverYellowNum = liverYellowNum + 1;
    return true;
}

// The fanfare depends on the item. Monster parts, the golden bee and the Bow of Light have a camera of their own.
void PlayerStateGetDemo::enter(PlayerStateChange* change)
{
    s32 messageLabel[2];
    CameraParam cameraParam2;
    sead::Vector3f lookAt;
    sead::Vector3f viewPosition;
    sead::Vector3f toLookAt;
    s32 b38[4];
    const char* fanfareName;
    GetDemoEvent* getDemoEvent2;
    CameraParam* limit;
    CameraParam* cameraParam;
    s32 setCamera;
    sead::Vector3f* position;
    f32 z;
    const char* heartPieceLabel;
    f32 x;
    s32 prevHeap = 1;
    sead::Vector3f* velocity = mVelocity;
    velocity->x = 0.0f;
    velocity->z = 0.0f;
    field<s32>(this, 0x94) = 0;
    s16 state = change->mState;
    if (state == 0x7B) {
        mAngleToCamera = sCameraMgr->mCamera->mAngleY + (s32)(s32)0x80000000;
        s32 newItem = change->mArg[0];
        mItem = (GetItem)newItem;
        if (newItem != 0) {
            sead::ExpHeap* modelHeap = mStateMgr->mGetDemoEvent->mModelHeap;
            if (modelHeap) prevHeap = (s32)sHeapMgr->setCurrentHeap(modelHeap);
            GetItemModel* p = new GetItemModel(mPlayer, mItem);
            mItemModel = p;
            vcall<void>(p, 0x10);
            sead::Heap* heap = (sead::Heap*)prevHeap;
            if (prevHeap != 1) sHeapMgr->setCurrentHeap(heap);
        }
        mPrevState = (u16)change->mPrevState;
        sSoundMgr->pauseBgmForFanfare();
        mIsRental = field<u8>(change, 0x14);
        s32 giverId = change->mArg[1];
        mGiverId = giverId;
        if (giverId != 0) {
            Actor* actor = sActorMgr->mTable.findById(giverId);
            InteractActor* interactActor = sead::DynamicCast<InteractActor>(actor);
            if (interactActor) {
                cameraParam2.mAtOffset.z = flt(-1);
                cameraParam2.mStereoParam.mFactor = 0.0f;
                cameraParam2.mStereoParam.mLevelDistance = 0.0f;
                interactActor->startAction((ActionInfo*)&cameraParam2.mStereoParam);
            }
        }
        mStartAngle = *mAngle;
        unk84 = (S_0028F218*)change->mArg[2];
        mFanfareName = sFanfareItemGetMini;
        GetItemModel* itemModel = mItemModel;
        if (itemModel) {
            if (mIsRental) {
                mFanfareName = sFanfareRental;
            } else {
                GetItem item = mItem;
                if (item == cGetItem_PendantPower || item == cGetItem_PendantWisdom || item == cGetItem_PendantCourage) {
                    fanfareName = sFanfarePendant;
                } else if (item == cGetItem_KinSta) {
                    fanfareName = sFanfareKinStaGet;
                } else if (item == cGetItem_BowLight) {
                    fanfareName = sFanfareLightArrow;
                } else {
                    if (itemModel->mParam->mDemoKind >= 2) goto L8E;
                    fanfareName = sFanfareItemGet;
                }
                mFanfareName = fanfareName;
            }
        }
    L8E:;
        sSoundMgr->prepareBgm_004EA120(mFanfareName);
        startAnim(false);
    } else if (state == 0x7C) {
        GetDemoEvent* getDemoEvent = mStateMgr->mGetDemoEvent;
        if (getDemoEvent) {
            GetItem item2 = mItem;
            if (item2 == cGetItem_LiverBlue || item2 == cGetItem_LiverPurple || item2 == cGetItem_LiverYellow || item2 == cGetItem_GoldenBee) {
                cameraParam2.mAngleX = 0;
                cameraParam2.mAngleY = 0;
                sCameraMgr->mCamera->getParam(&cameraParam2);
                cameraParam2.mStartFrames = sCameraParams[8].mStartFrames;
                cameraParam2.mEndFrames = sCameraParams[8].mEndFrames;
                lookAt = *mPosition;
                calcViewPosition(&viewPosition, &lookAt, cameraParam2.mAngleX, cameraParam2.mAngleY, cameraParam2.mDistance);
                toLookAt.setSub(lookAt, viewPosition);
                f32 x33 = toLookAt.x;
                f32 y = toLookAt.y;
                z = toLookAt.z;
                f32 distance = __builtin_sqrtf(x33 * x33 + y * y + z * z);
                if (distance > 0.0f) {
                    f32 scale = 25.0f / distance;
                    toLookAt.x = x33 * scale;
                    toLookAt.y = y * scale;
                    toLookAt.z = z * scale;
                }
                lookAt.setAdd(toLookAt, viewPosition);
                field<f32>(b38, 0x0) = 0.0f;
                field<f32>(b38, 0x4) = 0.0f;
                field<f32>(b38, 0x8) = 0.0f;
                getDemoEvent2 = getDemoEvent;
                limit = (CameraParam*)b38;
                cameraParam = &cameraParam2;
                setCamera = field<s32>(field<s32>(getDemoEvent, 0x0), 0x3C);
                position = &lookAt;
            } else if (item2 == cGetItem_BowLight) {
                (f32&)((sead::SafeString*)messageLabel)->mStringTop = -1.0f;
                cameraParam2.mFovy = 0.0f;
                (f32&)cameraParam2.mAngleX = -1.0f;
                cameraParam = &sCameraParams[85];
                getDemoEvent2 = getDemoEvent;
                limit = (CameraParam*)&((sead::SafeString*)messageLabel)->mStringTop;
                setCamera = field<s32>(field<s32>(getDemoEvent, 0x0), 0x3C);
                position = mPosition;
            } else {
                getDemoEvent2 = getDemoEvent;
                if (item2 == cGetItem_RentalSandRodFirst) {
                    cameraParam2.mFovy = -1.0f;
                    (f32&)cameraParam2.mAngleX = 0.0f;
                    (f32&)cameraParam2.mAngleY = -1.0f;
                    cameraParam = &sCameraParams[86];
                    limit = &cameraParam2;
                    setCamera = field<s32>(field<s32>(getDemoEvent2, 0x0), 0x3C);
                    position = mPosition;
                } else {
                    (f32&)cameraParam2.mAngleX = -1.0f;
                    (f32&)cameraParam2.mAngleY = 0.0f;
                    cameraParam2.mDistance = -1.0f;
                    limit = (CameraParam*)&cameraParam2.mAngleX;
                    cameraParam = &sCameraParams[8];
                    setCamera = field<s32>(field<s32>(getDemoEvent2, 0x0), 0x3C);
                    position = mPosition;
                }
            }
            ((void (*)(s32, s32, s32, s32))setCamera)((s32)getDemoEvent2, (s32)position, (s32)cameraParam, (s32)limit);
        }
        startAnim(true);
    } else if (state == 0x7D) {
        sSoundMgr->interruptBgm(mFanfareName);
        GetItemModel* itemModel2 = mItemModel;
        if (itemModel2) {
            itemModel2->update();
            mItemModel->setVisible(true);
            mItemModel->startEffect();
        }
        getGetItemModelName(((sead::SafeString*)messageLabel), (GetItem)(u8)mItem);
        if (mItem == cGetItem_HeartParts) {
            u8 pieceNum = mPlayer->mLife.mPieceNum;
            if (pieceNum == 0) {
                heartPieceLabel = "heartparts_01";
            } else if (pieceNum == 1) {
                heartPieceLabel = "heartparts_02";
            } else if (pieceNum == 2) {
                heartPieceLabel = "heartparts_03";
            } else {
                if (pieceNum != 3) goto L13D;
                heartPieceLabel = "heartparts";
            }
            ((sead::SafeString*)messageLabel)->mStringTop = heartPieceLabel;
        }
    L13D:;
        if (mItem == cGetItem_KinSta) {
            bool isKinStaFlagOn = sEventMgr->isFlagOn(0x3B6);
            if (!isKinStaFlagOn) {
                ((sead::SafeString*)messageLabel)->mStringTop = "kinsta";
            } else {
                ((sead::SafeString*)messageLabel)->mStringTop = mPlayer->mItems.mKinStaTotal < 0x63 ? "kinsta_flagon" : "kinsta_complete";
            }
        }
        if (mItem == cGetItem_RentalSandRod) {
            bool isSandRodFlagOn = sEventMgr->isFlagOn(0x255);
            ((sead::SafeString*)messageLabel)->mStringTop = !isSandRodFlagOn ? "item_rental_sandrod_first" : "item_rental_sandrod";
        }
        GetItem item3 = mItem;
        if (!mItemModel) {
            bool opensItemScreen = isItemScreenItem(item3);
            sMenuMgr->showGetItemMessage((*(sead::SafeString*)messageLabel), opensItemScreen, 0);
        } else {
            bool opensItemScreen2 = isItemScreenItem(item3);
            sMenuMgr->showGetItemMessage((*(sead::SafeString*)messageLabel), opensItemScreen2, mItemModel->mParam->mDemoKind);
            GetItem item4 = mItem;
            if (item4 == cGetItem_LiverBlue || item4 == cGetItem_LiverPurple || item4 == cGetItem_LiverYellow || item4 == cGetItem_GoldenBee) {
                ActorModel* model = mItemModel->mModel;
                cameraParam2.mAngleX = bits(model->mMatrix.m[0][3]);
                cameraParam2.mAngleY = bits(model->mMatrix.m[1][3]);
                cameraParam2.mDistance = model->mMatrix.m[2][3];
                sWorldRenderer->getViewCamera()->worldPosToCameraPos((sead::Vector3f*)&cameraParam2.mAngleX, (sead::Vector3f*)&cameraParam2.mAngleX);
                sWorldRenderer->getMainProjection()->project((sead::Vector3f*)&cameraParam2.mAngleX, (sead::Vector3f*)&cameraParam2.mAngleX);
                sMenuMgr->setMessagePosition(flt(cameraParam2.mAngleY) > 0.0f ? 0 : 2);
                goto L187;
            }
        }
        sMenuMgr->setMessagePosition(0);
        sead::Matrix34f* leftHandMatrix = mModel->getLeftHandMatrix();
        cameraParam2.mAngleX = bits(leftHandMatrix->m[0][3]);
        cameraParam2.mAngleY = bits(leftHandMatrix->m[1][3]);
        cameraParam2.mDistance = leftHandMatrix->m[2][3];
        EffectLight* effectLight = sLightMgr->mEffectLight;
        cameraParam2.mFovy = flt(mPlayer->mId);
        effectLight->start(cEffectLightKind_GetEvent, (s32*)&cameraParam2, (sead::Vector3f*)&cameraParam2.mAngleX);
    }
L187:;
    if (mItem != cGetItem_RingRental) return;
    mPlayer->mModel->setFace(6);
}

void PlayerStateGetDemo::startAnim(bool playsSound)
{
    s32 blendFrames;
    s32 anim;
    PlayerMover* mover = mMover;
    PlayerModel* model = mModel;
    if (((mover->mGround.mCodes & 128) != 0 && mover->mGround.mMaterial == cMaterial_Water) || model->mUpperAnim.mAnim == cPlayerAnim_ItemGetW) {
        model->mUpperAnim.play(cPlayerAnim_ItemGetW, true, true, 6);
        blendFrames = 6;
        anim = 0x71;
    } else {
        GetItemModel* itemModel = mItemModel;
        if (!itemModel) return;
        u8 demoKind = itemModel->mParam->mDemoKind;
        if (demoKind != 0) {
            if (demoKind != 3) return;
            model->mUpperAnim.play(cPlayerAnim_Dance, true, true, 6);
            model->mLowerAnim.play(cPlayerAnim_Dance, true, true, 6);
            if (playsSound) sSoundMgr->playSystemSE("SE_PL_EVENT_SWORD_UP", NULL);
            mModel->setFace(3);
            return;
        }
        model->mUpperAnim.play(cPlayerAnim_ItemGetB, true, true, 6);
        blendFrames = 6;
        anim = 0x70;
    }
    model->mLowerAnim.play((PlayerAnimId)anim, true, true, blendFrames);
}

void PlayerStateGetDemo::execute(PlayerStateId state, bool isInEvent)
{
    sead::Vector3f handPosition;
    s32 lightId[2];
    f32 x;
    sead::Vector3f* velocity = mVelocity;
    velocity->x = 0.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
    GetItemModel* itemModel = mItemModel;
    if (itemModel) {
        itemModel = (GetItemModel*)itemModel->mParam->mDemoKind;
        if ((u32)(s32)itemModel == (u32)3) {
            itemModel = (GetItemModel*)mStateMgr;
            ((PlayerStateMgr*)itemModel)->setGettingSword(true);
        }
    }
    if (state == cPlayerState_GetDemoBefore) {
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        s32 stateTimer = mStateMgr->mStateTimer;
        if ((f32)(u32)stateTimer >= 12.0f) {
            *mAngle = mAngleToCamera;
        } else {
            hermiteAngle(mAngle, mStartAngle, mAngleToCamera, 0.0f, 0.0f, (f32)(u32)stateTimer * 0.083333336f);
        }
        itemModel = (GetItemModel*)mStateMgr->mStateTimer;
        if ((u32)(s32)itemModel >= (u32)0xF) {
            *mAngle = mAngleToCamera;
            changeState(cPlayerState_GetDemoAnm);
        }
    } else if (state == cPlayerState_GetDemoAnm) {
        f32 rate = 0.0f;
        f32 frame2 = mModel->mLowerAnim.getFrame();
        if (frame2 >= 8.0f) {
            f32 frame4 = mModel->mLowerAnim.getFrame();
            if (frame4 > 29.0f) {
                rate = 1.0f;
            } else {
                rate = (mModel->mLowerAnim.getFrame() - 8.0f) * 0.04761905f;
            }
        }
        s32 angleToCamera = mAngleToCamera;
        hermiteAngle(mAngle, angleToCamera, angleToCamera + (s32)(s32)0x80000000, 0.0f, 0.0f, rate);
        itemModel = (GetItemModel*)mModel->mLowerAnim.isFinished();
        if (itemModel) changeState(cPlayerState_GetDemoMessage);
    } else if (state == cPlayerState_GetDemoMessage) {
        if (!mIsMessageClosed) {
            s32 isClosed = sMenuMgr->isGetItemMessageClosed();
            GetItemModel* itemModel2 = mItemModel;
            if (itemModel2) itemModel2->update();
            if (isClosed == 0) {
                sead::Matrix34f* leftHandMatrix = mModel->getLeftHandMatrix();
                handPosition.x = leftHandMatrix->m[0][3];
                handPosition.y = leftHandMatrix->m[1][3];
                handPosition.z = leftHandMatrix->m[2][3];
                EffectLight* effectLight = sLightMgr->mEffectLight;
                field<s32>(lightId, 0x0) = mPlayer->mId;
                effectLight->setPosition(cEffectLightKind_GetEvent, (s32*)lightId, &handPosition);
                return;
            }
            GetDemoEvent* getDemoEvent = mStateMgr->mGetDemoEvent;
            if (getDemoEvent) {
                s32 cameraParamIndex = mItem != cGetItem_BowLight ? 8 : 0x55;
                getDemoEvent->requestEnd(sCameraParams[cameraParamIndex].mEndFrames);
            }
            GetItem item = mItem;
            mIsMessageClosed = true;
            if (item == cGetItem_GanbariPowerUp) {
                mPlayer->mItems.setLevel(cItem_GanbariPowerUp, 2);
                mPlayer->mMagic->setExtended(true);
            }
            itemModel = mItemModel;
            if (itemModel) itemModel->fadeEffect();
        } else {
            giveItem(mItem, mPlayer);
            s16 prevState = mPrevState;
            if (prevState != 0x91 && prevState != 0x96 && prevState != 0x97) {
                *mAngle = mAngleToCamera + (s32)(s32)0x80000000;
                if (mModel->mUpperAnim.mAnim == cPlayerAnim_ItemGetW) {
                    changeState(cPlayerState_SwimWait);
                    return;
                }
                changeState(cPlayerState_Wait);
                return;
            }
            itemModel = (GetItemModel*)changeState(cPlayerState_Talk);
            if (itemModel) field<s32>(itemModel, 0x0) = (s32)unk84;
        }
    }
}

PlayerStateGetDemo::PlayerStateGetDemo(PlayerStateArg* arg)
    : PlayerState(arg)
{
    mItemModel = NULL;
    mItem = cGetItem_None;
    mGiverId = 0;
    mIsMessageClosed = false;
    mIsRental = false;
    mPrevState = -1;
    unk84 = NULL;
    mStartAngle = 0;
    const char* sFanfareItemGetMini2 = sFanfareItemGetMini;
    mAngleToCamera = 0;
    mFanfareName = sFanfareItemGetMini2;
}

PlayerStateGetDemo::~PlayerStateGetDemo()
{
    sead::ExpHeap* modelHeap = mPlayer->mStateMgr->mGetDemoEvent->mModelHeap;
    modelHeap->freeAll();
    GetItemModel* itemModel = mItemModel;
    if (itemModel && itemModel->mParam->mDemoKind == 3) mStateMgr->setGettingSword(false);
}

void PlayerStateMgr::setGettingSword(bool isOn)
{
    mIsGettingSword = isOn;
    if (isOn) mHeldItem = 0;
}

// Items that have a place on the item screen; it opens by itself to show them.
bool isItemScreenItem(GetItem item)
{
    switch (item - 9) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 10: case 11: case 12: case 17: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 39: case 43: case 44: case 45: case 46: case 47: case 48: case 64: case 65: case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 78: case 79: case 80: case 83: case 87:
        return true;
    case 9: case 13: case 14: case 15: case 16: case 18: case 19: case 20: case 21: case 22: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 40: case 41: case 42: case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 77: case 81: case 82: case 84: case 85: case 86: default:
        return false;
    }
}

bool giveItem(GetItem item, PlayerObject* player)
{
    s32 milkSlot;
    s32 bottleSlot;
    s32 redSlot;
    s32 blueSlot;
    s32 goldenBeeSlot;
    s32 beeSlot;
    s32 fairySlot;
    s32 messageSlot;
    s32 maturedSlot;
    s32 purpleSlot;
    s32 yellowSlot;
    switch (item) {
    case cGetItem_KeySmall:
        player->mItems.addSmallKey();
        break;
    case cGetItem_KeyBoss:
        player->mItems.addBossKey();
        break;
    case cGetItem_Compass:
        sMapMgr->mCourseInfo->setSavedFlag(0, true);
        break;
    case cGetItem_HeartContainer:
        player->addLifeMax(4);
        break;
    case cGetItem_RupeeRed:
        player->mItems.addRupees(0x14);
        break;
    case cGetItem_RupeeGreen:
        player->mItems.addRupees(1);
        break;
    case cGetItem_RupeeBlue:
        player->mItems.addRupees(5);
        break;
    case cGetItem_HeartParts:
        player->addHeartPiece();
        player->addLife(0x50, 1);
        break;
    case cGetItem_IceRod:
        player->mItems.setLevel(cItem_IceRod, 2);
        sMenuMgr->showNewItem(9);
        return true;
    case cGetItem_SandRod:
        player->mItems.setLevel(cItem_SandRod, 2);
        sMenuMgr->showNewItem(7);
        return true;
    case cGetItem_TornadeRod:
        player->mItems.setLevel(cItem_TornadeRod, 2);
        sMenuMgr->showNewItem(0xA);
        return true;
    case cGetItem_Bomb:
        player->mItems.setLevel(cItem_Bomb, 2);
        sMenuMgr->showNewItem(2);
        return true;
    case cGetItem_FireRod:
        player->mItems.setLevel(cItem_FireRod, 2);
        sMenuMgr->showNewItem(8);
        return true;
    case cGetItem_HookShot:
        player->mItems.setLevel(cItem_HookShot, 2);
        sMenuMgr->showNewItem(0xB);
        return true;
    case cGetItem_Boomerang:
        player->mItems.setLevel(cItem_Boomerang, 2);
        sMenuMgr->showNewItem(3);
        return true;
    case cGetItem_Hammer:
        player->mItems.setLevel(cItem_Hammer, 2);
        sMenuMgr->showNewItem(6);
        return true;
    case cGetItem_Bow:
        player->mItems.setLevel(cItem_Bow, 2);
        sMenuMgr->showNewItem(4);
        return true;
    case cGetItem_Shield: case cGetItem_RentalShield:
        player->mItems.setLevel(cItem_Shield, 2);
        break;
    case cGetItem_Bottle:
        bottleSlot = player->mItems.addBottle();
        sMenuMgr->showNewItem(bottleSlot + 0x12);
        return true;
    case cGetItem_PotionRed:
        redSlot = player->mItems.addPotionRed();
        sMenuMgr->showNewItem(redSlot + 0x12);
        return true;
    case cGetItem_PotionBlue:
        blueSlot = player->mItems.addPotionBlue();
        sMenuMgr->showNewItem(blueSlot + 0x12);
        return true;
    case cGetItem_StoneBeauty:
        player->mItems.setLevel(cItem_StoneBeauty, 2);
        break;
    case cGetItem_PendantPower:
        player->mItems.setLevel(cItem_PendantPower, 2);
        break;
    case cGetItem_PendantWisdom:
        player->mItems.setLevel(cItem_PendantWisdom, 2);
        break;
    case cGetItem_PendantCourage:
        player->mItems.setLevel(cItem_PendantCourage, 2);
        break;
    case cGetItem_Kandelaar:
        player->mItems.setLevel(cItem_Kandelaar, 2);
        sMenuMgr->showNewItem(0xC);
        return true;
    case cGetItem_SwordLv1:
        player->mItems.setLevel(cItem_Sword, 2);
        player->mItems.setLevel(cItem_SpecialMove, 2);
        player->mItemSlots[0].setItem(cItem_Sword, false, false);
        sMenuMgr->showNewItem(0);
        return true;
    case cGetItem_SwordLv2:
        player->mItems.setLevel(cItem_Sword, 3);
        sMenuMgr->showNewItem(0);
        return true;
    case cGetItem_SwordLv3:
        player->mItems.setLevel(cItem_Sword, 4);
        sMenuMgr->showNewItem(0);
        return true;
    case cGetItem_SwordLv4:
        player->mItems.setLevel(cItem_Sword, 5);
        sMenuMgr->showNewItem(0);
        return true;
    case cGetItem_Mizukaki:
        player->mItems.setLevel(cItem_Mizukaki, 2);
        break;
    case cGetItem_RentalIceRod:
        player->mItems.setLevel(cItem_IceRod, 1);
        sMenuMgr->showNewItem(9);
        break;
    case cGetItem_RentalSandRod:
        player->mItems.setLevel(cItem_SandRod, 1);
        sMenuMgr->showNewItem(7);
        break;
    case cGetItem_RentalTornadeRod:
        player->mItems.setLevel(cItem_TornadeRod, 1);
        sMenuMgr->showNewItem(0xA);
        break;
    case cGetItem_RentalBomb:
        player->mItems.setLevel(cItem_Bomb, 1);
        sMenuMgr->showNewItem(2);
        break;
    case cGetItem_RentalFireRod:
        player->mItems.setLevel(cItem_FireRod, 1);
        sMenuMgr->showNewItem(8);
        break;
    case cGetItem_RentalHookShot:
        player->mItems.setLevel(cItem_HookShot, 1);
        sMenuMgr->showNewItem(0xB);
        break;
    case cGetItem_RentalBoomerang:
        player->mItems.setLevel(cItem_Boomerang, 1);
        sMenuMgr->showNewItem(3);
        break;
    case cGetItem_RentalHammer:
        player->mItems.setLevel(cItem_Hammer, 1);
        sMenuMgr->showNewItem(6);
        break;
    case cGetItem_RentalBow:
        player->mItems.setLevel(cItem_Bow, 1);
        sMenuMgr->showNewItem(4);
        break;
    case cGetItem_RingRental:
        player->mItems.setLevel(cItem_RingRental, 2);
        break;
    case cGetItem_Bell:
        player->mItems.setLevel(cItem_Bell, 2);
        sMenuMgr->showNewItem(0xF);
        break;
    case cGetItem_RupeeGold:
        player->mItems.addRupees(0x12C);
        break;
    case cGetItem_RupeeSilver:
        player->mItems.addRupees(0x64);
        break;
    case cGetItem_PowerGlove:
        player->mItems.setLevel(cItem_PowerGlove, 2);
        break;
    case cGetItem_InsectNet:
        player->mItems.setLevel(cItem_InsectNet, 2);
        sMenuMgr->showNewItem(0xD);
        break;
    case cGetItem_PowerfulGlove:
        player->mItems.setLevel(cItem_PowerGlove, 3);
        break;
    case cGetItem_KinSta:
        player->mItems.addKinSta();
        break;
    case cGetItem_BadgeBee:
        player->mItems.setLevel(cItem_BadgeBee, 2);
        break;
    case cGetItem_GoldenBee: case cGetItem_GoldenBee2:
        goldenBeeSlot = player->mItems.addGoldenBee();
        sMenuMgr->showNewItem(goldenBeeSlot + 0x12);
        break;
    case cGetItem_HintGlasses:
        player->mItems.setLevel(cItem_HintGlasses, 2);
        sMenuMgr->showNewItem(0xE);
        break;
    case cGetItem_EscapeFruit:
        player->mItems.setLevel(cItem_EscapeFruit, 2);
        sMenuMgr->showNewItem(16);
        break;
    case cGetItem_StopFruit:
        player->mItems.setLevel(cItem_StopFruit, 2);
        sMenuMgr->showNewItem(0x11);
        break;
    case cGetItem_Bee:
        beeSlot = player->mItems.addBee();
        sMenuMgr->showNewItem(beeSlot + 0x12);
        break;
    case cGetItem_Fairy:
        fairySlot = player->mItems.addFairy();
        sMenuMgr->showNewItem(fairySlot + 0x12);
        break;
    case cGetItem_LiverBlue:
        sEventMgr->setFlag(0x38B, true);
        return player->mItems.addLiverBlue();
    case cGetItem_LiverPurple:
        sEventMgr->setFlag(0x38A, true);
        return player->mItems.addLiverPurple();
    case cGetItem_LiverYellow:
        sEventMgr->setFlag(0x38C, true);
        return player->mItems.addLiverYellow();
    case cGetItem_PackageSword:
        player->mItems.setLevel(cItem_PackageSword, 2);
        break;
    case cGetItem_ZeldaAmulet:
        player->mItems.setLevel(cItem_ZeldaAmulet, 2);
        break;
    case cGetItem_ClothesBlue:
        player->mItems.setLevel(cItem_Clothes, 3);
        break;
    case cGetItem_ClothesRed:
        player->mItems.setLevel(cItem_Clothes, 4);
        break;
    case cGetItem_HyruleShield:
        player->mItems.setLevel(cItem_Shield, 3);
        break;
    case cGetItem_OreYellow:
        player->mItems.setLevel(cItem_OreYellow, 2);
        sEventMgr->setFlag(0x3BB, true);
        break;
    case cGetItem_OreGreen:
        player->mItems.setLevel(cItem_OreGreen, 2);
        sEventMgr->setFlag(0x3BB, true);
        break;
    case cGetItem_OreBlue:
        player->mItems.setLevel(cItem_OreBlue, 2);
        sEventMgr->setFlag(0x3BB, true);
        break;
    case cGetItem_GanbariPowerUp: case cGetItem_TriforceCourage:
        break;
    case cGetItem_Pouch:
        player->mItems.setLevel(cItem_Pouch, 2);
        sMenuMgr->showNewItem(0x27);
        break;
    case cGetItem_DashBoots:
        player->mItems.setLevel(cItem_DashBoots, 2);
        break;
    case cGetItem_OreRed:
        player->mItems.setLevel(cItem_OreRed, 2);
        sEventMgr->setFlag(0x3BB, true);
        break;
    case cGetItem_MessageBottle:
        messageSlot = player->mItems.addMessageBottle();
        sEventMgr->setFlag(0x394, true);
        sMenuMgr->showNewItem(messageSlot + 0x12);
        break;
    case cGetItem_MilkMatured:
        maturedSlot = player->mItems.changeMessageToMilk();
        sMenuMgr->showNewItem(maturedSlot + 0x12);
        break;
    case cGetItem_PotionPurple:
        purpleSlot = player->mItems.addPotionPurple();
        sMenuMgr->showNewItem(purpleSlot + 0x12);
        break;
    case cGetItem_PotionYellow:
        yellowSlot = player->mItems.addPotionYellow();
        sMenuMgr->showNewItem(yellowSlot + 0x12);
        break;
    case cGetItem_IceRodLv2:
        player->mItems.setLevel(cItem_IceRod, 3);
        sMenuMgr->showNewItem(9);
        break;
    case cGetItem_SandRodLv2:
        player->mItems.setLevel(cItem_SandRod, 3);
        sMenuMgr->showNewItem(7);
        break;
    case cGetItem_TornadeRodLv2:
        player->mItems.setLevel(cItem_TornadeRod, 3);
        sMenuMgr->showNewItem(0xA);
        break;
    case cGetItem_BombLv2:
        player->mItems.setLevel(cItem_Bomb, 3);
        sMenuMgr->showNewItem(2);
        break;
    case cGetItem_FireRodLv2:
        player->mItems.setLevel(cItem_FireRod, 3);
        sMenuMgr->showNewItem(8);
        break;
    case cGetItem_HookShotLv2:
        player->mItems.setLevel(cItem_HookShot, 3);
        sMenuMgr->showNewItem(0xB);
        break;
    case cGetItem_BoomerangLv2:
        player->mItems.setLevel(cItem_Boomerang, 3);
        sMenuMgr->showNewItem(3);
        break;
    case cGetItem_HammerLv2:
        player->mItems.setLevel(cItem_Hammer, 3);
        sMenuMgr->showNewItem(6);
        break;
    case cGetItem_BowLv2:
        player->mItems.setLevel(cItem_Bow, 3);
        sMenuMgr->showNewItem(4);
        break;
    case cGetItem_SpecialMove:
        player->mItems.setLevel(cItem_SpecialMove, 3);
        break;
    case cGetItem_Milk:
        milkSlot = player->mItems.addMilk();
        sMenuMgr->showNewItem(milkSlot + 0x12);
        break;
    case cGetItem_KandelaarLv2:
        player->mItems.setLevel(cItem_Kandelaar, 3);
        sMenuMgr->showNewItem(0xC);
        break;
    case cGetItem_InsectNetLv2:
        player->mItems.setLevel(cItem_InsectNet, 3);
        sMenuMgr->showNewItem(0xD);
        break;
    case cGetItem_GanbariTubo:
        player->refillMagic();
        break;
    case cGetItem_RupeePurple:
        player->mItems.addRupees(0x32);
        break;
    case cGetItem_BowLight:
        player->mItems.setLevel(cItem_BowLight, 2);
        sMenuMgr->showNewItem(5);
        break;
    case cGetItem_Heart:
        player->addLife(4, 1);
        break;
    case cGetItem_RentalSandRodFirst:
        player->mItems.setLevel(cItem_SandRod, 1);
        break;
    case cGetItem_None: case cGetItem_RingHekiga: default:
        return false;
    }
    return true;
}

void GetItemModel::setVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void GetItemModel::startEffect()
{
    s32 b3c[10];
    mPlayer->mEventPlayer.setVariation(field<s32>(mParam, 0xE4));
    PlayerObject* player = mPlayer;
    if (!player->mEventPlayer.mEffects) {
        mEffect.mEvent = NULL;
        mEffect.mId = 0;
    } else {
        xlink::EventELink* event = mEffect.mEvent;
        if (event && event->mId == mEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b3c + 4), player->mEventPlayer.mEffects, "Get");
        copy<2>(&mEffect, (void*)((s32)b3c + 4));
    }
    sead::Vector3f* at = sCameraMgr->getAt();
    ((sead::Vector3f*)b3c)->setAdd(*at, mParam->mOffset);
    copy<3>((void*)((s32)b3c + 0x18), b3c);
    ((sead::Vector3f*)b3c)->setAdd(*(sead::Vector3f*)((s32)b3c + 0x18), sGetItemEffectOffset);
    copy<3>((void*)((s32)b3c + 0xC), b3c);
    xlink::EventELink* event2 = mEffect.mEvent;
    if (event2 && event2->mId == mEffect.mId) event2->setPosition((sead::Vector3f*)((s32)b3c + 0xC));
}

void GetItemModel::fadeEffect()
{
    xlink::EventELink* event = mEffect.mEvent;
    if (!event || event->mId != mEffect.mId) return;
    event->mFlags = event->mFlags & ~0x44 | 8;
    event->killEmitterSet();
}
