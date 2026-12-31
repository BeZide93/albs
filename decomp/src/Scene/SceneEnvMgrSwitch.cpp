#include "Scene/SceneEnvMgrSwitch.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/AreaSceneEnv.hpp"
#include "Scene/SceneEnv.hpp"
#include "Scene/SceneEnvScope.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SceneEnvMgr::addSwitchedEnvs()
{
    s32 nextIndex;
    s32 index = 0;
    if (mSwitchedEnvNum > 0) {
        do {
            s32 envNum = mSwitchedEnvNum;
            AreaSceneEnv* switchedEnv = (u32)envNum <= (u32)index ? mSwitchedEnvs : &mSwitchedEnvs[index];
            s32 v3 = index;
            AreaSceneEnv* switchedEnvs = mSwitchedEnvs;
            if ((u32)envNum > (u32)index) switchedEnvs = &switchedEnvs[v3];
            AreaSceneEnv* env = findOrAddEnv(switchedEnv->mName, switchedEnvs);
            u16 envIndex = env->mIndex;
            AreaSceneEnv* source = (u32)mSwitchedEnvNum <= (u32)index ? mSwitchedEnvs : &mSwitchedEnvs[index];
            env->mName.copy(source->mName);
            for (s32 v6 = 0; v6 < 3; v6++) {
                ((sead::BufferedSafeString*)((u8*)env + ((u32)v6 < 3 ? v6 * 0x13 : 0) * 4 + 0x50))->copy(*(sead::SafeString*)((u8*)source + ((u32)v6 < 3 ? v6 * 0x13 : 0) * 4 + 0x50));
            }
            for (s32 i = 0; i < 3; i++) {
                ((sead::BufferedSafeString*)((u8*)env + ((u32)i < 3 ? i * 0x13 : 0) * 4 + 0x134))->copy(*(sead::SafeString*)((u8*)source + ((u32)i < 3 ? i * 0x13 : 0) * 4 + 0x134));
            }
            for (s32 j = 0; j < 2; j++) {
                ((sead::BufferedSafeString*)((u8*)env + ((u32)j < 2 ? j * 0x13 : 0) * 4 + 0x218))->copy(*(sead::SafeString*)((u8*)source + ((u32)j < 2 ? j * 0x13 : 0) * 4 + 0x218));
            }
            env->mColorSetName.copy(source->mColorSetName);
            f32 a = source->mAmbientColor.a;
            copy<3>(&env->mAmbientColor, &source->mAmbientColor);
            env->mAmbientColor.a = a;
            memcpy((void*)env->mFixedLightDirections, (void*)source->mFixedLightDirections, 0x18);
            for (s32 k = 0; k < 4; k++) {
                s32 v9 = (s32)((u8*)env + k * 8 + 0x380);
                memcpy((void*)field<s32>(v9, 0x4), (void*)field<s32>(source, k * 8 + 0x384), field<s32>(v9, 0x0) << 2);
            }
            env->mFilter.copy(source->mFilter);
            f32 g = source->mFilterColor.g;
            f32 b = source->mFilterColor.b;
            f32 a2 = source->mFilterColor.a;
            env->mFilterColor.r = source->mFilterColor.r;
            env->mFilterColor.g = g;
            env->mFilterColor.b = b;
            env->mFilterColor.a = a2;
            env->mFilterFlags = source->mFilterFlags;
            env->mFixedLightFlags = source->mFixedLightFlags;
            env->mIsDark = source->mIsDark;
            env->mFollowKind = (u8)source->mFollowKind;
            env->mEffectLightParams = source->mEffectLightParams;
            env->mChangeFrameNum = (u16)source->mChangeFrameNum;
            env->mFlagValue = source->mFlagValue;
            env->mFlagKind = (u8)source->mFlagKind;
            env->mFlagIndex = source->mFlagIndex;
            env->mIsUsed = source->mIsUsed;
            field<u8>(env, 0x57E) = field<u8>(source, 0x57E);
            env->mScope = source->mScope;
            env->mIndex = source->mIndex;
            env->mIsSwitchedOn = source->mIsSwitchedOn;
            env->mDarkLight.copy(source->mDarkLight);
            env->mDarkBackgroundKind = source->mDarkBackgroundKind;
            s32 areaIdNum = source->mAreaIdNum;
            memcpy(env->mAreaIds, source->mAreaIds, areaIdNum << 1);
            if ((u32)env->mAreaIdNumMax >= (u32)areaIdNum) env->mAreaIdNum = areaIdNum;
            env->mIndex = envIndex;
            env->mIsSwitchedOn = false;
            nextIndex = index + 1;
            index = nextIndex;
        } while (mSwitchedEnvNum > nextIndex);
    }
}

void SceneEnvMgr::applyEffectLightParams()
{
    SceneEnvMgr* self = this;
    SceneEnv* env;
    s32 isReplaced;
    s32* currentIndex = &self->mAreaEnvIndex;
    s32 areaEnvIndex = *currentIndex;
    SceneEnv** activeEnvs = &self->mActiveEnvs[0];
    if (areaEnvIndex < 0) {
        env = NULL;
        isReplaced = (s32)env;
    } else {
        s32 areaEnvNum = self->mAreaEnvNum;
        env = (u32)areaEnvNum <= (u32)areaEnvIndex ? self->mAreaEnvs : &self->mAreaEnvs[areaEnvIndex];
        isReplaced = 0;
        if (env) {
            SceneEnvScope scope = env->mScope;
            if (scope < cSceneEnvScope_Object) {
                AreaSceneEnv* areaEnvs = self->mAreaEnvs;
                if ((u32)areaEnvNum > (u32)areaEnvIndex) areaEnvs = &areaEnvs[areaEnvIndex];
                activeEnvs[safeIndex(scope, 3)] = areaEnvs;
                env = NULL;
                isReplaced = 1;
            }
        }
    }
    f32 x = sDefaultEffectLightParams.x;
    f32 y = sDefaultEffectLightParams.y;
    f32 z = sDefaultEffectLightParams.z;
    if (!env || env->mEffectLightParams.z == 0.0f) {
        s32 i = 2;
        for (;;) {
            SceneEnv** envSlot = &activeEnvs[safeIndex(i, 3)];
            if ((*envSlot)->mEffectLightParams.z != 0.0f) break;
            i--;
            if (i < 0) goto L48;
        }
        env = activeEnvs[safeIndex(i, 3)];
    }
    x = env->mEffectLightParams.x;
    y = env->mEffectLightParams.y;
    z = env->mEffectLightParams.z;
L48:;
    sead::Vector3f* params = &sLightMgr->mEffectLightParams;
    params->x = x;
    params->y = y;
    params->z = z;
    if (isReplaced != 0) {
        s32 p5 = *currentIndex;
        SceneEnv** scopeEnv = &self->mScopeEnvs[0];
        SceneEnvScope scope2 = ((u32)self->mAreaEnvNum <= (u32)p5 ? self->mAreaEnvs : &self->mAreaEnvs[p5])->mScope;
        if ((u32)scope2 < 3) {
            scopeEnv = &scopeEnv[scope2];
            activeEnvs = &activeEnvs[scope2];
        }
        self = (SceneEnvMgr*)*scopeEnv;
        *activeEnvs = (SceneEnv*)self;
    }
}
