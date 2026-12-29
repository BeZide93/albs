#include "Actor/MapPartsMoveBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/TagDummy.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/RotationTrackerTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/ResourceBuffer.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "Sound/SystemSLink.hpp"
#include "Sound/UserInstanceSLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_0069E068;
extern s32 data_0069E06C;
extern u8 data_0069E070[];
extern u8 data_006E4B8C[];

void Actor::createSoundSourceFactory(bool isForced)
{
    if (!mSoundSourceFactory) {
        if (!isForced) {
            xlink::ResourceBuffer* resourceBuffer = sEffectMgr->mSoundLink->mResourceBuffer;
            if (!resourceBuffer->searchSoundUser(getEventPlayerName()->cstr())) return;
        }
        mSoundSourceFactory = new SoundSourceFactory(&((EventPlayerHost&)*this), this);
    }
}

void MapPartsMoveBase::updateRail()
{
    if (mArgs[0] > 0 && mRailMover->isAtRest() && !mIsCameraShaken) {
        sCameraMgr->shake((u8)(u16)mArgs[1]);
        mIsCameraShaken = true;
    }
    mRailMover->update();
    RailMover* railMover = mRailMover;
    s8 state = railMover->mStateMachine.mState;
    if ((state == 1 || state == 2 || railMover->mIsTriggerMoving) && (u16)mArgs[2] == 2) mIsCameraShaken = false;
}

// The rail movement begins when the actor's flag is on.
void MapPartsMoveBase::checkStart()
{
    if (mKind != 0 || isFlagOn(0)) mRailState = 1;
}

void MapPartsMoveBase::postCalc(s32 result)
{
    s32 isEnabled;
    if (((ActorParam*)&mParamProfile)->isEraseFlagOn()) mIsDead = true;
    bool isAppearFlagOn = ((ActorParam*)&mParamProfile)->isAppearFlagOn();
    if (!mIsAppeared && isAppearFlagOn) {
        mCollisionBody->mIsEnabled = true;
        mModel->setVisible(true);
        mIsAppeared = true;
    }
    if (unk478 == 0) {
        if (mLinkCount != 0) {
            ActorBase* tag = sActorMgr->mTable.findByPlacementId(mLinks[0], 0);
            if (tag) {
                TagDummy* tagDummy = sead::DynamicCast<TagDummy>(tag);
                if (tagDummy) {
                    s16 args = tagDummy->mArgs[0];
                    if (args == 0) {
                        unk478 = ((ActorParam*)&tagDummy->mParamProfile)->isFlagOn(0);
                        unk47A = sPlayerMgr->isPlayerScaled() ^ 1;
                    } else if (args == 1) {
                        RailMover* railMover = mRailMover;
                        s8 state = railMover->mStateMachine.mState;
                        if (state != 1 && state != 2 && !railMover->mIsTriggerMoving && !isFlagOn(0)) {
                            isEnabled = 0;
                        } else {
                            isEnabled = 1;
                        }
                        mCollisionBody->mIsEnabled = isEnabled;
                    }
                }
            }
        }
    } else if (mIsPlayerOn && unk47A == 0) {
        if (sPlayerMgr->isPlayerScaled()) sPlayerMgr->requestWallOut(true);
        unk47A = 1;
        mIsPlayerOn = false;
    }
    Actor::postCalc(result);
}

void MapPartsMoveBase::onTouched(s32* otherId, bool isStoodOn)
{
    if (!isStoodOn) return;
    if (isPlayerId(otherId)) {
        mIsPlayerOn = true;
        if (!Actor::isPlayerScaled()) {
            RailMover* railMover = mRailMover;
            if (railMover && railMover->mFirstPoint) {
                if (unk47B == 0) {
                    RailPoint* segmentStart = railMover->mSegmentStart;
                    if (segmentStart) {
                        RailPoint* segmentEnd = railMover->mSegmentEnd;
                        if (segmentEnd && segmentStart->mPosition.y != segmentEnd->mPosition.y) goto L2C;
                    }
                    if (sPlayerMgr->mPlayerPosition->y >= mPosition.y - 0.5f) goto L2C;
                }
                mCarriesPlayer = false;
                return;
            }
        L2C:;
            mCarriesPlayer = true;
        }
    }
}

// The rotation is in degrees.
void MapPartsMoveBase::setTransform(sead::Vector3f* scale, sead::Vector3f* rotation, sead::Vector3f* position)
{
    f32 x;
    u8* p;
    s32 v9;
    s32 v10;
    u8* p2;
    s32 v11;
    s32 v8;
    RotationTracker* rotationTracker = mRotationTracker;
    rotationTracker->savePrevious();
    sead::Matrix33f* matrix33f = &mRotationTracker->mRotation;
    makeRotationXYZ(matrix33f, degToAngle(rotation->x), degToAngle(rotation->y), degToAngle(rotation->z));
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, matrix33f, position);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale.x = scale->x;
    model2->mScale.y = scale->y;
    model2->mScale.z = scale->z;
    mModel->updateMatrix();
    mPosition = *position;
    CollisionModel* model3 = mCollisionBody->mModel;
    f32 x17 = scale->x - model3->mScale.x;
    if (-1.1920929e-7f <= x17 && x17 <= 1.1920929e-7f) {
        f32 x18 = scale->y - model3->mScale.y;
        if (-1.1920929e-7f <= x18 && x18 <= 1.1920929e-7f) {
            f32 x19 = scale->z - model3->mScale.z;
            if (-1.1920929e-7f <= x19 && x19 <= 1.1920929e-7f) {
                v8 = 1;
                goto L5A;
            }
        }
    }
    v8 = 0;
L5A:;
    if ((v8 ^ 1) != 0) {
        model3->mFlags |= 8;
        f32 x20 = scale->x;
        f32 x21 = x20 - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x21 && x21 <= 1.1920929e-7f) {
            f32 x22 = scale->y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x22 && x22 <= 1.1920929e-7f) {
                f32 x23 = scale->z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x23 && x23 <= 1.1920929e-7f) {
                    model3->mScale.x = sead::Vector3f::ones.x;
                    model3->mScale.y = flt((s32)data_007A9258);
                    model3->mScale.z = flt((s32)data_007A925C);
                    p = &model3->mFlags;
                    v9 = model3->mFlags & ~2;
                    goto L8D;
                }
            }
        }
        model3->mScale.x = x20;
        p = &model3->mFlags;
        model3->mScale.y = scale->y;
        model3->mScale.z = scale->z;
        v9 = model3->mFlags | 2;
    L8D:;
        *p = v9;
    }
    f32 x24 = matrix33f->m[0][0] - model3->mRotation.m[0][0];
    if (-1.1920929e-7f <= x24 && x24 <= 1.1920929e-7f) {
        f32 x25 = matrix33f->m[0][1] - model3->mRotation.m[0][1];
        if (-1.1920929e-7f <= x25 && x25 <= 1.1920929e-7f) {
            f32 x26 = matrix33f->m[0][2] - model3->mRotation.m[0][2];
            if (-1.1920929e-7f <= x26 && x26 <= 1.1920929e-7f) {
                f32 x27 = matrix33f->m[1][0] - model3->mRotation.m[1][0];
                if (-1.1920929e-7f <= x27 && x27 <= 1.1920929e-7f) {
                    f32 x28 = matrix33f->m[1][1] - model3->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x28 && x28 <= 1.1920929e-7f) {
                        f32 x29 = matrix33f->m[1][2] - model3->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x29 && x29 <= 1.1920929e-7f) {
                            f32 x30 = matrix33f->m[2][0] - model3->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x30 && x30 <= 1.1920929e-7f) {
                                f32 x31 = matrix33f->m[2][1] - model3->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x31 && x31 <= 1.1920929e-7f) {
                                    f32 x32 = matrix33f->m[2][2] - model3->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x32 && x32 <= 1.1920929e-7f) {
                                        v10 = 1;
                                        goto LE1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v10 = 0;
LE1:;
    if ((v10 ^ 1) != 0) {
        model3->mFlags |= 8;
        if (bits(matrix33f->m[0][0]) == 0x3F800000 && matrix33f->m[0][1] == 0.0f && matrix33f->m[0][2] == 0.0f && matrix33f->m[1][0] == 0.0f && bits(matrix33f->m[1][1]) == 0x3F800000 && matrix33f->m[1][2] == 0.0f && matrix33f->m[2][0] == 0.0f && matrix33f->m[2][1] == 0.0f && bits(matrix33f->m[2][2]) == 0x3F800000) {
            model3->mRotation.m[0][0] = 1.0f;
            model3->mRotation.m[0][1] = 0.0f;
            model3->mRotation.m[0][2] = 0.0f;
            model3->mRotation.m[1][0] = 0.0f;
            model3->mRotation.m[1][1] = 1.0f;
            p2 = &model3->mFlags;
            model3->mRotation.m[1][2] = 0.0f;
            model3->mRotation.m[2][0] = 0.0f;
            model3->mRotation.m[2][1] = 0.0f;
            model3->mRotation.m[2][2] = 1.0f;
            v11 = model3->mFlags & ~4;
        } else {
            copyMatrix(&model3->mRotation, matrix33f);
            p2 = &model3->mFlags;
            v11 = model3->mFlags | 4;
        }
        *p2 = v11;
    }
    model3->setPosition(&mPosition);
    mCollisionBody->update();
}

void MapPartsMoveBase::load()
{
    s32 modelCreateArg[15];
    s32 b38;
    s32 b34[4];
    f32 x;
    s32 flags;
    sead::Vector3f* vector3f2;
    sead::Vector3f* vector3f;
    sead::Vector3f* vector3f3;
    ModelResource* p6;
    const char* p = mModelName->cstr();
    sead::FormatFixedSafeString<64> string("%s/%s.bch", mFolder.cstr(), p);
    const char* p3 = mModelName->cstr();
    sead::FormatFixedSafeString<64> string2("%s/%s.kcl", mFolder.cstr(), p3);
    void* p5 = operator new(0x78);
    if (p5) {
        field<s32>(p5, 0x4) = (s32)this;
        field<u8>(p5, 0x74) = 1;
        field<s32>(p5, 0x0) = (s32)data_006E4B8C;
        field<u8>(p5, 0x75) = 1;
        field<f32>(p5, 0x8) = 1.0f;
        field<f32>(p5, 0xC) = 0.0f;
        field<f32>(p5, 0x10) = 0.0f;
        field<f32>(p5, 0x14) = 0.0f;
        field<f32>(p5, 0x18) = 1.0f;
        field<f32>(p5, 0x1C) = 0.0f;
        field<f32>(p5, 0x20) = 0.0f;
        field<f32>(p5, 0x24) = 0.0f;
        field<f32>(p5, 0x28) = 1.0f;
        field<f32>(p5, 0x2C) = 1.0f;
        field<f32>(p5, 0x30) = 0.0f;
        field<f32>(p5, 0x34) = 0.0f;
        field<f32>(p5, 0x38) = 0.0f;
        field<f32>(p5, 0x3C) = 1.0f;
        field<f32>(p5, 0x40) = 0.0f;
        field<f32>(p5, 0x44) = 0.0f;
        field<f32>(p5, 0x48) = 0.0f;
        field<f32>(p5, 0x4C) = 1.0f;
        field<f32>(p5, 0x50) = 1.0f;
        field<f32>(p5, 0x54) = 0.0f;
        field<f32>(p5, 0x58) = 0.0f;
        field<f32>(p5, 0x5C) = 0.0f;
        field<f32>(p5, 0x60) = 1.0f;
        field<f32>(p5, 0x64) = 0.0f;
        field<f32>(p5, 0x68) = 0.0f;
        field<f32>(p5, 0x6C) = 0.0f;
        field<f32>(p5, 0x70) = 1.0f;
    }
    mRotationTracker = (RotationTracker*)p5;
    ModelResource* modelResource = sModelResourceMgr->find(string, -1);
    if (modelResource->mModels.mPtrNum == 1) {
        p6 = *modelResource->mModels.ptrs();
    } else {
        p6 = (ModelResource*)modelResource->findModel(*mModelName);
    }
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)p6;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 0;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 0;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    s32 actorId = getActorId();
    if (actorId != cActorId_MapSurfaceRoom) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MapSurfaceFloor) goto L80;
    }
    flags = ((ModelCreateArg*)modelCreateArg)->mFlags;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = flags | 1;
L80:;
    if (mFloatArg != 0.0f && ((ActorParam*)&mParamProfile)->isRespawning()) {
        ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
        unk476 = 1;
    }
    unk470.create(false);
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = unk470.mHeap;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mModel = actorModel;
    actorModel->setPriority(0x24);
    ActorModel* model = mModel;
    model->mFlags |= 0x90000;
    mEventPlayer.mModel = mModel;
    CollisionBody* p7 = new CollisionBody();
    mCollisionBody = p7;
    (p7)->loadModel(string2);
    b38 = mId;
    mCollisionBody->setOwner(&b38);
    mCollisionBody->mTouchDelegate = &mTouchDelegate;
    mCollisionBody->mRoom = -0x64;
    s32 v17 = data_0069E068;
    s32 v18 = data_0069E06C;
    mTouchDelegate.mOwner = this;
    mTouchDelegate.mFunction[0] = v17;
    mTouchDelegate.mFunction[1] = v18;
    sCollisionMgr->addBody(mCollisionBody, 1);
    sead::SafeString* modelName = mModelName;
    modelName->assureTermination();
    mRailMover = new RailMover((ActorParam*)&mParamProfile);
    Actor::createEventPlayer();
    const char* p9 = mModelName->cstr();
    mEventName.format("%s_%d", p9, mPlacementId);
    const char* p10 = mEventName.cstr();
    mRailMover->setEvent(&((EventPlayerHost&)*this), p10);
    RailPoint* firstPoint = mRailMover->mFirstPoint;
    if (!firstPoint) {
        vector3f = (sead::Vector3f*)b34;
        vector3f2 = &mPosition;
        vector3f3 = &mStartScale;
        f32 x61 = (f32)(u32)mStartAngleY * 8.381903e-8f;
        f32 x62 = (f32)(u32)mStartAngleZ * 8.381903e-8f;
        field<f32>(b34, 0x0) = (f32)(u32)mStartAngleX * 8.381903e-8f;
        field<f32>(b34, 0x4) = x61;
        field<f32>(b34, 0x8) = x62;
    } else {
        Rail* rail = firstPoint->mRail;
        if (rail && rail->mPoints.mPtrNum == 2) {
            RailPoint** p11 = rail->mPoints.ptrs();
            if (p11) {
                RailPoint* p112 = p11[1];
                if (p112) {
                    sead::Vector3f* vector3f4 = &(*p11)->mPosition;
                    f32 x63 = vector3f4->x - p112->mPosition.x;
                    if (!(x63 > 0.0f)) x63 = -x63;
                    if (x63 < 0.001f) {
                        f32 x64 = vector3f4->y - p112->mPosition.y;
                        if (!(x64 > 0.0f)) x64 = -x64;
                        if (x64 < 0.001f) {
                            f32 x65 = vector3f4->z - p112->mPosition.z;
                            if (!(x65 > 0.0f)) x65 = -x65;
                            if (x65 < 0.001f && sStageMgr->mLocation.mCourse == cCourse_DungeonHagure) unk47B = 1;
                        }
                    }
                }
            }
        }
        s32 kind = mKind;
        if ((kind == 0 || kind == 3) && mFlagNums[0] != 0) {
            if (isFlagOn(0)) {
                RailMover* railMover7 = mRailMover;
                u8 mode = railMover7->mMode;
                if (mode != 0 && mode != 8) goto L139;
                mRailState = 2;
                railMover7->rest();
            }
            if (mRailState != 2) goto L14B;
            Rail* rail2 = firstPoint->mRail;
            RailPoint** p12 = rail2->mPoints.ptrs();
            if (p12) {
                s32 ptrNum = rail2->mPoints.mPtrNum;
                if ((u32)ptrNum > (u32)(ptrNum - 1)) {
                    firstPoint = p12[ptrNum - 1];
                    goto L14B;
                }
            }
            firstPoint = NULL;
            goto L14B;
        }
    L139:;
        mRailState = 1;
    L14B:;
        vector3f2 = &firstPoint->mPosition;
        vector3f = &firstPoint->mRotation;
        vector3f3 = &firstPoint->mScale;
    }
    setTransform(vector3f3, vector3f, vector3f2);
    registerEventReceiver();
    if (!mIsAppeared) {
        mModel->setVisible(false);
        mCollisionBody->mIsEnabled = false;
    }
}

void MapPartsMoveBase::calc()
{
    s32 b102c;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (mIsAppeared && (mKind != 3 || mFlagNums[1] == 0 || !isFlagOn(1))) {
        if (mRailMover->mFirstPoint) {
            u8 railState = mRailState;
            if (railState == 0) {
                checkStart();
            } else if (railState == 1) {
                updateRail();
            }
            mRailMover->calcTransform(&vector3, &vector2, &vector);
            setTransform(&vector3, &vector2, &vector);
        }
        if (mCarriesPlayer) {
            getMove(&vector3, sPlayerMgr->mPlayerPosition);
            b102c = 0;
            getTurn(&b102c);
            sPlayerMgr->addCarryMove(&vector3, &b102c);
            mCarriesPlayer = false;
        }
    }
}

MapPartsMoveBase::MapPartsMoveBase(ActorParam* param, bool loadsNow, const sead::SafeString& folder)
    : Actor(param)
{
    mModel = NULL;
    mCollisionBody = NULL;
    mRailMover = NULL;
    mRailState = 0;
    mFolder.mStringTop = folder.mStringTop;
    unk470.mHeap = NULL;
    mCarriesPlayer = false;
    mIsCameraShaken = false;
    unk476 = 0;
    mIsAppeared = param->isAppearFlagOn();
    unk478 = 0;
    mIsPlayerOn = false;
    unk47A = 0;
    unk47B = 0;
    mKind = param->mArgs[2];
    mTouchDelegate.mOwner = NULL;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069E070);
    createSoundSourceFactory(true);
    if (loadsNow) load();
}

void RailMover::setEvent(EventPlayerHost* owner, const char* name)
{
    s32 effect[2];
    mEventOwner = owner;
    mEventName = name;
    if (owner) {
        ((EventPlayer*)((u8*)owner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), (xlink::UserInstanceELink*)field<s32>(eventOwner, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)effect);
    }
}

void RailMover::executeReverse()
{
    s32 moveFrames;
    f32 x;
    s32 frames = mFrames;
    if (frames != 0) {
        s32 timer = mTimer;
        if (timer != 0) {
            x = (u32)frames <= (u32)timer ? 1.0f : (f32)(u32)timer * mInvFrames;
            goto L12;
        }
    }
    x = 0.0f;
L12:;
    copy<2>(&mSegmentStart, &mPoint);
    mRate = x;
    mIsReverse = true;
    u8 mode = mMode;
    if ((mode != 3 && mode != 0xB) || !mParam->isFlagOn(0)) {
        s32 timer2 = mTimer;
        if ((u32)mFrames <= (u32)timer2) {
            RailPoint* nextPoint = mNextPoint;
            if (nextPoint->mIsFirst) {
                u8 mode2 = mMode;
                if (mode2 == 3 || mode2 == 0xB) {
                    mStateMachine.change(5);
                    return;
                }
                mPoint = nextPoint;
                u16 turnFrames = mTurnFrames;
                mNextPoint = nextPoint->mNextPoints.mPtrNum != 0 ? (RailPoint*)*nextPoint->mNextPoints.mPtrs : NULL;
                if (turnFrames == 0) {
                    mStateMachine.change(1);
                    return;
                }
                mStateMachine.change(3);
                return;
            }
            mPoint = nextPoint;
            mNextPoint = nextPoint->mPrevPoints.mPtrNum != 0 ? (RailPoint*)*nextPoint->mPrevPoints.mPtrs : NULL;
            if (mMode == 0x14) {
                moveFrames = mMoveFrames;
            } else if (!nextPoint) {
                moveFrames = mMoveFrames;
                if (moveFrames == 0) {
                    moveFrames = 1;
                    mMoveFrames = 1;
                }
            } else {
                u8 speedKind = mSpeedKind;
                if (speedKind == 0) {
                    moveFrames = mMoveFrames;
                } else if (speedKind == 6) {
                    s8 state = mStateMachine.mState;
                    moveFrames = state == 2 || state == 8 ? nextPoint->mArgs[2] : nextPoint->mArgs[1];
                } else {
                    moveFrames = speedKind == 5 ? nextPoint->mArgs[0] : field<s32>(nextPoint, speedKind * 4 + 0x40);
                }
                if (moveFrames <= 0) moveFrames = 1;
            }
            s32 v = moveFrames;
            mFrames = moveFrames;
            if (v == 0) {
                mInvFrames = 0.0f;
            } else {
                mInvFrames = 1.0f / (f32)(u32)moveFrames;
            }
            mTimer = 0;
            if (v != 0) mTimer = 1;
            return;
        }
        mTimer = timer2 + 1;
    } else {
        RailPoint* nextPoint2 = mNextPoint;
        if (!nextPoint2->mIsLast) {
            mPoint = nextPoint2;
            mNextPoint = nextPoint2->mNextPoints.mPtrNum != 0 ? (RailPoint*)*nextPoint2->mNextPoints.mPtrs : NULL;
            mStateMachine.change(1);
            f32 x18 = 1.0f - x;
            mTimer = toUInt((f32)(u32)mFrames * x18);
            copy<2>(&mSegmentStart, &mPoint);
            mRate = x18;
            mIsReverse = false;
            return;
        }
        mStateMachine.change(6);
    }
}

// The end of a rail that is not run through again.
void RailMover::enterRest()
{
    s32 effect[2];
    RailPoint* point = mPoint;
    if (point) {
        mSegmentStart = point;
        mSegmentEnd = NULL;
        mRate = 0.0f;
        mIsReverse = false;
    }
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)effect);
    }
}

void RailMover::enterTurn()
{
    s32 effect[2];
    u16 turnFrames = mTurnFrames;
    mFrames = turnFrames;
    if (turnFrames == 0) {
        mInvFrames = 0.0f;
    } else {
        mInvFrames = 1.0f / (f32)(u32)turnFrames;
    }
    mTimer = 0;
    mSegmentStart = mPoint;
    mSegmentEnd = NULL;
    mRate = 0.0f;
    mIsReverse = false;
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
            return;
        }
        xlink::EventELink* event = mEventHandle.mEvent;
        if (event && event->mId == mEventHandle.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
        mEventHandle = (*(xlink::HandleELink*)effect);
    }
}

void RailMover::enterWait()
{
    s32 effect[3];
    u8 mode = mMode;
    if (mode == 3 || mode == 0xB) {
        mStateMachine.change(5);
        return;
    }
    EventPlayerHost* eventOwner = mEventOwner;
    if (eventOwner) {
        ((EventPlayer*)((u8*)eventOwner + 0x4))->setVariation(mStateMachine.mState);
        EventPlayerHost* eventOwner2 = mEventOwner;
        const char* eventName = mEventName;
        if (field<s32>(eventOwner2, 0x24) == 0) {
            mEventHandle.mEvent = NULL;
            mEventHandle.mId = 0;
        } else {
            xlink::EventELink* event = mEventHandle.mEvent;
            if (event && event->mId == mEventHandle.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), (xlink::UserInstanceELink*)field<s32>(eventOwner2, 0x24), eventName);
            mEventHandle = (*(xlink::HandleELink*)effect);
        }
    }
    RailPoint* firstPoint = mFirstPoint;
    mPoint = firstPoint;
    mSegmentStart = firstPoint;
    mSegmentEnd = NULL;
    mRate = 0.0f;
    mIsReverse = false;
    if (!mFirstPoint) {
        mStateMachine.change(4);
        return;
    }
    u16 waitFrames = mWaitFrames;
    mFrames = waitFrames;
    if (waitFrames == 0) {
        mInvFrames = 0.0f;
    } else {
        mInvFrames = 1.0f / (f32)(u32)waitFrames;
    }
    mTimer = 0;
}

void RailMover::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void RailMover::rest()
{
    if ((u8)mStateMachine.mState == 4) return;
    f32 lastPoint = flt((s32)mLastPoint);
    (f32&)mPoint = lastPoint;
    (f32&)mSegmentStart = lastPoint;
    mSegmentEnd = NULL;
    mRate = 0.0f;
    mIsReverse = false;
    mStateMachine.change(4);
}

void RailMover::executeRest()
{

}

void RailMover::executeTurn()
{
    s32 timer = mTimer;
    if ((u32)mFrames > (u32)timer) {
        mTimer = timer + 1;
    } else {
        RailPoint* point = mPoint;
        if (!point->mIsLast) {
            if (point->mIsFirst) mStateMachine.change(1);
        } else {
            mStateMachine.change(2);
        }
    }
}

void RailMover::executeWait()
{
    void* p5;
    Rail* rail;
    RailPoint** p6;
    bool v;
    RailPoint* point;
    void* p;
    u8 mode = mMode;
    if (mode != 5 && mode != 0xD) {
        if (mode != 4 && mode != 0xC && mode != 0x14) {
            s32 timer = mTimer;
            if ((u32)mFrames > (u32)timer) {
                mTimer = timer + 1;
                return;
            }
            RailPoint* point4 = mPoint;
            if (point4) {
                if (!point4->mIsLast) {
                    if (field<s32>(point4, 0x5C) > 0) {
                        void* p4 = point4->mNextPoints.mPtrNum != 0 ? *point4->mNextPoints.mPtrs : NULL;
                        mNextPoint = (RailPoint*)p4;
                        mSegmentStart = point4;
                        mSegmentEnd = (RailPoint*)p4;
                        mRate = 0.0f;
                        mIsReverse = false;
                        mStateMachine.change(1);
                        return;
                    }
                } else {
                    switch (mode) {
                    case 0: case 8:
                        break;
                    case 1: case 9:
                        p5 = point4->mPrevPoints.mPtrNum != 0 ? *point4->mPrevPoints.mPtrs : NULL;
                        mNextPoint = (RailPoint*)p5;
                        mSegmentStart = point4;
                        mSegmentEnd = (RailPoint*)p5;
                        mRate = 0.0f;
                        mIsReverse = true;
                        mStateMachine.change(2);
                        return;
                    case 2: case 10:
                        rail = point4->mRail;
                        p6 = rail->mPoints.ptrs();
                        if (p6) p6 = rail->mPoints.mPtrNum != 0 ? (RailPoint**)*p6 : NULL;
                        mNextPoint = (RailPoint*)p6;
                        mSegmentStart = point4;
                        mSegmentEnd = (RailPoint*)p6;
                        mRate = 0.0f;
                        mIsReverse = false;
                        mStateMachine.change(1);
                        return;
                    case 3: case 4: case 5: case 6: case 7: default:
                        return;
                    }
                }
            }
            mStateMachine.change(4);
            return;
        }
        bool v4 = mParam->isFlagOn(0);
        s8 prevFlags = mPrevFlags[0];
        mPrevFlags[0] = v4;
        u8 mode2 = mMode;
        s32 v6 = 0;
        s32 v7 = prevFlags == v4 ? v6 : 1;
        s32 v8 = mode2;
        s32 v9 = 5;
        if (v8 != v9) {
            v8 = mode2;
            v9 = 0xD;
        }
        if (v8 != v9) {
            bool v10 = mParam->isFlagOn(1);
            s8 prevFlags2 = mPrevFlags[1];
            mPrevFlags[1] = v10;
            if (prevFlags2 != v10) v6 = 1;
        }
        if (mMode == 0x14) {
            if (v7 != 0) {
                RailPoint* firstPoint2 = mFirstPoint;
                mRotation = firstPoint2->mRotation;
                RailPoint* lastPoint2 = mLastPoint;
                mRotationStep = lastPoint2->mRotation;
                goto L7B;
            }
            if (v6 == 0) return;
            RailPoint* firstPoint = mFirstPoint;
            mRotation = firstPoint->mRotation;
            RailPoint* lastPoint = mLastPoint;
            mRotationStep = lastPoint->mRotation;
            mRotationStep.setMul(mRotationStep, -1.0f);
        } else {
            if (v7 != 0) {
                RailPoint* point3 = mPoint;
                void* p3 = point3->mNextPoints.mPtrNum != 0 ? *point3->mNextPoints.mPtrs : NULL;
                mNextPoint = (RailPoint*)p3;
                if (!p3) return;
                goto L7B;
            }
            if (v6 == 0) return;
            RailPoint* point2 = mPoint;
            void* p2 = point2->mPrevPoints.mPtrNum != 0 ? *point2->mPrevPoints.mPtrs : NULL;
            mNextPoint = (RailPoint*)p2;
            if (!p2) return;
        }
        mStateMachine.change(8);
        return;
    }
    v = mParam->isFlagOn(0);
    if (!v || !mPoint->mIsFirst) {
        ActorParam* param = mParam;
        s32 v3 = param->mFlagNums[1] + mPoint->mIndex;
        if (v3 - 1 < 0 || !sMapMgr->isFlagOn(v3 - 1, param->mFlagKinds[1])) return;
    }
    point = mPoint;
    p = point->mNextPoints.mPtrNum != 0 ? *point->mNextPoints.mPtrs : NULL;
    mNextPoint = (RailPoint*)p;
    if (!p) return;
L7B:;
    mStateMachine.change(7);
    return;
}

RailMover::RailMover(ActorParam* param)
{
    s16 v8;
    void* ptrs;
    RailPoint* p2;
    mFirstPoint = NULL;
    mLastPoint = NULL;
    mPoint = NULL;
    mNextPoint = NULL;
    mTimer = 0;
    mFrames = 0;
    mInvFrames = 1.0f;
    mMode = param->mRailMode;
    mSpeedKind = param->mRailSpeedKind;
    mWaitFrames = param->mRailWaitFrames;
    mMoveFrames = param->mRailMoveFrames;
    mTurnFrames = param->mRailTurnFrames;
    mSegmentStart = NULL;
    mSegmentEnd = NULL;
    mRate = 0.0f;
    mIsReverse = false;
    mParam = param;
    mWaterLevel = 0;
    mIsTriggerMoving = false;
    mRotation = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mRotationStep.z = sead::Vector3f::zero.z;
    mEventOwner = NULL;
    mEventName = NULL;
    mRotationStep.x = x;
    mRotationStep.y = y;
    mEventHandle.mEvent = NULL;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(0, "cState_Wait", &RailMover::enterWait, &RailMover::executeWait, NULL);
    mStateMachine.registerState(1, "cState_Round", &RailMover::enterRound, &RailMover::executeRound, NULL);
    mStateMachine.registerState(2, "cState_Reverse", &RailMover::enterReverse, &RailMover::executeReverse, NULL);
    mStateMachine.registerState(3, "cState_Turn", &RailMover::enterTurn, &RailMover::executeTurn, NULL);
    mStateMachine.registerState(4, "cState_Rest", &RailMover::enterRest, &RailMover::executeRest, NULL);
    mStateMachine.registerState(5, "cState_RestRound", &RailMover::enterRestRound, &RailMover::executeRestRound, NULL);
    mStateMachine.registerState(6, "cState_RestReverse", &RailMover::enterRestReverse, &RailMover::executeRestReverse, NULL);
    mStateMachine.registerState(7, "cState_TriggerRound", &RailMover::enterTriggerRound, &RailMover::executeTriggerRound, NULL);
    mStateMachine.registerState(8, "cState_TriggerReverse", &RailMover::enterTriggerReverse, &RailMover::executeTriggerReverse, NULL);
    u8 mode = mMode;
    s32 rails = param->mRails[1];
    s32 rails2 = param->mRails[0];
    if ((mode == 5 || mode == 0xD) && param->isFlagOn(0)) {
        s16 args = param->mArgs[3];
        s32 i = 0;
        s32 v = i;
        if (args > 0) {
            do {
                bool v2 = sMapMgr->isFlagOn(param->mFlagNums[1] + v, param->mFlagKinds[1]);
                if (!v2) break;
                v++;
                i++;
            } while (args > v);
        }
        rails = i + 1;
    }
    if (rails2 < 0 || rails < 0) mStateMachine.change(4);
    mPrevFlags[0] = param->isFlagOn(0);
    mPrevFlags[1] = param->isFlagOn(1);
    s32 actorId = param->getActorId();
    if (actorId != cActorId_MapSurfaceRoom) {
        s32 actorId2 = param->getActorId();
        if (actorId2 != cActorId_MapSurfaceFloor) goto L19C;
    }
    v8 = param->mArgs[3];
    if (v8 >= 0) {
        MapMgr* sMapMgr2 = sMapMgr;
        CourseWork* courseWork = sActorMgr->mCourseWork;
        rails = v8 == 0 ? courseWork->mWaterLevels[0] : courseWork->mWaterLevels[1];
        bool v9 = sMapMgr2->hasRails();
        if ((v9 ^ 1) == 0) {
            sead::PtrArrayImpl* ptrArrayImpl = sMapMgr2->getRails();
            if ((u32)ptrArrayImpl->mPtrNum > (u32)rails2) {
                ptrs = ptrArrayImpl->mPtrs[rails2];
                goto L191;
            }
        }
        ptrs = NULL;
    L191:;
        s32 v10 = field<s32>(ptrs, 0x20) - 1;
        if (v10 >= 2) v10 = 2;
        if (rails < 0) {
            rails = 0;
        } else if (v10 < rails) {
            rails = v10;
        }
        mWaterLevel = rails;
    }
L19C:;
    RailPoint* railPoint = sMapMgr->getRailPoint(rails2, rails);
    mFirstPoint = railPoint;
    Rail* rail = railPoint->mRail;
    RailPoint** p = rail->mPoints.ptrs();
    if (p) {
        s32 ptrNum = rail->mPoints.mPtrNum;
        if ((u32)ptrNum > (u32)(ptrNum - 1)) {
            p2 = p[ptrNum - 1];
            goto L1AC;
        }
    }
    p2 = NULL;
L1AC:;
    mLastPoint = p2;
    mSegmentStart = railPoint;
    mSegmentEnd = NULL;
    mRate = 0.0f;
    mIsReverse = false;
    mStateMachine.change(0);
}
