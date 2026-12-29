#include "Scene/SceneEnvMgrActive.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/AreaSceneEnv.hpp"
#include "Scene/SceneEnv.hpp"
#include "Scene/SceneEnvScope.hpp"
#include "Types.hpp"

// Tells every room which env its area has and loads the light sets of all envs in use.
void SceneEnvMgr::assignRoomEnvs()
{
    s32 envIndex;
    MapRoom* mapRoom;
    s32 j;
    s16 placementId;
    AreaSceneEnv* areaEnvs;
    s32 areaEnvNum;
    AreaSceneEnv* areaSceneEnv;
    s32 k;
    s16* areaIds;
    s32 areaIdNum;
    s16* areaId;
    bool isEnvAdded;
L0_0:;
    LightMgr* sLightMgr2 = sLightMgr;
    MapRooms* rooms = sMapMgr->mRooms;
    bool isAdded = sLightMgr2->addTransition(-1);
    if (!isAdded) goto L10;
LD:;
    loadLightSets(-1);
L10:;
    s32 i = 0;
    if (rooms->mRoomNum <= 0) goto L58;
L16:;
    envIndex = -1;
L1A:;
    if (rooms->mRoomNum > i) goto L23;
    goto L1D;
L23:;
    mapRoom = &rooms->mRooms[i];
    goto L27;
L1D:;
    mapRoom = NULL;
L27:;
    j = 0;
    if (mAreaEnvNum <= 0) goto L4A;
L2B:;
    placementId = mapRoom->mParam.mPlacementId;
    areaEnvs = mAreaEnvs;
    areaEnvNum = mAreaEnvNum;
L2E:;
    areaSceneEnv = (u32)areaEnvNum <= (u32)j ? areaEnvs : &areaEnvs[j];
    k = 0;
    if (areaSceneEnv->mAreaIdNum <= 0) goto L47;
L38:;
    areaIds = areaSceneEnv->mAreaIds;
    areaIdNum = areaSceneEnv->mAreaIdNum;
L3C:;
    areaId = (u32)areaIdNum > (u32)k ? &areaIds[k] : areaIds;
    if (*areaId != placementId) goto L44;
    goto L42;
L44:;
    k++;
    if (areaIdNum > k) goto L3C;
L47:;
    j++;
    if (areaEnvNum > j) goto L2E;
    goto L4A;
L42:;
    envIndex = j;
L4A:;
    mapRoom->mSceneEnvIndex = envIndex;
    isEnvAdded = sLightMgr2->addTransition(envIndex);
    if (!isEnvAdded) goto L54;
L51:;
    loadLightSets(envIndex);
L54:;
    i++;
    if (rooms->mRoomNum > i) goto L1F;
    goto L58;
L1F:;
    envIndex = -1;
    if (i >= 0) goto L1A;
    goto L1D;
L58:;
}

void SceneEnvMgr::chooseAreaEnv()
{
    bool isScopedFlagOn;
    bool isFlagOn;
    mOrderNum = 0;
    s32 envIndex = 0;
    if (mAreaEnvNum > 0) {
        do {
            AreaSceneEnv* areaSceneEnv = (u32)mAreaEnvNum <= (u32)envIndex ? mAreaEnvs : &mAreaEnvs[envIndex];
            envIndex++;
            areaSceneEnv->mIsSwitchedOn = false;
        } while (mAreaEnvNum > envIndex);
    }
    s32 usesFlags = 0;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) usesFlags = sMapMgr2->isFlagOn(1, 4);
    mAreaEnvIndex = -1;
    s32 i = 0;
    if (mAreaEnvNum > 0) {
        do {
            AreaSceneEnv* areaSceneEnv2 = (u32)mAreaEnvNum <= (u32)i ? mAreaEnvs : &mAreaEnvs[i];
            if (areaSceneEnv2->mScope >= cSceneEnvScope_Object || areaSceneEnv2->mFlagKind < 0) {
                s16 areaId = mAreaId;
                s32 j = 0;
                if (areaSceneEnv2->mAreaIdNum > 0) {
                    s16* areaIds = areaSceneEnv2->mAreaIds;
                    s32 areaIdNum = areaSceneEnv2->mAreaIdNum;
                    for (;;) {
                        s16* envAreaId = (u32)areaIdNum > (u32)j ? &areaIds[j] : areaIds;
                        if (*envAreaId == areaId) break;
                        j++;
                        if (areaIdNum <= j) goto L81;
                    }
                    if (areaSceneEnv2->mFlagKind >= 0) {
                        if (!sMapMgr2) {
                            isFlagOn = false;
                        } else {
                            isFlagOn = sMapMgr2->isFlagOn(areaSceneEnv2->mFlagIndex, (u8)areaSceneEnv2->mFlagKind);
                        }
                        if ((-usesFlags & (s32)sMapMgr2) == 0 || areaSceneEnv2->mFlagValue != isFlagOn) goto L81;
                        areaSceneEnv2->mIsSwitchedOn = true;
                    }
                    s32 areaEnvIndex = mAreaEnvIndex;
                    if (areaEnvIndex >= 0) {
                        AreaSceneEnv* areaEnvs = mAreaEnvs;
                        if ((u32)mAreaEnvNum > (u32)areaEnvIndex) areaEnvs = &areaEnvs[areaEnvIndex];
                        s8 flagKind = areaSceneEnv2->mFlagKind;
                        s8 bestFlagKind = areaEnvs->mFlagKind;
                        if (flagKind <= bestFlagKind && (flagKind != bestFlagKind || areaSceneEnv2->mFlagIndex <= areaEnvs->mFlagIndex)) goto L81;
                    }
                    mAreaEnvIndex = i;
                }
            } else {
                if (!sMapMgr2) {
                    isScopedFlagOn = false;
                } else {
                    isScopedFlagOn = sMapMgr2->isFlagOn(areaSceneEnv2->mFlagIndex, (u8)areaSceneEnv2->mFlagKind);
                }
                if ((-usesFlags & (s32)sMapMgr2) != 0 && areaSceneEnv2->mFlagValue == isScopedFlagOn) {
                    mAreaEnvIndex = i;
                    areaSceneEnv2->mIsSwitchedOn = true;
                    break;
                }
            }
        L81:;
            i++;
        } while (mAreaEnvNum > i);
        s32 areaEnvIndex2 = mAreaEnvIndex;
        if (areaEnvIndex2 >= 0) {
            s32 orderNum = mOrderNum;
            if (mOrderNumMax > orderNum) {
                s16* order = mOrder;
                mOrderNum = orderNum + 1;
                order[orderNum] = areaEnvIndex2;
            }
        }
    }
    updateSwitches(false);
}

void SceneEnvMgr::updateSwitches(bool appliesChange)
{
    s32 i;
    s32 newEnvIndex;
    AreaSceneEnv* newEnv;
    s32 changeFrames;
    s32 isFlagOn;
    s32 usesFlags = 0;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) usesFlags = sMapMgr2->isFlagOn(1, 4);
    s32 orderNum = mOrderNum;
    if (orderNum != 0) {
        s16 order = mOrder[orderNum - 1];
        if (order >= 0) {
            if (usesFlags == 0) goto L80;
            AreaSceneEnv* areaSceneEnv = (u32)mAreaEnvNum <= (u32)order ? mAreaEnvs : &mAreaEnvs[order];
            if (areaSceneEnv->mFlagKind >= 0) {
                bool isOrderFlagOn = sMapMgr2->isFlagOn(areaSceneEnv->mFlagIndex, (u8)areaSceneEnv->mFlagKind);
                if (areaSceneEnv->mFlagValue != isOrderFlagOn) {
                    areaSceneEnv->mIsSwitchedOn = false;
                    s32 orderNum2 = mOrderNum;
                    if (orderNum2 > 0) mOrderNum = orderNum2 - 1;
                }
            }
        }
    }
    i = 0;
    while (usesFlags != 0) {
        s32 areaEnvNum = mAreaEnvNum;
        s32 v5 = i;
        if (areaEnvNum <= v5) break;
        AreaSceneEnv* areaSceneEnv2 = (u32)areaEnvNum <= (u32)v5 ? mAreaEnvs : &mAreaEnvs[i];
        if (areaSceneEnv2->mFlagKind >= 0) {
            AreaSceneEnv* areaSceneEnv3 = (u32)areaEnvNum <= (u32)i ? mAreaEnvs : &mAreaEnvs[i];
            isFlagOn = sMapMgr2->isFlagOn(areaSceneEnv3->mFlagIndex, (u8)areaSceneEnv3->mFlagKind);
            if (areaSceneEnv3->mScope == cSceneEnvScope_Object) {
                s16 areaId = mAreaId;
                s32 j = 0;
                if (areaSceneEnv3->mAreaIdNum <= 0) goto L77;
                s16* areaIds = areaSceneEnv3->mAreaIds;
                s32 areaIdNum = areaSceneEnv3->mAreaIdNum;
                for (;;) {
                    s16* envAreaId = (u32)areaIdNum > (u32)j ? &areaIds[j] : areaIds;
                    if (*envAreaId == areaId) break;
                    j++;
                    if (areaIdNum <= j) goto L77;
                }
            }
            if (!areaSceneEnv3->mIsSwitchedOn && areaSceneEnv3->mFlagValue == isFlagOn) {
                areaSceneEnv3->mIsSwitchedOn = true;
                s32 orderNum3 = mOrderNum;
                s32 newOrder = (s16)i;
                if (orderNum3 < mOrderNumMax) {
                    s16* order2 = mOrder;
                    mOrderNum = orderNum3 + 1;
                    order2[orderNum3] = newOrder;
                }
            }
        }
    L77:;
        i++;
    }
    if (mOrderNum == 0) {
        newEnvIndex = -1;
        goto L85;
    }
L80:;
    newEnvIndex = mOrder[mOrderNum - 1];
L85:;
    AreaSceneEnv* oldEnv = (AreaSceneEnv*)mAreaEnvIndex;
    if ((u32)(s32)oldEnv != (u32)newEnvIndex) {
        if ((s32)oldEnv < 0) {
            oldEnv = NULL;
        } else {
            oldEnv = (u32)mAreaEnvNum <= (u32)(s32)oldEnv ? mAreaEnvs : &mAreaEnvs[(s32)oldEnv];
        }
        if (newEnvIndex < 0) {
            newEnv = NULL;
        } else {
            newEnv = (u32)mAreaEnvNum <= (u32)newEnvIndex ? mAreaEnvs : &mAreaEnvs[newEnvIndex];
        }
        mAreaEnvIndex = newEnvIndex;
        if (appliesChange) {
            if (newEnv) {
                s32 v9 = (s32)((u8*)newEnv + 0x500);
                if (field<s8>(v9, 0x78) >= 0) {
                    changeFrames = field<s16>(v9, 0x74);
                    goto LB3;
                }
            }
            if (oldEnv) {
                s32 v11 = (s32)((u8*)oldEnv + 0x500);
                if (field<s8>(v11, 0x78) >= 0) {
                    changeFrames = field<s16>(v11, 0x74);
                    goto LB3;
                }
            }
            changeFrames = 0;
        LB3:;
            mChangeFrameNum = changeFrames;
            MapRoom* mapRoom = sMapMgr->findCurrentRoom();
            s32 changeFrameNum = changeFrames;
            if (mapRoom) mapRoom->mSceneEnvIndex = newEnvIndex;
            mAreaEnvIndex = newEnvIndex;
            sLightMgr->changeEnvironment(newEnvIndex, (f32)changeFrameNum);
            applyLightFollowers();
            applyLights();
            applyFilter();
            applyEffectLightParams();
        }
    }
}

// Hands the active env's kind of following light and its two fixed lights to the lights of the player and of the dark.
void SceneEnvMgr::applyLightFollowers()
{
    f32 x0;
    f32 x1;
    f32 x2;
    sead::Vector3f* direction;
    SceneEnv* fixedEnv;
    AreaSceneEnv* areaSceneEnv;
    DarkLightFollower* darkLights2;
    LightFollower* playerLights5;
    s32 j;
    s32 isScoped;
    f32 x;
    s32 i;
    SceneEnv* activeEnv;
    s8 followKind2;
    LightFollower* playerLights2;
    F3 q1;
    F3 q2;
    F3 q3;
    s32 areaEnvIndex = mAreaEnvIndex;
    SceneEnv** activeEnvs = &mActiveEnvs[0];
    if (areaEnvIndex < 0) {
        areaSceneEnv = NULL;
        isScoped = (s32)areaSceneEnv;
    } else {
        s32 areaEnvNum = mAreaEnvNum;
        areaSceneEnv = (u32)areaEnvNum <= (u32)areaEnvIndex ? mAreaEnvs : &mAreaEnvs[areaEnvIndex];
        isScoped = 0;
        if (areaSceneEnv) {
            SceneEnvScope scope = areaSceneEnv->mScope;
            if (scope < cSceneEnvScope_Object) {
                areaSceneEnv = NULL;
                isScoped = 1;
                activeEnvs[safeIndex(scope, 3)] = (u32)areaEnvNum <= (u32)areaEnvIndex ? mAreaEnvs : &mAreaEnvs[areaEnvIndex];
            }
        }
    }
    LightFollower* playerLights = sLightMgr->mTransition->mPlayerLights;
    if (playerLights) {
        playerLights->mKind = 0;
        q1 = vcall<F3>(playerLights, 0x14);
        x0 = q1.v[0];
        x1 = q1.v[1];
        x2 = q1.v[2];
    }
    if (areaSceneEnv) {
        s8 followKind = areaSceneEnv->mFollowKind;
        if (followKind > 0) {
            LightFollower* playerLights3 = sLightMgr->mTransition->mPlayerLights;
            if (!playerLights3) goto L5C;
            playerLights3->mKind = followKind;
            q3 = vcall<F3>(playerLights3, 0x14, (s32)playerLights3);
            x0 = q3.v[0];
            x1 = q3.v[1];
            x2 = q3.v[2];
            goto L5C;
        }
    }
    i = 2;
    for (;;) {
        activeEnv = activeEnvs[safeIndex(i, 3)];
        if (activeEnv->mFollowKind > 0) break;
        i--;
        if (i < 0) goto L5C;
    }
    followKind2 = activeEnv->mFollowKind;
    playerLights2 = sLightMgr->mTransition->mPlayerLights;
    if (playerLights2) {
        playerLights2->mKind = followKind2;
        q2 = vcall<F3>(playerLights2, 0x14);
        x0 = q2.v[0];
        x1 = q2.v[1];
        x2 = q2.v[2];
    }
L5C:;
    u8* fixedLightFlags = &areaSceneEnv->mFixedLightFlags;
    for (j = 0; j < 2; j++) {
        s32 isFixed = 0;
        if (!areaSceneEnv || (*fixedLightFlags & lsl(1, j)) == 0) {
            s32 lightBit = lsl(1, j);
            s32 k = 2;
            for (;;) {
                fixedEnv = activeEnvs[safeIndex(k, 3)];
                if ((fixedEnv->mFixedLightFlags & lightBit) != 0) break;
                k--;
                if (k < 0) goto L7E;
            }
            isFixed = 1;
            direction = &fixedEnv->mFixedLightDirections[0];
            if ((u32)j >= 2) goto L6A;
        } else {
            isFixed = 1;
            direction = &areaSceneEnv->mFixedLightDirections[0];
            if ((u32)j >= 2) goto L6A;
        }
        direction = &direction[j];
    L6A:;
        x0 = direction->x;
        x1 = direction->y;
        x2 = direction->z;
    L7E:;
        LightMgr* sLightMgr2 = sLightMgr;
        s32 lightIndex = j == 0 ? 1 : 2;
        DarkLightFollower* darkLights = sLightMgr2->mTransition->mDarkLights;
        if (darkLights && lightIndex != 0) {
            u16 flags = darkLights->mFlags;
            s32 darkFlag = (u16)lsl(1, lightIndex == 2 ? 5 : 4);
            darkLights->mFlags = isFixed != 0 ? darkFlag | flags : flags & ~darkFlag;
        }
        LightFollower* playerLights4 = sLightMgr2->mTransition->mPlayerLights;
        if (!playerLights4 || lightIndex == 0) {
            if (isFixed == 0) goto LBB;
        } else {
            s32 playerFlag = (u16)lsl(1, lightIndex == 2 ? 5 : 4);
            if (isFixed == 0) {
                playerLights4->mFlags &= ~playerFlag;
                goto LBB;
            }
            playerLights4->mFlags = playerFlag | playerLights4->mFlags;
        }
        darkLights2 = sLightMgr2->mTransition->mDarkLights;
        if (darkLights2) {
            sead::Vector3f* darkPosition = &darkLights2->mPositions[safeIndex(lightIndex, 3)];
            darkPosition->x = x0;
            darkPosition->y = x1;
            darkPosition->z = x2;
        }
        playerLights5 = sLightMgr2->mTransition->mPlayerLights;
        if (playerLights5) {
            sead::Vector3f* playerPosition = &playerLights5->mPositions[safeIndex(lightIndex, 3)];
            playerPosition->x = x0;
            playerPosition->y = x1;
            playerPosition->z = x2;
        }
    LBB:;
    }
    if (isScoped != 0) {
        s32 areaEnvIndex2 = mAreaEnvIndex;
        SceneEnv** scopeEnvs = &mScopeEnvs[0];
        SceneEnvScope scope2 = ((u32)mAreaEnvNum <= (u32)areaEnvIndex2 ? mAreaEnvs : &mAreaEnvs[areaEnvIndex2])->mScope;
        if ((u32)scope2 < 3) {
            scopeEnvs = &scopeEnvs[scope2];
            activeEnvs = &activeEnvs[scope2];
        }
        *activeEnvs = *scopeEnvs;
    }
}
