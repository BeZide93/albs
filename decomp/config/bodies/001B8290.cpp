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
