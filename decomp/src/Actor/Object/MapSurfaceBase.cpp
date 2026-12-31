#include "Actor/Object/MapSurfaceBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MapSurfaceKind.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/WaterSurface.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/CompareText.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The surface moves a single time and shows a mesh of its own while it does.
void MapSurfaceBase::updateOnce()
{
    s32 scale2;
    sead::Vector3f position;
    sead::Vector3f scale;
    sead::Vector3f rotation;
    f32 x;
    if (mRailMover->mFirstPoint) {
        u8 railState = mRailState;
        if (railState == 0) {
            checkStart();
        } else if (railState == 1) {
            updateRail();
        }
        mRailMover->calcTransform(&scale, &rotation, &position);
        setTransform(&scale, &rotation, &position);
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
            ActorModel* model = mModel;
            if (movesNow == 0) {
                if (model) model->setMeshVisible(false, mMeshes.mLevels[1]);
            } else {
                if (model) model->setMeshVisible(true, mMeshes.mLevels[1]);
                mMeshTimer = 0x5A;
                mCollisionBody->mIsEnabled = false;
            }
        }
        s16 meshTimer = mMeshTimer;
        if (meshTimer > 0) {
            mMeshTimer = meshTimer - 1;
        } else if (meshTimer == 0) {
            mMeshTimer = meshTimer - 1;
            ActorModel* model2 = mModel;
            if (model2) {
                model2->setMeshVisible(false, mMeshes.mLevels[0]);
                mModel->setMeshVisible(true, mMeshes.mLevels[2]);
            }
        }
        if (mIsMoving) {
            ActorModel* model3 = mModel;
            if (model3 && mSwitchAnimator) {
                model3->mFlags |= 0x40000000;
                model3->mMatrix.m[0][0] = 1.0f;
                model3->mMatrix.m[0][1] = 0.0f;
                model3->mMatrix.m[0][2] = 0.0f;
                model3->mMatrix.m[1][0] = 0.0f;
                model3->mMatrix.m[1][1] = 1.0f;
                model3->mMatrix.m[1][2] = 0.0f;
                model3->mMatrix.m[2][0] = 0.0f;
                model3->mMatrix.m[2][1] = 0.0f;
                model3->mMatrix.m[2][2] = 1.0f;
                model3->mMatrix.m[0][3] = position.x;
                model3->mMatrix.m[1][3] = position.y;
                model3->mMatrix.m[2][3] = position.z;
                mSwitchAnimator->update();
                mSwitchAnimator->apply(mModel, 0);
            }
            Animator* waveAnimator = mWaveAnimator;
            if (waveAnimator) {
                waveAnimator->update();
                mWaveAnimator->apply(mModel, 0);
            }
        }
    }
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
    if (mCarriesPlayer) {
        getMove(&position, sPlayerMgr->mPlayerPosition);
        scale2 = 0;
        getTurn(&scale2);
        sPlayerMgr->addCarryMove(&position, &scale2);
        mCarriesPlayer = false;
    }
}

// The model has a mesh for each of the levels; the new one shows once the surface has moved.
void MapSurfaceBase::updateLevels()
{
    s32 b70[17];
    if (mRailMover->mFirstPoint) {
        u8 railState = mRailState;
        if (railState == 0) {
            checkStart();
        } else if (railState == 1) {
            updateRail();
        }
        mRailMover->calcTransform((sead::Vector3f*)((s32)b70 + 0x24), (sead::Vector3f*)((s32)b70 + 0x30), (sead::Vector3f*)((s32)b70 + 8));
        setTransform((sead::Vector3f*)((s32)b70 + 0x24), (sead::Vector3f*)((s32)b70 + 0x30), (sead::Vector3f*)((s32)b70 + 8));
        if (mIsMini) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            f32 y = mPosition.y;
            if (y > sPlayerMgr2->mPlayerPosition->y) sPlayerMgr2->swimAtHeight(y);
        }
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
        s32 v11 = state;
        s32 v12 = 1;
        if (v11 != v12) {
            v11 = state;
            v12 = 2;
        }
        bool isMoving = mIsMoving;
        s32 movesNow = v11 != v12 ? railMover->mIsTriggerMoving : 1;
        if (isMoving != movesNow) {
            mIsMoving = movesNow;
            ActorModel* waveModel = mWaveModel;
            if (movesNow == 0) {
                if (waveModel) waveModel->setVisible(false);
            } else {
                if (waveModel) waveModel->setVisible(true);
                mMeshTimer = 0x5B;
                Animator* waveAnimator = mWaveAnimator;
                if (waveAnimator) waveAnimator->setFrame(0.0f, 1.0f);
                Animator* switchAnimator = mSwitchAnimator;
                if (switchAnimator) switchAnimator->setFrame(0.0f, 1.0f);
            }
        }
        s16 meshTimer = mMeshTimer;
        if (meshTimer > 0) {
            mMeshTimer = meshTimer - 1;
        } else if (meshTimer == 0) {
            mMeshTimer = meshTimer - 1;
            mModel->setMeshVisible(false, mMeshes.mLevels[mPrevWaterLevel]);
            mModel->setMeshVisible(true, mMeshes.mLevels[mWaterLevel]);
        }
        if (mIsMoving) {
            if (mWaveModel) {
                Animator* waveAnimator2 = mWaveAnimator;
                if (waveAnimator2) {
                    waveAnimator2->update();
                    mWaveAnimator->apply(mWaveModel, 0);
                    ActorModel* waveModel2 = mWaveModel;
                    waveModel2->mFlags |= 0x40000000;
                    waveModel2->mMatrix.m[0][0] = 1.0f;
                    waveModel2->mMatrix.m[0][1] = 0.0f;
                    waveModel2->mMatrix.m[0][2] = 0.0f;
                    waveModel2->mMatrix.m[1][0] = 0.0f;
                    waveModel2->mMatrix.m[1][1] = 1.0f;
                    waveModel2->mMatrix.m[1][2] = 0.0f;
                    waveModel2->mMatrix.m[2][0] = 0.0f;
                    waveModel2->mMatrix.m[2][1] = 0.0f;
                    waveModel2->mMatrix.m[2][2] = 1.0f;
                    waveModel2->mMatrix.m[0][3] = field<f32>(b70, 0x8);
                    waveModel2->mMatrix.m[1][3] = field<f32>(b70, 0xC);
                    waveModel2->mMatrix.m[2][3] = field<f32>(b70, 0x10);
                    mWaveModel->updateMatrix();
                }
            }
            Animator* switchAnimator2 = mSwitchAnimator;
            if (switchAnimator2) {
                switchAnimator2->update();
                mSwitchAnimator->apply(mModel, 0);
            }
            if (mIsMini) playSE2(sead::SafeString("SE_MiniDanSurface_MOVE"), NULL);
        }
    }
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
    if (mCarriesPlayer) {
        getMove((sead::Vector3f*)b70, sPlayerMgr->mPlayerPosition);
        field<s32>(b70, 0xC) = 0;
        getTurn((s32*)((s32)b70 + 0xC));
        sPlayerMgr->addCarryMove((sead::Vector3f*)b70, (s32*)((s32)b70 + 0xC));
        mCarriesPlayer = false;
    }
}

// The surface is there or not, by its flag.
void MapSurfaceBase::updateOnOff()
{
    sead::Vector3f position;
    s32 turn;
    sead::Vector3f scale;
    sead::Vector3f rotation;
    f32 x;
    ActorModel* model;
    s32 isVisible;
    if (mRailMover->mFirstPoint) {
        u8 railState = mRailState;
        if (railState == 0) {
            checkStart();
        } else if (railState == 1) {
            updateRail();
        }
        mRailMover->calcTransform(&scale, &rotation, &position);
        setTransform(&scale, &rotation, &position);
        RailMover* railMover = mRailMover;
        mWaterLevel = railMover->mWaterLevel;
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
            ActorModel* waveModel = mWaveModel;
            if (movesNow == 0) {
                if (waveModel) waveModel->setVisible(false);
                bool isHagure = containsText(*mModelName, "Hagure");
                if (!isHagure) goto L5F;
                model = mModel;
                if (!model) goto L5F;
                if (!mIsOn) goto L5A;
            } else {
                if (waveModel) waveModel->setVisible(true);
                Animator* waveAnimator = mWaveAnimator;
                if (waveAnimator) waveAnimator->setFrame(0.0f, 1.0f);
                Animator* switchAnimator = mSwitchAnimator;
                if (switchAnimator) switchAnimator->setFrame(0.0f, 1.0f);
                bool isHagureMoving = containsText(*mModelName, "Hagure");
                if ((isHagureMoving ^ 1) == 0) goto L5F;
                model = mModel;
                if (!model) goto L5F;
                if (!mIsOn) goto L5A;
            }
            isVisible = 0;
            goto L5D;
        L5A:;
            isVisible = 1;
        L5D:;
            model->setVisible(isVisible);
        }
    L5F:;
        if (mIsMoving) {
            if (mWaveModel) {
                Animator* waveAnimator2 = mWaveAnimator;
                if (waveAnimator2) {
                    waveAnimator2->update();
                    mWaveAnimator->apply(mWaveModel, 0);
                    ActorModel* waveModel2 = mWaveModel;
                    waveModel2->mFlags |= 0x40000000;
                    waveModel2->mMatrix.m[0][0] = 1.0f;
                    waveModel2->mMatrix.m[0][1] = 0.0f;
                    waveModel2->mMatrix.m[0][2] = 0.0f;
                    waveModel2->mMatrix.m[1][0] = 0.0f;
                    waveModel2->mMatrix.m[1][1] = 1.0f;
                    waveModel2->mMatrix.m[1][2] = 0.0f;
                    waveModel2->mMatrix.m[2][0] = 0.0f;
                    waveModel2->mMatrix.m[2][1] = 0.0f;
                    waveModel2->mMatrix.m[2][2] = 1.0f;
                    waveModel2->mMatrix.m[0][3] = position.x;
                    waveModel2->mMatrix.m[1][3] = position.y;
                    waveModel2->mMatrix.m[2][3] = position.z;
                    mWaveModel->updateMatrix();
                }
            }
            Animator* switchAnimator2 = mSwitchAnimator;
            if (switchAnimator2) {
                switchAnimator2->update();
                mSwitchAnimator->apply(mModel, 0);
            }
        }
    }
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
    if (mCarriesPlayer) {
        getMove(&position, sPlayerMgr->mPlayerPosition);
        turn = 0;
        getTurn(&turn);
        sPlayerMgr->addCarryMove(&position, &turn);
        mCarriesPlayer = false;
    }
}

void MapSurfaceBase::createOnce()
{
    const char* mainAnimatorName;
    Animator* animator;
    const char* switchAnimatorName;
    const char* waveAnimatorName;
    load();
    sead::FormatFixedSafeString<64> modelPath("%s/%s.bch", "MapActor", mModelName->cstr());
    sead::FormatFixedSafeString<64> waveAnimName("%s", mModelName->cstr());
    sead::FormatFixedSafeString<64> animName("%s", mModelName->cstr());
    sead::FormatFixedSafeString<64> switchAnimName("switch");
    mMeshes.mLevels[0] = mModel->findMesh("WaterSurface_1");
    mMeshes.mLevels[1] = mModel->findMesh("WaterSurface_2");
    mMeshes.mLevels[2] = mModel->findMesh("WaterSurface_3");
    u8 levels = mMeshes.mLevels[0];
    ActorModel* model = mModel;
    if (mRailState == 2) {
        model->setMeshVisible(false, levels);
        mModel->setMeshVisible(false, mMeshes.mLevels[1]);
        mModel->setMeshVisible(true, mMeshes.mLevels[2]);
        mCollisionBody->mIsEnabled = false;
    } else {
        model->setMeshVisible(true, levels);
        mModel->setMeshVisible(false, mMeshes.mLevels[1]);
        mModel->setMeshVisible(false, mMeshes.mLevels[2]);
        mCollisionBody->mIsEnabled = true;
        mMeshTimer = -1;
    }
    ModelResource* modelResource = sModelResourceMgr->find(modelPath, -1);
    ActorProfile* profile = mProfile;
    void* mainAnimator = operator new(0xA8);
    void* p6 = mainAnimator;
    if (p6) {
        if (!profile) {
            mainAnimatorName = "animator";
        } else {
            mainAnimatorName = sEmptyString.cstr();
        }
        new (p6) Animator(1, mainAnimatorName, 1);
        mainAnimator = p6;
    }
    mAnimator = (Animator*)mainAnimator;
    ((Animator*)mainAnimator)->loadResource(0, animName, modelResource);
    mAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    void* switchAnimator = operator new(0xA8);
    void* p9 = switchAnimator;
    if (p9) {
        if (!profile) {
            switchAnimatorName = "animator";
        } else {
            switchAnimatorName = sEmptyString.cstr();
        }
        new (p9) Animator(1, switchAnimatorName, 1);
        switchAnimator = p9;
    }
    mSwitchAnimator = (Animator*)switchAnimator;
    ((Animator*)switchAnimator)->loadResource(0, switchAnimName, modelResource);
    mSwitchAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request2(0, 0xA, false);
    mSwitchAnimator->play(&request2);
    void* waveAnimator = operator new(0xA8);
    void* p12 = waveAnimator;
    if (p12) {
        if (!profile) {
            waveAnimatorName = "animator";
        } else {
            waveAnimatorName = sEmptyString.cstr();
        }
        new (p12) Animator(1, waveAnimatorName, 1);
        waveAnimator = p12;
    }
    mWaveAnimator = (Animator*)waveAnimator;
    ((Animator*)waveAnimator)->loadResource_00169688(0, waveAnimName, modelResource);
    mWaveAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request3(0, 0xA, false);
    mWaveAnimator->play(&request3);
    if (isFlagOn(0)) {
        AnimTrack* tracks = mWaveAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
        mWaveAnimator->apply(mModel, 0);
    }
}

void MapSurfaceBase::createLevels()
{
    s32 createArg[15];
    const char* mainAnimatorName;
    Animator* animator;
    const char* switchAnimatorName;
    const char* waveAnimatorName;
    load();
    sead::FormatFixedSafeString<64> modelPath("%s/%s.bch", "MapActor", mModelName->cstr());
    sead::FormatFixedSafeString<64> waveName("%sWave", mModelName->cstr());
    sead::FormatFixedSafeString<64> switchAnimName("%s_switch", mModelName->cstr());
    sead::FormatFixedSafeString<64> waveAnimName("%s_switch", waveName.cstr());
    mIsMini = containsText(*mModelName, "Mini");
    ModelResource* modelResource = sModelResourceMgr->find(modelPath, -1);
    ModelData* modelData = modelResource->findModel(waveName);
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = modelData;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->mModelKind = 1;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    mWaveModel = actorModel;
    actorModel->setPriority(0x24);
    ActorModel* waveModel = mWaveModel;
    waveModel->mFlags |= 0x90000;
    ActorProfile* profile = mProfile;
    void* p5 = operator new(0xA8);
    void* p6 = p5;
    if (p5) {
        if (!profile) {
            mainAnimatorName = "animator";
        } else {
            mainAnimatorName = sEmptyString.cstr();
        }
        new (p6) Animator(1, mainAnimatorName, 1);
        p5 = p6;
    }
    mAnimator = (Animator*)p5;
    ((Animator*)p5)->loadResource(0, *mModelName, modelResource);
    mAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    void* switchAnimator = operator new(0xA8);
    void* p9 = switchAnimator;
    if (switchAnimator) {
        if (!profile) {
            switchAnimatorName = "animator";
        } else {
            switchAnimatorName = sEmptyString.cstr();
        }
        new (p9) Animator(1, switchAnimatorName, 1);
        switchAnimator = p9;
    }
    mSwitchAnimator = (Animator*)switchAnimator;
    ((Animator*)switchAnimator)->loadResource(0, switchAnimName, modelResource);
    mSwitchAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request2(0, 0xA, false);
    mSwitchAnimator->play(&request2);
    void* waveAnimator = operator new(0xA8);
    void* p12 = waveAnimator;
    if (waveAnimator) {
        if (!profile) {
            waveAnimatorName = "animator";
        } else {
            waveAnimatorName = sEmptyString.cstr();
        }
        new (p12) Animator(1, waveAnimatorName, 1);
        waveAnimator = p12;
    }
    mWaveAnimator = (Animator*)waveAnimator;
    ((Animator*)waveAnimator)->loadResource(0, waveAnimName, modelResource);
    mWaveAnimator->createBuffers(-1, -1, mWaveModel);
    AnimRequest request3(0, 0xA, false);
    mWaveAnimator->play(&request3);
    mWaveModel->setVisible(false);
    bool isMiniC = containsText(*mModelName, "dgn_MiniC_WaterOn");
    if (!isMiniC) {
        mMeshes.mLevels[0] = 0;
        mMeshes.mLevels[1] = 1;
        mMeshes.mLevels[2] = 2;
    } else {
        mMeshes.mLevels[0] = mModel->findMesh("dgn_MiniC_WaterOn1");
        mMeshes.mLevels[1] = mModel->findMesh("dgn_MiniC_WaterOn2");
        mMeshes.mLevels[2] = mModel->findMesh("dgn_MiniC_WaterOn3");
    }
    mModel->setMeshVisible(false, mMeshes.mLevels[0]);
    mModel->setMeshVisible(false, mMeshes.mLevels[1]);
    mModel->setMeshVisible(false, mMeshes.mLevels[2]);
    CourseWork* courseWork = sActorMgr->mCourseWork;
    s32 waterLevel = mWaterGroup == 0 ? (u16)courseWork->mWaterLevels[0] : (u16)courseWork->mWaterLevels[1];
    mWaterLevel = waterLevel;
    mModel->setMeshVisible(true, mMeshes.mLevels[(s16)waterLevel]);
}

void MapSurfaceBase::createOnOff()
{
    s32 createArg[15];
    Animator* animator;
    const char* switchAnimatorName;
    const char* waveAnimatorName;
    const char* mainAnimatorName;
    load();
    sead::FormatFixedSafeString<64> modelPath("%s/%s.bch", "MapActor", mModelName->cstr());
    sead::FormatFixedSafeString<64> waveName("%sWave", mModelName->cstr());
    sead::FormatFixedSafeString<64> switchAnimName("%s_switch", mModelName->cstr());
    sead::FormatFixedSafeString<64> waveAnimName("%s_switch", waveName.cstr());
    ModelResource* modelResource = sModelResourceMgr->find(modelPath, -1);
    ModelData* modelData = modelResource->findModel(waveName);
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = modelData;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ((ModelCreateArg*)createArg)->mModelKind = 1;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    mWaveModel = actorModel;
    actorModel->setPriority(0x24);
    ActorModel* waveModel = mWaveModel;
    waveModel->mFlags |= 0x90000;
    ActorProfile* profile = mProfile;
    void* p5 = operator new(0xA8);
    void* p6 = p5;
    if (p5) {
        if (!profile) {
            mainAnimatorName = "animator";
        } else {
            mainAnimatorName = sEmptyString.cstr();
        }
        new (p6) Animator(1, mainAnimatorName, 1);
        p5 = p6;
    }
    mAnimator = (Animator*)p5;
    ((Animator*)p5)->loadResource(0, *mModelName, modelResource);
    mAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    void* switchAnimator = operator new(0xA8);
    void* p9 = switchAnimator;
    if (switchAnimator) {
        if (!profile) {
            switchAnimatorName = "animator";
        } else {
            switchAnimatorName = sEmptyString.cstr();
        }
        new (p9) Animator(1, switchAnimatorName, 1);
        switchAnimator = p9;
    }
    mSwitchAnimator = (Animator*)switchAnimator;
    ((Animator*)switchAnimator)->loadResource(0, switchAnimName, modelResource);
    mSwitchAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request2(0, 0xA, false);
    mSwitchAnimator->play(&request2);
    void* waveAnimator = operator new(0xA8);
    void* p12 = waveAnimator;
    if (waveAnimator) {
        if (!profile) {
            waveAnimatorName = "animator";
        } else {
            waveAnimatorName = sEmptyString.cstr();
        }
        new (p12) Animator(1, waveAnimatorName, 1);
        waveAnimator = p12;
    }
    mWaveAnimator = (Animator*)waveAnimator;
    ((Animator*)waveAnimator)->loadResource(0, waveAnimName, modelResource);
    mWaveAnimator->createBuffers(-1, -1, mWaveModel);
    AnimRequest request3(0, 0xA, false);
    mWaveAnimator->play(&request3);
    mWaveModel->setVisible(false);
    mIsOn = isFlagOn(0);
    bool isHagure = containsText(*mModelName, "Hagure");
    if (isHagure) mIsOn = !mIsOn ? 1 : 0;
    mModel->setVisible(mIsOn);
}

void MapSurfaceBase::createMain()
{
    s32 createArg[15];
    s32 waveName[20];
    const char* mainAnimatorName;
    Animator* animator;
    const char* switchAnimatorName;
    const char* waveAnimatorName;
    const char* stampAnimatorName;
    load();
    sead::FormatFixedSafeString<64> modelPath("%s/%s.bch", "MapActor", mModelName->cstr());
    new (waveName) sead::FormatFixedSafeString<64>("%sWave", mModelName->cstr());
    sead::FormatFixedSafeString<64> switchAnimName("%s_switch", mModelName->cstr());
    sead::FormatFixedSafeString<64> waveAnimName("%s_switch", ((sead::SafeString*)waveName)->cstr());
    sead::FormatFixedSafeString<64> stampAnimName("%s_StampSwitch", mModelName->cstr());
    ModelResource* modelResource = sModelResourceMgr->find(modelPath, -1);
    field<s32>(waveName, 0x4C) = (s32)modelResource;
    ModelData* modelData = modelResource->findModel(*(sead::SafeString*)waveName);
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = modelData;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->mModelKind = 1;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    mWaveModel = actorModel;
    actorModel->setPriority(0x24);
    ActorModel* waveModel = mWaveModel;
    waveModel->mFlags |= 0x90000;
    ActorProfile* profile = mProfile;
    void* p6 = operator new(0xA8);
    void* p7 = p6;
    if (p6) {
        if (!profile) {
            mainAnimatorName = "animator";
        } else {
            mainAnimatorName = sEmptyString.cstr();
        }
        new (p7) Animator(1, mainAnimatorName, 1);
        p6 = p7;
    }
    mAnimator = (Animator*)p6;
    ((Animator*)p6)->loadResource(0, *mModelName, (ModelResource*)field<s32>(waveName, 0x4C));
    mAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    void* switchAnimator = operator new(0xA8);
    void* p10 = switchAnimator;
    if (p10) {
        if (!profile) {
            switchAnimatorName = "animator";
        } else {
            switchAnimatorName = sEmptyString.cstr();
        }
        new (p10) Animator(1, switchAnimatorName, 1);
        switchAnimator = p10;
    }
    mSwitchAnimator = (Animator*)switchAnimator;
    ((Animator*)switchAnimator)->loadResource(0, switchAnimName, (ModelResource*)field<s32>(waveName, 0x4C));
    mSwitchAnimator->createBuffers(-1, -1, mModel);
    AnimRequest request2(0, 0xA, false);
    mSwitchAnimator->play(&request2);
    void* waveAnimator = operator new(0xA8);
    void* p13 = waveAnimator;
    if (waveAnimator) {
        if (!profile) {
            waveAnimatorName = "animator";
        } else {
            waveAnimatorName = sEmptyString.cstr();
        }
        new (p13) Animator(1, waveAnimatorName, 1);
        waveAnimator = p13;
    }
    mWaveAnimator = (Animator*)waveAnimator;
    ((Animator*)waveAnimator)->loadResource(0, waveAnimName, (ModelResource*)field<s32>(waveName, 0x4C));
    mWaveAnimator->createBuffers(-1, -1, mWaveModel);
    AnimRequest request3(0, 0xA, false);
    mWaveAnimator->play(&request3);
    mWaveModel->setVisible(false);
    mMeshes.mLevels[0] = mModel->findMesh("dgn_WaterSurfaceMain_1");
    mMeshes.mLevels[1] = mModel->findMesh("dgn_WaterSurfaceMain_2");
    mMeshes.mLevels[2] = mModel->findMesh("dgn_WaterSurfaceMain_3");
    mMeshes.mLevels[3] = mModel->findMesh("dgn_WaterSurfaceMain_4");
    mMeshes.mLevels[4] = mModel->findMesh("dgn_WaterSurfaceMain_5");
    mMeshes.mLevels[5] = mModel->findMesh("dgn_WaterSurfaceMain_6");
    s32 meshIndex = 0;
    mMeshes.mEdge = mModel->findMesh("dgn_WaterSurface_Edge");
    do {
        mModel->setMeshVisible(false, mMeshes.mLevels[meshIndex]);
        meshIndex = (s16)(meshIndex + 1);
    } while (meshIndex < 7);
    if (!mIsOn) {
        void* stampAnimator = operator new(0xA8);
        void* p16 = stampAnimator;
        if (stampAnimator) {
            if (!profile) {
                stampAnimatorName = "animator";
            } else {
                stampAnimatorName = sEmptyString.cstr();
            }
            new (p16) Animator(1, stampAnimatorName, 1);
            stampAnimator = p16;
        }
        mStampAnimator = (Animator*)stampAnimator;
        ((Animator*)stampAnimator)->loadResource(0, stampAnimName, (ModelResource*)field<s32>(waveName, 0x4C));
        mStampAnimator->createBuffers(-1, -1, mWaveModel);
        AnimRequest stampRequest(0, 0xA, false);
        mStampAnimator->play(&stampRequest);
    }
    CourseWork* courseWork = sActorMgr->mCourseWork;
    mWaterLevel = mWaterGroup == 0 ? (u16)courseWork->mWaterLevels[0] : (u16)courseWork->mWaterLevels[1];
    s32 meshOffset = sMapMgr->isFlagOn(0x7E, 3);
    if (meshOffset != 0) meshOffset = 3;
    mMeshOffset = meshOffset;
    mModel->setMeshVisible(true, mMeshes.mLevels[mMeshOffset + mWaterLevel]);
    bool hasEdge = sMapMgr->isFlagOn(7, 3);
    mIsOn = hasEdge;
    mModel->setMeshVisible(hasEdge, mMeshes.mEdge);
}

void MapSurfaceBase::calc()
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

MapSurfaceBase::MapSurfaceBase(ActorParam* param)
    : WaterSurface(param, false, "MapActor")
{
    s32 newKind;
    bool isOnOff;
    mWaterLevel = 0;
    mWaterGroup = (u16)param->mArgs[3];
    mWaveModel = NULL;
    mAnimator = NULL;
    mSwitchAnimator = NULL;
    mWaveAnimator = NULL;
    mStampAnimator = NULL;
    mIsMoving = false;
    mIsOn = false;
    mIsMini = false;
    sead::SafeString* modelName = param->mModelName;
    bool v = isEqual(*modelName, "dgn_WaterSurfaceEnt");
    if (!v && !isEqual(*modelName, "dgn_WaterSurfaceB1Na") && !isEqual(*modelName, "dgn_WaterSurfaceB1Nb") && !isEqual(*modelName, "dgn_WaterSurfaceB1Nc")) {
        isOnOff = isEqual(*modelName, "dgn_HagureSurfaceB3");
        if (!isOnOff) goto L48;
    }
    isOnOff = true;
L48:;
    if (isOnOff) {
        newKind = 3;
    } else {
        bool v6 = isEqual(*modelName, "WaterSurface_33");
        if (v6) {
            newKind = 4;
        } else {
            bool isMain = containsText(*modelName, "dgn_WaterSurfaceMain");
            newKind = 0;
            if (isMain) {
                newKind = 2;
            } else {
                bool isDungeon = containsText(*modelName, "dgn_");
                if (isDungeon) newKind = 1;
            }
        }
    }
    mSurfaceKind = (MapSurfaceKind)newKind;
    mMeshOffset = 0;
    mPrevWaterLevel = 0;
    mMeshTimer = -1;
    mWaveTimer = -1;
    mStampTimer = 32;
    MapSurfaceKind surfaceKind = mSurfaceKind;
    if (surfaceKind == cMapSurfaceKind_Levels) {
        createLevels();
    } else if (surfaceKind == cMapSurfaceKind_Main) {
        createMain();
    } else if (surfaceKind == cMapSurfaceKind_OnOff) {
        createOnOff();
    } else if (surfaceKind == cMapSurfaceKind_Once) {
        createOnce();
    }
    s32 i = 0;
    for (;;) {
        ActorModel* model = mModel;
        s32 drawableNum = model->mDrawables.mPtrNum;
        s32 v21 = i;
        if (drawableNum <= v21) break;
        Drawable* drawable = (u32)drawableNum > (u32)v21 ? model->mDrawables.unsafeAt(i) : NULL;
        bool writesDepth = isWritingDepth(drawable);
        if (!writesDepth) {
            u32 sortKey = drawable->mSortKey;
            drawable->mPriority = 0x73;
            drawable->mSortKey = sortKey & ~0x7F80000 | 0x3980000;
        }
        i++;
    }
}

void PlayerMgr::swimAtHeight(f32 height)
{
    mStateMgr->swimAtHeight(height);
}

MapSurfaceMeshes::MapSurfaceMeshes()
{
    field<s32>(this, 0x0) = 0;
    field<u16>(this, 0x4) = 0;
    mEdge = 0;
}
