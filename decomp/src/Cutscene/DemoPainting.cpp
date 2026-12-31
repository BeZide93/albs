#include "Cutscene/DemoPaintingParts.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/S_00709C78_8.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Collision/WallTracerWork.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 func_002FF5BC(s32);
extern s32 data_00694EEC;
extern s32 data_00694EF0;

bool DemoPainting::onContact(ContactInfo* contact)
{
    f32 y;
    if (contact->mNormal.y < 0.1f) {
        f32 x = contact->mNormal.x;
        y = contact->mNormal.y;
        mWallNormal.z = contact->mNormal.z;
        mWallNormal.x = x;
        mWallNormal.y = y;
    }
    return true;
}

void DemoPainting::update()
{
    s32 b107c[15];
    WallTraceArg wallTraceArg;
    s32 bac[11];
    sead::Matrix34f matrix;
    f32 x16;
    DemoMgr* sDemoMgr3;
    sead::Vector3f* vector3f2;
    sead::Vector3f* vector3f3;
    sead::Vector3f* vector3f4;
    f32* p;
    s32 centerNode;
    s32 v4;
    sead::Matrix34f* matrices2;
    f32 m;
    f32 x;
    f32 y;
    ActorModel* paintingModel = mPaintingModel;
    if (!paintingModel->mIsVisible) {
        mIsOnWall = false;
        if (paintingModel) {
            paintingModel->mFlags |= 1;
            mPaintingModel->setVisible(false);
        }
    } else {
        bool isOnWall = mIsOnWall;
        field<f32>(&wallTraceArg, 0x48) = 0.0f;
        wallTraceArg.mRightTexture = 1.0f;
        wallTraceArg.mLeftTexture = 1.0f;
        wallTraceArg.mRangeRate = 1.0f;
        wallTraceArg.unk64 = 0;
        wallTraceArg.mModel = NULL;
        wallTraceArg.mSteepness = 1.0f;
        wallTraceArg.mIgnoresObstacles = false;
        wallTraceArg.mKeepsMesh = false;
        if (!isOnWall) x16 = 0.0f;
        wallTraceArg.mIgnoredActorMax = 4;
        wallTraceArg.mIgnoredActors = &wallTraceArg.mIgnoredActorBuffer[0];
        wallTraceArg.mIgnoredActorNum = 0;
        wallTraceArg.mIsOnWall = false;
        wallTraceArg.mAreaWalls = NULL;
        wallTraceArg.mIsCacheUsed = false;
        wallTraceArg.mApproach = NULL;
        wallTraceArg.mActorId = NULL;
        wallTraceArg.mPolygonIndex = NULL;
        if (isOnWall) x16 = mSpeed;
        wallTraceArg.mMove.x = x16;
        wallTraceArg.mMove.y = 0.0f;
        wallTraceArg.mOffset = sead::Vector3f::zero;
        wallTraceArg.mHeight = mHeight;
        x = mWidth * 0.5f;
        wallTraceArg.mRightWidth = x;
        wallTraceArg.mLeftWidth = x;
        wallTraceArg.mExitRadius = 2.0f;
        wallTraceArg.mReach = 1.5f;
        DemoActor* demoActor = sDemoMgr->getActor(mActorIndex);
        if (!mIsOnWall) {
            if (unk9E == 0) {
                if (!demoActor) {
                    DemoMgr* sDemoMgr2 = sDemoMgr;
                    sead::Vector3f* vector3f = sDemoMgr2 ? &sDemoMgr2->mOffset : (sead::Vector3f*)&sead::Vector3f::zero;
                    wallTraceArg.mPosition.x = vector3f->x;
                    wallTraceArg.mPosition.y = vector3f->y;
                    wallTraceArg.mPosition.z = vector3f->z;
                    goto LEA;
                }
                s32 transNode = demoActor->mTransNode;
                if (demoActor->mIsTransPlaying) {
                    ActorModel* transModel = demoActor->mTransModel;
                    if (transModel) {
                        s32 v3 = transNode * 3;
                        sead::Matrix34f* matrices = transModel->mSkeletonState->mMatrices;
                        p = &matrices->m[v3][0];
                        if (matrices->m[v3]) goto LC3;
                    }
                }
                centerNode = demoActor->mCenterNode;
                v4 = centerNode * 3;
                matrices2 = demoActor->mModel->mSkeletonState->mMatrices;
                p = &matrices2->m[v4][0];
                if (!matrices2->m[v4]) {
                    mPosition.x = 0.0f;
                    mPosition.y = 0.0f;
                    mPosition.z = 0.0f;
                    goto LD4;
                }
            LC3:;
                mPosition.x = p[3];
                mPosition.y = p[7];
                mPosition.z = p[11];
            LD4:;
                sDemoMgr3 = sDemoMgr;
                vector3f2 = (sead::Vector3f*)&wallTraceArg;
                vector3f3 = &mPosition;
                if (sDemoMgr3) goto LAC;
            } else {
                sDemoMgr3 = sDemoMgr;
                vector3f2 = (sead::Vector3f*)&wallTraceArg;
                vector3f3 = &mPosition;
                if (sDemoMgr3) goto LAC;
            }
            vector3f4 = (sead::Vector3f*)&sead::Vector3f::zero;
            goto LDA;
        LAC:;
            vector3f4 = &sDemoMgr3->mOffset;
        LDA:;
            vector3f2->setAdd(*vector3f3, *vector3f4);
        LEA:;
            wallTraceArg.mModel = NULL;
            if (!demoActor) {
                makeIdentity(&matrix);
                m = matrix.m[1][0];
                f32 m2 = matrix.m[2][0];
                wallTraceArg.mAxes.m[0][0] = matrix.m[0][0];
                wallTraceArg.mAxes.m[0][1] = m;
                wallTraceArg.mAxes.m[0][2] = m2;
                f32 m3 = matrix.m[1][1];
                f32 m4 = matrix.m[2][1];
                wallTraceArg.mAxes.m[1][0] = matrix.m[0][1];
                wallTraceArg.mAxes.m[1][1] = m3;
                wallTraceArg.mAxes.m[1][2] = m4;
                f32 m5 = matrix.m[2][2];
                f32 m6 = matrix.m[1][2];
                wallTraceArg.mAxes.m[2][0] = matrix.m[0][2];
                wallTraceArg.mAxes.m[2][1] = m6;
                wallTraceArg.mAxes.m[2][2] = m5;
            } else {
                ActorModel* model = demoActor->mModel;
                f32 m7 = model->mMatrix.m[2][0];
                f32 m8 = model->mMatrix.m[1][0];
                wallTraceArg.mAxes.m[0][0] = model->mMatrix.m[0][0];
                wallTraceArg.mAxes.m[0][1] = m8;
                wallTraceArg.mAxes.m[0][2] = m7;
                f32 m9 = model->mMatrix.m[1][1];
                f32 m10 = model->mMatrix.m[2][1];
                wallTraceArg.mAxes.m[1][0] = model->mMatrix.m[0][1];
                wallTraceArg.mAxes.m[1][1] = m9;
                wallTraceArg.mAxes.m[1][2] = m10;
                f32 m11 = model->mMatrix.m[1][2];
                f32 m12 = model->mMatrix.m[2][2];
                wallTraceArg.mAxes.m[2][0] = model->mMatrix.m[0][2];
                wallTraceArg.mAxes.m[2][1] = m11;
                wallTraceArg.mAxes.m[2][2] = m12;
            }
            wallTraceArg.mActorId = NULL;
        } else {
            wallTraceArg.mModel = mPaintingModel;
            sead::Matrix33f* matrix33f = &mWallTracer->mAxes;
            wallTraceArg.mAxes.m[0][0] = matrix33f->m[0][0];
            wallTraceArg.mAxes.m[0][1] = matrix33f->m[0][1];
            wallTraceArg.mAxes.m[0][2] = matrix33f->m[0][2];
            wallTraceArg.mAxes.m[1][0] = matrix33f->m[1][0];
            wallTraceArg.mAxes.m[1][1] = matrix33f->m[1][1];
            wallTraceArg.mAxes.m[1][2] = matrix33f->m[1][2];
            wallTraceArg.mAxes.m[2][0] = matrix33f->m[2][0];
            wallTraceArg.mAxes.m[2][1] = matrix33f->m[2][1];
            wallTraceArg.mAxes.m[2][2] = matrix33f->m[2][2];
            wallTraceArg.mActorId = &mWallTracer->mActorId;
            wallTraceArg.mPolygonIndex = &mWallTracer->mPolygonIndex;
            sead::Vector3f* vector3f5 = &mWallTracer->mPosition;
            wallTraceArg.mPosition.x = vector3f5->x;
            wallTraceArg.mPosition.y = vector3f5->y;
            wallTraceArg.mPosition.z = vector3f5->z;
            wallTraceArg.mIsOnWall = true;
            ActorModel* model2 = mModel;
            model2->mFlags |= 0x40000000;
            model2->mMatrix.m[0][0] = wallTraceArg.mAxes.m[0][0];
            model2->mMatrix.m[0][1] = wallTraceArg.mAxes.m[1][0];
            model2->mMatrix.m[0][2] = wallTraceArg.mAxes.m[2][0];
            model2->mMatrix.m[0][3] = mPosition.x;
            model2->mMatrix.m[1][0] = wallTraceArg.mAxes.m[0][1];
            model2->mMatrix.m[1][1] = wallTraceArg.mAxes.m[1][1];
            model2->mMatrix.m[1][2] = wallTraceArg.mAxes.m[2][1];
            model2->mMatrix.m[1][3] = mPosition.y;
            model2->mMatrix.m[2][0] = wallTraceArg.mAxes.m[0][2];
            model2->mMatrix.m[2][1] = wallTraceArg.mAxes.m[1][2];
            model2->mMatrix.m[2][2] = wallTraceArg.mAxes.m[2][2];
            model2->mMatrix.m[2][3] = mPosition.z;
            Animator* baseAnimator = mBaseAnimator;
            if (baseAnimator) {
                baseAnimator->update();
                mBaseAnimator->apply(mModel, 0);
            }
            Animator* materialAnimator = mMaterialAnimator;
            if (materialAnimator) {
                materialAnimator->update();
                mMaterialAnimator->apply(mModel, 0);
            }
        }
        ActorModel* paintingModel2 = mPaintingModel;
        if (paintingModel2) {
            paintingModel2->setTextureScaleU(mIsMirrored ? 1.0f : -1.0f);
            mPaintingModel->setTextureOffsetU(mIsMirrored ? 0.0f : 1.0f);
            ActorModel* paintingModel3 = mPaintingModel;
            paintingModel3->mFlags &= ~1;
            mPaintingModel->setVisible(true);
        }
        ActorModel* model3 = mModel;
        if (model3) model3->setVisible(true);
        ModelTexture* modelTexture = mModelTexture;
        if (modelTexture) {
            modelTexture->addModel(mModel, false);
            modelTexture = (ModelTexture*)func_002FF5BC((s32)mModelTexture);
        }
        if (demoActor) {
            if (x16 == 0.0f) {
                xlink::EventELink* event = demoActor->mAfterImage.mEvent;
                if (event && event->mId == demoActor->mAfterImage.mId) {
                    nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                    if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                    event->mFlags = event->mFlags & ~4 | 8;
                }
            } else {
                field<s16>(bac, 0x10) = -1;
                field<s32>(bac, 0x0) = 0;
                field<s32>(bac, 0x4) = 0;
                field<s32>(bac, 0x8) = 0;
                field<s32>(bac, 0xC) = 0;
                field<s32>(bac, 0x14) = 0xFF;
                field<s32>(bac, 0x18) = 0;
                field<s32>(bac, 0x1C) = 0;
                field<s32>(bac, 0x20) = 0;
                field<f32>(bac, 0x24) = 0.0f;
                field<u8>(bac, 0x28) = 0;
                field<u8>(bac, 0x29) = 1;
                memcpy(b107c, bac, 0x2A);
                copy<3>((void*)((s32)b107c + 0x30), (void*)&sead::Vector3f::zero);
                field<s32>(b107c, 0x1C) = (s32)&mPosition;
                field<s32>(b107c, 0x20) = (s32)&mPreviousPosition;
                field<f32>(b107c, 0x2C) = 1.0f;
                field<s32>(b107c, 0x14) = 0x78;
                field<s32>(b107c, 0x4) = (s32)mContactDelegate;
                sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)b107c, 0xFF, 2.0f, 4.0f);
                demoActor->updateAfterImage(mPosition, mWallNormal);
            }
        }
        mWallTracer->trace(&wallTraceArg);
        WallTracer* wallTracer = mWallTracer;
        s32 i = 0;
        WallTracerWork* sWallTracerWork2 = sWallTracerWork;
        if (sWallTracerWork2->mPolygons.mPtrNum > 0) {
            do {
                WallPolygon* p3 = sWallTracerWork2->mPolygons.unsafeAt(i);
                i++;
                p3->mOwnerId = (s32)sWallTracerWork2->mFreePolygons;
                sWallTracerWork2->mFreePolygons = p3;
            } while (sWallTracerWork2->mPolygons.mPtrNum > i);
        }
        sWallTracerWork2->mPolygons.mPtrNum = 0;
        s32 j = 0;
        if (sWallTracerWork2->mBodyPolygons.mPtrNum > 0) {
            do {
                WallPolygon* p4 = sWallTracerWork2->mBodyPolygons.unsafeAt(j);
                j++;
                p4->mOwnerId = (s32)sWallTracerWork2->mFreeBodyPolygons;
                sWallTracerWork2->mFreeBodyPolygons = p4;
            } while (sWallTracerWork2->mBodyPolygons.mPtrNum > j);
        }
        sWallTracerWork2->mBodyPolygons.mPtrNum = 0;
        sWallTracerWork2->mClipTriangleNum = 0;
        ((sead::ListImpl*)&wallTracer->mSidePolygons)->clear();
        ((sead::ListImpl*)&wallTracer->mUpPolygons)->clear();
        if (mWallTracer->mResult != 0) {
            mIsOnWall = true;
            mPreviousPosition = mPosition;
            sead::Vector3f* vector3f6 = &mWallTracer->mPosition;
            f32 x39 = vector3f6->x;
            y = vector3f6->y;
            mPosition.z = vector3f6->z;
            mPosition.x = x39;
            mPosition.y = y;
        }
    }
}

DemoPainting::DemoPainting()
{
    mResource = NULL;
    mModel = NULL;
    mBaseAnimator = NULL;
    mVisibilityAnimator = NULL;
    mMaterialAnimator = NULL;
    mNextBaseAnim = -1;
    mNextBaseAnimBlend = 0;
    mNextMaterialAnim = -1;
    mFrontTilt = 0;
    mCenterNode = -1;
    mBackTilt = 0;
    mIsBasePlaying = false;
    mIsVisibilityPlaying = false;
    mIsMaterialPlaying = false;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mPreviousPosition.x = 0.0f;
    mPreviousPosition.y = 0.0f;
    mPreviousPosition.z = 0.0f;
    mTextureCenter.x = 0.0f;
    mTextureCenter.y = 0.6f;
    mTextureCenter.z = 0.0f;
    unk64 = 0;
    mModelTexture = NULL;
    mContactDelegate = &mOwnContactDelegate;
    mPaintingModel = NULL;
    mWallTracer = NULL;
    mActorIndex = -1;
    mTextureScale = 1.0f;
    mWidth = 2.0f;
    mHeight = 2.0f;
    mSpeed = 0.0f;
    mIsOnWall = false;
    mIsMirrored = true;
    unk9E = 0;
    s32 v = data_00694EEC;
    s32 v2 = data_00694EF0;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = v;
    mOwnContactDelegate.mFunction[1] = v2;
}

DemoActor* DemoMgr::getActor(s32 index)
{
    return (u32)index <= 0xF ? mActors[index] : NULL;
}

void DemoActor::updateAfterImage(const sead::Vector3f& position, const sead::Vector3f& direction)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    s32 effect[2];
    sead::Vector3f vector3;
    sead::Matrix34f matrix;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    if (!mAfterImage.mEvent) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (!effects) {
            mAfterImage.mId = 0;
            return;
        }
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "AfterImage");
        mAfterImage = (*(xlink::HandleELink*)effect);
        if (!mAfterImage.mEvent) return;
    }
    if (mAfterImage.mEvent->mId == mAfterImage.mId) {
        vector.x = 0.0f;
        vector.y = 1.0f;
        vector.z = 0.0f;
        f32 x5 = direction.x * 0.0f + direction.y * 1.0f + direction.z * 0.0f;
        if (!(x5 > 0.0f)) x5 = -x5;
        if (x5 > 0.999f) {
            vector.x = 1.0f;
            vector.y = 0.0f;
        }
        crossProduct(&vector2, &vector, (sead::Vector3f*)&direction);
        vector3 = vector2;
        vector3.normalize();
        crossProduct(&vector4, (sead::Vector3f*)&direction, &vector3);
        vector5 = vector4;
        vector5.normalize();
        matrix.m[0][0] = vector3.x;
        matrix.m[1][0] = vector3.y;
        matrix.m[2][0] = vector3.z;
        matrix.m[0][1] = vector5.x;
        matrix.m[1][1] = vector5.y;
        matrix.m[2][1] = vector5.z;
        matrix.m[0][2] = direction.x;
        matrix.m[1][2] = direction.y;
        matrix.m[2][2] = direction.z;
        matrix.m[0][3] = position.x;
        matrix.m[1][3] = position.y;
        matrix.m[2][3] = position.z;
        mAfterImage.mEvent->setMatrix(&matrix, 1.0f);
    }
}
