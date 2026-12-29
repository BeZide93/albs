#include "Actor/Object/ObjIceRod.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A184C;
extern s32 data_006A1850;
extern s32 data_006A1884;
extern s32 data_006A1888;

bool ObjIceRod::onGroundContact(ContactInfo* contact)
{
    s32 isHit;
    u16 attribute4;
    u16 attribute3;
    s32 isLava = 0;
    u16 attribute = contact->mAttribute;
    f32 heightOffset = 0.0f;
    s32 isIce = isLava;
    s32 typeBit = lsl(1, attribute & 0x1F);
    if ((typeBit & 0x88) == 0) {
        if ((typeBit & 16) != 0 && (s32)((u32)(attribute & 0x7E0) >> 5) == 0xB) {
            isHit = 0;
            return isHit;
        }
        mHasGround = true;
    } else {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_MojLavaUp) {
                mHasLava = true;
                u16 attribute2 = contact->mAttribute;
                heightOffset = 0.5f;
                if ((lsl(1, attribute2 & 0x1F) & 0xD80) == 0 || (s32)((u32)(attribute2 & 0x7E0) >> 5) != 0xD) {
                    isIce = 1;
                    mHasIce = true;
                }
                isLava = 1;
            }
        }
        mHasGround = true;
        if (isLava != 0) {
            attribute3 = contact->mAttribute;
            if ((lsl(1, attribute3 & 0x1F) & 2) == 0) goto L48;
            goto L43;
        }
    }
    attribute4 = contact->mAttribute;
    if ((lsl(1, attribute4 & 0x1F) & 0xD80) == 0) {
        attribute3 = contact->mAttribute;
        if ((lsl(1, attribute3 & 0x1F) & 2) == 0) goto L48;
    } else if ((s32)((u32)(attribute4 & 0x7E0) >> 5) == 0xB) {
        isLava = 1;
        mHasLava = true;
        attribute3 = contact->mAttribute;
        if ((lsl(1, attribute3 & 0x1F) & 2) == 0) goto L48;
    } else {
        attribute3 = contact->mAttribute;
        if ((lsl(1, attribute3 & 0x1F) & 2) == 0) goto L48;
    }
L43:;
    if ((s32)((u32)(attribute3 & 0x7E0) >> 5) == 0x16) {
        isIce = 1;
        mHasIce = true;
    }
L48:;
    f32 height = contact->mPosition.y + heightOffset;
    if (isLava != 0 && height > mLavaHeight) mLavaHeight = height;
    if (isIce != 0 && height > mIceHeight) mIceHeight = height;
    f32 lineTopHeight = mLineTopHeight;
    f32 topHeight = mTopHeight;
    if (!(lineTopHeight > height)) lineTopHeight = height;
    mLineTopHeight = lineTopHeight;
    if (topHeight > height) height = topHeight;
    mTopHeight = height;
    isHit = 1;
    return isHit;
}

void ObjIceRod::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

ObjIceRod::ObjIceRod(ActorParam* param)
    : Actor(param)
{
    s32 v = data_006A184C;
    s32 v2 = data_006A1850;
    mGroundDelegate.mOwner = this;
    mGroundDelegate.mFunction[0] = v;
    mGroundDelegate.mFunction[1] = v2;
    mStateMachine.mOwner = NULL;
    mUnusedDelegate.mOwner = NULL;
    s32 v3 = data_006A1884;
    s32 v4 = data_006A1888;
    mUnusedDelegate.mFunction[0] = v3;
    mUnusedDelegate.mFunction[1] = v4;
    mLavaHeight = 0.0f;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mIcicleIds, (void*)&constructActorHandle, 4, 4);
    mShadowLinkId = 0;
    mIsPlaced[0] = false;
    mIsPlaced[1] = false;
    mIsPlaced[2] = false;
    mIsPlaced[3] = false;
    mShadowLinkId = param->mParentId;
    mIsLv2 = param->mFloatArg != 0.0f ? 1 : 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjIceRod::enterWait, &ObjIceRod::executeWait, NULL);
    mStateMachine.registerState(cState_Icicle, "cState_Icicle", &ObjIceRod::enterIcicle, &ObjIceRod::executeIcicle, NULL);
    mStateMachine.change(cState_Wait);
}

ObjIceRod::~ObjIceRod()
{

}
