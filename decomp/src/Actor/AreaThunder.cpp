#include "Actor/AreaThunder.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapDungeon.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void AreaThunder::postCalc(s32 result)
{
    f32 nextBrightness;
    RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(sEventMgr->mCurrent);
    if (roomChangeEvent && roomChangeEvent->mKind == cRoomChangeKind_Menu) {
        if ((u8)mStateMachine.mState == cState_On) mStateMachine.change(cState_Off);
        if (mTimer == 1) mTimer = 2;
    }
    mStateMachine.execute();
    if (!mMapModel || mMaterial < 0) return;
    f32 targetBrightness = mTargetBrightness;
    f32 brightness = mBrightness;
    f32 step = (targetBrightness - brightness) * 0.2f;
    if (!(0.0f < step)) step = -step;
    if (step < 0.01f) {
        step = 0.01f;
    } else if (step > 3.40282347e38f) {
        step = 3.40282347e38f;
    }
    if (!(brightness < targetBrightness)) {
        if (!(brightness > targetBrightness)) goto L7B;
        nextBrightness = brightness - step;
        if (!(nextBrightness <= targetBrightness) && !(nextBrightness > brightness)) goto L7A;
    } else {
        nextBrightness = brightness + step;
        if (!(targetBrightness <= nextBrightness) && !(brightness > nextBrightness)) goto L7A;
    }
    mBrightness = targetBrightness;
    goto L7B;
L7A:;
    mBrightness = nextBrightness;
L7B:;
    mMapModel->setMaterialFlag400(1, mMaterial);
    f32 x12 = mBrightness * 255.0f;
    s32 alphaByte = toInt(x12);
    if ((f32)alphaByte != x12 && !(0.0f <= x12)) alphaByte--;
    mMapModel->setMaterialAlpha(mMaterial, 0, (u8)alphaByte);
}

void AreaThunder::enterOff()
{
    setFlag(0, false);
    s32 materialKind = mMaterialKind;
    if (materialKind >= 0) mTargetBrightness = *sThunderBrightness[materialKind * 2];
    mTimer = (s32)sGlobalRandom->getU32(0x96) + 0x1E;
}

void AreaThunder::executeOn()
{
    s32 v = mTimer - 1;
    mTimer = v;
    if (v != 0) return;
    mStateMachine.change(cState_Off);
}

void AreaThunder::executeOff()
{
    s32 v = mTimer - 1;
    mTimer = v;
    if (v != 0) return;
    mStateMachine.change(cState_On);
}

AreaThunder::AreaThunder(ActorParam* param)
    : Actor(param)
{
    s32 string2[2];
    s32 string[2];
    mStateMachine.mOwner = NULL;
    mTimer = 0;
    mMapModel = NULL;
    mMaterial = 0;
    mMaterialKind = 0;
    mBrightness = 0.125f;
    mTargetBrightness = 0.125f;
    if (param->mLinkCount != 0) {
        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(param->mLinks[0], 0);
        if (actorBase) {
            MapDungeon* mapDungeon = sead::DynamicCast<MapDungeon>(actorBase);
            if (mapDungeon) {
                mMapModel = mapDungeon->mModel;
                s16 args = param->mArgs[0];
                if (args == 1) {
                    new (((sead::SafeString*)string)) sead::SafeString("m_shadow");
                    mMaterial = mMapModel->findMaterial((*(sead::SafeString*)string));
                    mMaterialKind = 0;
                } else if (args == 2) {
                    new (((sead::SafeString*)string2)) sead::SafeString("m_shine");
                    mMaterial = mMapModel->findMaterial((*(sead::SafeString*)string2));
                    mMaterialKind = 1;
                } else {
                    mMaterial = -1;
                    if (mMaterialKind < 0) goto L4E;
                }
                f32 sThunderBrightness2 = *sThunderBrightness[mMaterialKind * 2];
                mTargetBrightness = sThunderBrightness2;
                mBrightness = sThunderBrightness2;
            }
        }
    }
L4E:;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Off, "cState_Off", &AreaThunder::enterOff, &AreaThunder::executeOff, NULL);
    mStateMachine.registerState(cState_On, "cState_On", &AreaThunder::enterOn, &AreaThunder::executeOn, NULL);
    mStateMachine.change(cState_Off);
}

AreaThunder::~AreaThunder()
{
    setFlag(0, false);
}
