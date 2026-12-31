#include "Actor/Object/MapLoruleCastle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapDungeonParts.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/S_0070BC24_DC.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/SweepQuery.hpp"
#include "Field/Course.hpp"
#include "Field/FieldAreaInfo2.hpp"
#include "Field/MapAnim.hpp"
#include "Field/MapField.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Library/CameraActivate.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s8 data_0069E05C[];
extern s8 data_0069E05E[];
extern s8 data_0069E061[];

FieldAreaInfo* findFieldAreaInfo(const sead::SafeString& name)
{
    s32 rest[3];
    s32 k;
    s32 isEqual;
    s32 i = 0;
    if (sFieldAreaInfoNum > 0) {
        for (;;) {
            s32 sFieldAreaInfoNum2 = sFieldAreaInfoNum;
            FieldAreaInfo* sFieldAreaInfos2 = sFieldAreaInfos;
            if ((u32)sFieldAreaInfoNum2 > (u32)i) sFieldAreaInfos2 = &sFieldAreaInfos2[i];
            if (*sFieldAreaInfos2->mName.mStringTop != 0) {
                FieldAreaInfo* sFieldAreaInfos3 = sFieldAreaInfos;
                if ((u32)sFieldAreaInfoNum2 > (u32)i) sFieldAreaInfos3 = &sFieldAreaInfos3[i];
                sead::SafeString* safeString = &sFieldAreaInfos3->mName;
                s32 length = name.calcLength();
                s32 nameLength = safeString->calcLength();
                s32 j = 0;
                if (length - nameLength >= 0) {
                    for (;;) {
                        new (((sead::SafeString*)rest)) sead::SafeString(&name.mStringTop[j]);
                        s32 maxLength = nameLength;
                        ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)rest));
                        const char* restTop = ((sead::SafeString*)rest)->cstr();
                        const char* nameTop = safeString->cstr();
                        if (restTop != nameTop) {
                            if (maxLength > 0x40000) {
                                maxLength = 0x40000;
                                k = 0;
                            } else {
                                k = 0;
                                if (maxLength <= 0) goto L6A;
                            }
                            const char* stringTop = ((sead::SafeString*)rest)->mStringTop;
                            for (;;) {
                                s32 stringTop2 = (s8)stringTop[k];
                                if (stringTop2 == 0 && nameTop[k] == 0) goto L6A;
                                if (stringTop2 == 0) break;
                                s32 p22 = (s8)nameTop[k];
                                if (p22 == 0 || stringTop2 != p22) break;
                                k++;
                                if (k >= maxLength) goto L6A;
                            }
                            isEqual = 0;
                            goto L6D;
                        }
                    L6A:;
                        isEqual = 1;
                    L6D:;
                        if (isEqual != 0) break;
                        j++;
                        if (length - nameLength < j) goto L7D;
                    }
                    if (j != -1) break;
                }
            }
        L7D:;
            i++;
            if (sFieldAreaInfoNum <= i) return NULL;
        }
        FieldAreaInfo* sFieldAreaInfos4 = sFieldAreaInfos;
        if ((u32)sFieldAreaInfoNum > (u32)i) sFieldAreaInfos4 = &sFieldAreaInfos4[i];
        return sFieldAreaInfos4;
    }
    return NULL;
}

void MapLoruleCastle::enterWait()
{
    s32 color[1];
    u32* constantColor = mModel->getConstantColor(mSkyMaterial, 0);
    field<s32>(color, 0x0) = *constantColor;
    field<u8>(color, 0x3) = 0xFF;
    mModel->setConstantColor(mSkyMaterial, 0, (u32*)color);
}

void MapLoruleCastle::executeChangeSky()
{
    s32 color[1];
    s32 frame = mFrame;
    if (frame >= mFrameNum) {
        mStateMachine.change(cState_Hold);
        return;
    }
    f32 rate = mRate;
    mFrame = frame + 1;
    u32* constantColor = mModel->getConstantColor(mSkyMaterial, 0);
    field<s32>(color, 0x0) = *constantColor;
    field<u8>(color, 0x3) = toUInt((1.0f - rate * (f32)frame) * 255.0f);
    mModel->setConstantColor(mSkyMaterial, 0, (u32*)color);
}

void MapLoruleCastle::enterChangeSky()
{
    mFrame = 0;
    mRate = 1.0f / (f32)mFrameNum;
}

void MapLoruleCastle::executeHold()
{

}

void MapLoruleCastle::executeWait()
{

}

MapLoruleCastle::MapLoruleCastle(ActorParam* param)
    : MapField(param)
{
    s32 b30[3];
    mSkyMaterial = 0;
    mFrameNum = 1;
    mFrame = 0;
    mRate = 1.0f;
    field<s32>(b30, 0x8) = (s32)&mStateMachine;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MapLoruleCastle::enterWait, &MapLoruleCastle::executeWait, NULL);
    mStateMachine.registerState(cState_ChangeSky, "cState_ChangeSky", &MapLoruleCastle::enterChangeSky, &MapLoruleCastle::executeChangeSky, NULL);
    mStateMachine.registerState(cState_Hold, "cState_Hold", &MapLoruleCastle::enterHold, &MapLoruleCastle::executeHold, NULL);
    mFlags |= 2;
    s32 skyMaterial = mModel->findMaterial("m_Demo_u_Castle_vr");
    mSkyMaterial = skyMaterial;
    mModel->setMaterialFlag400(1, skyMaterial);
    ((StateMachine<MapLoruleCastle>*)field<s32>(b30, 0x8))->change(cState_Wait);
}

MapLoruleCastle::~MapLoruleCastle()
{

}

void MapMgr::setFieldArea(FieldAreaInfo* area)
{
    mPreviousFieldArea = mFieldArea;
    mFieldArea = area;
    if (sStageMgr->mPreloadNum == 0) mPreviousFieldArea = NULL;
}

// Shows the meshes called slit_on or those called slit_off, depending on whether cracks in walls are open.
void switchSlitMeshes(ActorModel* model)
{
    s32 b38[4];
    s32 v;
    s32 v2;
    s32 i = 0;
    s32 ptrNum = model->mDrawables.mPtrNum;
    field<s32>(b38, 0x8) = sIsSlitOn;
    if (ptrNum > 0) {
    LF:;
        for (;;) {
            const char* meshName = model->getMeshName(i);
            s32 j = 0;
            field<s32>(b38, 0x4) = (s32)meshName;
            for (;;) {
                v = field<s32>(b38, 0x4);
                v2 = (s32)(j < 0 || ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(meshName))->calcLength() < j ? (void*)data_006C57E0 : (void*)(v + j));
                if (field<u8>(v2, 0x0) != 0) {
                    s32 v3 = field<s32>(b38, 0x4);
                    s32 v4 = (s32)(j < 0 || ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(meshName))->calcLength() < j ? (void*)data_006C57E0 : (void*)(v3 + j));
                    if (field<s8>(v4, 0x0) == data_0069E061[j]) {
                        j++;
                        if (j < 5) continue;
                        break;
                    }
                }
            LC0:;
                i++;
                if (i < ptrNum) goto LF;
                return;
            }
            s32 k = 0;
            for (;;) {
                s32 v5 = field<s32>(b38, 0x4);
                s32 v6 = (s32)(k + 5 < 0 || ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(meshName))->calcLength() < k + 5 ? (void*)data_006C57E0 : (void*)(v5 + k + 5));
                if (field<u8>(v6, 0x0) == 0) break;
                s32 v7 = field<s32>(b38, 0x4);
                s32 v8 = (s32)(k + 5 < 0 || ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(meshName))->calcLength() < k + 5 ? (void*)data_006C57E0 : (void*)(v7 + k + 5));
                if (field<s8>(v8, 0x0) != data_0069E05C[k]) break;
                k++;
                if (k >= 2) {
                    model->setMeshVisible(field<s32>(b38, 0x8), i);
                    goto LC0;
                }
            }
            for (s32 m = 0; m < 3; m++) {
                s32 v9 = field<s32>(b38, 0x4);
                s32 v10 = (s32)(m + 5 < 0 || ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(meshName))->calcLength() < m + 5 ? (void*)data_006C57E0 : (void*)(v9 + m + 5));
                if (field<u8>(v10, 0x0) == 0) goto LC0;
                s32 v11 = field<s32>(b38, 0x4);
                s32 v12 = (s32)(m + 5 < 0 || ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(meshName))->calcLength() < m + 5 ? (void*)data_006C57E0 : (void*)(v11 + m + 5));
                if (field<s8>(v12, 0x0) != data_0069E05E[m]) goto LC0;
            }
            model->setMeshVisible(field<s32>(b38, 0x8) ^ 1, i);
            goto LC0;
        }
    }
}

MapField::MapField(ActorParam* param)
    : Actor(param)
{
    s32 b1c8[101];
    f32 x;
    s32 j;
    s32 v19;
    s32 v20;
    ActorBase* p62;
    s32 v78;
    f32 x135;
    s32 v79;
    s32 v81;
    CollisionModel* model2;
    f32 x148;
    s32 v82;
    s32 v83;
    mEffects.mNum = 0;
    mEffects.mNumMax = 0xA;
    mEffects.unk8 = 0;
    if ((s32)((u8*)this + 0x418) != 0) mEffects.unk8 = (s32)((u8*)this + 0x418);
    __aeabi_vec_ctor_nocookie_nodtor((u8*)this + 0x418, (void*)&constructMapEffect, 0x1C, 0xA);
    field<s32>(b1c8, 0x174) = (s32)&mModel;
    mModel = NULL;
    field<s32>(b1c8, 0x170) = (s32)&mBody;
    mBody = NULL;
    field<s32>(b1c8, 0x130) = (s32)&mAnimators;
    mAnimators.mPtrNum = 0;
    mAnimators.mPtrNumMax = 0;
    mAnimators.mPtrs = NULL;
    field<s32>(b1c8, 0x98) = (s32)&mMapAnims;
    mMapAnims.mPtrNum = 0;
    mMapAnims.mPtrNumMax = 0;
    mMapAnims.mPtrs = NULL;
    mMaterialHeap.mHeap = NULL;
    unk554.mHeap = NULL;
    unk558.mHeap = NULL;
    mCommandHeap.mHeap = NULL;
    mAreaInfo = NULL;
    mIsLow = false;
    field<u8>(this, 0x565) = 1;
    mIsVisibilitySet = false;
    field<u8>(this, 0x567) = 0;
    mMaterialHeap.create(false);
    unk554.create(false);
    unk558.create(false);
    mCommandHeap.create(false);
    new ((void*)((s32)b1c8 + 0xE4)) sead::FormatFixedSafeString<64>("MapActor/%s.bch", param->mModelName->cstr());
    new ((void*)((s32)b1c8 + 0x24)) sead::FormatFixedSafeString<64>("MapActor/%s.kcl", param->mModelName->cstr());
    sead::SafeString* modelName = param->mModelName;
    field<s32>(b1c8, 0xA8) = (s32)modelName;
    s32 v12 = modelName->calcLength();
    s32 v13 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("low"))->calcLength();
    s32 i = 0;
    field<s32>(b1c8, 0x9C) = v12 - v13;
    if (v12 - v13 >= 0) {
        for (;;) {
            s32 v14 = v13;
            new ((void*)((s32)b1c8 + 0x78)) sead::SafeString((const char*)(field<s32>(field<s32>(b1c8, 0xA8), 0x4) + i));
            ((void (*)(s32))data_006F5990)((s32)b1c8 + 0x78);
            const char* p4 = ((sead::SafeString*)((s32)b1c8 + 0x78))->cstr();
            const char* p5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("low"))->cstr();
            if (p4 != p5) {
                if (v14 > 0x40000) {
                    v14 = 0x40000;
                    j = 0;
                } else {
                    j = 0;
                    if (v14 <= 0) goto LB4;
                }
                s32 v17 = field<s32>(b1c8, 0x7C);
                for (;;) {
                    s8 v18 = field<s8>(v17, j);
                    if (v18 == 0 && p5[j] == 0) goto LB4;
                    if (v18 == 0) break;
                    s32 p52 = (s8)p5[j];
                    if (p52 == 0 || v18 != p52) break;
                    j++;
                    if (j >= v14) goto LB4;
                }
                v19 = 0;
                goto LB7;
            }
        LB4:;
            v19 = 1;
        LB7:;
            if (v19 != 0) break;
            i++;
            if (field<s32>(b1c8, 0x9C) < i) goto LC1;
        }
        if (i != -1) {
            v20 = 1;
            goto LC2;
        }
    }
LC1:;
    v20 = 0;
LC2:;
    mIsLow = v20;
    field<s32>(b1c8, 0x180) = (s32)&mEffects.unkF4;
    if (v20 != 0) {
        if (sSceneMgr->mSceneKind == cSceneKind_Staffroll) {
            mIsDead = true;
            return;
        }
        ActorMgr* sActorMgr2 = sActorMgr;
        field<s32>(b1c8, 0x74) = (s32)sActorMgr2;
        ActorBase** p6 = ((ActorMgr*)field<s32>(b1c8, 0x74))->findNextActor(cActorId_MapField, sActorMgr2->mTable.mActors);
        s32 v22 = field<s32>(field<s32>(b1c8, 0x74), 0x3DBC8);
        if ((u32)(s32)p6 != (u32)v22) {
            for (;;) {
                p62 = *p6;
                if (p62 && !p62->mIsDead && field<u8>(p62, 0x564) != 0) {
                    sead::SafeString* modelName2 = p62->mModelName;
                    field<s32>(b1c8, 0x94) = (s32)param->mModelName;
                    modelName2->assureTermination();
                    const char* p7 = modelName2->cstr();
                    s32 v25 = field<s32>(b1c8, 0x94);
                    const char* p8 = p7;
                    field<s32>(b1c8, 0x70) = v25;
                    ((void (*)(s32))field<s32>(field<s32>(v25, 0x0), 0x8))(field<s32>(b1c8, 0x70));
                    s32 v28 = field<s32>(field<s32>(b1c8, 0x70), 0x4);
                    if ((u32)(s32)p8 == (u32)v28) break;
                    const char* stringTop = modelName2->mStringTop;
                    for (s32 k = 0; k <= 0x40000; k++) {
                        s32 stringTop2 = (s8)stringTop[k];
                        if (stringTop2 != field<s8>(v28, k)) break;
                        if (stringTop2 == 0) goto L173;
                    }
                }
                ActorBase** p9 = ((ActorMgr*)field<s32>(b1c8, 0x74))->findNextActor(cActorId_MapField, &p6[1]);
                p6 = p9;
                if ((u32)(s32)p9 == (u32)v22) goto L116;
            }
        L173:;
            p62->mIsDead = true;
        }
    }
L116:;
    ModelResource* modelResource = sModelResourceMgr->find(*(sead::SafeString*)((s32)b1c8 + 0xE4), -1);
    ModelResource* ptrNum = (ModelResource*)modelResource->mModels.mPtrNum;
    ModelResource* modelResource2 = ptrNum;
    if (modelResource2) ptrNum = *modelResource->mModels.ptrs();
    new ((void*)((s32)b1c8 + 0x134)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(b1c8, 0x13C) = (s32)data_006F5988;
    if (!modelResource2) ptrNum = NULL;
    field<s32>(b1c8, 0x144) = (s32)ptrNum;
    field<s32>(b1c8, 0x140) = (s32)data_006C57E0;
    field<u8>(b1c8, 0x150) = 0;
    field<u8>(b1c8, 0x16C) = 1;
    field<u8>(b1c8, 0x151) = 0;
    field<s32>(b1c8, 0x168) = 0;
    field<s32>(b1c8, 0x148) = 0;
    field<s32>(b1c8, 0x164) = 0;
    field<s32>(b1c8, 0x158) = 0;
    field<s32>(b1c8, 0x154) = 0;
    field<s32>(b1c8, 0x160) = 0;
    field<s32>(b1c8, 0x15C) = 0;
    field<u8>(b1c8, 0x16D) = 0xC4;
    field<s32>(b1c8, 0x14C) = 1;
    field<s32>(b1c8, 0x154) = (s32)mMaterialHeap.mHeap;
    field<s32>(b1c8, 0x158) = (s32)mCommandHeap.mHeap;
    field<s32>(b1c8, 0x15C) = (s32)unk554.mHeap;
    field<s32>(b1c8, 0x160) = (s32)unk558.mHeap;
    ActorModel* actorModel = createActorModel((ModelCreateArg*)((s32)b1c8 + 0x134));
    mModel = actorModel;
    actorModel->mFlags |= 0x90000;
    mEventPlayer.mModel = mModel;
    ModelResource* sharedResource = sMapMgr->mSharedResource;
    if (sharedResource) {
        s32 ptrNum2 = sharedResource->mAnims.mPtrNum;
        if (ptrNum2 > 0) {
            sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)field<s32>(b1c8, 0x98), ptrNum2, NULL, 4);
            s32 m = 0;
            do {
                void* p11 = (u32)sharedResource->mAnims.mPtrNum > (u32)m ? sharedResource->mAnims.mPtrs[m] : NULL;
                if (field<u8>(field<s32>(p11, 0x0), 0x5) == 1 && ((AnimData*)p11)->bind(mModel)) {
                    MapAnim* mapAnim = sMapMgr->addAnim((AnimData*)p11);
                    s32 v34 = field<s32>(b1c8, 0x98);
                    s32 v35 = field<s32>(v34, 0x0);
                    if (field<s32>(v34, 0x4) > v35) {
                        field<s32>(field<s32>(v34, 0x8), v35 * 4) = (s32)mapAnim;
                        field<s32>(v34, 0x0)++;
                    }
                }
                m++;
            } while (m < ptrNum2);
        }
    }
    s32 ptrNum3 = modelResource->mAnims.mPtrNum;
    if (ptrNum3 > 0) {
        sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)field<s32>(b1c8, 0x130), ptrNum3, NULL, 4);
        s32 n = 0;
        s32 v37 = n;
        do {
            void* p13 = (u32)modelResource->mAnims.mPtrNum > (u32)n ? modelResource->mAnims.mPtrs[n] : NULL;
            if (field<u8>(field<s32>(p13, 0x0), 0x5) == 1 && ((AnimData*)p13)->bind(mModel)) {
                Animator* p14 = new Animator(1, *param->mModelName, 1);
                void* p15 = p14;
                (p14)->setResource(0, (AnimData*)p13);
                ((Animator*)p15)->createBuffers(-1, -1, mModel);
                s32 v42 = field<s32>(b1c8, 0x84);
                field<s32>(b1c8, 0x90) = (s32)b1c8 + 0x94;
                field<s32>(b1c8, 0x8C) = 3;
                field<s32>(b1c8, 0x84) = v42 | 0xFF;
                field<s32>(b1c8, 0x88) = v37;
                field<s32>(b1c8, 0xDC) = 0xA;
                field<u8>(b1c8, 0xE0) = v37;
                f32 x75 = field<f32>(b1c8, 0x84);
                field<s32>(b1c8, 0x88) = 1;
                field<s32>(b1c8, 0x94) = v37;
                field<f32>(b1c8, 0xA8) = x75;
                field<f32>(b1c8, 0x98) = 0.0f;
                field<f32>(b1c8, 0x9C) = 1.0f;
                field<f32>(b1c8, 0xA0) = -1.0f;
                field<f32>(b1c8, 0xA4) = 1.0f;
                ((Animator*)p15)->play((AnimRequest*)((s32)b1c8 + 0x88));
                s32 v45 = field<s32>(b1c8, 0x130);
                s32 v46 = field<s32>(v45, 0x0);
                if (v46 < field<s32>(v45, 0x4)) {
                    field<s32>(field<s32>(v45, 0x8), v46 * 4) = (s32)p15;
                    field<s32>(v45, 0x0)++;
                }
            }
            n++;
        } while (n < ptrNum3);
    }
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_FieldLight || course == cCourse_FieldDark || course == cCourse_E3Field) {
        FieldAreaInfo* fieldAreaInfo = findFieldAreaInfo(*param->mModelName);
        mAreaInfo = fieldAreaInfo;
        if (fieldAreaInfo && field<u8>(field<s32>(b1c8, 0x180), 0x64) == 0) sMapMgr->setFieldArea(fieldAreaInfo);
    }
    if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight) switchSlitMeshes(mModel);
    if (mFlagNums[0] != 0) {
        bool v52 = isFlagOn(0);
        mEffects.switchMeshes(mModel, v52);
    }
    ActorModel* model = mModel;
    model->setPriority(0x24);
    makeRotationXYZ((sead::Matrix33f*)b1c8, param->mAngleX, param->mAngleY, param->mAngleZ);
    s32 v60 = field<s32>(field<s32>(b1c8, 0x174), 0x0);
    field<s32>(v60, 0x164) |= 0x40000000;
    makeMatrix((sead::Matrix34f*)(v60 + 128), (sead::Matrix33f*)b1c8, &param->mPosition);
    s32 v62 = field<s32>(field<s32>(b1c8, 0x174), 0x0);
    field<s32>(v62, 0x164) |= 0x40000000;
    field<s32>(v62, 0x74) = bits(param->mScale.x);
    field<s32>(v62, 0x78) = bits(param->mScale.y);
    field<s32>(v62, 0x7C) = bits(param->mScale.z);
    ((ActorModel*)field<s32>(field<s32>(b1c8, 0x174), 0x0))->updateMatrix();
    s32 v65 = field<s32>(b1c8, 0x130);
    bool isVisible = mModel->mIsVisible;
    for (s32 v66 = 0; mAnimators.mPtrNum > v66; v66++) {
        Animator* animator7 = (u32)field<s32>(v65, 0x0) > (u32)v66 ? (Animator*)field<s32>(field<s32>(v65, 0x8), v66 * 4) : NULL;
        animator7->update();
        if (isVisible) animator7->apply(mModel, 0);
    }
    if (isVisible) {
        for (s32 v71 = 0; mMapAnims.mPtrNum > v71; v71++) {
            ((u32)mMapAnims.mPtrNum > (u32)v71 ? (MapAnim*)mMapAnims.mPtrs[v71] : NULL)->apply(mModel);
        }
    }
    sead::FileDevice* fileDevice = sGameResourceMgr->findWorldFileDevice(*(sead::SafeString*)((s32)b1c8 + 0x24), 4);
    if (fileDevice) {
        CollisionBody* p16 = new CollisionBody();
        mBody = p16;
        if (param->mAngleX == 0 && param->mAngleY == 0 && param->mAngleZ == 0) {
            f32 x128 = param->mScale.x - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x128 && 1.1920929e-7f >= x128) {
                f32 x129 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x129 && 1.1920929e-7f >= x129) {
                    f32 x130 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x130 && 1.1920929e-7f >= x130) {
                        (p16)->loadKcl(*(sead::SafeString*)((s32)b1c8 + 0x24));
                        goto L372;
                    }
                }
            }
        }
        (p16)->loadModel(*(sead::SafeString*)((s32)b1c8 + 0x24));
        v78 = field<s32>(field<s32>(field<s32>(b1c8, 0x170), 0x0), 0x14);
        x135 = field<f32>(b1c8, 0x0) - field<f32>(v78, 0x18);
        if (-1.1920929e-7f <= x135 && x135 <= 1.1920929e-7f) {
            f32 x136 = field<f32>(b1c8, 0x4) - field<f32>(v78, 0x1C);
            if (-1.1920929e-7f <= x136 && x136 <= 1.1920929e-7f) {
                f32 x137 = field<f32>(b1c8, 0x8) - field<f32>(v78, 0x20);
                if (-1.1920929e-7f <= x137 && x137 <= 1.1920929e-7f) {
                    f32 x138 = field<f32>(b1c8, 0xC) - field<f32>(v78, 0x24);
                    if (-1.1920929e-7f <= x138 && x138 <= 1.1920929e-7f) {
                        f32 x139 = field<f32>(b1c8, 0x10) - field<f32>(v78, 0x28);
                        if (-1.1920929e-7f <= x139 && x139 <= 1.1920929e-7f) {
                            f32 x140 = field<f32>(b1c8, 0x14) - field<f32>(v78, 0x2C);
                            if (-1.1920929e-7f <= x140 && x140 <= 1.1920929e-7f) {
                                f32 x141 = field<f32>(b1c8, 0x18) - field<f32>(v78, 0x30);
                                if (-1.1920929e-7f <= x141 && x141 <= 1.1920929e-7f) {
                                    f32 x142 = field<f32>(b1c8, 0x1C) - field<f32>(v78, 0x34);
                                    if (-1.1920929e-7f <= x142 && x142 <= 1.1920929e-7f) {
                                        f32 x143 = field<f32>(b1c8, 0x20) - field<f32>(v78, 0x38);
                                        if (-1.1920929e-7f <= x143 && x143 <= 1.1920929e-7f) {
                                            v79 = 1;
                                            goto L2F2;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        v79 = 0;
    L2F2:;
        if ((v79 ^ 1) != 0) {
            s32 v80 = field<u8>(v78, 0xA8) | 8;
            field<u8>(v78, 0xA8) = v80;
            if (field<s32>(b1c8, 0x0) == 0x3F800000 && field<f32>(b1c8, 0x4) == 0.0f && field<f32>(b1c8, 0x8) == 0.0f && field<f32>(b1c8, 0xC) == 0.0f && field<s32>(b1c8, 0x10) == 0x3F800000 && field<f32>(b1c8, 0x14) == 0.0f && field<f32>(b1c8, 0x18) == 0.0f && field<f32>(b1c8, 0x1C) == 0.0f && field<s32>(b1c8, 0x20) == 0x3F800000) {
                field<f32>(v78, 0x18) = 1.0f;
                field<f32>(v78, 0x1C) = 0.0f;
                field<f32>(v78, 0x20) = 0.0f;
                field<f32>(v78, 0x24) = 0.0f;
                field<f32>(v78, 0x28) = 1.0f;
                field<f32>(v78, 0x2C) = 0.0f;
                field<f32>(v78, 0x30) = 0.0f;
                field<f32>(v78, 0x34) = 0.0f;
                field<f32>(v78, 0x38) = 1.0f;
                v81 = v80 & ~4;
            } else {
                copyMatrix((sead::Matrix33f*)(v78 + 0x18), (sead::Matrix33f*)b1c8);
                v81 = field<u8>(v78, 0xA8) | 4;
            }
            field<u8>(v78, 0xA8) = v81;
        }
        model2 = mBody->mModel;
        x148 = param->mScale.x - model2->mScale.x;
        if (-1.1920929e-7f <= x148 && x148 <= 1.1920929e-7f) {
            f32 x149 = param->mScale.y - model2->mScale.y;
            if (-1.1920929e-7f <= x149 && x149 <= 1.1920929e-7f) {
                f32 x150 = param->mScale.z - model2->mScale.z;
                if (-1.1920929e-7f <= x150 && x150 <= 1.1920929e-7f) {
                    v82 = 1;
                    goto L337;
                }
            }
        }
        v82 = 0;
    L337:;
        if ((v82 ^ 1) != 0) {
            model2->mFlags |= 8;
            f32 x151 = param->mScale.x;
            f32 x152 = x151 - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x152 && x152 <= 1.1920929e-7f) {
                f32 x153 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x153 && x153 <= 1.1920929e-7f) {
                    f32 x154 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x154 && x154 <= 1.1920929e-7f) {
                        model2->mScale.x = sead::Vector3f::ones.x;
                        model2->mScale.y = flt((s32)data_007A9258);
                        model2->mScale.z = flt((s32)data_007A925C);
                        v83 = model2->mFlags & ~2;
                        goto L371;
                    }
                }
            }
            model2->mScale.x = x151;
            model2->mScale.y = param->mScale.y;
            model2->mScale.z = param->mScale.z;
            v83 = model2->mFlags | 2;
        L371:;
            model2->mFlags = v83;
        }
    L372:;
        mBody->mRoom = (u16)mRoom;
        field<s32>(b1c8, 0x7C) = mId;
        ((CollisionBody*)field<s32>(field<s32>(b1c8, 0x170), 0x0))->setOwner((s32*)((s32)b1c8 + 0x7C));
        ((CollisionBody*)field<s32>(field<s32>(b1c8, 0x170), 0x0))->setKclPosition(&mPosition);
        ((CollisionBody*)field<s32>(field<s32>(b1c8, 0x170), 0x0))->update();
        sCollisionMgr->addBody((CollisionBody*)field<s32>(field<s32>(b1c8, 0x170), 0x0), 0);
    }
}

void MapLoruleCastle::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    ActorBase::calc();
}
