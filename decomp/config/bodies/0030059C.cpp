void AreaSceneEnv::load(ByamlIter* iter)
{
    ByamlIter areaIds;
    if (iter->tryGetIterByKey(&areaIds, "areaId")) {
        s32 areaId;
        for (s32 i = 0; areaIds.tryGetIntByIndex(&areaId, i); ++i) {
            if (mAreaIdNum < mAreaIdNumMax) mAreaIds[mAreaIdNum++] = areaId;
        }
    }
    mDarkBackgroundKind = 0;
    mIsDark = false;
    iter->tryGetBoolByKey(&mIsDark, sSceneEnvDarkKey.cstr());
    if (mIsDark) {
        mIsUsed = true;
        iter->tryGetBoolByKey((bool*)&mDarkBackgroundKind, sSceneEnvDarkBackgroundKey.cstr());
        const char* lights = NULL;
        if (iter->tryGetStringByKey(&lights, sSceneEnvDarkLightKey.cstr())) copyText_00689894(&mDarkLight, lights, -1);
    }
    SceneEnv::load(iter);
}
