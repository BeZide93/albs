#include "Field/MapFieldParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/FieldAreaInfo2.hpp"
#include "Field/MapAnim.hpp"
#include "Field/MapField.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void MapField::updateAllLowVisibilities()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** actorPtr = sActorMgr2->findNextActor(cActorId_MapField, sActorMgr2->mTable.mActors);
        while (sActorMgr2->mTable.mEnd != actorPtr) {
            ActorBase* actor = *actorPtr;
            if (actor) ((MapField*)actor)->updateLowVisibility();
            actorPtr = sActorMgr2->findNextActor(cActorId_MapField, &actorPtr[1]);
        }
    }
}

void MapField::onRoomLeave(s32 kind, s32 roomParity)
{
    bool isDead = mIsDead;
    ActorBase::onRoomLeave(kind, roomParity);
    if (mIsDead && !isDead) {
        FieldAreaInfo* areaInfo = mAreaInfo;
        if (areaInfo && !mIsLow) {
            FieldAreaInfo** p = &sMapMgr->mPreviousFieldArea;
            if (*p == areaInfo) {
                *p = NULL;
                MapField::updateAllLowVisibilities();
            }
        }
    }
}

void MapField::postCalc(s32 result)
{
    if (!mIsVisibilitySet && mIsLow) {
        FieldAreaInfo* areaInfo = mAreaInfo;
        if (areaInfo) {
            bool v = sMapMgr->isOtherFieldArea(areaInfo);
            mModel->setVisible(v);
        }
    }
    bool isVisible = mModel->mIsVisible;
    for (s32 i = 0; mAnimators.mPtrNum > i; i++) {
        void* p = (u32)mAnimators.mPtrNum > (u32)i ? mAnimators.mPtrs[i] : NULL;
        ((Animator*)p)->update();
        if (isVisible) ((Animator*)p)->apply(mModel, 0);
    }
    if (isVisible) {
        for (s32 j = 0; mMapAnims.mPtrNum > j; j++) {
            ((u32)mMapAnims.mPtrNum > (u32)j ? (MapAnim*)mMapAnims.mPtrs[j] : NULL)->apply(mModel);
        }
    }
    mEffects.update(this, mModel);
    Actor::postCalc(result);
}

// The low-detail map is shown only while neither the current nor the previous area is this one.
void MapField::updateLowVisibility()
{
    if (mIsLow) {
        FieldAreaInfo* areaInfo = mAreaInfo;
        if (areaInfo) {
            bool isElsewhere = sMapMgr->isOtherFieldArea(areaInfo);
            mModel->setVisible(isElsewhere);
        }
    }
}

void MapField::createEventPlayer()
{
    if (!mIsLow) {
        Actor::createEventPlayer();
        sead::FixedSafeString<64> effectName(*mModelName);
        if (!sEventMgr->isFlagOn(0xD2)) {
            StageMgr* sStageMgr2 = sStageMgr;
            s32 stage = sStageMgr2->mLocation.mStage;
            if ((s8)field<s32>(sStageMgr2, 0x18) == 0 && stage == 0xF) {
                const char* stringTop = effectName.mStringTop;
                s32 nameLength = effectName.calcLength();
                s32 v5 = nameLength;
                if (v5 < 0) v5 = 0;
                s32 suffixLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_asa"))->calcLength();
                s32 restSize = effectName.mBufferSize - v5;
                if (restSize <= suffixLength) suffixLength = restSize - 1;
                if (suffixLength > 0) {
                    memcpy((void*)&stringTop[v5], (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_asa"))->cstr(), suffixLength);
                    s32 end = v5 + suffixLength;
                    if (end > nameLength) ((char*)stringTop)[end] = 0;
                }
            }
        }
        if (sSceneMgr->mSceneKind == cSceneKind_Staffroll) {
            StageMgr* sStageMgr3 = sStageMgr;
            if (sStageMgr3->mLocation.mCourse == cCourse_FieldLight && sStageMgr3->mLocation.mStage == 0xD) return;
        }
        mEffects.create(this, effectName);
    }
}

// Whether it is neither the area the player is in nor the one that is being left: then its simple model is shown.
bool MapMgr::isOtherFieldArea(FieldAreaInfo* area)
{
    FieldAreaInfo* previousFieldArea = mPreviousFieldArea;
    if (!previousFieldArea || previousFieldArea != area) {
        FieldAreaInfo* fieldArea = mFieldArea;
        if (!fieldArea || fieldArea != area) return true;
    }
    return false;
}
