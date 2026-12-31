#include "Actor/Object/MojCaveZoraSpring.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StaticArrays11.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojCaveZoraSpring::calc()
{
    s32 lastColor1[4];
    s32 lastColor0[4];
    s32 color1[4];
    s32 color4u82[1];
    s32 color0[4];
    s32 color4u8[1];
    f32 b;
    f32 a;
    f32 r;
    f32 g;
    if (!mModel) return;
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    s32 colorIndex = mColorIndex;
    f32 rate = 0.0f;
    if (colorIndex == 0) {
        s32 fadeDuration = mFadeDuration;
        if (fadeDuration != 0) {
            s32 timer = mFadeTimer + 1;
            mFadeTimer = timer;
            if (rate != (f32)(u32)fadeDuration) rate = ((f32)(u32)timer - rate) / ((f32)(u32)fadeDuration - rate);
            r = sMojCaveZoraSpringFirstColor0.r;
            ((sead::Color4f*)color0)->r = r + (sMojCaveZoraSpringSecondColor0.r - r) * rate;
            g = sMojCaveZoraSpringFirstColor0.g;
            ((sead::Color4f*)color0)->g = g + (sMojCaveZoraSpringSecondColor0.g - g) * rate;
            b = sMojCaveZoraSpringFirstColor0.b;
            ((sead::Color4f*)color0)->b = b + (sMojCaveZoraSpringSecondColor0.b - b) * rate;
            a = sMojCaveZoraSpringFirstColor0.a;
            ((sead::Color4f*)color0)->a = a + (sMojCaveZoraSpringSecondColor0.a - a) * rate;
            convertColor(((sead::Color4u8*)color4u8), ((sead::Color4f*)color0));
            mModel->setConstantColor(mWaterMaterial, 0, (u32*)((sead::Color4u8*)color4u8));
            f32 r2 = sMojCaveZoraSpringFirstColor1.r;
            ((sead::Color4f*)color1)->r = r2 + (sMojCaveZoraSpringSecondColor1.r - r2) * rate;
            f32 g2 = sMojCaveZoraSpringFirstColor1.g;
            ((sead::Color4f*)color1)->g = g2 + (sMojCaveZoraSpringSecondColor1.g - g2) * rate;
            f32 b2 = sMojCaveZoraSpringFirstColor1.b;
            ((sead::Color4f*)color1)->b = b2 + (sMojCaveZoraSpringSecondColor1.b - b2) * rate;
            f32 a2 = sMojCaveZoraSpringFirstColor1.a;
            ((sead::Color4f*)color1)->a = a2 + (sMojCaveZoraSpringSecondColor1.a - a2) * rate;
            convertColor(((sead::Color4u8*)color4u8), ((sead::Color4f*)color1));
            mModel->setConstantColor(mWaterMaterial, 1, (u32*)((sead::Color4u8*)color4u8));
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            if ((u32)mFadeTimer >= (u32)mFadeDuration) {
                mColorIndex = 1;
                mFadeDuration = 0;
            }
        }
    } else if (colorIndex == 1) {
        s32 fadeDuration2 = mFadeDuration;
        if (fadeDuration2 != 0) {
            s32 timer2 = mFadeTimer + 1;
            mFadeTimer = timer2;
            if (rate != (f32)(u32)fadeDuration2) rate = ((f32)(u32)timer2 - rate) / ((f32)(u32)fadeDuration2 - rate);
            f32 r3 = sMojCaveZoraSpringSecondColor0.r;
            ((sead::Color4f*)lastColor0)->r = r3 + (sMojCaveZoraSpringLastColor0.r - r3) * rate;
            f32 g3 = sMojCaveZoraSpringSecondColor0.g;
            ((sead::Color4f*)lastColor0)->g = g3 + (sMojCaveZoraSpringLastColor0.g - g3) * rate;
            f32 b3 = sMojCaveZoraSpringSecondColor0.b;
            ((sead::Color4f*)lastColor0)->b = b3 + (sMojCaveZoraSpringLastColor0.b - b3) * rate;
            f32 a3 = sMojCaveZoraSpringSecondColor0.a;
            ((sead::Color4f*)lastColor0)->a = a3 + (sMojCaveZoraSpringLastColor0.a - a3) * rate;
            convertColor(((sead::Color4u8*)color4u82), ((sead::Color4f*)lastColor0));
            mModel->setConstantColor(mWaterMaterial, 0, (u32*)((sead::Color4u8*)color4u82));
            f32 r4 = sMojCaveZoraSpringSecondColor1.r;
            ((sead::Color4f*)lastColor1)->r = r4 + (sMojCaveZoraSpringLastColor1.r - r4) * rate;
            f32 g4 = sMojCaveZoraSpringSecondColor1.g;
            ((sead::Color4f*)lastColor1)->g = g4 + (sMojCaveZoraSpringLastColor1.g - g4) * rate;
            f32 b4 = sMojCaveZoraSpringSecondColor1.b;
            ((sead::Color4f*)lastColor1)->b = b4 + (sMojCaveZoraSpringLastColor1.b - b4) * rate;
            f32 a4 = sMojCaveZoraSpringSecondColor1.a;
            ((sead::Color4f*)lastColor1)->a = a4 + (sMojCaveZoraSpringLastColor1.a - a4) * rate;
            convertColor(((sead::Color4u8*)color4u82), ((sead::Color4f*)lastColor1));
            mModel->setConstantColor(mWaterMaterial, 1, (u32*)((sead::Color4u8*)color4u82));
            if ((u32)mFadeTimer >= (u32)mFadeDuration) {
                mColorIndex = 2;
                mFadeDuration = 0;
            }
        }
    }
    mModel->updateMatrix();
}

MojCaveZoraSpring::MojCaveZoraSpring(ActorParam* param)
    : Actor(param)
{
    s32 packedColor[1];
    sead::Matrix33f rotation;
    AnimRequest request;
    s32 ownerId;
    f32 x;
    s32 isSameRotation;
    CollisionBody* body;
    s32 rotationFlags;
    s32 isSameScale;
    s32 scaleFlags;
    mModelResource = mProfile->mModelResources[0];
    field<s32>(((sead::Color4u8*)packedColor), 0x0) = 1;
    mModel = createModel(1, 0, 0, field<s32>(((sead::Color4u8*)packedColor), 0x0), 0, 0);
    mAnimator = NULL;
    body = new CollisionBody();
    ActorModel* model = mModel;
    mColorIndex = 0;
    mFadeTimer = 0;
    mFadeDuration = 0;
    mCollisionBody = body;
    mWaterMaterial = -1;
    if (!model) {
        mIsDead = true;
    } else {
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &mPosition);
        mWaterMaterial = mModel->findMaterial("m_water");
        ActorModel* model2 = mModel;
        model2->setPriority(0x24);
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x90000;
        mModel->setMaterialFlag400(1, mWaterMaterial);
        Animator* animator_ = new Animator(1, sEmptyString, 1);
        mAnimator = animator_;
        (animator_)->loadResource(0, sMojCaveZoraSpringMaterialAnimNames[0], mModelResource);
        mAnimator->createBuffers(-1, -1, NULL);
        request.mTracks = &request.mTrackBuffer[0];
        request.mTrackNumMax = 3;
        request.mBlendFrames = 0xA;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        if (!sEventMgr->isFlagOn(0x144)) {
            convertColor(((sead::Color4u8*)packedColor), &sMojCaveZoraSpringFirstColor0);
            mModel->setConstantColor(mWaterMaterial, 0, (u32*)((sead::Color4u8*)packedColor));
            convertColor(((sead::Color4u8*)packedColor), &sMojCaveZoraSpringFirstColor1);
            mModel->setConstantColor(mWaterMaterial, 1, (u32*)((sead::Color4u8*)packedColor));
            mColorIndex = 0;
        } else {
            convertColor(((sead::Color4u8*)packedColor), &sMojCaveZoraSpringLastColor0);
            mModel->setConstantColor(mWaterMaterial, 0, (u32*)((sead::Color4u8*)packedColor));
            convertColor(((sead::Color4u8*)packedColor), &sMojCaveZoraSpringLastColor1);
            mModel->setConstantColor(mWaterMaterial, 1, (u32*)((sead::Color4u8*)packedColor));
            mColorIndex = 2;
        }
        makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
        mCollisionBody->loadModel("Actor/CaveZoraSpring.kcl");
        CollisionModel* model4 = mCollisionBody->mModel;
        f32 x61 = rotation.m[0][0] - model4->mRotation.m[0][0];
        if (-1.1920929e-7f <= x61 && x61 <= 1.1920929e-7f) {
            f32 x62 = rotation.m[0][1] - model4->mRotation.m[0][1];
            if (-1.1920929e-7f <= x62 && x62 <= 1.1920929e-7f) {
                f32 x63 = rotation.m[0][2] - model4->mRotation.m[0][2];
                if (-1.1920929e-7f <= x63 && x63 <= 1.1920929e-7f) {
                    f32 x64 = rotation.m[1][0] - model4->mRotation.m[1][0];
                    if (-1.1920929e-7f <= x64 && x64 <= 1.1920929e-7f) {
                        f32 x65 = rotation.m[1][1] - model4->mRotation.m[1][1];
                        if (-1.1920929e-7f <= x65 && x65 <= 1.1920929e-7f) {
                            f32 x66 = rotation.m[1][2] - model4->mRotation.m[1][2];
                            if (-1.1920929e-7f <= x66 && x66 <= 1.1920929e-7f) {
                                f32 x67 = rotation.m[2][0] - model4->mRotation.m[2][0];
                                if (-1.1920929e-7f <= x67 && x67 <= 1.1920929e-7f) {
                                    f32 x68 = rotation.m[2][1] - model4->mRotation.m[2][1];
                                    if (-1.1920929e-7f <= x68 && x68 <= 1.1920929e-7f) {
                                        f32 x69 = rotation.m[2][2] - model4->mRotation.m[2][2];
                                        if (-1.1920929e-7f <= x69 && x69 <= 1.1920929e-7f) {
                                            isSameRotation = 1;
                                            goto L102;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        isSameRotation = 0;
    L102:;
        if ((isSameRotation ^ 1) != 0) {
            s32 changedFlags = model4->mFlags | 8;
            model4->mFlags = changedFlags;
            if (bits(rotation.m[0][0]) == 0x3F800000 && rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
                model4->mRotation.m[0][0] = 1.0f;
                model4->mRotation.m[0][1] = 0.0f;
                model4->mRotation.m[0][2] = 0.0f;
                model4->mRotation.m[1][0] = 0.0f;
                model4->mRotation.m[1][1] = 1.0f;
                model4->mRotation.m[1][2] = 0.0f;
                model4->mRotation.m[2][0] = 0.0f;
                model4->mRotation.m[2][1] = 0.0f;
                model4->mRotation.m[2][2] = 1.0f;
                rotationFlags = changedFlags & ~4;
            } else {
                copyMatrix(&model4->mRotation, &rotation);
                rotationFlags = model4->mFlags | 4;
            }
            model4->mFlags = rotationFlags;
        }
        mCollisionBody->mModel->setPosition(&mPosition);
        CollisionModel* model5 = mCollisionBody->mModel;
        f32 x74 = param->mScale.x - model5->mScale.x;
        if (-1.1920929e-7f <= x74 && x74 <= 1.1920929e-7f) {
            f32 x75 = param->mScale.y - model5->mScale.y;
            if (-1.1920929e-7f <= x75 && x75 <= 1.1920929e-7f) {
                f32 x76 = param->mScale.z - model5->mScale.z;
                if (-1.1920929e-7f <= x76 && x76 <= 1.1920929e-7f) {
                    isSameScale = 1;
                    goto L163;
                }
            }
        }
        isSameScale = 0;
    L163:;
        if ((isSameScale ^ 1) != 0) {
            model5->mFlags |= 8;
            f32 x77 = param->mScale.x;
            f32 x78 = x77 - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x78 && x78 <= 1.1920929e-7f) {
                f32 x79 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x79 && x79 <= 1.1920929e-7f) {
                    f32 x80 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x80 && x80 <= 1.1920929e-7f) {
                        model5->mScale.x = sead::Vector3f::ones.x;
                        model5->mScale.y = flt((s32)data_007A9258);
                        model5->mScale.z = flt((s32)data_007A925C);
                        scaleFlags = model5->mFlags & ~2;
                        goto L19E;
                    }
                }
            }
            model5->mScale.x = x77;
            model5->mScale.y = param->mScale.y;
            model5->mScale.z = param->mScale.z;
            scaleFlags = model5->mFlags | 2;
        L19E:;
            model5->mFlags = scaleFlags;
        }
        ownerId = mId;
        mCollisionBody->setOwner(&ownerId);
        mCollisionBody->mRoom = (u16)mRoom;
        sCollisionMgr->addBody(mCollisionBody, 2);
        mCollisionBody->update();
        mFlags |= 2;
    }
}

MojCaveZoraSpring::~MojCaveZoraSpring()
{

}

void convertColor(sead::Color4u8* out, sead::Color4f* color)
{
    f32 r = color->r;
    f32 x = 0.0f;
    if (r > 1.0f) {
        r = 1.0f;
    } else if (r < x) {
        r = x;
    }
    f32 g = color->g;
    s32 red = (u8)toUInt(0.5f + r * 255.0f);
    if (g > 1.0f) {
        g = 1.0f;
    } else if (g < x) {
        g = x;
    }
    f32 b = color->b;
    f32 zero_ = x;
    s32 green = (u8)toUInt(0.5f + g * 255.0f);
    if (b > 1.0f) {
        x = 1.0f;
    } else if (!(b < x)) {
        x = b;
    }
    f32 a = color->a;
    s32 blue = (u8)toUInt(0.5f + x * 255.0f);
    if (a > 1.0f) {
        a = 1.0f;
    } else if (a < zero_) {
        a = zero_;
    }
    out->r = red;
    out->g = green;
    out->b = blue;
    out->a = toUInt(0.5f + a * 255.0f);
}
