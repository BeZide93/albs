#include "Actor/Object/MapFixed.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Object/TagDummy.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 data_0070C888;
extern s32 data_0070C88C;
extern u8 data_0070C890[];
extern u8 data_0070C898[];

void MapEffects::update(Actor* actor, ActorModel* model)
{
    s32 handle[3];
    sead::Vector3f localPosition;
    sead::Vector3f position;
    f32 x17;
    f32 x;
    f32 y;
    s32 m;
    f32 z;
    s32 isRunning;
    s32 timer;
    s32 isStillRunning;
    s32 emitterSet;
    if (mNum != 0) {
        bool isVisible = model->mIsVisible;
        if ((s32)(model->mFlags & 0x40000000) != 0) {
            x = model->mScale.x;
            y = model->mScale.y;
            z = model->mScale.z;
            f32 x2 = model->mMatrix.m[0][0] * x;
            f32 x3 = model->mMatrix.m[1][0] * x;
            f32 x4 = model->mMatrix.m[2][0] * x;
            f32 x5 = model->mMatrix.m[0][1] * y;
            m = bits(model->mMatrix.m[1][3]);
            f32 m2 = model->mMatrix.m[1][2];
            f32 m3 = model->mMatrix.m[2][2];
            f32 x6 = model->mMatrix.m[1][1] * y;
            s32 m4 = bits(model->mMatrix.m[2][3]);
            f32 x7 = model->mMatrix.m[2][1] * y;
            f32 x8 = model->mMatrix.m[0][2] * z;
            field<s32>(model, 0xBC) = bits(model->mMatrix.m[0][3]);
            field<s32>(model, 0xCC) = m;
            field<s32>(model, 0xDC) = m4;
            field<f32>(model, 0xB0) = x2;
            field<f32>(model, 0xC0) = x3;
            field<f32>(model, 0xD0) = x4;
            field<f32>(model, 0xB4) = x5;
            field<f32>(model, 0xC4) = x6;
            field<f32>(model, 0xD4) = x7;
            field<f32>(model, 0xB8) = x8;
            field<f32>(model, 0xC8) = m2 * z;
            field<f32>(model, 0xD8) = m3 * z;
            model->mFlags &= ~0x40000000;
        }
        field<s32>(handle, 0x8) = (s32)((u8*)model + 0xB0);
        s32 num = mNum;
        for (s32 i = 0; num > i; i++) {
            s32 effect = (u32)num <= (u32)i ? unk8 : unk8 + (i * 7 << 2);
            s32 event2 = field<s32>(effect, 0x0);
            if (!isVisible) {
                if (event2 == 0 || field<s32>(event2, 0x1C) != field<s32>(effect, 0x4)) goto LD2;
                emitterSet = field<s32>(event2, 0x20);
                if (emitterSet == 0 || field<s32>(event2, 0x24) != field<s32>(emitterSet, 0xC) || field<s32>(emitterSet, 0x4) <= 0) goto LCE;
            } else {
                if (event2 != 0 && field<s32>(event2, 0x1C) == field<s32>(effect, 0x4)) {
                    s32 eventFlags = field<s32>(event2, 0x3C);
                    if ((eventFlags & 4) != 0 || (eventFlags & 64) != 0) {
                        isRunning = 1;
                        goto L76;
                    }
                    s32 v6 = field<s32>(event2, 0x20);
                    if (v6 != 0 && field<s32>(event2, 0x24) == field<s32>(v6, 0xC)) {
                        if (field<s32>(v6, 0x4) <= 0) goto L7D;
                        goto L78;
                    }
                }
                isRunning = 0;
            L76:;
                if (isRunning == 0) goto L7D;
            L78:;
                timer = field<s32>(effect, 0x18) - 1;
                field<s32>(effect, 0x18) = timer;
                if (timer > 0) goto LD2;
            L7D:;
                s32 effectPosition = field<s32>((u32)mNum > (u32)i ? unk8 + (i * 7 << 2) : unk8, 0xC) + 64;
                f32 x9 = field<f32>(effectPosition, 0x4);
                f32 x10 = field<f32>(effectPosition, 0x8);
                localPosition.x = field<f32>(effectPosition, 0x0);
                localPosition.y = x9;
                localPosition.z = x10;
                transformPoint(&position, (sead::Matrix34f*)field<s32>(handle, 0x8), &localPosition);
                bool isInView = isSphereInView(sWorldRenderer, &position, 5.0f);
                event2 = field<s32>(effect, 0x0);
                if (isInView) {
                    if (event2 != 0 && field<s32>(event2, 0x1C) == field<s32>(effect, 0x4)) {
                        s32 v11 = field<s32>(event2, 0x3C);
                        if ((v11 & 4) != 0 || (v11 & 64) != 0) {
                            isStillRunning = 1;
                            goto LAA;
                        }
                        s32 v13 = field<s32>(event2, 0x20);
                        if (v13 != 0 && field<s32>(event2, 0x24) == field<s32>(v13, 0xC)) {
                            if (field<s32>(v13, 0x4) > 0) goto LD2;
                            goto LAC;
                        }
                    }
                    isStillRunning = 0;
                LAA:;
                    if (isStillRunning != 0) goto LD2;
                LAC:;
                    xlink::UserInstanceELink* user = actor->mEventPlayer.mEffects;
                    if (!user) {
                        field<s32>(handle, 0x0) = 0;
                        field<f32>(handle, 0x4) = x17;
                    } else {
                        xlink::UserInstanceELink::emit((xlink::HandleELink*)handle, user, (xlink::LocatorELink*)(effect + 8), user->mConditions[0], user->mConditions[1], user->mConditions[2]);
                    }
                    s32 v16 = field<s32>(handle, 0x0);
                    s32 v17 = field<s32>(handle, 0x4);
                    field<s32>(effect, 0x18) = 0x1E;
                    field<s32>(effect, 0x0) = v16;
                    field<s32>(effect, 0x4) = v17;
                    goto LD2;
                }
                if (event2 == 0 || field<s32>(event2, 0x1C) != field<s32>(effect, 0x4)) goto LD2;
                emitterSet = field<s32>(event2, 0x20);
                if (emitterSet == 0 || field<s32>(event2, 0x24) != field<s32>(emitterSet, 0xC) || field<s32>(emitterSet, 0x4) <= 0) goto LCE;
            }
            field<u8>(emitterSet, 0x280) = 1;
        LCE:;
            field<s32>(event2, 0x3C) = field<s32>(event2, 0x3C) & ~4 | 8;
        LD2:;
            num = mNum;
        }
    }
}

// Shows the meshes with "after" in their name and hides those with "before", or the other way round.
void MapEffects::switchMeshes(ActorModel* model, bool isAfter)
{
    s32 b40[2];
    s32 part[2];
    s32 k;
    s32 isBeforeMesh;
    s32 mesh;
    s32 isVisible;
    s32 i;
    s32 v9;
    s32 afterLength;
    s32 m;
    const char* after;
    s32 n;
    s32 isAfterMesh;
    const char* before;
    if ((data_0070C88C & 1) != 0) {
        if ((data_0070C888 & 1) != 0) goto L26;
    } else if (__cxa_guard_acquire((s32*)&data_0070C88C) == 0) {
        if ((data_0070C888 & 1) != 0) goto L26;
    } else {
        new ((void*)data_0070C890) sead::SafeString("before");
        if ((data_0070C888 & 1) != 0) goto L26;
    }
    if (__cxa_guard_acquire((s32*)&data_0070C888) != 0) new ((void*)data_0070C898) sead::SafeString("after");
L26:;
    s32 meshNum = model->mDrawables.mPtrNum;
    for (i = 0; i < meshNum; i++) {
        const char* meshName_ = model->getMeshName(i);
        field<s32>(b40, 0x4) = (s32)meshName_;
        s32 nameLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(meshName_))->calcLength();
        s32 beforeLength = ((sead::SafeString*)data_0070C890)->calcLength();
        s32 j = 0;
        if (nameLength - beforeLength >= 0) {
            for (;;) {
                new (((sead::SafeString*)part)) sead::SafeString((const char*)(field<s32>(b40, 0x4) + j));
                s32 v5 = beforeLength;
                ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)part));
                const char* p2 = ((sead::SafeString*)part)->cstr();
                before = ((sead::SafeString*)data_0070C890)->cstr();
                if (p2 != before) {
                    if (v5 > 0x40000) {
                        v5 = 0x40000;
                        k = 0;
                    } else {
                        k = 0;
                        if (v5 <= 0) goto L81;
                    }
                    const char* stringTop = ((sead::SafeString*)part)->mStringTop;
                    for (;;) {
                        s32 stringTop2 = (s8)stringTop[k];
                        if (stringTop2 == 0 && before[k] == 0) goto L81;
                        if (stringTop2 == 0) break;
                        s32 p32 = (s8)before[k];
                        if (p32 == 0 || stringTop2 != p32) break;
                        k++;
                        if (k >= v5) goto L81;
                    }
                    isBeforeMesh = 0;
                    goto L84;
                }
            L81:;
                isBeforeMesh = 1;
            L84:;
                if (isBeforeMesh != 0) break;
                j++;
                if (nameLength - beforeLength < j) goto L96;
            }
            if (j != -1) {
                mesh = i;
                isVisible = isAfter ^ 1;
                goto L8C;
            }
        }
    L96:;
        v9 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(meshName_))->calcLength();
        afterLength = ((sead::SafeString*)data_0070C898)->calcLength();
        m = 0;
        if (v9 - afterLength < 0) goto L8D;
        for (;;) {
            new (((sead::SafeString*)part)) sead::SafeString((const char*)(field<s32>(b40, 0x4) + m));
            s32 v11 = afterLength;
            ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)part));
            const char* p4 = ((sead::SafeString*)part)->cstr();
            after = ((sead::SafeString*)data_0070C898)->cstr();
            if (p4 != after) {
                if (v11 > 0x40000) {
                    v11 = 0x40000;
                    n = 0;
                } else {
                    n = 0;
                    if (v11 <= 0) goto LE6;
                }
                const char* stringTop3 = ((sead::SafeString*)part)->mStringTop;
                for (;;) {
                    s32 stringTop32 = (s8)stringTop3[n];
                    if (stringTop32 == 0 && after[n] == 0) goto LE6;
                    if (stringTop32 == 0) break;
                    s32 p52 = (s8)after[n];
                    if (p52 == 0 || stringTop32 != p52) break;
                    n++;
                    if (n >= v11) goto LE6;
                }
                isAfterMesh = 0;
                goto LF3;
            }
        LE6:;
            isAfterMesh = 1;
        LF3:;
            if (isAfterMesh != 0) break;
            m++;
            if (v9 - afterLength < m) goto L8D;
        }
        if (m == -1) goto L8D;
        isVisible = isAfter;
        mesh = i;
    L8C:;
        model->setMeshVisible(isVisible, mesh);
    L8D:;
    }
}

void MapFixed::createEventPlayer()
{
    Actor::createEventPlayer();
    mEffects.create(this, *mModelName);
}

void MapFixed::postCalc(s32 result)
{
    if (isFlagOn(0)) {
        CollisionBody* body = mBody;
        bool isActive = isRoomActive();
        if (isActive) isActive = true;
        body->mIsEnabled = isActive;
        mModel->setVisible(true);
        mModel->updateMatrix();
    }
    if (isFlagOn(1)) {
        mBody->mIsEnabled = false;
        mModel->setVisible(false);
        mModel->updateMatrix();
        mIsDead = true;
    }
    if (mFlagNums[0] != 0 && mFlagNums[1] != 0) {
        CollisionBody* body2 = mBody;
        body2->mIsEnabled = isRoomActive();
    }
    if (mWaitsForTag) {
        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mLinks[0], 0);
        if (actorBase) {
            TagDummy* tagDummy = sead::DynamicCast<TagDummy>(actorBase);
            if (tagDummy) {
                if (tagDummy->mFlagNums[0] != 0) {
                    bool isAfter = tagDummy->isFlagOn(0);
                    mEffects.switchMeshes(mModel, isAfter);
                }
                mWaitsForTag = false;
            }
        }
    }
    mEffects.update(this, mModel);
    Actor::postCalc(result);
}

void MapFixed::calc()
{
    Animator* animator = mAnimator;
    if (animator) {
        animator->update();
        mAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
}
