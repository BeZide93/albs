#include "Resource/ActorGeneralParam.hpp"

#include "Math/DirectionVector.hpp"
#include "System/Byaml.hpp"
#include "Types.hpp"

void ActorGeneralParam::load(ByamlIter* iter)
{
    s32 value;
    const char* extraName;
    value = 0;
    if (iter->tryGetIntByKey(&value, "IsValid")) mIsValid = value;
    if (iter->tryGetIntByKey(&value, "IsClip")) mIsClip = value;
    if (iter->tryGetIntByKey(&value, "LightType")) mLightType = value;
    if (iter->tryGetIntByKey(&value, "GroundColor")) mGroundColor = value;
    if (iter->tryGetIntByKey(&value, "MassByteSize")) mMassByteSize = value;
    iter->tryGetFloatByKey(&mRotationScale, "RotaionScale");
    iter->tryGetFloatByKey(&mRotateNorthScale, "RotateNorthScale");
    iter->tryGetFloatByKey(&mExecutableDistance, "ExecutableDistance");
    extraName = NULL;
    if (iter->tryGetStringByKey(&extraName, "ExtraName")) mExtraName = getActorExtraNameIndex(extraName);
}
