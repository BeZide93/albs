#include "Scene/ColorSet.hpp"

#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Cutscene/DemoStartFadeCommand.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/FrameHeap.hpp"
#include "Heap/Heap.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceFactory.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Scene/SceneEnv.hpp"
#include "Scene/SceneEnvScope.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Byaml.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays8.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

void func_0016A4F8();
void func_0016A7DC();
extern s32 sColorSetSizes[4];
extern const char* sColorSetKeys[4];

void ColorSet::load(ByamlIter* iter)
{
    s32 value;
    reset();
    ByamlIter list;
    for (s32 i = 0; i < 4; i++) {
        if (iter->tryGetIterByKey(&list, sColorSetKeys[i])) {
            s32 buffer = (s32)((u8*)this + i * 8);
            for (s32 j = 0; field<s32>(buffer, 0x0) > j; j++) {
                if (list.tryGetIntByIndex(&value, j << 2)) {
                    s32 red = value;
                    s32 color = field<s32>(buffer, 0x4);
                    if ((u32)field<s32>(buffer, 0x0) > (u32)j) color = color + (j << 2);
                    field<u8>(color, 0x0) = red;
                }
                if (list.tryGetIntByIndex(&value, (j << 2) + 1)) {
                    s32 green = value;
                    s32 color2 = field<s32>(buffer, 0x4);
                    if ((u32)field<s32>(buffer, 0x0) > (u32)j) color2 = color2 + (j << 2);
                    field<u8>(color2, 0x1) = green;
                }
                if (list.tryGetIntByIndex(&value, (j << 2) + 2)) {
                    s32 blue = value;
                    s32 color3 = field<s32>(buffer, 0x4);
                    if ((u32)field<s32>(buffer, 0x0) > (u32)j) color3 = color3 + (j << 2);
                    field<u8>(color3, 0x2) = blue;
                }
                if (list.tryGetIntByIndex(&value, (j << 2) + 3)) {
                    s32 alpha = value;
                    s32 color4 = field<s32>(buffer, 0x4);
                    if ((u32)field<s32>(buffer, 0x0) > (u32)j) color4 = color4 + (j << 2);
                    field<u8>(color4, 0x3) = alpha;
                }
            }
        }
    }
}

void ColorSet::reset()
{
    s32 i = 0;
    if (mMaterialColorNum > 0) {
        do {
            sead::Color4u8* materialColor = (u32)mMaterialColorNum > (u32)i ? &mMaterialColors[i] : mMaterialColors;
            i++;
            field<s32>(materialColor, 0x0) = (s32)0xFF000000 | (0xFF & 0xFF >> 8) << 16 | (0xFF & 0xFF >> 16) << 8 | 0xFF >> 0x18;
        } while (mMaterialColorNum > i);
    }
    s32 j = 0;
    if (mShadeColorNum > 0) {
        do {
            sead::Color4u8* shadeColor = (u32)mShadeColorNum > (u32)j ? &mShadeColors[j] : mShadeColors;
            j++;
            field<s32>(shadeColor, 0x0) = (s32)0xFF000000 | (0xFF & (u32)(s32)(s32)0x808080FF >> 8) << 16 | (0xFF & (u32)(s32)(s32)0x808080FF >> 16) << 8 | (u32)(s32)(s32)0x808080FF >> 0x18;
        } while (mShadeColorNum > j);
    }
    s32 k = 0;
    if (mShadowColorNum > 0) {
        do {
            sead::Color4u8* shadowColor = (u32)mShadowColorNum > (u32)k ? &mShadowColors[k] : mShadowColors;
            k++;
            field<s32>(shadowColor, 0x0) = (s32)0xFF000000 | (0xFF & (u32)(s32)(s32)0x9999B3FF >> 8) << 16 | (0xFF & (u32)(s32)(s32)0x9999B3FF >> 16) << 8 | (u32)(s32)(s32)0x9999B3FF >> 0x18;
        } while (mShadowColorNum > k);
    }
    s32 m = 0;
    if (mDarkColorNum > 0) {
        do {
            sead::Color4u8* darkColor = (u32)mDarkColorNum > (u32)m ? &mDarkColors[m] : mDarkColors;
            m++;
            field<s32>(darkColor, 0x0) = (s32)0xFF000000 | (0xFF & 0xFF >> 8) << 16 | (0xFF & 0xFF >> 16) << 8 | 0xFF >> 0x18;
        } while (mDarkColorNum > m);
    }
}

sead::Color4u8::Color4u8()
{
    field<s32>(this, 0x0) = -1;
}

// Takes the colors that the other set has; an alpha of 255 means that it has none.
void ColorSet::override(ColorSet* source)
{
    for (s32 i = 0; i < 4; i++) {
        s32 buffer = (s32)((u8*)this + i * 8);
        s32 sourceBuffer = (s32)((u8*)source + i * 8);
        for (s32 j = 0; field<s32>(buffer, 0x0) > j; j++) {
            s32 sourceNum = field<s32>(sourceBuffer, 0x0);
            s32 sourceColor = (u32)sourceNum > (u32)j ? field<s32>(sourceBuffer, 0x4) + (j << 2) : field<s32>(sourceBuffer, 0x4);
            if (field<u8>(sourceColor, 0x3) != 0xFF) field<s32>((u32)field<s32>(buffer, 0x0) > (u32)j ? field<s32>(buffer, 0x4) + (j << 2) : field<s32>(buffer, 0x4), 0x0) = field<s32>((u32)sourceNum > (u32)j ? field<s32>(sourceBuffer, 0x4) + (j << 2) : field<s32>(sourceBuffer, 0x4), 0x0);
        }
    }
}

ColorSet::ColorSet()
{
    void* colors;
    __aeabi_vec_ctor_nocookie_nodtor(this, (void*)&func_0016A4F8, 8, 4);
    s32 nextColors = (s32)((u8*)this + 0x20);
    for (s32 i = 0; i < 4; i++) {
        s32 num = sColorSetSizes[i];
        if (num << 2 == 0) {
            colors = NULL;
        } else {
            colors = (void*)(nextColors + 3 & ~3);
            nextColors = (s32)((u8*)colors + num * 4);
        }
        s32 buffer = (s32)((u8*)this + i * 8);
        if (colors) __aeabi_vec_ctor_nocookie_nodtor(colors, (void*)&func_0016A7DC, 4, num);
        if (num > 0 && colors) {
            field<s32>(buffer, 0x4) = (s32)colors;
            field<s32>(buffer, 0x0) = num;
        }
    }
    reset();
}

void SceneEnv::loadColorSet()
{
    s32 path[35];
    GameLoadArg loadArg;
    if (*mColorSetName.mStringTop != 0) {
        sead::Heap* heap = sead::FrameHeap::tryCreate(0x2800, "tmp", sGameResourceMgr->mCurrentHeap, -1, false);
        new (&loadArg) sead::SafeString((const char*)data_006C57E0);
        loadArg.mInstanceAlignment = 32;
        loadArg.mLoadDataAlignment = 0;
        loadArg.mLoadDataBufferSize = 0;
        loadArg.mFactory = NULL;
        loadArg.mFolder.mStringTop = "World";
        loadArg.mLevel = 7;
        loadArg.mLoadDataBuffer = NULL;
        loadArg.mInstanceHeap = heap;
        field<s32>(&loadArg, 0x2C) = (s32)data_006F5988;
        loadArg.mArchive = 4;
        field<s32>(path, 0x4) = (s32)path + 0xC;
        field<s32>(path, 0x8) = 128;
        loadArg.mCopiesData = true;
        loadArg.mDevice = NULL;
        loadArg.mLoadDataHeap = heap;
        loadArg.mDivSize = 0;
        loadArg.mIsUnlisted = true;
        loadArg.unk36 = 0xF;
        field<u8>(path, 0x8B) = 0;
        field<s32>(path, 0x0) = (s32)data_006F6B40;
        copyText_00689894((sead::BufferedSafeString*)path, "Byaml/ColorSet/", -1);
        field<s32>(path, 0x0) = (s32)data_006F5B80;
        ((sead::BufferedSafeString*)path)->append(mColorSetName, -1);
        loadArg.mPath.mStringTop = (const char*)field<s32>(path, 0x4);
        GameResource* gameResource = sGameResourceMgr->load(&loadArg);
        if (gameResource) {
            ByamlIter iter(gameResource->mRawData);
            mColorSet.load(&iter);
        }
        heap->destroy();
    }
}

template <class T>
static T clamp(T value, T min, T max)
{
    return value < min ? min : value > max ? max : value;
}

void SceneEnv::load(ByamlIter* iter)
{
    const char* name = NULL;

    if (mScope < 0) {
        for (s32 i = 0; i < 4; i++) {
            s32 value;
            if (iter->tryGetIntByKey(&value, sSceneEnvScopeKeys[i].cstr())) {
                mScope = (SceneEnvScope)i;
                break;
            }
        }
    }

    ByamlIter switchList;
    if (iter->tryGetIterByKey(&switchList, sSceneEnvSwitchKey.cstr())) {
        s32 value;
        bool flagValue;
        if (switchList.tryGetIntByIndex(&value, 0)) mFlagKind = clamp<s32>(value, -1, 5);
        if (switchList.tryGetIntByIndex(&value, 1)) mFlagIndex = value;
        if (switchList.tryGetIntByIndex(&value, 2)) mChangeFrameNum = value;
        if (switchList.tryGetBoolByIndex(&flagValue, 3)) mFlagValue = flagValue;
    }

    for (s32 i = 0; i < 3; i++) {
        if (iter->tryGetStringByKey(&name, sSceneEnvCharacterLightKeys[i].cstr())) {
            mCharacterLights[safeIndex(i, 3)] = name;
            mIsUsed = true;
        }
    }
    for (s32 i = 0; i < 3; i++) {
        if (iter->tryGetStringByKey(&name, sSceneEnvBackgroundLightKeys[i].cstr())) {
            mBackgroundLights[safeIndex(i, 3)] = name;
            mIsUsed = true;
        }
    }
    if (mScope != cSceneEnvScope_Object) {
        for (s32 i = 0; i < 2; i++) {
            if (iter->tryGetStringByKey(&name, sSceneEnvFogKeys[i].cstr())) {
                mFogs[safeIndex(i, 2)] = name;
                mIsUsed = true;
            }
        }
    }
    if (iter->tryGetStringByKey(&name, sSceneEnvColorSetKey.cstr())) {
        copyText_00689894(&mColorSetName, name, -1);
        loadColorSet();
        mIsUsed = true;
    }

    ByamlIter list;
    if (iter->tryGetIterByKey(&list, sSceneEnvAmbientKey.cstr())) {
        f32 value;
        list.tryGetFloatByIndex(&value, 0);
        mAmbientColor.r = clamp(value, 0.0f, 1.0f);
        list.tryGetFloatByIndex(&value, 1);
        mAmbientColor.g = clamp(value, 0.0f, 1.0f);
        list.tryGetFloatByIndex(&value, 2);
        mAmbientColor.b = clamp(value, 0.0f, 1.0f);
        mAmbientColor.a = 1.0f;
        mIsUsed = true;
    }

    mFollowKind = 0;
    mFixedLightFlags = 0;
    for (s32 i = 0; i < 2; i++) {
        if (iter->tryGetIterByKey(&list, sSceneEnvFixedLightKeys[i].cstr())) {
            mFixedLightFlags |= 1 << i;
            list.tryGetFloatByIndex(&mFixedLightDirections[safeIndex(i, 2)].x, 0);
            list.tryGetFloatByIndex(&mFixedLightDirections[safeIndex(i, 2)].y, 1);
            list.tryGetFloatByIndex(&mFixedLightDirections[safeIndex(i, 2)].z, 2);
            mIsUsed = true;
        }
    }
    s32 followKind;
    if (iter->tryGetIntByKey(&followKind, sSceneEnvFollowKey.cstr())) mFollowKind = followKind;

    mFilterFlags = 0;
    mFilter.buffer()[0] = '\0';
    s32 noFilter = 0;
    if (iter->tryGetStringByKey(&name, sSceneEnvFilterKey.cstr())) {
        copyText_00689894(&mFilter, name, -1);
        mIsUsed = true;
    } else if (iter->tryGetIntByKey(&noFilter, sSceneEnvNoFilterKey.cstr())) {
        mFilterFlags |= 1;
        mIsUsed = true;
    }
    if (iter->tryGetIterByKey(&list, sSceneEnvFilterColorKey.cstr())) {
        mFilterFlags |= 2;
        list.tryGetFloatByIndex(&mFilterColor.r, 0);
        list.tryGetFloatByIndex(&mFilterColor.g, 1);
        list.tryGetFloatByIndex(&mFilterColor.b, 2);
        list.tryGetFloatByIndex(&mFilterColor.a, 3);
        mIsUsed = true;
    }

    mEffectLightParams.x = 0.0f;
    mEffectLightParams.y = 0.0f;
    mEffectLightParams.z = 0.0f;
    sead::Vector3f effectLightParams = { 0.0f, 0.0f, 0.0f };
    if (iter->tryGetIterByKey(&list, sSceneEnvEffectLightKey.cstr())) {
        list.tryGetFloatByIndex(&effectLightParams.x, 0);
        list.tryGetFloatByIndex(&effectLightParams.y, 1);
        list.tryGetFloatByIndex(&effectLightParams.z, 2);
        if (effectLightParams.z != 0.0f) mEffectLightParams = effectLightParams;
    }
}

void SceneEnv::reset()
{
    mIsUsed = false;
    mIndex = 0;
    mDarkBackgroundKind = 0;
    mIsDark = false;
    mFixedLightFlags = 0;
    mChangeFrameNum = -1;
    mFlagIndex = 0;
    mFlagValue = true;
    mFlagKind = -1;
    mFollowKind = 0;
    mEffectLightParams.x = 0.0f;
    mEffectLightParams.y = 0.0f;
    mEffectLightParams.z = 0.0f;
    s32 i = 0;
    do {
        sead::FixedSafeString<64>* characterLight = &mCharacterLights[safeIndex(i, 3)];
        i++;
        *((char*)characterLight->mStringTop) = 0;
    } while (i < 3);
    s32 j = 0;
    do {
        sead::FixedSafeString<64>* backgroundLight = &mBackgroundLights[safeIndex(j, 3)];
        j++;
        *((char*)backgroundLight->mStringTop) = 0;
    } while (j < 3);
    s32 k = 0;
    do {
        sead::FixedSafeString<64>* fog = &mFogs[safeIndex(k, 2)];
        k++;
        *((char*)fog->mStringTop) = 0;
    } while (k < 2);
    *((char*)mFilter.mStringTop) = 0;
    mFilterFlags = 0;
    *((char*)mColorSetName.mStringTop) = 0;
    f32 r = sBlack.r;
    f32 g = sBlack.g;
    f32 b = sBlack.b;
    mAmbientColor.a = sBlack.a;
    mAmbientColor.a = 0.0f;
    mAmbientColor.r = r;
    mAmbientColor.g = g;
    mAmbientColor.b = b;
    mFixedLightDirections[0] = sead::Vector3f::zero;
    mFixedLightDirections[1] = sead::Vector3f::zero;
    mIsSwitchedOn = false;
}

SceneEnv::SceneEnv()
{
    mFilterColor.r = cColorElementMin;
    mFilterColor.g = cColorElementMin;
    mFilterColor.b = cColorElementMin;
    mFilterColor.a = cColorElementMax;
    mAmbientColor.r = cColorElementMin;
    mAmbientColor.g = cColorElementMin;
    mAmbientColor.b = cColorElementMin;
    mAmbientColor.a = cColorElementMax;
    mFilterFlags = 0;
    mFixedLightFlags = 0;
    field<u8>(this, 0x57E) = 1;
}

SceneEnv::~SceneEnv()
{
    __aeabi_vec_dtor((void*)mFogs, (void*)&func_0049125C, 0x4C, 2);
    __aeabi_vec_dtor((void*)mBackgroundLights, (void*)&func_0049125C, 0x4C, 3);
    __aeabi_vec_dtor((void*)mCharacterLights, (void*)&func_0049125C, 0x4C, 3);
}
