#include "Actor/Npc/NpcShopManKinStaStates.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjKinSta10.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/TalkFlowPlayerParts.hpp"
#include "Field/MapField.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmEvent.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 data_007279D0;

void NpcShopManKinSta::enterAbsorbPre()
{
    f32 x = mStartPosition.x;
    f32 y = mStartPosition.y;
    f32 z = mStartPosition.z;
    EaseOutAngle* easeOut = mEaseOut;
    easeOut->mFrom = 0.0f;
    easeOut->mTo = -1.0f;
    easeOut->mStep = 0.05f;
    easeOut->mValue = 0.0f;
    easeOut->mProgress = 0.0f;
    playAnim(3, -1);
    mPosition.x = x;
    mPosition.y = y;
    mPosition.z = z;
    playSE(sead::SafeString("SE_ShopManKinSta_VACUUM_PRE"), NULL);
    sSoundMgr->runBgmEvent(cBgmEvent_KinStaAbsorb);
    MapField* mapField = mMapField;
    if (mapField) mapField->playMapAnim(*(mAbsorbsPlayer ? &sNpcShopManKinStaAbsorbPlayerMapAnimName : &sNpcShopManKinStaAbsorbMapAnimName));
}

void NpcShopManKinSta::executePowerUpSelect()
{
    if (!sMenuMgr->isSelectPowerUpClosed()) return;
    ItemId selectedPowerUp = sMenuMgr->getSelectedPowerUp();
    if (selectedPowerUp == cItem_Num) {
        mIsSelectCanceled = true;
    } else {
        mSelectedItem = selectedPowerUp;
    }
    mIsActionDone = true;
    startSpeaking();
}

void NpcShopManKinSta::executeChangeKinSta10()
{
    if ((s32)mStateMachine.mTimer != 0x78) return;
    s32 v = (s32)(((s64)0x66666667 * getDeliveredKinStaNum()) >> 32);
    s32 index = (v >> 2) - (v >> 0x1F) - 1;
    if (index < 0) {
        index = 0;
    } else if (index > 9) {
        index = 9;
    }
    ObjKinSta10::create(&mKinSta10Positions[safeIndex(index, 0xA)], mId);
    mIsActionDone = true;
    startSpeaking();
}

void NpcShopManKinSta::enterWalkKinSta()
{
    s32 deliveredNum = getDeliveredKinStaNum();
    s32 v2 = (s32)(((s64)0x66666667 * deliveredNum) >> 32);
    s32 v3 = -((v2 >> 2) - (v2 >> 0x1F));
    s32 standingNum = deliveredNum + v3 * 0xA;
    if (standingNum < 0) {
        standingNum = 0;
    } else if (standingNum > 0xA) {
        standingNum = 0xA;
    }
    mKinStaNum = standingNum;
    s32 kinStaNum = sPlayerMgr->getKinStaNum();
    mWalkingKinStaNum = kinStaNum;
    s32 freeNum = 0xA - mKinStaNum;
    if (kinStaNum < 0) {
        kinStaNum = 0;
    } else if (freeNum < kinStaNum) {
        kinStaNum = freeNum;
    }
    mWalkingKinStaNum = kinStaNum;
    sPlayerMgr->useKinSta((u8)kinStaNum);
}

void NpcShopManKinSta::enterAbsorbAfter()
{
    f32 x = mStartPosition.x;
    f32 y = mStartPosition.y;
    f32 x2 = mStartPosition.z + -1.0f;
    EaseOutAngle* easeOut = mEaseOut;
    easeOut->mFrom = -1.0f;
    easeOut->mTo = 0.0f;
    easeOut->mStep = 0.05f;
    easeOut->mValue = -1.0f;
    easeOut->mProgress = 0.0f;
    playAnim(3, -1);
    mPosition.z = x2;
    mPosition.x = x;
    mPosition.y = y;
    playSE(sead::SafeString("SE_ShopManKinSta_RETURN"), NULL);
}

void NpcShopManKinSta::executeWalkKinStaAfter()
{
    if ((s32)mStateMachine.mTimer <= 0x3C) return;
    mIsActionDone = true;
    startSpeaking();
}

void NpcShopManKinSta::enterPowerUpSelect()
{
    sMenuMgr->openSelectPowerUp();
    mIsSelectCanceled = false;
}

void NpcShopManKinSta::enterChangeKinSta10()
{
    sead::Vector3f jumpTarget;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    s32 v = (s32)(((s64)0x66666667 * getDeliveredKinStaNum()) >> 32);
    s32 v2 = (v >> 2) - (v >> 0x1F) - 1;
    if (v2 < 0) {
        v2 = 0;
    } else if (v2 > 9) {
        v2 = 9;
    }
    sead::Vector3f* position = &mKinSta10Positions[0];
    if ((u32)v2 < 0xA) {
        v2 *= 3;
        position = (sead::Vector3f*)((u8*)position + v2 * 4);
    }
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    while (actors != end) {
        v2 = data_007279D0;
        ActorBase* actors2 = *actors;
        if ((v2 & 1) == 0) {
            v2 = __cxa_guard_acquire((s32*)&data_007279D0);
            if (v2 != 0) {
                data_007279D4 = (s32)data_006F6314;
                v2 = (s32)&data_007279D0;
            }
        }
        if (actors2) {
            v2 = actors2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_007279D4);
            if (v2 != 0) goto L3F;
        }
        actors2 = NULL;
    L3F:;
        if (actors2) {
            u32 delay = sPadMgr->mRandom.getU32(0x1E);
            jumpTarget.y = y;
            jumpTarget.x = 0.6f - sPadMgr->mRandom.getF32() * 1.2f + x;
            jumpTarget.z = 0.6f - sPadMgr->mRandom.getF32() * 1.2f + z;
            ((ObjKinSta*)actors2)->startJump(&jumpTarget, delay, 0x64);
        }
        actors = &actors[1];
    }
}

void NpcShopManKinSta::enterWalkKinStaAfter()
{

}
