#include "Actor/Object/KokkoParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/Kokko.hpp"
#include "Actor/Object/KokkoActionDelegate.hpp"
#include "Actor/Object/KokkoBranchDelegate.hpp"
#include "Actor/Object/KokkoContactDelegate.hpp"
#include "Actor/Object/KokkoKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkOption.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/Event.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Message/KokkoTalker.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWriter.hpp"
#include "Message/MessageWriterPage.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u16 sKokkoGameLevels[100];
extern f32 data_006A1C94[];

void MiniGameMgr::startKokko()
{
    s32 kokkoLevel = mKokkoLevel;
    if ((u32)kokkoLevel >= 4) {
        kokkoLevel = 0;
        mKokkoLevel = kokkoLevel;
    }
    if ((u8)kokkoLevel == 3) {
        start(cMiniGameKind_Kokko, -1, -1);
        return;
    }
    start(cMiniGameKind_Kokko, toFrames(30.0f), 0);
}

bool Kokko::isWallAhead(s32 angle, f32 distance)
{
    s32 query[11];
    sead::Vector3f to;
    sead::Vector3f offset;
    sead::Vector3f from;
    from = mPosition;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    to.z = mPosition.z;
    to.x = x;
    to.y = y;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = distance + 1.0f;
    rotateY(&offset, angle);
    to.setAdd(to, offset);
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)&from;
    field<s32>(query, 0x1C) = (s32)&to;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x78;
    return sCollisionMgr->checkLine((SweepQuery*)query, 0x33);
}

bool Kokko::collide(s32 codeMask)
{
    sead::Vector3f center;
    sead::Vector3f correction;
    f32 x;
    correction = *&sead::Vector3f::zero;
    center.x = 0.0f;
    center.y = 0.5f;
    center.z = 0.0f;
    s32 isTouching = moveAndCollide(&correction, &center, codeMask, 0.5f);
    if (isTouching == 0) {
        mHasHitWall = false;
    } else {
        mHasHitWall = true;
        mPosition.setAdd(mPosition, correction);
        mThrowGuide.mMode = 1;
        isTouching = 1;
        mThrowGuide.mState = 0;
    }
    return isTouching;
}

void Kokko::updateSwarm()
{
    sead::Vector3f offset2;
    s32 param[177];
    sead::Vector3f offset;
    sead::Vector3f position;
    f32 x;
    s8* attackerKind = (s8*)mAttackerKind;
    if ((u32)(s32)attackerKind != (u32)1) {
        attackerKind = (s8*)mDamageNum;
        if ((u32)(s32)attackerKind >= (u32)0xA) {
            mDamageNum = 0xA;
            attackerKind = &mStateMachine.mState;
            if (mCanSwarm && sMiniGameMgr->mKind != cMiniGameKind_Kokko) {
                if (field<u16>(attackerKind, 0xD4) == 0) {
                    attackerKind = (s8*)isFlagOn(0);
                    if (attackerKind) return;
                }
                u32 time = mSpawnTimer.mTime;
                if (mSpawnTimer.mDuration > time) {
                    attackerKind = (s8*)((s32)time + 1);
                    mSpawnTimer.mTime = (s32)attackerKind;
                } else {
                    s32 duration = toUInt(12.0f + sGlobalRandom->getF32() * 1.0f * 12.0f);
                    mSpawnTimer.mDuration = duration;
                    if (duration == 0) {
                        mSpawnTimer.mRate = 0.0f;
                    } else {
                        mSpawnTimer.mRate = 1.0f / (f32)(u32)duration;
                    }
                    mSpawnTimer.mTime = 0;
                    s32 kokkoNum = sActorMgr->countActors(cActorId_ObjKokko);
                    attackerKind = (s8*)sActorMgr->countActors(cActorId_ObjHonekko);
                    if (kokkoNum <= 0x46 && (s32)attackerKind <= 0x46) {
                        position = *Actor::getPlayerPosition();
                        offset = *&sead::Vector3f::zero;
                        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                        sead::Vector3f* playerVelocity = sPlayerMgr2->mPlayerVelocity;
                        f32 velocityX = playerVelocity->x;
                        f32 velocityZ = playerVelocity->z;
                        if (velocityX * velocityX + velocityZ * velocityZ >= 0.5f) {
                            makeVector(&offset2, *sPlayerMgr2->mPlayerAngle, 9.0f);
                            offset2.y = 0.0f;
                        } else {
                            makeVector(&offset2, toInt((sGlobalRandom->getF32() * 360.0f + -180.0f) * 11930464.0f), 9.0f);
                            offset2.y = 0.0f;
                        }
                        offset2.y = 5.0f;
                        position.setAdd(position, offset2);
                        ((ActorParam*)param)->mAngleY = 0;
                        ((ActorParam*)param)->mAngleZ = 0;
                        ((ActorParam*)param)->mAngleX = 0;
                        ((ActorParam*)param)->mPlacementType = 0;
                        ((ActorParam*)param)->mParentId = 0;
                        field<s32>(((ActorParam*)param), 0x2C0) = 0;
                        ((ActorParam*)param)->reset();
                        s32 actorId = getActorId();
                        s32 cActorId_ObjKokko2 = cActorId_ObjKokko;
                        if (actorId != cActorId_ObjKokko2) {
                            ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjHonekko);
                        } else {
                            ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjKokko2);
                        }
                        ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
                        ((ActorParam*)param)->mAngleY = mAngle;
                        ((ActorParam*)param)->mPosition = position;
                        ((ActorParam*)param)->mArgs[1] = mKind;
                        ((ActorParam*)param)->mArgs[2] = 1;
                        ((ActorParam*)param)->mParentId = mId;
                        sActorMgr->requestSpawn(((ActorParam*)param));
                        playSE(sead::SafeString("SE_Kokko_V_BIRTH_KOKKO"), NULL);
                    }
                }
            }
        }
    }
}

void Kokko::changeAnim(s32 anim, f32 speed)
{
    AnimRequest request;
    mKokkoModel->setVisible(true);
    mShadow->setVisible(true);
    if (mKind != cKokkoKind_Big) {
        request.mTracks = &request.mTrackBuffer[0];
        request.mTrackNumMax = 3;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = anim;
        request.mBlendFrames = 0xA;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        AnimTrack* tracks = mAnimator->mTracks;
        if (tracks->mFrame != 0.0f) {
            tracks->mFrame = 0.0f;
            tracks->mIsFrameSet = true;
        }
        mAnimator->mTracks->mSpeed = speed;
    }
    mIsWingSoundPlayed = false;
}

bool Kokko::updateAction(s32 action)
{
    TalkEvent* talkEvent;
    FlowPlayer* flowPlayer;
    s32 isDone;
    if (action != 4) {
        if (action == 5) {
            MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
            sMiniGameMgr2->mKokkoTalk = 0;
            MiniGameKind kind = sMiniGameMgr2->mKind;
            if (kind == cMiniGameKind_Kokko) {
                isDone = sMiniGameMgr2->mFlags & 4;
                if (isDone != 0) return true;
            } else {
                if (!mHasNoRecord) {
                    mRecordSeconds = sMiniGameMgr2->getKokkoRecordSecondsPart();
                    mRecordCentiseconds.format(L"%02d", sMiniGameMgr->getKokkoRecordCentisecondsPart());
                }
                sMiniGameMgr->startKokko();
                isDone = 0;
            }
            return isDone;
        }
        if (action == 6) return sMenuMgr->isMiniGameTextClosed();
        if (action == 7) {
            TalkEvent* talkEvent3 = mTalkEvent;
            FlowPlayer* flowPlayer12 = talkEvent3->getFlowPlayer();
            if (flowPlayer12->mIsSceneChangeRequested) goto L4D;
            TalkEvent* talkEvent4 = mTalkEvent;
            talkEvent4->getFlowPlayer()->requestSceneChange(0, 0x29, 0, 0);
            goto L4D;
        }
        return true;
    }
    talkEvent = mTalkEvent;
    flowPlayer = talkEvent->getFlowPlayer();
    if (!flowPlayer->mIsSceneChangeRequested) {
        TalkEvent* talkEvent2 = mTalkEvent;
        talkEvent2->getFlowPlayer()->requestSceneChange(0, 0x17, 0, 0);
    }
L4D:;
    TalkEvent* talkEvent5 = mTalkEvent;
    FlowPlayer* flowPlayer23 = talkEvent5->getFlowPlayer();
    return flowPlayer23->mIsSceneChangeStarted;
}

void Kokko::playWingSound(s32 anim, f32 volume, f32 pitch)
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mAnim == anim) {
        tracks = (AnimTrack*)bits(tracks->mFrame);
        if (!mIsWingSoundPlayed) {
            if ((s32)tracks < 0x40000000) {
                SoundHandle sound;
                playSE(sead::SafeString("SE_Kokko_WING"), &sound);
                if (sound.isAttached()) {
                    sound.setVolume(0, volume);
                    sound.setPitch_0025B824(pitch);
                }
                mIsWingSoundPlayed = true;
            }
        } else if ((s32)tracks >= 0x40000000) {
            mIsWingSoundPlayed = false;
        }
    }
}

void Kokko::executeLifted()
{
    calcLiftScale();
    sPlayerMgr->getHandsPosition(&mPosition);
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    mAngle = *sPlayerMgr2->mPlayerAngle;
    if (sPlayerMgr2->isOnGround()) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        mGroundHeight = playerPosition->y;
    }
    playSE2(sead::SafeString("SE_Kokko_V_LIFTED"), NULL);
    playWingSound(6, 1.0f, 1.0f);
}

void Kokko::executeThrown()
{
    calcLiftScale();
    if (!(mVelocity.y < 0.0f) || !isOnGround()) {
        if ((s32)mStateMachine.mTimer > 0xA) mCollider->mIsEnabled = true;
    } else {
        mCollider->mIsEnabled = true;
        mCalcsOutOfRange = true;
        mViewDistanceSq = 400.0f;
        mStateMachine.change(cState_Run);
    }
    f32 velocityY = mVelocity.y - 0.0125f;
    if (velocityY < -0.8f) velocityY = -0.8f;
    mVelocity.y = velocityY;
    playWingSound(6, 1.0f, 1.0f);
}

s32 Kokko::evaluateBranch(s32 branchNum, s32 branch)
{
    bool hasNoRecord;
    if (branch == 0) return mLevel;
    if (branch == 1) {
        TalkEvent* talkEvent = mTalkEvent;
        FlowPlayer* flowPlayer = talkEvent->getFlowPlayer();
        KokkoTalker* talker = mTalker;
        flowPlayer->mEventTalker = talker;
        if (!flowPlayer->mMainTalker) flowPlayer->mMainTalker = talker;
        flowPlayer->mSpeaker = talker;
        KokkoTalker* talker2 = mTalker;
        talker2->mNumber0 = sMiniGameMgr->getKokkoSecondsPartLeft();
        KokkoTalker* talker3 = mTalker;
        talker3->mNumber1 = sMiniGameMgr->getKokkoCentisecondsPartLeft();
        if (sMiniGameMgr->mLastEnd == 1) goto L4C;
    } else {
        MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
        if (branch == 2) {
            if (sMiniGameMgr2->mLastEnd == 1) {
                sMiniGameMgr2->mKokkoTalk = 1;
                goto L4C;
            }
        } else {
            if (branch == 4) {
                TalkEvent* talkEvent2 = mTalkEvent;
                FlowPlayer* flowPlayer7 = talkEvent2->getFlowPlayer();
                KokkoTalker* talker4 = mTalker;
                flowPlayer7->mEventTalker = talker4;
                if (!flowPlayer7->mMainTalker) flowPlayer7->mMainTalker = talker4;
                flowPlayer7->mSpeaker = talker4;
                KokkoTalker* talker5 = mTalker;
                talker5->mNumber0 = sMiniGameMgr->getKokkoSecondsPart();
                KokkoTalker* talker6 = mTalker;
                talker6->mNumber1 = sMiniGameMgr->getKokkoCentisecondsPart();
                hasNoRecord = mHasNoRecord;
                if (hasNoRecord == 1) return hasNoRecord;
                mTalker->mNumber2 = mRecordSeconds;
                sMenuMgr->setMessageString(&mRecordCentiseconds);
                goto L4C;
            }
            if (branch == 0xB) {
                s32 kokkoSecondsPart3 = sMiniGameMgr2->getKokkoSecondsPart();
                if (kokkoSecondsPart3 < 0x64) goto L4C;
            } else {
                if (branch != 0xA) goto L4C;
                s32 kokkoSecondsPart6 = sMiniGameMgr2->getKokkoSecondsPart();
                if (kokkoSecondsPart6 < 0x12C) goto L4C;
                if (kokkoSecondsPart6 >= 0x1F4) return kokkoSecondsPart6 < 0x2BC ? 2 : 3;
            }
        }
    }
    return 1;
L4C:;
    hasNoRecord = false;
    return hasNoRecord;
}

void Kokko::postCalc(s32 result)
{
    CarryObject::postCalc(result);
    if (mAttackerKind == 1 && (result == 0 || isPreloading()) && !isSphereInView(sWorldRenderer, &mPosition, 0.0f)) mIsDead = true;
}

void Kokko::enterRun()
{
    mTargetAngle = mAngle;
    mTurnWait = 0;
    mSpeed = 0.09f;
    changeAnim(2, 1.0f);
    mLiftScale = 1.0f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mGroundHeight = playerPosition->y;
}

bool Kokko::filterPush(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind != cHitKind_Hammer) {
            if (hitKind > cHitKind_Hammer) {
                if (hitKind != cHitKind_Tornado && hitKind != cHitKind_ShockWave && hitKind != cHitKind_Bomb) return true;
            } else if (hitKind != cHitKind_Fire && hitKind != cHitKind_Sword && hitKind != cHitKind_SwordBeam) {
                return true;
            }
        }
        return false;
    }
    return true;
}

void Kokko::executeGameWait()
{

}

void Kokko::enterFall()
{
    mCalcsOutOfRange = true;
    mViewDistanceSq = -1.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void Kokko::enterFlow()
{
    mTalkRequest = 0;
}

void Kokko::enterMove()
{
    mKokkoModel->setVisible(true);
    mShadow->setVisible(true);
    s32 duration = toUInt(69.0f + sGlobalRandom->getF32() * 1.0f * 46.0f);
    mTimer.mDuration = duration;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    mSpeed = 0.03f;
    f32 random = sGlobalRandom->getF32();
    mTargetAngle = toInt((f32)mAngle + (random * 90.0f + -45.0f) * 11930464.0f);
    changeAnim(1, 1.0f);
}

void Kokko::enterWait()
{
    mKokkoModel->setVisible(true);
    mShadow->setVisible(true);
    s32 duration = toUInt(40.0f + sGlobalRandom->getF32() * 1.0f * 40.0f);
    mTimer.mDuration = duration;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    mSpeed = 0.0f;
    changeAnim(0, 1.0f);
}

void Kokko::executeMiniGame()
{
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    if (sMiniGameMgr2->mKind == cMiniGameKind_Kokko) {
        if ((sMiniGameMgr2->mFlags & 4) != 0) {
            u32 time = mSpawnTimer.mTime;
            if (time >= mSpawnTimer.mDuration) {
                s32 kind = 0;
                f32 step = sMiniGameMgr2->getSeconds() * 0.01f;
                if (step < 0.0f) {
                    step = 0.0f;
                } else if (step > 9.0f) {
                    step = 9.0f;
                }
                u8 level = mLevel;
                s32 stepNum = toInt(step);
                if (level == 1) {
                    mSpawnTimer.mDuration = 0x1E;
                    mSpawnTimer.mRate = 0.033333335f;
                    mSpawnTimer.mTime = 0;
                    u32 dice = sPadMgr->mRandom.getU32(0x64);
                    if (dice >= 0xF) goto L3F;
                } else if (level == 2) {
                    mSpawnTimer.mDuration = 0x19;
                    mSpawnTimer.mRate = 0.04f;
                    mSpawnTimer.mTime = 0;
                    u32 dice2 = sPadMgr->mRandom.getU32(0x64);
                    if (dice2 >= 0x28) goto L3F;
                } else {
                    if (level != 3) {
                        mSpawnTimer.mDuration = 0x1E;
                        mSpawnTimer.mRate = 0.033333335f;
                        mSpawnTimer.mTime = 0;
                        sPadMgr->mRandom.getU32();
                        goto L3F;
                    }
                    u16* row = &sKokkoGameLevels[stepNum * 10];
                    u16 interval = *row;
                    mSpawnTimer.mDuration = interval;
                    if (interval == 0) {
                        mSpawnTimer.mRate = 0.0f;
                    } else {
                        mSpawnTimer.mRate = 1.0f / (f32)(u32)interval;
                    }
                    mSpawnTimer.mTime = 0;
                    u32 dice3 = sPadMgr->mRandom.getU32(0x64);
                    if (dice3 >= row[1]) goto L3F;
                }
                kind = 3;
            L3F:;
                spawnGameKokko(kind, false);
                u8 level2 = mLevel;
                if (level2 == 1) {
                    u32 dice4 = sPadMgr->mRandom.getU32(0x64);
                    if (dice4 >= 0x23) return;
                } else if (level2 == 2) {
                    u32 dice5 = sPadMgr->mRandom.getU32(0x64);
                    if (dice5 >= 0x14) return;
                } else {
                    sead::Random* random = &sPadMgr->mRandom;
                    if (level2 == 3) {
                        u32 dice6 = random->getU32(0x64);
                        if (dice6 >= sKokkoGameLevels[stepNum * 10 + 2]) return;
                    } else {
                        u32 dice7 = random->getU32(0x64);
                        if (dice7 >= 0x1E) return;
                    }
                }
                spawnGameKokko(0, true);
                return;
            }
            mSpawnTimer.mTime = (s32)time + 1;
        }
    } else {
        mStateMachine.change(mHasGameTalk == 1 ? 9 : 0xB);
    }
}

void Kokko::executeReaction()
{
    f32 x = mVelocity.x;
    mVelocity.x = x + (0.0f - x) * 0.083333336f;
    f32 z = mVelocity.z;
    mVelocity.z = z + (0.0f - z) * 0.083333336f;
    bool isTouchingWall = isOnWall();
    if (isTouchingWall) {
        f32 x2 = mVelocity.z * 0.8f;
        mVelocity.x *= 0.8f;
        mVelocity.z = x2;
    }
    if ((s32)mStateMachine.mTimer >= 0x14) {
        setFlash(true);
    } else {
        s32 isFlashing = (sSceneMgr->mFrame & 3) == 0 ? (!mIsFlashing ? 1 : 0) : 1;
        if (mIsFlashing != isFlashing) setFlash(isFlashing);
    }
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Run);
    }
}

void Kokko::executeFlyAttack()
{
    s32 isAttackPhase2;
    s32 isNear;
    f32 speed;
    f32 speedBits;
    calcLiftScale();
    mSpeed = 0.12f;
    u8 level = mLevel;
    if (level == 0) {
        if (!mIsAttackPhase2) {
            if (getPlayerDistanceSq() < 20.25f) {
                isNear = 1;
            } else {
                isNear = 0;
            }
            mIsAttackPhase2 = isNear;
            if (isNear == 0) {
                u32 time = mTimer.mTime;
                if (time < mTimer.mDuration) {
                    mTimer.mTime = (s32)time + 1;
                    if (!isOnGround()) {
                        if (!mIsAttackPhase2) goto L9E;
                        goto L95;
                    }
                }
                mIsAttackPhase2 = true;
            }
        }
    L95:;
        chaseRate(&mPitch, 0x20000000, sKokkoAttackTurnSpeedMin, sKokkoAttackTurnSpeedMax, 1.0f);
    L9E:;
        makeVector(&mVelocity, mPitch, mAngle, mSpeed);
        mPosition.setAdd(mPosition, mVelocity);
        if (mIsAttackPhase2 && mPosition.y <= mTouchPosition.y + 5.0f) {
            collide(0xDDF);
            u32 time2 = mTimer.mTime;
            if (time2 < mTimer.mDuration) {
                mTimer.mTime = (s32)time2 + 1;
                if (!isOnGround()) {
                    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                    if (!(playerPosition->y + 2.0f > mPosition.y)) goto LCD;
                }
            }
            mVelocity.y = 0.0f;
            mStateMachine.change(cState_GndAttack);
        }
    LCD:;
        u32 time3 = mTimer.mTime;
        if (mTimer.mDuration > time3) {
            isAttackPhase2 = (s32)time3 + 1;
            mTimer.mTime = isAttackPhase2;
            return;
        }
        isAttackPhase2 = isSphereInView(sWorldRenderer, &mPosition, 2.0f);
        if (isAttackPhase2 != 0) return;
    } else {
        f32 x26 = (f32)(level - 1);
        if (x26 < 0.0f) x26 = 0.0f;
        s32 levelKind = (u8)toUInt(x26);
        if (levelKind == 1) {
            speed = 0.08f;
        } else {
            if (levelKind != 2) {
                if (levelKind != 3) {
                    speed = 0.065f;
                    mSpeed = speed;
                    goto L23;
                }
                KokkoKind kind = mKind;
                if (kind == cKokkoKind_Falling) {
                    u8 gameStep = mGameStep;
                    speedBits = data_006A1C94[gameStep * 5];
                } else {
                    u8 gameStep2 = mGameStep;
                    u16* row = &sKokkoGameLevels[gameStep2 * 10];
                    if (kind != cKokkoKind_Big) {
                        mSpeed = field<f32>(row, 0x8);
                        goto L3F;
                    }
                    speedBits = field<f32>(row, 0xC);
                }
                mSpeed = speedBits;
                goto L3F;
            }
            speed = 0.09f;
        }
        mSpeed = speed;
    L23:;
        if (mKind == cKokkoKind_Big) mSpeed = speed * 0.7f;
    L3F:;
        makeVector(&mVelocity, mPitch, mAngle, mSpeed);
        mPosition.setAdd(mPosition, mVelocity);
        if (isSphereInView(sWorldRenderer, &mPosition, 2.0f)) {
            KokkoKind kind2 = mKind;
            mIsAttackPhase2 = true;
            if (kind2 == cKokkoKind_Big) {
                playSE2(sead::SafeString("SE_Kokko_V_MOVE_ANGLY_L"), NULL);
            } else {
                playSE2(sead::SafeString("SE_Kokko_V_MOVE_ANGLY"), NULL);
            }
            playWingSound(7, 0.9f, 1.2f);
            return;
        }
        u32 time4 = mTimer.mTime;
        if (time4 >= mTimer.mDuration) {
            isAttackPhase2 = mIsAttackPhase2;
        } else {
            mTimer.mTime = (s32)time4 + 1;
            isAttackPhase2 = mIsAttackPhase2;
            if (isAttackPhase2 == 0) return;
        }
    }
    mIsDead = true;
}

void Kokko::executeGndAttack()
{
    sead::Vector3f away;
    if (!mIsAttackPhase2 && !mHasHitWall) {
        chaseRate(&mPitch, 0, sKokkoAttackTurnSpeedMin, sKokkoAttackTurnSpeedMax, 1.0f);
    } else {
        mIsAttackPhase2 = true;
        mTimer.mTime = 0x1E;
        calcLiftScale();
        mTurnWait = 0;
        away.setSub(mPosition, *Actor::getPlayerPosition());
        s32 awayAngle = angleOf(away);
        mFleeAngle = awayAngle;
        chaseRate(&mAngle, awayAngle, sKokkoAttackTurnSpeedMin, sKokkoAttackTurnSpeedMax, 1.0f);
        chaseRate(&mPitch, (s32)(s32)0xE0000000, sKokkoAttackTurnSpeedMin, sKokkoAttackTurnSpeedMax, 1.0f);
    }
    makeVector(&mVelocity, mPitch, mAngle, mSpeed);
    mPosition.setAdd(mPosition, mVelocity);
    if (!(mTouchPosition.y + 5.0f >= mPosition.y)) {
        Collider* collider = mCollider;
        if (collider && collider->mIsEnabled == 1) setHitAttr(collider);
    } else {
        collide(0xDDF);
    }
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else if (!isSphereInView(sWorldRenderer, &mPosition, 2.0f) || mPosition.y > mTouchPosition.y + 15.0f) {
        mIsDead = true;
    }
    playWingSound(8, 1.0f, 1.0f);
}

void Kokko::enterLifted()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mCollider->mIsEnabled = false;
    sSoundMgr->playLiftSound(true);
    playSE(sead::SafeString("SE_Kokko_V_ANGLY"), NULL);
    changeAnim(6, 1.0f);
}

void Kokko::enterThrown()
{
    mSpeed = 0.15f;
    mVelocity.y = 0.1f;
    changeAnim(6, 1.0f);
    mCalcsOutOfRange = true;
    mViewDistanceSq = -1.0f;
    playSE(sead::SafeString("SE_Kokko_V_ANGLY"), NULL);
}

void Kokko::updateModel()
{
    f32 x;
    f32 z;
    f32 y;
    CollisionShape* interactShape;
    ActorModel* kokkoModel = mKokkoModel;
    kokkoModel->mFlags |= 0x40000000;
    makeRotation(&kokkoModel->mMatrix, mPitch, mAngle, 0);
    ActorModel* kokkoModel2 = mKokkoModel;
    kokkoModel2->mFlags |= 0x40000000;
    kokkoModel2->mMatrix.m[0][3] = mPosition.x;
    kokkoModel2->mMatrix.m[1][3] = mPosition.y;
    kokkoModel2->mMatrix.m[2][3] = mPosition.z;
    if (mKind != cKokkoKind_Big && (u8)mStateMachine.mState == cState_Fall) {
        ActorModel* kokkoModel3 = mKokkoModel;
        f32 scale = mFallScale * mLiftScale;
        kokkoModel3->mFlags |= 0x40000000;
        kokkoModel3->mScale.x = scale;
        kokkoModel3->mScale.y = scale;
        kokkoModel3->mScale.z = scale;
    } else {
        ActorModel* kokkoModel4 = mKokkoModel;
        f32 liftScale = mLiftScale;
        u32 flags = kokkoModel4->mFlags;
        kokkoModel4->mScale.x = liftScale;
        kokkoModel4->mFlags = flags | 0x40000000;
        kokkoModel4->mScale.y = liftScale;
        kokkoModel4->mScale.z = liftScale;
    }
    mKokkoModel->updateMatrix();
    mShadow->setPosition(&mShadowPosition);
    KokkoKind kind = mKind;
    if (mLevel == 0) {
        if (kind != cKokkoKind_Big) {
            f32 x14 = mPosition.x;
            if (mAttackerKind != 1) {
                interactShape = mInteractShape;
                if (interactShape) goto L52;
            }
            interactShape = mShape;
        L52:;
            interactShape->mPosition.x = x14;
            interactShape->mPosition.y = mPosition.y;
            interactShape->mPosition.z = mPosition.z;
            interactShape->update();
            return;
        }
    } else if (kind == cKokkoKind_Falling) {
        return;
    }
    f32 x19 = mShadowPosition.x;
    z = mShadowPosition.z;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    y = playerPosition->y;
    CollisionShape* shape = mShape;
    shape->mPosition.x = x19;
    shape->mPosition.y = y;
    shape->mPosition.z = z;
    mShape->update();
}

bool Kokko::calcOutOfRange()
{
    if (mKind != cKokkoKind_MiniGame && mAttackerKind == 1) {
        mStateMachine.execute();
        mAnimator->update();
        mAnimator->apply(mKokkoModel, 0);
        updateModel();
        if ((u8)mStateMachine.mState == cState_GndAttack && mTimer.mTime >= mTimer.mDuration) mIsDead = true;
    }
    return true;
}

void Kokko::calcLiftScale()
{
    f32 scale = 1.0f;
    f32 scaleBits = 0.25f * (mPosition.y - mGroundHeight - 0.0f) / 2.0f + scale;
    if (scaleBits > 1.0f) scale = scaleBits;
    mLiftScale = scaleBits;
    mLiftScale = scale;
}

void Kokko::enterGameWait()
{
    mTalkRequest = 1;
}

void Kokko::enterMiniGame()
{

}

void Kokko::enterReaction()
{
    f32 cos;
    f32 sin;
    sead::Vector3f away;
    f32 x;
    cos = 0.0f;
    sin = 0.0f;
    away.setSub(mPosition, *Actor::getPlayerPosition());
    sinCos(&sin, &cos, angleOf(away));
    f32 velocityZ = cos * 0.3f;
    mVelocity.x = sin * 0.3f;
    mVelocity.z = velocityZ;
    if (mCanSwarm && !isFlagOn(0)) {
        s32 damageNum = (u8)(mDamageNum + 1);
        mDamageNum = damageNum;
        if ((u32)damageNum >= 0xA) {
            mDamageNum = 0xA;
            if (mAngryTimer == 0) {
                mAngryTimer = 0x1F4;
                s32 duration = toUInt(12.0f + sGlobalRandom->getF32() * 1.0f * 12.0f);
                mSpawnTimer.mDuration = duration;
                if (duration == 0) {
                    mSpawnTimer.mRate = 0.0f;
                } else {
                    mSpawnTimer.mRate = 1.0f / (f32)(u32)duration;
                }
                mSpawnTimer.mTime = 0;
                setFlag(0, true);
                mCalcsOutOfRange = true;
                mViewDistanceSq = -1.0f;
            }
        }
    }
    changeAnim(3, 1.0f);
    playSE(sead::SafeString("SE_Kokko_V_ANGLY"), NULL);
    playSE(sead::SafeString("SE_Kokko_DAMAGE"), NULL);
}

void Kokko::onEventCalc(Event* event)
{
    s32 option[1];
    if (mHasGameTalk == 1) {
        s8 talkRequest = mTalkRequest;
        if (talkRequest == 0) {
            initTalkOption((u8*)option);
            field<u8>(option, 0x0) = 1;
            TalkEvent* talkEvent = mTalkEvent;
            if (!talkEvent->requestTalk(mTalker, (u8*)option, &sKokkoStartLabel)) return;
        } else {
            if (talkRequest != 1) return;
            initTalkOption((u8*)option);
            field<u8>(option, 0x0) = 1;
            TalkEvent* talkEvent2 = mTalkEvent;
            if (!talkEvent2->requestTalk(mTalker, (u8*)option, &sKokkoGameLabel)) return;
        }
        mTalkRequest = -1;
    }
}

void Kokko::enterFlyAttack()
{
    sead::Vector3f toPlayer;
    f32 rate;
    s32 v5;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 angle = angleOf(toPlayer);
    u8 level = mLevel;
    mAngle = angle;
    sead::Random* sGlobalRandom2 = sGlobalRandom;
    if (level == 0) {
        f32 random = sGlobalRandom2->getF32();
        mAngle = toInt((random * 20.0f + -10.0f) * 11930464.0f) + mAngle;
    } else {
        f32 random2 = sGlobalRandom2->getF32();
        mAngle = toInt((random2 * 50.0f + -25.0f) * 11930464.0f) + mAngle;
    }
    mFleeAngle = mAngle;
    changeAnim(7, 1.0f);
    if (mLevel == 0) {
        v5 = 0;
        rate = 0.006666667f;
        mTimer.mDuration = 0x96;
    } else {
        Animator* animator = mAnimator;
        u32 frame = sGlobalRandom->getU32(toUInt(animator->mTracks->mEndFrame));
        AnimTrack* tracks = animator->mTracks;
        f32 startFrame = (f32)(u32)frame;
        if (tracks->mFrame != startFrame) {
            tracks->mFrame = startFrame;
            tracks->mIsFrameSet = true;
        }
        rate = 0.008333334f;
        v5 = 0;
        mTimer.mDuration = 0x78;
    }
    mTimer.mRate = rate;
    mTimer.mTime = v5;
}

void Kokko::enterGndAttack()
{
    mTouchPosition = mPosition;
    changeAnim(8, 1.0f);
    mIsFleeAngleNew = false;
    mIsAttackPhase2 = false;
    if (mKind == cKokkoKind_Big) {
        playSE(sead::SafeString("SE_Kokko_V_ANGLY_L"), NULL);
    } else {
        playSE2(sead::SafeString("SE_Kokko_V_ANGLY"), NULL);
    }
    collide(0xDDF);
}

bool Kokko::onHit(ContactInfo* contact)
{
    mHitInfo->add(mHitAttr, contact);
    return true;
}

void Kokko::setFlash(bool isOn)
{
    s32 colors[2];
    mIsFlashing = isOn;
    field<u8>(colors, 0x0) = 0xFF;
    field<u8>(colors, 0x1) = 0xFF;
    field<u8>(colors, 0x2) = 0xFF;
    field<u8>(colors, 0x3) = 0xFF;
    u8 sKokkoFlashColor2 = sKokkoFlashColor[2];
    u8 sKokkoFlashColor3 = sKokkoFlashColor[1];
    u8 sKokkoFlashColor4 = sKokkoFlashColor[0];
    field<u8>(colors, 0x4) = sKokkoFlashColor[3];
    field<u8>(colors, 0x5) = sKokkoFlashColor2;
    field<u8>(colors, 0x6) = sKokkoFlashColor3;
    field<u8>(colors, 0x7) = sKokkoFlashColor4;
    ActorModel* kokkoModel = mKokkoModel;
    if (kokkoModel) {
        for (s32 material = 0; kokkoModel->mMaterialStates->mNum > material; material++) {
            kokkoModel->setConstantColor(material, 2, isOn ? (u32*)colors : (u32*)((s32)colors + 4));
        }
    }
}

void Kokko::spawnGameKokko(s16 kind, bool isFalling)
{
    s32 param[177];
    sead::Vector3f position;
    sead::Vector3f offset;
    position = mPosition;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    offset.z = sead::Vector3f::zero.z;
    offset.x = x;
    offset.y = y;
    makeVector(&offset, toInt((sGlobalRandom->getF32() * 360.0f + -180.0f) * 11930464.0f), 9.0f);
    offset.y = 0.0f;
    if (!isFalling) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        offset.y = playerPosition->y + 0.2f;
    } else {
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        offset.y = playerPosition2->y + 10.0f;
    }
    position.setAdd(position, offset);
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    if (kind == 3) {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjKokkoBig);
    } else {
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjKokko);
    }
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition = position;
    ((ActorParam*)param)->mArgs[1] = kind;
    ((ActorParam*)param)->mArgs[2] = !isFalling ? 2 : 3;
    if (mLevel == 3) {
        f32 step = sMiniGameMgr->getSeconds() * 0.01f;
        if (step < 0.0f) {
            step = 0.0f;
        } else if (step > 9.0f) {
            step = 9.0f;
        }
        ((ActorParam*)param)->mArgs[3] = toInt(step);
    }
    field<s32>(((ActorParam*)param), 0x32) = field<s32>(this, 0x36);
    field<u16>(((ActorParam*)param), 0x30) = field<u16>(this, 0x34);
    ((ActorParam*)param)->mParentId = mId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool Kokko::onContact(ContactInfo* contact)
{
    sead::Vector3f difference2;
    s32 angleDiff;
    sead::Vector3f difference;
    f32 x;
    f32 y = contact->mNormal.y;
    s32 state = (u8)mStateMachine.mState;
    s32 material = contact->mAttribute & 0x1F;
    if (!(y > 0.0f)) y = -y;
    s32 v2 = material == 6 ? 1 : 0;
    s32 normalY = bits(y);
    if (state != 5) {
        if (normalY > 0x3F7D70A4 && ((material == 0xB ? 1 : 0) | (material == 0xA ? 1 : 0)) != 0) {
            mTouchesPit = true;
        } else {
            if (v2 != 0 && normalY > 0x3F7D70A4) return false;
            if (0x3F4CCCCD > normalY || v2 != 0) {
                s32 wallAngle = angleOf(contact->mNormal);
                angleDiff = mAngle - wallAngle + (s32)(s32)0x80000000;
                s32 facing = absAngle(&angleDiff);
                if (facing >= sKokkoWallAngle || mAttackerKind == 1) return Actor::onContact(contact);
                if (mTurnWait == 0) {
                    if (mSpeed != 0.0f && (s32)((u32)(mAngle + 0x20000000) >> 0x1E) == (s32)((u32)(mTargetAngle + 0x20000000) >> 0x1E)) {
                        difference.setSub(mPosition, mTouchPosition);
                        f32 diffX = difference.x;
                        f32 diffZ = difference.z;
                        if (diffX * diffX + diffZ * diffZ < 0.0016f) {
                            s32 awayAngle = ((u32)(wallAngle + 0x20000000) >> 0x1E ^ 2) << 0x1E;
                            u32 dice = sGlobalRandom->getU32(0x64);
                            s32 targetAngle = mTargetAngle;
                            s32 newAngle = dice < 0x32 ? awayAngle + 0x40000000 : awayAngle + (s32)(s32)0xC0000000;
                            if (newAngle == targetAngle) newAngle += (s32)(s32)0x80000000;
                            mTargetAngle = newAngle;
                        }
                    }
                    s32 state2 = (u8)mStateMachine.mState;
                    mTurnWait = 0xA;
                    if (state2 == 2) {
                        difference2.setSub(mPosition, *Actor::getPlayerPosition());
                        s32 quarter = (u32)(angleOf(difference2) + 0x20000000) >> 0x1E;
                        s32 fleeAngle = quarter << 0x1E;
                        if ((s32)((u32)(mTargetAngle + 0x20000000) >> 0x1E) == quarter && (s32)((u32)(wallAngle + 0x20000000) >> 0x1E ^ 2) == quarter) {
                            u32 dice2 = sGlobalRandom->getU32(0x64);
                            s32 targetAngle2 = mTargetAngle;
                            fleeAngle = dice2 < 0x32 ? fleeAngle + 0x40000000 : fleeAngle + (s32)(s32)0xC0000000;
                            if (targetAngle2 == fleeAngle) fleeAngle += (s32)(s32)0x80000000;
                        }
                        mFleeAngle = fleeAngle;
                        mIsFleeAngleNew = true;
                    }
                }
            }
            mTouchPosition = mPosition;
        }
        return Actor::onContact(contact);
    }
    return false;
}

void Kokko::calc()
{
    sead::Vector3f offset;
    sead::Vector3f push;
    f32 y;
    f32 x;
    s32 turnWait = (s16)mTurnWait;
    if (turnWait > 0) mTurnWait = turnWait - 1;
    mStateMachine.execute();
    if (mKind != cKokkoKind_MiniGame) {
        if (mAttackerKind == 1) {
            mAnimator->update();
            mAnimator->apply(mKokkoModel, 0);
            updateModel();
            if (sMiniGameMgr->mKind == cMiniGameKind_Kokko) {
                GuardContact* guardContact = mGuardContact;
                if (guardContact && guardContact->mActorId != 0 && !sPlayerMgr->isBlinking()) {
                    GuardContact* guardContact2 = mGuardContact;
                    s32 playerId = sPlayerMgr->getPlayerId();
                    if (guardContact2->mActorId == playerId) {
                        sMiniGameMgr->finish();
                        GuardContact* guardContact3 = mGuardContact;
                        guardContact3->mActorId = 0;
                        guardContact3->mDepth = -3.40282347e38f;
                    }
                }
            }
        } else {
            u16 angryTimer = mAngryTimer;
            if (angryTimer != 0) {
                s32 angryTimer2 = (angryTimer - 1) * 0x10000;
                mAngryTimer = (u32)angryTimer2 >> 16;
                if ((s32)((u32)angryTimer2 >> 16) == 0) {
                    setFlag(0, false);
                    mDamageNum = 0;
                    mCalcsOutOfRange = true;
                    mViewDistanceSq = 100.0f;
                }
            }
            if (mCanSwarm && isFlagOn(0) && mAngryTimer == 0) mDamageNum = 0;
            s8 state = mStateMachine.mState;
            if (state != 4 && state != 6 && state != 5) {
                f32 velocityY = mVelocity.y - 0.0125f;
                if (velocityY < -0.8f) velocityY = -0.8f;
                mVelocity.y = velocityY;
                if (isOnGround()) {
                    if (mTouchesPit) mStateMachine.change(cState_Fall);
                    mVelocity.y = 0.0f;
                }
            }
            if (sPlayerMgr->isChangingRoom() || sPlayerMgr->isChangingRoomNextStage() || sPlayerMgr->isChangingRoomNext() || sPlayerMgr->isChangingRoomFloor()) {
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                if (playerPosition->y > mPosition.y) {
                    sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
                    mPosition.y = playerPosition2->y;
                    mVelocity.y = 0.0f;
                }
            }
            s8 state2 = mStateMachine.mState;
            if (state2 != 4 && state2 != 5) {
                if (state2 != 3) {
                    y = mVelocity.y;
                    setVelocity(mAngle, mSpeed);
                    mVelocity.y = y;
                }
                mPosition.setAdd(mPosition, mVelocity);
                if (mTurnWait == 0 && (u8)mStateMachine.mState == cState_Run) {
                    s32 swayTime = (s16)(mSwayTime + 1);
                    mSwayTime = swayTime;
                    f32* sinCos = &sSinCosTable[((u32)(swayTime * 0x471C7180) >> 0x18) * 4];
                    offset.x = (*sinCos + sinCos[1] * ((f32)(u32)(swayTime * 0x471C7180 & 0xFFFFFF) * 5.9604645e-8f)) * 0.06f;
                    offset.y = 0.0f;
                    offset.z = 0.0f;
                    rotateY(&offset, mAngle);
                    mPosition.setAdd(mPosition, offset);
                }
                s32 codeMask = 0xDDF;
                HitInfo* hitInfo = mHitInfo;
                if ((u8)mStateMachine.mState == cState_Thrown) codeMask -= 64;
                hitInfo->clear();
                s8 state3 = mStateMachine.mState;
                if (state3 != 5 && state3 != 6) checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1608, NULL, NULL);
                if (mHitInfo->mKindMask != 0) {
                    if ((u8)mStateMachine.mState == cState_Reaction) goto LFF;
                    mStateMachine.change(cState_Reaction);
                }
                if ((u8)mStateMachine.mState == cState_Thrown) goto L14B;
            LFF:;
                push.x = 0.0f;
                push.y = 0.0f;
                push.z = 0.0f;
                checkHitInRoom(&push, mShape, (ContactDelegate*)&mPushFilter, 0x170C, NULL, NULL);
                if (push.x != 0.0f || push.y != 0.0f || push.z != 0.0f) {
                    s32 pushAngle = angleOf(push);
                    chaseRate(&mAngle, pushAngle, sKokkoTurnSpeedMin, 0x71C71C7, 0.5f);
                    f32 pushX = push.x;
                    f32 pushZ = push.z;
                    f32 animSpeed = __builtin_sqrtf(pushX * pushX + pushZ * pushZ) * 10.0f + 1.0f;
                    Animator* animator = mAnimator;
                    if (animSpeed > 1.5f) animSpeed = 1.5f;
                    animator->mTracks->mSpeed = animSpeed;
                    push.setMul(push, 0.5f);
                    mPosition.setAdd(mPosition, push);
                } else {
                    mAnimator->mTracks->mSpeed = 1.0f;
                }
            L14B:;
                collide(codeMask);
            }
            mAnimator->update();
            mAnimator->apply(mKokkoModel, 0);
            updateModel();
            s8 state4 = mStateMachine.mState;
            if (state4 != 4 && state4 != 0 && state4 != 1) updateSwarm();
        }
    }
}

void Kokko::executeRun()
{
    sead::Vector3f away;
    s32 fleeAngle;
    if (mTurnWait == 0) {
        away.setSub(mPosition, *Actor::getPlayerPosition());
        mFleeAngle = angleOf(away);
        mIsFleeAngleNew = true;
    }
    if (mIsFleeAngleNew) {
        if (isOnWall()) {
            fleeAngle = mFleeAngle + (s32)(s32)0x80000000;
        } else {
            fleeAngle = mFleeAngle;
        }
        mTargetAngle = fleeAngle;
    }
    mIsFleeAngleNew = false;
    chaseRate(&mAngle, mTargetAngle, 0x16C16C1, 0x71C71C7, 0.7f);
    playSE2(sead::SafeString("SE_Kokko_V_RUN"), NULL);
    playWingSound(2, 0.7f, 1.0f);
}

bool Kokko::onThrow(s32 throwerId, sead::Vector3f* velocity)
{
    f32 x;
    bool isThrown = CarryObject::onThrow(throwerId, velocity);
    if (isThrown) {
        mStateMachine.change(velocity->x == 0.0f && velocity->y == 0.0f && velocity->z == 0.0f ? 0 : 6);
        isThrown = true;
    }
    return isThrown;
}

bool Kokko::onLift(s32 carrierId)
{
    if (mAttackerKind == 1 || !CarryObject::onLift(carrierId)) return false;
    mStateMachine.change(cState_Lifted);
    return true;
}

void Kokko::executeFall()
{
    f32 fallScale = mFallScale;
    f32 newScale = fallScale + (0.01f - fallScale) * 0.25f;
    mFallScale = newScale;
    if (newScale < 0.1f) {
        if (!touchesWater()) ((EventPlayerHost&)*this).playValley();
        mIsDead = true;
    }
}

void Kokko::executeFlow()
{
    TalkEvent* talkEvent = mTalkEvent;
    FlowPlayer* flowPlayer = talkEvent->getFlowPlayer();
    if (flowPlayer->isAtEnd() || !mHasGameTalk) {
        MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
        if (sMiniGameMgr2->mKind == cMiniGameKind_Kokko) {
            mLevel = sMiniGameMgr2->mKokkoLevel;
            mStateMachine.change(cState_MiniGame);
        }
    }
}

void Kokko::executeMove()
{
    sead::Vector3f toStart2;
    sead::Vector3f toStart;
    s32 angleDiff;
    f32 x;
    chaseRate(&mAngle, mTargetAngle, sKokkoTurnSpeedMin, sKokkoTurnSpeedMax, 0.3f);
    mSpeed = 0.03f;
    if (isOnWall() || mTurnWait != 0) {
        toStart.setSub(mStartPosition, mPosition);
        s32 startAngle = angleOf(toStart);
        mTargetAngle = startAngle;
        angleDiff = mAngle - startAngle;
        s32 turn = absAngle(&angleDiff);
        if ((u32)turn > (u32)sKokkoTurnSpeedMin) mSpeed = 0.0f;
    }
    if (getStartDistanceSqXZ() > 4.0f) {
        toStart2.setSub(mStartPosition, mPosition);
        mTargetAngle = angleOf(toStart2);
    }
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 diffX = playerPosition->x - mPosition.x;
    f32 diffZ = playerPosition->z - mPosition.z;
    if (diffX * diffX + diffZ * diffZ <= 2.0f) sPlayerMgr->requestLookAt(&mPosition, 1, 0.07f);
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        Animator* animator = mAnimator;
        if ((u8)toUInt(animator->mTracks->mEndFrame) == (u8)toUInt(animator->mTracks->mFrame)) mStateMachine.change(cState_Wait);
    }
    playSE2(sead::SafeString("SE_Kokko_V_NORMAL"), NULL);
}

void Kokko::executeWait()
{
    sead::Vector3f toStart;
    s32 angleDiff;
    f32 x;
    calcLiftScale();
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 diffX = playerPosition->x - mPosition.x;
    f32 diffZ = playerPosition->z - mPosition.z;
    if (diffX * diffX + diffZ * diffZ <= 2.0f) sPlayerMgr->requestLookAt(&mPosition, 1, 0.07f);
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
        playSE2(sead::SafeString("SE_Kokko_V_NORMAL"), NULL);
    } else {
        mStateMachine.change(cState_Move);
        if (isWallAhead(mTargetAngle, 2.0f)) {
            toStart.setSub(mStartPosition, mPosition);
            s32 startAngle = angleOf(toStart);
            mTargetAngle = startAngle;
            angleDiff = mAngle - startAngle;
            s32 turn = absAngle(&angleDiff);
            if ((u32)turn > (u32)sKokkoTurnSpeedMin) mSpeed = 0.0f;
        }
    }
}

static f32 clamp(f32 value, f32 min, f32 max)
{
    if (value < min) return min;
    return value > max ? max : value;
}

static void setFrame(AnimTrack* track, f32 frame)
{
    if (track->mFrame == frame) return;
    track->mFrame = frame;
    track->mIsFrameSet = true;
}

static bool hasGameTalk(Course course)
{
    return (u32)course <= cCourse_EnemyAttackL && course != cCourse_Dummy7;
}

Kokko::Kokko(ActorParam* param)
    : CarryObject(param, true),
      mGuardContact(new GuardContact()),
      mHitInfo(new HitInfo()),
      mOwnContactDelegate(this, &Kokko::onContact),
      mHitDelegate(this, &Kokko::onHit),
      mPushFilter(this, &Kokko::filterPush),
      mGuardDelegate(NULL, NULL),
      mColorAnimator(NULL),
      mShape(NULL),
      mCollider(new Collider()),
      unk578(0xF),
      unk579(-1),
      unk57A(-1),
      unk588(0),
      unk58A(1),
      unk58C(1.0f),
      mPitch(0),
      mTargetAngle(0),
      mFleeAngle(0),
      mSwayTime(0),
      mTurnWait(0),
      mSpeed(0.0f),
      mGroundHeight(param->mPosition.y),
      mLiftScale(1.0f),
      mFallScale(1.0f),
      mAngryTimer(0),
      mDamageNum(0),
      mLevel(0),
      mGameStep(0),
      mIsFlashing(false),
      mIsFleeAngleNew(false),
      mCanSwarm(param->mFlagNums[0] != 0),
      mIsAttackPhase2(false),
      mHasHitWall(false),
      mIsWingSoundPlayed(false),
      mAttackerKind(0),
      mTalkEvent(NULL),
      mTalker(NULL),
      mActionDelegate(NULL, NULL),
      mBranchDelegate(NULL, NULL),
      mRecordSeconds(0),
      mTalkRequest(-1),
      mHasGameTalk(true),
      mHasNoRecord(false),
      mTouchesPit(false)
{

    mKind = (KokkoKind)(u32)clamp((f32)(u8)param->mArgs[1], 0.0f, 4.0f);
    if (getActorId() == cActorId_ObjHonekko) {
        mKind = cKokkoKind_Honekko;
    } else if (getActorId() == cActorId_ObjKokkoMiniGame) {
        mKind = cKokkoKind_MiniGame;
    }

    if (mKind == cKokkoKind_MiniGame) {
        sPlayerMgr->setLowLifeSoundOff(true);
        sMenuMgr->closeMainGameScene();
        sMenuMgr->mFlags |= 1;
        mLevel = (u32)clamp((f32)param->mArgs[0], 0.0f, 3.0f);

        mStateMachine.initialize(this, 12);
        mEventPlayer.mStateMachine = &mStateMachine;
        mEventPlayer.mStateNum = 12;
        mStateMachine.registerState(9, "cState_GameWait", &Kokko::enterGameWait, &Kokko::executeGameWait, NULL);
        mStateMachine.registerState(10, "cState_MiniGame", &Kokko::enterMiniGame, &Kokko::executeMiniGame, NULL);
        mStateMachine.registerState(11, "cState_Flow", &Kokko::enterFlow, &Kokko::executeFlow, NULL);
        mCalcsOutOfRange = true;
        mViewDistanceSq = -1.0f;
        mHasGameTalk = hasGameTalk(sStageMgr->mLocation.mCourse);
        mHasNoRecord = !sMiniGameMgr->hasRecord(0);

        mTalkEvent = new TalkEvent();
        mActionDelegate = KokkoActionDelegate(this, &Kokko::updateAction);
        mTalkEvent->mFlowPlayer.mEventHandler = &mActionDelegate;
        mBranchDelegate = KokkoBranchDelegate(this, &Kokko::evaluateBranch);
        mTalkEvent->mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
        registerEventReceiver();
        mTalker = new KokkoTalker(this);
        mStateMachine.change(11);
        return;
    }

    mShadow = createShadow(0);
    mAttackerKind = (u32)clamp((f32)(u8)param->mArgs[2], 0.0f, 3.0f);
    bool isHarmless = false;
    if (mAttackerKind == 2 || mAttackerKind == 3) {
        isHarmless = true;
        if (mAttackerKind == 3) {
            sead::Vector3f scale;
            scale.x = 1.0f;
            scale.y = 4.0f;
            scale.z = 1.0f;
            mShadow->setScale(&scale);
            mKind = cKokkoKind_Falling;
        }
        mAttackerKind = 1;
    }

    mKokkoModel = createModel(1, 0, 0, true, 0, 0);
    for (s32 i = 0; i < mKokkoModel->mMaterialStates->mNum; i++) {
        H3dMaterialState* state = &mKokkoModel->mMaterialStates->mStates[i];
        if (state != NULL) state->mFlags |= 0x400;
    }
    mTouchPosition = mPosition;
    mModel = mKokkoModel;

    ModelResource* resource = mProfile->mModelResources[0];
    if (mKind == cKokkoKind_Big) {
        mAnimator = createAnimator(1, true);
        mAnimator->loadResource_00169688(0, "fly", resource);
        mAnimator->createBuffers(-1, -1, NULL);
    } else {
        mAnimator = createAnimator(9, true);
        for (s32 i = 0; i < 9; i++) mAnimator->loadResource_00169688(i, sObjKokkoAnimNames[i], resource);
        mAnimator->createBuffers(-1, -1, NULL);
        mAngle = (s32)((sGlobalRandom->getF32() * 360.0f - 180.0f) * 11930464.0f);
    }
    AnimRequest request(0, 0, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->apply(mKokkoModel, 0);

    if (mKind == cKokkoKind_Falling) {
        mColorAnimator = new Animator(1, sEmptyString, 1);
        mColorAnimator->loadResource(0, "color", mProfile->mModelResources[0]);
        mColorAnimator->bind(0, mKokkoModel);
        mColorAnimator->createBuffers(-1, -1, NULL);
        AnimRequest colorRequest(0, 10, false);
        mColorAnimator->play(&colorRequest);
        setFrame(mColorAnimator->mTracks, 1.0f);
        mColorAnimator->mTracks->mSpeed = 0.0f;
        mColorAnimator->update();
        mColorAnimator->apply(mKokkoModel, 0);
    }

    mShadow->setVisible(true);
    if (mAttackerKind == 1) {
        Actor* parent = sActorMgr->mTable.findById(mParentId);
        if (parent == NULL) {
            mIsDead = true;
            return;
        }
        s32 shapeIndex = 0;
        Kokko* game = sead::DynamicCast<Kokko>(parent);
        if (game != NULL && game->mKind == cKokkoKind_MiniGame) {
            mLevel = game->mLevel + 1 > 4 ? 4 : game->mLevel + 1;
            if (mLevel == 4) mGameStep = (u32)clamp((f32)param->mArgs[3], 0.0f, 9.0f);
            if (mKind != cKokkoKind_Big) shapeIndex = 1;
        }
        mShape = createShape(shapeIndex);
        mShape->mPosition = mPosition;
        mShape->update();
        mCalcsOutOfRange = true;
        mViewDistanceSq = -1.0f;
    } else {
        createInteractShape(0);
        mShape = mInteractShape;
        mInteractCollider.unk3C = 0.8f;
        registerInteractCollider();
    }
    updateModel();

    mOwnContactDelegate = KokkoContactDelegate(this, &Kokko::onContact);
    mContactDelegate = (ContactDelegate*)&mOwnContactDelegate;
    mHitDelegate = KokkoContactDelegate(this, &Kokko::onHit);
    mPushFilter = KokkoContactDelegate(this, &Kokko::filterPush);
    mGuardDelegate = KokkoContactDelegate(this, &Kokko::onGuardContact);
    mCollider->unk3C = 0.8f;
    s32 ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mGuardDelegate, 0xF7FF);

    mStateMachine.initialize(this, 12);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 12;
    mStateMachine.registerState(0, "cState_Wait", &Kokko::enterWait, &Kokko::executeWait, NULL);
    mStateMachine.registerState(1, "cState_Move", &Kokko::enterMove, &Kokko::executeMove, NULL);
    mStateMachine.registerState(2, "cState_Run", &Kokko::enterRun, &Kokko::executeRun, NULL);
    mStateMachine.registerState(3, "cState_Reaction", &Kokko::enterReaction, &Kokko::executeReaction, NULL);
    mStateMachine.registerState(4, "cState_Fall", &Kokko::enterFall, &Kokko::executeFall, NULL);
    mStateMachine.registerState(5, "cState_Lifted", &Kokko::enterLifted, &Kokko::executeLifted, NULL);
    mStateMachine.registerState(6, "cState_Thrown", &Kokko::enterThrown, &Kokko::executeThrown, NULL);
    mStateMachine.registerState(7, "cState_FlyAttack", &Kokko::enterFlyAttack, &Kokko::executeFlyAttack, NULL);
    mStateMachine.registerState(8, "cState_GndAttack", &Kokko::enterGndAttack, &Kokko::executeGndAttack, NULL);
    if (isHarmless) mCollider->mAttr.mDamage = 0;

    if (mKind != cKokkoKind_Big && mAttackerKind != 1) {
        if (mCollider != NULL) setHitAttr(mCollider);
        mStateMachine.change(sGlobalRandom->getU32(100) < 50 ? 0 : 1);
        return;
    }
    if (mKind == cKokkoKind_Falling && mCollider != NULL) setHitAttr(mCollider);
    mStateMachine.change(7);
}

Kokko::~Kokko()
{
    KokkoKind kind = mKind;
    if (kind == cKokkoKind_MiniGame) {
        sPlayerMgr->setItemsDisabled(false);
        TalkEvent* talkEvent = mTalkEvent;
        FlowPlayer* flowPlayer = talkEvent->getFlowPlayer();
        if (!flowPlayer->isAtEnd()) {
            TalkEvent* talkEvent2 = mTalkEvent;
            FlowPlayer* flowPlayer7 = talkEvent2->getFlowPlayer();
            flowPlayer7->end();
        }
    }
}

void MenuMgr::setMessageString(sead::WSafeString* text)
{
    text->cstr();
    f32 stringTop = flt((s32)text->mStringTop);
    s32 length = text->calcLength();
    (f32&)mMessageSlot.mString.mText = stringTop;
    mMessageSlot.mString.mFile = NULL;
    mMessageSlot.mString.mSize = length << 1;
    mMessageSlot.mString.mIndex = -1;
    MessageWindow* window = mMessageSlot.mWindow;
    if (window) {
        MessageWriter* writer = window->mText.mWriter;
        if (writer) {
            writer->mString.mSize = mMessageSlot.mString.mSize;
            writer->mString.mIndex = -1;
            (f32&)writer->mString.mText = stringTop;
            writer->mString.mFile = NULL;
        }
    }
}

f32 MiniGameMgr::getSeconds()
{
    return (f32)(u32)mTime * 0.016666668f;
}

s32 MiniGameMgr::getKokkoSecondsPartLeft()
{
    s32 lastTimeLeft = mLastTimeLeft;
    return lastTimeLeft == -1 ? 0 : (s16)toInt((f32)(u32)lastTimeLeft * 0.016666668f);
}

s32 MiniGameMgr::getKokkoRecordSecondsPart()
{
    return (s16)toInt((f32)(u32)mRecords[0] * 0.016666668f);
}

s32 MiniGameMgr::getKokkoSecondsPart()
{
    return (s16)toInt((f32)(u32)mLastTime * 0.016666668f);
}

s32 MiniGameMgr::getKokkoCentisecondsPartLeft()
{
    s32 v;
    s32 lastTimeLeft = mLastTimeLeft;
    if (lastTimeLeft == -1) {
        v = 0;
    } else {
        s32 v2 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)lastTimeLeft)) >> 32) >> 5;
        f32 x = (f32)(u32)((lastTimeLeft + (v2 - (v2 << 4) << 2)) * 0x64) * 0.016666668f;
        s32 v3 = toInt(x);
        if ((f32)v3 != x && 0.0f <= x) v3++;
        v = (s16)v3;
    }
    return v;
}

s32 MiniGameMgr::getKokkoRecordCentisecondsPart()
{
    s32 records = mRecords[0];
    s32 v = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)records)) >> 32) >> 5;
    f32 x = (f32)(u32)((records + (v - (v << 4) << 2)) * 0x64) * 0.016666668f;
    s32 v2 = toInt(x);
    if ((f32)v2 != x && 0.0f <= x) v2++;
    return (s16)v2;
}

s32 MiniGameMgr::getKokkoCentisecondsPart()
{
    s32 lastTime = mLastTime;
    s32 v = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0x88888889 * (u32)lastTime)) >> 32) >> 5;
    f32 x = (f32)(u32)((lastTime + (v - (v << 4) << 2)) * 0x64) * 0.016666668f;
    s32 v2 = toInt(x);
    if ((f32)v2 != x && 0.0f <= x) v2++;
    return (s16)v2;
}

f32 Kokko::getCarrySpeedRate()
{
    return 1.0f;
}
