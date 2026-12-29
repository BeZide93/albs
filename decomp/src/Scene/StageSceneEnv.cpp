#include "Scene/StageSceneEnv.hpp"

#include "Gfx/ModelTextureInit.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Raw.hpp"
#include "Scene/SceneEnv.hpp"
#include "System/Byaml.hpp"
#include "Types.hpp"

void StageSceneEnv::load(ByamlIter* iter)
{
    s32 darkLight[2];
    mDarkBackgroundKind = 0;
    mIsDark = false;
    iter->tryGetBoolByKey(&mIsDark, sSceneEnvDarkKey.cstr());
    if (mIsDark) {
        mIsUsed = true;
        iter->tryGetBoolByKey((bool*)&mDarkBackgroundKind, sSceneEnvDarkBackgroundKey.cstr());
        field<s32>(darkLight, 0x0) = 0;
        if (iter->tryGetStringByKey((const char**)darkLight, sSceneEnvDarkLightKey.cstr())) copyText_00689894(&mDarkLight, (const char*)field<s32>(darkLight, 0x0), -1);
    }
    SceneEnv::load(iter);
}

void StageSceneEnv::reset()
{
    SceneEnv::reset();
    mDarkBackgroundKind = 0;
    copyText_00689894(&mDarkLight, "cmn_darkness.bch", -1);
}
