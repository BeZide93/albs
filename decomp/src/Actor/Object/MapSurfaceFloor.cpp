#include "Actor/Object/MapSurfaceFloor.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSurfaceKind.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// Like updateLevels(), for the water of a whole dungeon, which looks different once flag 0x7E is on.
void MapSurfaceFloor::updateMain()
{
    s32 b58[11];
    s16 waveTimer;
    field<s32>(b58, 0x0) = (s32)&mModel;
    if (mRailMover->mFirstPoint) {
        u8 railState = mRailState;
        if (railState == 0) {
            checkStart();
        } else if (railState == 1) {
            updateRail();
        }
        mRailMover->calcTransform((sead::Vector3f*)((s32)b58 + 16), (sead::Vector3f*)((s32)b58 + 0x1C), (sead::Vector3f*)((s32)b58 + 4));
        setTransform((sead::Vector3f*)((s32)b58 + 16), (sead::Vector3f*)((s32)b58 + 0x1C), (sead::Vector3f*)((s32)b58 + 4));
        s8 waterLevel = mRailMover->mWaterLevel;
        if (mWaterLevel != waterLevel) {
            CourseWork* courseWork = sActorMgr->mCourseWork;
            if (mWaterGroup == 0) {
                courseWork->mWaterLevels[0] = waterLevel;
            } else {
                courseWork->mWaterLevels[1] = waterLevel;
            }
            mPrevWaterLevel = (u16)mWaterLevel;
        }
        mWaterLevel = waterLevel;
        RailMover* railMover = mRailMover;
        s8 state = railMover->mStateMachine.mState;
        s32 v9 = state;
        s32 v10 = 1;
        if (v9 != v10) {
            v9 = state;
            v10 = 2;
        }
        bool isMoving = mIsMoving;
        s32 movesNow = v9 != v10 ? railMover->mIsTriggerMoving : 1;
        if (isMoving != movesNow) {
            mIsMoving = movesNow;
            if (movesNow == 0) {
                ActorModel* waveModel = mWaveModel;
                if (waveModel) waveModel->setVisible(false);
            } else {
                mMeshTimer = 0x5B;
                ActorModel* waveModel2 = mWaveModel;
                if (waveModel2) waveModel2->setVisible(true);
                Animator* waveAnimator = mWaveAnimator;
                if (waveAnimator) waveAnimator->setFrame(0.0f, 1.0f);
                Animator* switchAnimator = mSwitchAnimator;
                if (switchAnimator) switchAnimator->setFrame(0.0f, 1.0f);
            }
        }
        s16 meshTimer = mMeshTimer;
        if (meshTimer <= 0) {
            if (meshTimer == 0) {
                mMeshTimer = meshTimer - 1;
                mModel->setMeshVisible(false, mMeshes.mLevels[mMeshOffset + mPrevWaterLevel]);
                if (mMeshOffset == 0 && sMapMgr->isFlagOn(0x7E, 3)) mMeshOffset = 3;
                mModel->setMeshVisible(true, mMeshes.mLevels[mMeshOffset + mWaterLevel]);
            }
        } else if (mMeshOffset != 0 || !sMapMgr->isFlagOn(0x7E, 3)) {
            mMeshTimer = (u16)mMeshTimer - 1;
        } else {
            s32 stampTimer = mStampTimer;
            s32 v22 = stampTimer;
            if (v22 <= 0) stampTimer = (u16)mMeshTimer;
            s32 framesLeft = stampTimer - 1;
            if (v22 <= 0) {
                mMeshTimer = framesLeft;
                goto LA5;
            }
            mStampTimer = framesLeft;
        }
        if (mStampTimer > 0) goto LC8;
    LA5:;
        waveTimer = mWaveTimer;
        if (waveTimer <= 0) {
            if (waveTimer == 0) {
                ActorModel* waveModel3 = mWaveModel;
                if (waveModel3) waveModel3->setVisible(false);
                mWaveTimer = (u16)mWaveTimer - 1;
            }
        } else {
            mWaveTimer = waveTimer - 1;
            Animator* waveAnimator2 = mWaveAnimator;
            if (waveAnimator2) {
                waveAnimator2->update();
                mWaveAnimator->apply(mWaveModel, 0);
            }
            Animator* switchAnimator2 = mSwitchAnimator;
            if (switchAnimator2) {
                switchAnimator2->update();
                mSwitchAnimator->apply(mModel, 0);
            }
        }
    LC8:;
        if (mIsMoving) {
            if (mWaveModel) {
                Animator* waveAnimator3 = mWaveAnimator;
                if (waveAnimator3) {
                    waveAnimator3->update();
                    mWaveAnimator->apply(mWaveModel, 0);
                    ActorModel* waveModel4 = mWaveModel;
                    waveModel4->mFlags |= 0x40000000;
                    waveModel4->mMatrix.m[0][0] = 1.0f;
                    waveModel4->mMatrix.m[0][1] = 0.0f;
                    waveModel4->mMatrix.m[0][2] = 0.0f;
                    waveModel4->mMatrix.m[1][0] = 0.0f;
                    waveModel4->mMatrix.m[1][1] = 1.0f;
                    waveModel4->mMatrix.m[1][2] = 0.0f;
                    waveModel4->mMatrix.m[2][0] = 0.0f;
                    waveModel4->mMatrix.m[2][1] = 0.0f;
                    waveModel4->mMatrix.m[2][2] = 1.0f;
                    waveModel4->mMatrix.m[0][3] = field<f32>(b58, 0x4);
                    waveModel4->mMatrix.m[1][3] = field<f32>(b58, 0x8);
                    waveModel4->mMatrix.m[2][3] = field<f32>(b58, 0xC);
                    mWaveModel->updateMatrix();
                }
            }
            Animator* switchAnimator3 = mSwitchAnimator;
            if (switchAnimator3) {
                switchAnimator3->update();
                mSwitchAnimator->apply(mModel, 0);
            }
        }
        if (mMeshOffset == 0 && sMapMgr->isFlagOn(0x7E, 3) && mWaveTimer < 0) {
            mMeshTimer = 0x5A;
            mWaveTimer = 0xB4;
            mStampTimer = 32;
            mPrevWaterLevel = (u16)mWaterLevel;
            ActorModel* waveModel5 = mWaveModel;
            if (waveModel5) waveModel5->setVisible(true);
            Animator* waveAnimator4 = mWaveAnimator;
            if (waveAnimator4) waveAnimator4->setFrame(0.0f, 1.0f);
            Animator* switchAnimator4 = mSwitchAnimator;
            if (switchAnimator4) switchAnimator4->setFrame(0.0f, 1.0f);
        }
    }
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    if (!mIsOn) {
        mIsOn = sMapMgr->isFlagOn(7, 3);
    } else if (mStampAnimator) {
        mModel->setMeshVisible(true, mMeshes.mEdge);
        mStampAnimator->update();
        mStampAnimator->apply((ActorModel*)field<s32>(field<s32>(b58, 0x0), 0x0), 0);
    }
    mModel->updateMatrix();
    if (mCarriesPlayer) {
        getMove((sead::Vector3f*)b58, sPlayerMgr->mPlayerPosition);
        field<s32>(b58, 0xC) = 0;
        getTurn((s32*)((s32)b58 + 0xC));
        sPlayerMgr->addCarryMove((sead::Vector3f*)b58, (s32*)((s32)b58 + 0xC));
        mCarriesPlayer = false;
    }
}

void MapSurfaceFloor::postCalc(s32 result)
{
    if (mSurfaceKind == cMapSurfaceKind_Main) {
        if (sMapMgr->isFlagOn(0x1F, 0)) {
            mIsDead = true;
        } else {
            updateMain();
        }
    }
    MapPartsMoveBase::postCalc(result);
}

void MapSurfaceFloor::calc()
{
    MapSurfaceKind surfaceKind = mSurfaceKind;
    if (surfaceKind == cMapSurfaceKind_Levels) {
        updateLevels();
        return;
    }
    if (surfaceKind == cMapSurfaceKind_OnOff) {
        updateOnOff();
        return;
    }
    if (surfaceKind != cMapSurfaceKind_Once) return;
    updateOnce();
}

MapSurfaceFloor::~MapSurfaceFloor()
{

}
