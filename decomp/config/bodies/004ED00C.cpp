ActorBase::ActorBase(ActorParam* param)
    : mParamProfile(((ActorParam&)mParamProfile = *param).mProfile),         // all that it is given stands first in an actor
      mHeap(sead::Heap::getCurrent()),
      mId(sActorMgr->mNewId),
      mProfile(param->mProfile),
      mRoomParity(sStageMgr->mStageHeapIndex),
      unk2D5(sActorMgr->unk3DBD8[0]),
      mIsReady(false),
      mIsDead(false),
      mFlags(0)
{
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mIsRegistered = false;
    mEventReceiver.mDefaultDelegate.mObject = this;
    (void (ActorBase::*&)(Event*))mEventReceiver.mDefaultDelegate.mFunction = &ActorBase::onEventCalc;
    mEventReceiver.mDelegate = &mEventReceiver.mDefaultDelegate;
}
