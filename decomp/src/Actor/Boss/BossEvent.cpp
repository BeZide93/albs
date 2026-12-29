#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossDieStep.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/BossEventCalcDelegate.hpp"
#include "Actor/Boss/BossEventStep.hpp"
#include "Actor/Boss/EnemyMediumGanonWait.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/EventDelegateTypes.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/WaitEvent.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

BossEvent::BossEvent(ActorBase* owner, bool watchesLife)
    : mOwner((Actor*)owner),
      mEnemy(sead::DynamicCast<EnemyBase>(owner)),
      mCameraEvent(new CameraEvent("\203\173\203\130\216\200\226\123\211\211\217\157\203\103\203\170\203\223\203\147" /* ボス死亡演出イベント */, owner->mId, 6, true)),
      mWaitEvent(new WaitEvent(0, 6)),
      mEventCameraParam(15),
      mDieCameraParam(15),
      mCameraParam(15),
      mStartFrames(-1),
      mEndFrames(-1),
      mCameraTarget(NULL),
      mCameraDelegate(NULL),
      mWaitStartDelegate(this, &BossEvent::onWaitStart),
      mWaitEndDelegate(this, &BossEvent::onWaitEnd),
      mDieCameraEndDelegate(this, &BossEvent::onDieCameraEnd),
      mCameraEndDelegate(this, &BossEvent::onCameraEnd),
      mExplosionTimer(385, 1.0f),
      mDieEndTimer(300, 1.0f),
      unkE8(0),
      mDieStep(cBossDieStep_None),
      mStep(cBossEventStep_None),
      mCameraMode(cBossCameraMode_Fixed),
      unkF5(0),
      mIsEndDelayed(false),
      mSkipsExplosion(false),
      mStopsEffects(false),
      mWatchesLife(watchesLife),
      mCanInterrupt(false),
      mIsPlayerStopped(false),
      mHasCheckedEnemies(false)
{
    const f32 cMax = 3.40282347e38f;
    mModelBox.mMin.x = cMax;
    mModelBox.mMin.y = cMax;
    mModelBox.mMin.z = cMax;
    mModelBox.mMax.x = -cMax;
    mModelBox.mMax.y = -cMax;
    mModelBox.mMax.z = -cMax;

    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mIsRegistered = false;
    BossEventCalcDelegate* calcDelegate = new (&mEventReceiver.mDefaultDelegate) BossEventCalcDelegate(this, &BossEvent::onEventCalc);
    mEventReceiver.mDelegate = (EventDelegate*)calcDelegate;

    mWaitEvent->mStartCallback = (EventCallback*)&mWaitStartDelegate;
    mWaitEvent->mEndCallback = (EventCallback*)&mWaitEndDelegate;
    sEventMgr->addReceiver(&mEventReceiver);
}

BossEvent::~BossEvent()
{
    bool wasPlayerStopped = mIsPlayerStopped;
    if (wasPlayerStopped) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) sPlayerMgr2->setPlayerActiveInEvents();
        mIsPlayerStopped = false;
    }
    if (mEventReceiver.mIsRegistered) {
        sead::ListImpl* list = mEventReceiver.mList;
        if (list) {
            mEventReceiver.mList = NULL;
            mEventReceiver.mListNode.erase();
            list->mCount--;
        }
        mEventReceiver.mIsRegistered = false;
    }
}

void EnemyMediumGanonWait::onWaitEnd()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->setPlayerActiveInEvents();
    EffectSystem* sEffectSystem2 = sEffectSystem;
    if (sEffectSystem2) sEffectSystem2->mIsPaused = false;
    mStep = 0;
}

void EnemyMediumGanonWait::onWaitStart()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->clearPlayerActiveInEvents();
    EffectSystem* sEffectSystem2 = sEffectSystem;
    if (sEffectSystem2) sEffectSystem2->mIsPaused = true;
}

void EnemyMediumGanonWait::onEventCalc(Event* event)
{
    if (mStep == 1 && mWaitEvent->request((u16)mFrames)) mStep = 2;
}
