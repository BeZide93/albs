#include "Actor/AnimatorNames.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Library/CompareText.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

const char* Animator::getAnimName(s32 index)
{
    const char* name;
    s32 resourceNum = mResourceNum;
    AnimData** resources = mResources;
    AnimData** p = (u32)resourceNum > (u32)index ? &resources[index] : resources;
    if (!*p) {
        name = "";
    } else {
        if ((u32)resourceNum > (u32)index) resources = &resources[index];
        name = (*resources)->mAnimation->mName;
    }
    return name;
}

s32 Animator::findAnim(const sead::SafeString& name, s32 start)
{
    s32 isMatch;
    s32 i = 0;
    s32 index = i;
    if (mResourceNum > 0) {
        for (;;) {
            s32 resourceNum = mResourceNum;
            AnimData** p = (u32)resourceNum > (u32)index ? &mResources[index] : mResources;
            if (*p) {
                H3dAnimation* animation = (*((u32)resourceNum > (u32)index ? &mResources[index] : mResources))->mAnimation;
                if (animation && name.isEqual(animation->mName)) {
                    isMatch = 1;
                } else {
                    isMatch = 0;
                }
                if (isMatch != 0) {
                    s32 matchIndex = i;
                    i++;
                    if (matchIndex == start) break;
                }
            }
            index++;
            if (mResourceNum <= index) return -1;
        }
        return index;
    }
    return -1;
}

void Animator::markAnimatedMaterials(ActorModel* model)
{
    for (s32 i = 0; mTrackNum > i; i++) {
        s32 trackNum = mTrackNum;
        AnimTrack* animTrack = (u32)trackNum > (u32)i ? &mTracks[i] : mTracks;
        if (animTrack->mResource) (((u32)trackNum <= (u32)i ? mTracks : &mTracks[i])->mResource)->markAnimatedMaterials(model);
    }
}

// The lantern's light in a dark room, as a sphere; false without the lantern or while a torch is lit.
bool LightMgr::getKandelaarLight(CollisionShapeSphere* outSphere)
{
    f32 range;
    LightTransition* transition = mTransition;
    if (transition) {
        DarkLightFollower* darkLights = transition->mDarkLights;
        if (darkLights && darkLights->mLevel == 1) {
            LightSet* light = darkLights->mLights.mLights.at(0);
            range = 0.0f;
            bool hasRange = ((Light*)light)->getAttenuationStart(&range);
            if (hasRange) {
                outSphere->mRadius = range;
                outSphere->mPosition = darkLights->mPositions[0];
                return true;
            }
        }
    }
    return false;
}

s32 LightMgr::getSlot3Index(s32 room)
{
    LightSlot* slots;
    s32 sceneEnvIndex = -1;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) {
        MapRoom* mapRoom = sMapMgr2->getMapRoom(room);
        if (mapRoom) sceneEnvIndex = mapRoom->mSceneEnvIndex;
    }
    s32 i = 0;
    if (mTransitions.mPtrNum > 0) {
        s32 ptrNum = mTransitions.mPtrNum;
        for (;;) {
            void* p = (u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL;
            if (field<s16>(p, 0x6) == sceneEnvIndex) break;
            i++;
            if (ptrNum <= i) goto L25;
        }
        slots = (LightSlot*)field<s32>((u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL, 0x14);
        if (!slots) return 3;
        return slots->mIndex;
    }
L25:;
    LightTransition* transition = mTransition;
    if (!transition) return 3;
    slots = transition->mSlots[3];
    if (!slots) return 3;
    return slots->mIndex;
}

s32 LightMgr::getMainSlotIndex(s32 room)
{
    s32 sceneEnvIndex = -1;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) {
        MapRoom* mapRoom = sMapMgr2->getMapRoom(room);
        if (mapRoom) {
            sceneEnvIndex = mapRoom->mSceneEnvIndex;
        } else {
            MapRoom* currentMapRoom = sMapMgr->getCurrentMapRoom();
            sceneEnvIndex = currentMapRoom->mSceneEnvIndex;
        }
    }
    s32 i = 0;
    if (mTransitions.mPtrNum > 0) {
        s32 ptrNum = mTransitions.mPtrNum;
        for (;;) {
            void* transition = (u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL;
            if (field<s16>(transition, 0x6) == sceneEnvIndex) break;
            i++;
            if (ptrNum <= i) return getMainSlotIndex();
        }
        s32 slot = field<s32>((u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL, 0x8);
        if (slot != 0) slot = field<s32>(slot, 0x4);
        return slot;
    }
    return getMainSlotIndex();
}

s32 LightMgr::getSlot3Index()
{
    s32 index;
    LightTransition* transition = mTransition;
    if (transition) {
        LightSlot* slots = transition->mSlots[3];
        if (slots) {
            index = slots->mIndex;
            return index;
        }
    }
    index = 3;
    return index;
}
