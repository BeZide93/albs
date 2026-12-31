#include "Actor/Player/PlayerStateDie.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Camera/DirectCamera.hpp"
#include "Event/Event.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/Course.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_007110F8;
extern s32 data_007110FC;
extern f32 data_0079648C;
extern f32 data_00796490;
extern f32 data_00796494;
extern f32 data_00796498;
extern f32 data_0079649C;
extern f32 data_007964A0;
extern f32 data_007964A4;
extern f32 data_007964A8;
extern f32 data_007964AC;
extern f32 data_007964B0;
extern f32 data_007964B4;
extern f32 data_007964B8;
extern f32 data_007964BC;
extern f32 data_007964C0;
extern f32 data_007964C4;
extern f32 data_007964C8;
extern f32 data_007964CC;
extern f32 data_007964D0;
extern f32 data_007964D4;
extern f32 data_007964D8;
extern f32 data_007964DC;
extern f32 data_007964E0;
extern f32 data_007964E4;
extern f32 data_007964E8;

void PlayerObject::setDrawnOverDarkness(bool isOn)
{
    mModel->setDrawnOverDarkness(isOn);
    for (s32 i = 0; i < 0x19; i++) {
        mParts[i]->setDrawnOverDarkness(isOn);
    }
}

bool PlayerObject::addLife(s32 num)
{
    mLife.add(num);
    return true;
}

void PlayerItems::useFairyBottle()
{
    s32 v;
    s8 item2;
    s32 i;
    PlayerObject* player = mPlayer;
    s8 item = player->mItemSlots[2].mItem;
    if (item >= 0 && (u32)(item - 0x12) <= 4) {
        v = (s32)((u8*)this + item * 4);
        if (field<s32>(v, 0x28) != 0 && field<s32>(v, 0x94) == 5) goto L2F;
    }
    item2 = player->mItemSlots[1].mItem;
    if (item2 >= 0 && (u32)(item2 - 0x12) <= 4) {
        v = (s32)((u8*)this + item2 * 4);
        if (field<s32>(v, 0x28) != 0 && field<s32>(v, 0x94) == 5) goto L2F;
    }
    i = 0x12;
    for (;;) {
        if ((u32)(i - 0x12) <= 4) {
            s32 v2 = (s32)((u8*)this + i * 4);
            if (field<s32>(v2, 0x28) != 0 && field<s32>(v2, 0x94) == 5) break;
        }
        i++;
        if (i > 0x16) return;
    }
    mLevels[i + 27] = 0;
    return;
L2F:;
    field<s32>(v, 0x94) = 0;
}

void BgmMgr::playPlayerDown()
{
    stop(0x10000, -1, 0xF, false);
    sSoundMgr->endScreenBasedSound();
    SoundMgr* sSoundMgr2 = sSoundMgr;
    sSoundMgr2->mScreenBasedFlags |= 4;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) return;
    }
    prepare(sBgmNameGameOver);
    ((StateMachine<EnvSoundMgr>*)&mStateMachine)->change(1);
    mIsPlayerDownEnding = false;
}

void SoundMgr::endPlayerDown()
{
    mBgmMgr->endPlayerDown();
}

void BgmMgr::playPlayerDownResurge()
{
    s32 life = sPlayerMgr->getLife();
    if (life == 0 && sPlayerMgr->hasFairyLeft()) {
        (mVolumeFaders.at(1))->set(0xF, 0.0f);
        ((StateMachine<EnvSoundMgr>*)&mStateMachine)->change(2);
    }
}

void PlayerPart::setDrawnOverDarkness(bool isOn)
{
    ActorModel* model = mModel;
    u32 flags = model->mFlags;
    model->mFlags = isOn ? (s32)(flags | 0x200000) : (s32)(flags & ~0x200000);
    ActorModel* model2 = mModel;
    u32 flags2 = model2->mFlags;
    model2->mFlags = isOn ? (s32)(flags2 | 1) : (s32)(flags2 & ~1);
    mModel->setRegistered(isOn, -1);
}

void PlayerStateDie::enter(PlayerStateChange* change)
{
    f32 x;
    mStateMgr->stopBlinking();
    sEventMgr->cancel(mStateMgr->mRoomChangeEvent);
    WorldRenderer* sWorldRenderer2 = sWorldRenderer;
    f32 x5 = 0.0f;
    mStencilSphere = sWorldRenderer2->mStencilSphere;
    mStencilPlane = sWorldRenderer2->mStencilPlane;
    s16 state = change->mState;
    if (state != 0x98) {
        if (state == 0x99) {
            sEventMgr->cancel(mStateMgr->mRoomChangeEvent);
            sFilterMgr->suspendExtraFilter(false, 0x5A);
            sFilterMgr->mIsGlassFilterOff = true;
            mTimer.mDuration = 0x78;
            mTimer.mRate = 0.008333334f;
            mTimer.mTime = 0;
            mModel->setFace(2);
            s32* angle = mAngle;
            mAngleSpring.mValue = (f32)(u32)*angle * 8.381903e-8f;
            mAngleSpring.mVelocity = x5;
            mStartAngle = (f32)(u32)*angle * 8.381903e-8f;
            mGoalAngle = -630.0f;
            mStep = 0;
            sActorMgr->mCourseWork->mWaterLevels[0] = 0;
            sSoundMgr->playSystemSE("SE_PL_DOWN_START", NULL);
        } else if (state == 0x9A) {
            mTimer.mDuration = 0x2D;
            mTimer.mRate = 0.022222223f;
            mTimer.mTime = 0;
            mPlayer->addLife(0x14);
            u16* p4 = &sMenuMgr->mFlags;
            *p4 &= ~0x103;
            mPlayer->mItems.useFairyBottle();
            return;
        }
        return;
    }
    ActorModel* stencilSphere = sWorldRenderer2->mStencilSphere;
    mStencilSphere = stencilSphere;
    mStencilPlane = sWorldRenderer2->mStencilPlane;
    stencilSphere->setVisible(true);
    mStencilSphere->setRegistered(true, -1);
    mStencilPlane->setVisible(true);
    mStencilPlane->setRegistered(true, -1);
    mSphereScale = 15.0f;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mLocation.mCourse == cCourse_DungeonBoss && sStageMgr2->mLocation.mStage == 0) {
        StereoRenderCamera* camera = sWorldRenderer->getCamera();
        sead::DirectCamera* directCamera = (s32)(camera->mFlags & 1) != 0 ? &camera->mDirectCamera : (sead::DirectCamera*)&camera->mLookAtCamera;
        if (!sead::IsDerivedFrom<sead::LookAtCamera>(directCamera)) directCamera = NULL;
        if (!directCamera) {
            mSphereScale = 15.0f;
        } else {
            sead::Vector3f* vector3f = &mPlayer->mPosition;
            f32 x6 = directCamera->mDirectMatrix.m[0][0] - vector3f->x;
            f32 x7 = directCamera->mDirectMatrix.m[0][1] - vector3f->y;
            f32 x8 = directCamera->mDirectMatrix.m[0][2] - vector3f->z;
            f32 distance = __builtin_sqrtf(x6 * x6 + x7 * x7 + x8 * x8) - 1.0f;
            if (distance < 0.1f) {
                distance = 0.1f;
            } else if (distance > 15.0f) {
                distance = 15.0f;
            }
            mSphereScale = distance;
        }
    }
    ActorModel* stencilSphere2 = mStencilSphere;
    PlayerObject* player = mPlayer;
    stencilSphere2->mFlags |= 0x40000000;
    stencilSphere2->mMatrix.m[0][3] = player->mPosition.x;
    stencilSphere2->mMatrix.m[1][3] = player->mPosition.y;
    stencilSphere2->mMatrix.m[2][3] = player->mPosition.z;
    ActorModel* stencilSphere3 = mStencilSphere;
    f32 sphereScale = mSphereScale;
    u32 flags = stencilSphere3->mFlags;
    stencilSphere3->mScale.x = sphereScale;
    stencilSphere3->mFlags = flags | 0x40000000;
    stencilSphere3->mScale.y = sphereScale;
    stencilSphere3->mScale.z = sphereScale;
    mStencilSphere->updateMatrix();
    if ((data_007110F8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007110F8) != 0) {
        data_0079648C = 100.0f;
        data_00796490 = x5;
        data_00796494 = x5;
        data_00796498 = x5;
        data_0079649C = x5;
        data_007964A0 = 100.0f;
        data_007964A4 = x5;
        data_007964A8 = x5;
        data_007964AC = x5;
        data_007964B0 = x5;
        data_007964B4 = 100.0f;
        data_007964B8 = -1.0f;
    }
    sead::Matrix34f* matrix34f = &sWorldRenderer->getCamera()->mInverseViewMatrix;
    ActorModel* stencilPlane = mStencilPlane;
    stencilPlane->mFlags |= 0x40000000;
    multiplyMatrix(&stencilPlane->mMatrix, matrix34f, (sead::Matrix34f*)&data_0079648C);
    mStencilPlane->updateMatrix();
    mTimer.mDuration = 0x2D;
    mTimer.mRate = 0.022222223f;
    mTimer.mTime = 0;
    mPlayer->setDrawnOverDarkness(true);
    Event* current = sEventMgr->mCurrent;
    if (!current || current != mStateMgr->mGameOverEvent) {
        changeState(cPlayerState_Wait);
    } else {
        u32 time = mTimer.mTime;
        u32 v19 = time;
        u32 v20 = mTimer.mDuration;
        if (v19 < v20) {
            v19 = time;
            v20 = 0x2D;
        }
        bool* p2 = &sWorldRenderer->mIsWorldHidden;
        if (v19 >= v20) {
            *p2 = true;
        } else {
            *p2 = false;
        }
        ActorModel* stencilSphere4 = mStencilSphere;
        PlayerObject* player2 = mPlayer;
        stencilSphere4->mFlags |= 0x40000000;
        stencilSphere4->mMatrix.m[0][3] = player2->mPosition.x;
        stencilSphere4->mMatrix.m[1][3] = player2->mPosition.y;
        stencilSphere4->mMatrix.m[2][3] = player2->mPosition.z;
        u32 duration = mTimer.mDuration;
        ActorModel* stencilSphere5 = mStencilSphere;
        if ((s32)duration != 0) {
            u32 time2 = mTimer.mTime;
            if ((s32)time2 != 0) x5 = duration <= time2 ? 1.0f : (f32)(u32)time2 * mTimer.mRate;
        }
        f32 sphereScale2 = mSphereScale;
        stencilSphere5->mFlags |= 0x40000000;
        f32 modelScale = (1.0f - x5) * sphereScale2;
        if (modelScale < 0.01f) modelScale = 0.01f;
        stencilSphere5->mScale.x = modelScale;
        stencilSphere5->mScale.y = modelScale;
        stencilSphere5->mScale.z = modelScale;
        mStencilSphere->updateMatrix();
        u32 time3 = mTimer.mTime;
        if (time3 < mTimer.mDuration) {
            mTimer.mTime = (s32)time3 + 1;
        } else if ((u32)mStateMgr->mStateTimer > 0x37) {
            changeState(cPlayerState_DieAnm);
        }
    }
    sSoundMgr->startPlayerDown();
    mModel->setFace(2);
}

void PlayerStateDie::execute(PlayerStateId state, bool isInEvent)
{
    sead::Vector3f direction;
    f32 x20;
    u32 time5;
    f32 x = 0.0f;
    if ((data_007110FC & 1) == 0 && __cxa_guard_acquire((s32*)&data_007110FC) != 0) {
        data_007964BC = 100.0f;
        data_007964C0 = x;
        data_007964C4 = x;
        data_007964C8 = x;
        data_007964CC = x;
        data_007964D0 = 100.0f;
        data_007964D4 = x;
        data_007964D8 = x;
        data_007964DC = x;
        data_007964E0 = x;
        data_007964E4 = 100.0f;
        data_007964E8 = -1.0f;
    }
    sead::Matrix34f* matrix34f = &sWorldRenderer->getCamera()->mInverseViewMatrix;
    ActorModel* stencilPlane = mStencilPlane;
    stencilPlane->mFlags |= 0x40000000;
    multiplyMatrix(&stencilPlane->mMatrix, matrix34f, (sead::Matrix34f*)&data_007964BC);
    mStencilPlane->updateMatrix();
    sead::Vector3f* velocity = mVelocity;
    f32 x10 = 1.0f;
    velocity->x = x;
    velocity->y = x;
    velocity->z = x;
    if (state == cPlayerState_DieBefore) {
        Event* current = sEventMgr->mCurrent;
        if (!current || current != mStateMgr->mGameOverEvent) {
            changeState(cPlayerState_Wait);
            return;
        }
        u32 time = mTimer.mTime;
        u32 v4 = time;
        u32 v5 = mTimer.mDuration;
        if (v4 < v5) {
            v4 = time;
            v5 = 0x2D;
        }
        bool* p2 = &sWorldRenderer->mIsWorldHidden;
        if (v4 >= v5) {
            *p2 = true;
        } else {
            *p2 = false;
        }
        ActorModel* stencilSphere = mStencilSphere;
        PlayerObject* player = mPlayer;
        stencilSphere->mFlags |= 0x40000000;
        stencilSphere->mMatrix.m[0][3] = player->mPosition.x;
        stencilSphere->mMatrix.m[1][3] = player->mPosition.y;
        stencilSphere->mMatrix.m[2][3] = player->mPosition.z;
        u32 duration = mTimer.mDuration;
        ActorModel* stencilSphere2 = mStencilSphere;
        if ((s32)duration != 0) {
            u32 time2 = mTimer.mTime;
            if ((s32)time2 != 0) x = duration <= time2 ? x10 : (f32)(u32)time2 * mTimer.mRate;
        }
        f32 sphereScale = mSphereScale;
        stencilSphere2->mFlags |= 0x40000000;
        f32 closeScale = (x10 - x) * sphereScale;
        if (closeScale < 0.01f) closeScale = 0.01f;
        stencilSphere2->mScale.x = closeScale;
        stencilSphere2->mScale.y = closeScale;
        stencilSphere2->mScale.z = closeScale;
        mStencilSphere->updateMatrix();
        u32 time3 = mTimer.mTime;
        if (time3 < mTimer.mDuration) {
            mTimer.mTime = (s32)time3 + 1;
        } else if ((u32)mStateMgr->mStateTimer > 0x37) {
            changeState(cPlayerState_DieAnm);
        }
    } else if (state == cPlayerState_DieAnm) {
        sWorldRenderer->mIsWorldHidden = true;
        GameOverEvent* gameOverEvent = mStateMgr->mGameOverEvent;
        if (gameOverEvent && gameOverEvent->mCameraRequest.mId == 0) {
            direction.x = -1.0f;
            direction.y = x;
            direction.z = -1.0f;
            gameOverEvent->setCamera(mPosition, &sCameraParams[1], &direction);
        }
        s32 step = mStep;
        if (step == 0) {
            u32 duration2 = mTimer.mDuration;
            if ((s32)duration2 != 0) {
                u32 time4 = mTimer.mTime;
                if ((s32)time4 != 0) {
                    x20 = duration2 <= time4 ? x10 : (f32)(u32)time4 * mTimer.mRate;
                    goto LC5;
                }
            }
            x20 = x;
        LC5:;
            f32 startAngle = mStartAngle;
            f32 x21 = x20 / x10;
            f32 x22 = x21 * x21 - x21;
            f32 x23 = x21 * x21 - x22 * x21 * 2.0f;
            *mAngle = degToAngle(startAngle - x23 * startAngle + x23 * mGoalAngle + (x22 * x21 - x22) * x + x22 * x21 * x);
            if ((s32)(mTimer.mDuration - mTimer.mTime) == 0xF) {
                PlayerModel* model = mModel;
                model->mUpperAnim.play(cPlayerAnim_DieEd, true, true, 6);
                model->mLowerAnim.play(cPlayerAnim_DieEd, true, true, 6);
            }
            time5 = mTimer.mTime;
            if (time5 >= mTimer.mDuration) {
                mTimer.mDuration = 0x3C;
                mStep = 1;
                mTimer.mRate = 0.016666668f;
                mTimer.mTime = 0;
                sSoundMgr->playSystemSE("SE_PL_DOWN_END", NULL);
                sSoundMgr->playRandomVoice("SE_PV_DOWN_END", NULL);
                sSoundMgr->endPlayerDown();
                goto L129;
            }
        } else {
            if (step != 1) goto L129;
            time5 = mTimer.mTime;
            if (time5 >= mTimer.mDuration) {
                mStateMgr->mGameOverEvent->mCanContinue = true;
                goto L129;
            }
        }
        mTimer.mTime = (s32)time5 + 1;
    L129:;
        f32 tiltBackRate2 = mModel->getTiltBackRate();
        mModel->mTiltRate = tiltBackRate2 + -tiltBackRate2 * 0.1f;
        LightMgr* sLightMgr2 = sLightMgr;
        LightTransition* transition = sLightMgr2->mTransition;
        if (transition) {
            DarkLightFollower* darkLights = transition->mDarkLights;
            if (darkLights && darkLights->mEntryNum != 0) sLightMgr2->addLitNum(2, sLightMgr2->mRoom);
        }
    } else if (state == cPlayerState_Resurge) {
        if ((u32)mStateMgr->mStateTimer > 0x1E) approach(mAngle, 0, 0.05f);
        if ((u32)mStateMgr->mStateTimer > 0x50) mModel->mTiltRate = x10;
        ActorModel* stencilSphere3 = mStencilSphere;
        PlayerObject* player2 = mPlayer;
        stencilSphere3->mFlags |= 0x40000000;
        stencilSphere3->mMatrix.m[0][3] = player2->mPosition.x;
        stencilSphere3->mMatrix.m[1][3] = player2->mPosition.y;
        stencilSphere3->mMatrix.m[2][3] = player2->mPosition.z;
        u32 duration3 = mTimer.mDuration;
        ActorModel* stencilSphere4 = mStencilSphere;
        if ((s32)duration3 != 0) {
            u32 time6 = mTimer.mTime;
            if ((s32)time6 != 0) {
                if (duration3 <= time6) goto L164;
                x10 = (f32)(u32)time6 * mTimer.mRate;
                goto L164;
            }
        }
        x10 = x;
    L164:;
        stencilSphere4->mFlags |= 0x40000000;
        f32 x38 = x10 * 15.0f;
        if (x38 < 0.01f) x38 = 0.01f;
        stencilSphere4->mScale.x = x38;
        stencilSphere4->mScale.y = x38;
        stencilSphere4->mScale.z = x38;
        mStencilSphere->updateMatrix();
        if (mStateMgr->mStateTimer == 0x82) {
            sFilterMgr->resumeExtraFilter(0x5A);
            sFilterMgr->mIsGlassFilterOff = false;
        }
        if ((u32)mStateMgr->mStateTimer < 0x82) {
            sWorldRenderer->mIsWorldHidden = true;
        } else {
            u32 time7 = mTimer.mTime;
            if (time7 < mTimer.mDuration) mTimer.mTime = (s32)time7 + 1;
            sWorldRenderer->mIsWorldHidden = false;
        }
        if ((u32)mStateMgr->mStateTimer < 0x64) {
            LightMgr* sLightMgr3 = sLightMgr;
            LightTransition* transition2 = sLightMgr3->mTransition;
            if (transition2) {
                DarkLightFollower* darkLights2 = transition2->mDarkLights;
                if (darkLights2 && darkLights2->mEntryNum != 0) sLightMgr3->addLitNum(2, sLightMgr3->mRoom);
            }
        }
        PlayerStateMgr* stateMgr = mStateMgr;
        if ((u32)stateMgr->mStateTimer >= 0x1E) stateMgr->mGameOverEvent->mCanEndRevival = true;
        PlayerStateMgr* stateMgr2 = mStateMgr;
        Event* current2 = sEventMgr->mCurrent;
        if (!current2 || current2 != stateMgr2->mGameOverEvent) {
            stateMgr2->startBlinking(0);
            changeState((PlayerStateId)(mInput->mStickPower > x ? 1 : 0));
        }
    } else if (state == cPlayerState_DieRental) {
        LightMgr* sLightMgr4 = sLightMgr;
        LightTransition* transition3 = sLightMgr4->mTransition;
        if (transition3) {
            DarkLightFollower* darkLights3 = transition3->mDarkLights;
            if (darkLights3 && darkLights3->mEntryNum != 0) sLightMgr4->addLitNum(2, sLightMgr4->mRoom);
        }
        sWorldRenderer->mIsWorldHidden = true;
    }
}

PlayerStateDie::PlayerStateDie(PlayerStateArg* arg)
    : PlayerState(arg)
{
    unk70 = 0;
    unk71 = 0;
    mStencilSphere = NULL;
    mStencilPlane = NULL;
    mSphereScale = 15.0f;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mAngleSpring.reset((f32)(u32)*mAngle * 8.381903e-8f);
    s32* angle = mAngle;
    mGoalAngle = (f32)(u32)*angle * 8.381903e-8f;
    mStartAngle = (f32)(u32)*angle * 8.381903e-8f;
    mStep = 0;
}

PlayerStateDie::~PlayerStateDie()
{
    mModel->mTiltRate = 1.0f;
    mStencilSphere->setRegistered(false, -1);
    mStencilSphere->setVisible(false);
    mStencilPlane->setRegistered(false, -1);
    mStencilPlane->setVisible(false);
    mPlayer->setDrawnOverDarkness(false);
    sFilterMgr->resumeExtraFilter(-1);
    sFilterMgr->mIsGlassFilterOff = false;
    sWorldRenderer->mIsWorldHidden = false;
}

void PlayerModel::setDrawnOverDarkness(bool isOn)
{
    ActorModel* model = mModel;
    u32 flags = model->mFlags;
    model->mFlags = isOn ? (s32)(flags | 0x200000) : (s32)(flags & ~0x200000);
    ActorModel* model2 = mModel;
    u32 flags2 = model2->mFlags;
    model2->mFlags = isOn ? (s32)(flags2 | 1) : (s32)(flags2 & ~1);
    mModel->setRegistered(isOn, -1);
}

void SoundMgr::startPlayerDown()
{
    bool v = sPlayerMgr->hasFairyLeft();
    BgmMgr* bgmMgr = mBgmMgr;
    if (!v) {
        bgmMgr->playPlayerDown();
    } else {
        bgmMgr->playPlayerDownResurge();
    }
    s32 v7 = toUInt(getPlayerDownFadeFrames());
    mPlayer->setPlayerVolume(0x4000004, v7, 0.0f);
    mPlayer->setPlayerVolume(0x4000008, v7, 0.0f);
    mPlayer->setPlayerVolume(0x4000009, v7, 0.0f);
    mPlayer->setPlayerVolume(0x400000A, v7, 0.0f);
}

f32 getPlayerDownFadeFrames()
{
    return 15.0f;
}
