#include "Actor/Npc/NpcBirdLift.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionShape.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Resource/Path.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069EC54[];

s32 NpcBirdLift::startAction(ActionInfo* info)
{
    return 0;
}

// Floats toward its target, up and down in waves, and turns to the angle, or where it flies if there is none.
void NpcBirdLift::fly(s32* angle, s32 a2, bool turnsFreely)
{
    NpcBirdLift* self = this;
    sead::Vector3f target2;
    sead::Vector3f target;
    sead::Vector3f difference;
    f32 newSpeed;
    NpcBirdLift* npcBirdLift = self;
    s32* p = &self->mItemIdBuffer[6];
    if (angle) self = (NpcBirdLift*)*angle;
    if (!angle) {
        target.setSub(npcBirdLift->mTargetPosition, npcBirdLift->mPosition);
        self = (NpcBirdLift*)angleOf(target);
        npcBirdLift->mFlyAngle.unk4 = (s32)self;
    }
    approach(&npcBirdLift->mFlyAngle.unk0, (s32)self, 0.25f);
    if (!turnsFreely) {
        s32 angle2 = npcBirdLift->mFlyAngle.unk0;
        s32 sideAngle = sNpcBirdLiftSideAngle;
        if (angle2 <= -sideAngle || sideAngle <= angle2) {
            npcBirdLift->mFacesRight = npcBirdLift->mAngle > 0 ? 1 : 0;
        } else {
            s32 threshold = (s32)(sideAngle + ((u32)sideAngle >> 0x1F)) >> 1;
            if (field<u8>(p, 0x81) != 0) threshold = -threshold;
            s32 facesRight = angle2 > threshold ? 1 : 0;
            angle2 = facesRight != 0 ? sideAngle : -sideAngle;
            npcBirdLift->mFacesRight = facesRight;
        }
        approach(&npcBirdLift->mAngle, angle2, 0.5f);
    } else {
        approach(&npcBirdLift->mAngle, npcBirdLift->mFlyAngle.unk0, 0.5f);
        s32 v8 = npcBirdLift->mAngle <= 0 ? 0 : 1;
        npcBirdLift->mFacesRight = v8;
        npcBirdLift->mFacesRight = v8;
    }
    npcBirdLift->mHoverAngle = sNpcBirdLiftHoverAngleSpeed + npcBirdLift->mHoverAngle;
    target2 = npcBirdLift->mTargetPosition;
    s32 hoverAngle = npcBirdLift->mHoverAngle;
    f32* sinCos = &sSinCosTable[((u32)hoverAngle >> 0x18) * 4];
    target2.y = target2.y + (*sinCos + sinCos[1] * ((f32)(u32)(hoverAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.5f;
    difference.setSub(target2, npcBirdLift->mPosition);
    npcBirdLift->mVelocity.setMulAdd(0.01f, difference, npcBirdLift->mVelocity);
    npcBirdLift->mVelocity.setMul(npcBirdLift->mVelocity, 0.9f);
    f32 animSpeed = npcBirdLift->mAnimSpeed;
    f32 step = (1.0f - animSpeed) * 0.1f;
    if (!(step > 0.0f)) step = -step;
    if (step < 0.01f) {
        step = 0.01f;
    } else if (step > 0.2f) {
        step = 0.2f;
    }
    if (!(animSpeed < 1.0f)) {
        if (!(animSpeed > 1.0f)) goto L92;
        newSpeed = animSpeed - step;
        if (!(newSpeed <= 1.0f) && !(newSpeed > animSpeed)) goto L91;
    } else {
        newSpeed = animSpeed + step;
        if (!(1.0f <= newSpeed) && !(animSpeed > newSpeed)) goto L91;
    }
    npcBirdLift->mAnimSpeed = 1.0f;
    goto L92;
L91:;
    npcBirdLift->mAnimSpeed = newSpeed;
L92:;
    Animator* animator = npcBirdLift->mAnimator;
    if (animator->mTracks->mAnim == 0) animator->mTracks->mSpeed = flt(p[34]);
}

void NpcBirdLift::onTalkEnd()
{
    TalkActor::onTalkEnd();
    func_006592AC(&mStateMachine, 0);
}

void NpcBirdLift::enterWait()
{
    sead::Vector3f offset;
    sead::Vector3f direction;
    sead::Random* random = &sPadMgr->mRandom;
    s32 frames = (s32)random->getU32(0x78) + 0x3C;
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    f32 x = random->getF32() * 1.0f + -0.5f;
    f32 x2 = random->getF32() * 0.5f + 1.5f;
    offset.z = random->getF32() * 1.0f + -0.5f;
    offset.x = x;
    offset.y = x2;
    mTargetPosition.setAdd(mHomePosition, offset);
    mHoverAngle = 0;
    mAnimSpeed = 3.0f;
    direction.setSub(mTargetPosition, mPosition);
    mFlyAngle.unk4 = angleOf(direction);
    AnimRequest request(0, 0xA, false);
    mAnimator->playIfChanged(&request);
}

bool NpcBirdLift::playAnimByName(const sead::SafeString& name)
{
    s32 string[2];
    s32 b2b0;
    s32 b2ac[64];
    s32 b1ac[67];
    s32 ba0[6];
    s32 j;
    s32 v11;
    s32 v = name.calcLength();
    s32 v2 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(":"))->calcLength();
    s32 i = 0;
    field<s32>(((sead::SafeString*)string), 0x0) = v - v2;
    if (v - v2 >= 0) {
        do {
            const char* stringTop = name.mStringTop;
            b2b0 = (s32)data_006F5988;
            field<s32>(b2ac, 0x0) = (s32)&stringTop[i];
            s32 v3 = v2;
            ((void (*)(s32))data_006F5990)((s32)&b2b0);
            vcall<void>((&b2b0), 0x8);
            s32 v8 = field<s32>(b2ac, 0x0);
            const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(":"))->cstr();
            if ((u32)v8 != (u32)(s32)p) {
                if (v3 > 0x40000) {
                    v3 = 0x40000;
                    j = 0;
                } else {
                    j = 0;
                    if (v3 <= 0) goto L59;
                }
                s32 v9 = field<s32>(b2ac, 0x0);
                for (;;) {
                    s8 v10 = field<s8>(v9, j);
                    if (v10 == 0 && p[j] == 0) goto L59;
                    if (v10 == 0) break;
                    s32 p2 = (s8)p[j];
                    if (p2 == 0 || v10 != p2) break;
                    j++;
                    if (j >= v3) goto L59;
                }
                v11 = 0;
                goto L5C;
            }
        L59:;
            v11 = 1;
        L5C:;
            if (v11 != 0) goto L63;
            i++;
        } while (field<s32>(((sead::SafeString*)string), 0x0) >= i);
    }
    i = -1;
L63:;
    field<s32>(ba0, 0x10) = (s32)&mAnimator;
    if (i == -1) {
        mTalkAnim = mAnimator->findAnim(name, 0);
    } else {
        s32 v13 = name.calcLength();
        ((sead::SafeString*)string)->mStringTop = (const char*)b2ac;
        b2b0 = 0x100;
        field<s32>(ba0, 0x14) = (s32)data_006F7088;
        ((char*)((sead::SafeString*)string)->mStringTop)[255] = 0;
        field<s32>(ba0, 0x8) = (s32)data_006F6B90;
        field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_006F6B90;
        void* stringTop2 = (void*)((sead::SafeString*)string)->mStringTop;
        s32 v14 = name.calcLength();
        s32 v15 = b2b0;
        if (v15 <= v14) v14 = v15 - 1;
        memcpy(stringTop2, (void*)name.cstr(), v14);
        field<u8>(stringTop2, v14) = 0;
        field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_006F5BD0;
        field<s32>(ba0, 0xC) = (s32)data_006F5BD0;
        s32 v18 = v13 - i;
        const char* stringTop3 = ((sead::SafeString*)string)->mStringTop;
        s32 v19 = ((sead::SafeString*)string)->calcLength();
        if (v18 >= 0) {
            if (v18 > v19) v18 = v19;
            ((char*)stringTop3)[v19 + v18 * -1] = 0;
        }
        s32 v20 = i + 1;
        const char* stringTop4 = (const char*)name.calcLength();
        const char* p3 = (const char*)v20;
        s32 v21 = 0;
        if ((s32)p3 >= v21) {
            p3 = stringTop4;
            v21 = v20;
            if ((s32)p3 >= v21) stringTop4 = name.mStringTop;
        }
        if ((s32)p3 < v21) stringTop4 = data_00725978;
        field<s32>(b1ac, 0x4) = (s32)b1ac + 0xC;
        s32 v22 = field<s32>(b1ac, 0x4);
        if ((s32)p3 >= v21) stringTop4 = &stringTop4[v20];
        field<s32>(b1ac, 0x8) = 0x100;
        field<u8>(v22, 0xFF) = 0;
        field<s32>(b1ac, 0x0) = field<s32>(ba0, 0x8);
        ((sead::BufferedSafeString*)b1ac)->copy(stringTop4);
        field<s32>(b1ac, 0x0) = field<s32>(ba0, 0xC);
        mTalkAnim = mAnimator->findAnim((*(sead::SafeString*)string), 0);
        mNextTalkAnim = ((Animator*)field<s32>(field<s32>(ba0, 0x10), 0x0))->findAnim(*(sead::SafeString*)b1ac, 0);
    }
    AnimRequest animRequest(mTalkAnim, 0xA, false);
    mAnimator->playIfChanged(&animRequest);
    return true;
}

s32 NpcBirdLift::setTalkTarget(Actor* target, s32 turnsBody)
{
    sead::Vector3f vector;
    if (!target) return (s32)this;
    vector.setSub(target->mPosition, mPosition);
    mHasTalkTarget = true;
    s32 v = angleOf(vector);
    mTalkAngle = v;
    return v;
}

void NpcBirdLift::executeEventTalk()
{
    sead::Vector3f toPlayer;
    s32 playerAngle;
    mTargetPosition = mHomePosition;
    mTargetPosition.y += 1.5f;
    Animator* animator = mAnimator;
    AnimTrack* tracks = animator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L47;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L47;
        }
        s32 anim = animator->mTracks->mAnim;
        s32 nextTalkAnim = mNextTalkAnim;
        if (mTalkAnim != anim) {
            if (nextTalkAnim != anim) goto L47;
            mNextTalkAnim = -1;
        } else {
            mTalkAnim = -1;
            if (nextTalkAnim >= 0) {
                AnimRequest request2(nextTalkAnim, 0xA, false);
                mAnimator->play(&request2);
                goto L47;
            }
        }
        AnimRequest request(0, 0xA, false);
        mAnimator->play(&request);
    }
L47:;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32* angle = NULL;
    playerAngle = angleOf(toPlayer);
    if (mHasTalkTarget) {
        angle = &mTalkAngle;
    } else if ((s32)mStateMachine.mTimer > 0x1E) {
        angle = &playerAngle;
    }
    fly(angle, 1, true);
}

void NpcBirdLift::updateModel()
{
    sead::Vector3f position;
    sead::Vector3f shadowPosition;
    f32 x;
    f32 y;
    f32 z;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    position = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &position);
    ActorModel* model2 = mModel;
    f32 scale = *mProfile->mBaseScale;
    s32 v7 = model2->mFlags | 0x40000000;
    model2->mScale.x = scale;
    model2->mFlags = v7;
    model2->mScale.y = scale;
    model2->mScale.z = scale;
    mModel->updateMatrix();
    CollisionShape* interactShape = mInteractShape;
    interactShape->mPosition = position;
    interactShape->update();
    CollisionShape* shape = mShape;
    y = mPosition.y;
    z = mPosition.z;
    shape->mPosition.x = mPosition.x;
    shape->mPosition.y = y;
    shape->mPosition.z = z;
    mShape->update();
    sead::Matrix34f* matrices = mModel->mSkeletonState->mMatrices;
    shadowPosition.x = matrices->m[0][3];
    shadowPosition.y = matrices->m[1][3];
    shadowPosition.z = matrices->m[2][3];
    mShadow->setPosition(&shadowPosition);
}

void NpcBirdLift::calc()
{
    sead::Vector3f vector;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mPosition.setAdd(mPosition, mVelocity);
    updateModel();
    if (mIgnoresWalls != 1) {
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        moveAndCollide(&vector, 0xD9F, 0.8f);
    }
}

void NpcBirdLift::onTalkJoin()
{
    func_006592AC(&mStateMachine, 1);
}

void NpcBirdLift::onSpeakStart()
{
    func_006592AC(&mStateMachine, 1);
}

void NpcBirdLift::executeWait()
{
    sead::Vector3f vector;
    s32 b14[2];
    vector.setSub(*Actor::getPlayerPosition(), mPosition);
    s32* p = NULL;
    field<s32>(b14, 0x0) = angleOf(vector);
    if (mTimer.mTime > 0x1E) p = (s32*)b14;
    fly(p, 1, false);
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        enterWait();
    }
}

NpcBirdLift::NpcBirdLift(ActorParam* param)
    : TalkActor(param, 0xC)
{
    f32 x;
    NpcBirdLift* npcBirdLift;
    mStateMachine.mOwner = NULL;
    mModelResource = NULL;
    mShape = createShape(0);
    mShadow = createShadow(0);
    mHitInfo = new HitInfo();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069EC54);
    mHitDelegate.mOwner = this;
    mItemIds.mPtrNum = 0;
    mItemIds.mPtrNumMax = 0;
    mItemIds.mPtrs = NULL;
    mFreeItemId = NULL;
    mItemIdWork = NULL;
    if (mItemIdBuffer) {
        s32 v4 = 0;
        s32 i = 9;
        mFreeItemId = &mItemIdBuffer[0];
        do {
            i--;
            mItemIdBuffer[v4] = (s32)&mItemIdBuffer[v4 + 1];
            v4++;
        } while (i != 0);
        mItemIdBuffer[9] = 0;
        mItemIdWork = &mItemIdBuffer[0];
        mItemIds.setBuffer(0xA, (void*)mItemIdPtrs);
    }
    f32 y = mPosition.y;
    f32 x13 = mPosition.x;
    f32 z = mPosition.z;
    mTargetPosition.y = y;
    mTargetPosition.x = x13;
    mHomePosition.y = y;
    mTargetPosition.z = z;
    mHomePosition.x = x13;
    mHomePosition.z = z;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mItemTimer.mTime = 0;
    mItemTimer.mDuration = 0;
    mItemTimer.mRate = 1.0f;
    mHoverAngle = 0;
    mFlyAngle.unk0 = 0;
    mFlyAngle.unk4 = 0;
    mTalkAngle = 0;
    mTalkAnim = -1;
    mNextTalkAnim = -1;
    mPhase = 0;
    mFacesRight = true;
    mIgnoresWalls = false;
    mIsFinished = false;
    mHasPlayerDied = false;
    mHasTalkTarget = false;
    mAnimSpeed = 1.0f;
    if (deleteUnlessFlagged() != 0) {
        npcBirdLift = this;
    } else {
        mAngle = sNpcBirdLiftSideAngle;
        createInteractShape(0);
        mModelResource = mProfile->mModelResources[0];
        mModel = createModel(0, 0, 0, true, 0, 0);
        mAnimator = createAnimator(0xE, true);
        for (s32 j = 0; j < 0xE; j++) {
            mAnimator->loadResource_00169688(j, sNpcBirdLiftAnimNames[j], mProfile->mModelResources[0]);
        }
        mAnimator->createBuffers(-1, -1, NULL);
        AnimRequest animRequest(0, 0xA, false);
        mAnimator->play(&animRequest);
        registerInteractCollider();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 6;
        mStateMachine.initialize(this, 6);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcBirdLift::enterWait, &NpcBirdLift::executeWait, NULL);
        mStateMachine.registerState(cState_EventTalk, "cState_EventTalk", &NpcBirdLift::enterEventTalk, &NpcBirdLift::executeEventTalk, &NpcBirdLift::exitEventTalk);
        mStateMachine.registerState(cState_PreCollectRental, "cState_PreCollectRental", &NpcBirdLift::enterPreCollectRental, &NpcBirdLift::executePreCollectRental, NULL);
        mStateMachine.registerState(cState_CollectRental, "cState_CollectRental", &NpcBirdLift::enterCollectRental, &NpcBirdLift::executeCollectRental, NULL);
        mStateMachine.registerState(cState_PreCollectSandRod, "cState_PreCollectSandRod", &NpcBirdLift::enterPreCollectSandRod, &NpcBirdLift::executePreCollectSandRod, NULL);
        mStateMachine.registerState(cState_CollectSandRod, "cState_CollectSandRod", &NpcBirdLift::enterCollectSandRod, &NpcBirdLift::executeCollectSandRod, NULL);
        mTargetPosition.setAdd(mStartPosition, sead::Vector3f::ey);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mHomePosition = mStartPosition;
        s16 args = mArgs[0];
        if (args == 1) {
            mIgnoresWalls = true;
            mFlags |= 2;
            ActorModel* model = mModel;
            model->mFlags |= 1;
            mModel->setRegistered(true, -1);
            ActorModel* model2 = mModel;
            model2->mFlags |= 0x200000;
            mStateMachine.change(cState_PreCollectRental);
        } else if (args == 2) {
            mFlags |= 2;
            mStateMachine.change(cState_PreCollectSandRod);
        } else {
            mStateMachine.change(cState_Wait);
        }
        updateModel();
        npcBirdLift = this;
    }
}

NpcBirdLift::~NpcBirdLift()
{

}

s32 NpcBirdLift::getAction(ActionInfo* info)
{
    return 0;
}

s32 NpcBirdLift::getTalkPosition(sead::Vector3f* out)
{
    NpcBirdLift* self = this;
    if (out) {
        out->x = self->mPosition.x;
        f32 y = self->mPosition.y;
        out->y = y;
        self = (NpcBirdLift*)bits(self->mPosition.z);
        out->z = flt((s32)self);
        out->y = y + 0.5f;
    }
    return (s32)self;
}

s32 func_006592AC(StateMachine<NpcBirdLift>* a0, s32 a1)
{
    s32 v;
    s8 state = a0->mState;
    if (state == a1) {
        v = 0;
    } else {
        if (state != -1) {
            StateMachine<NpcBirdLift>::Exit* exit = a0->mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 v2 = field<s32>(exit, state * 8 + 0x4);
                if ((v2 & 1) == 0 || v2 == 0) goto L19;
            }
            (a0->mOwner->*exit[state])(a1);
        }
    L19:;
        EventPlayer* events = a0->mEvents;
        s32 state2 = (u8)a0->mState;
        a0->mState = a1;
        a0->mTimer = 0;
        a0->mPrevState = state2;
        if (events) {
            s8 state3 = a0->mState;
            const char* p = ((u32)field<s32>(a0, 0x8) <= (u32)state3 ? (sead::SafeString*)field<s32>(a0, 0xC) : (sead::SafeString*)(field<s32>(a0, 0xC) + state3 * 0x24))->cstr();
            a0->mEvents->start(p);
        }
        s8 state4 = a0->mState;
        StateMachine<NpcBirdLift>::Enter* enter = a0->mEnter;
        if (field<s32>(enter, state4 * 8) == 0) {
            s32 v7 = field<s32>(enter, state4 * 8 + 0x4);
            if ((v7 & 1) == 0 || v7 == 0) goto L51;
        }
        (a0->mOwner->*enter[state4])();
    L51:;
        v = 1;
    }
    return v;
}
