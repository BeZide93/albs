#include "Actor/ActorProfileParts.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "Types.hpp"

extern f32 sDefaultBaseScale;

ActorProfile::ActorProfile(s32 create, s32 id, const sead::SafeString& name, sead::PtrArrayImpl* actionSlotNames, const sead::SafeString& label, f32* baseScale)
{
    s32 actorName[3];
    f32* p = baseScale;
    mCreate = create;
    mId = id;
    const char* stringTop = name.mStringTop;
    if (!p) p = &sDefaultBaseScale;
    mName.mStringTop = stringTop;
    mBaseScale = p;
    getActorName(((sead::SafeString*)actorName), id);
    mShapeTable.init((*(sead::SafeString*)actorName));
    s32 index = 0;
    s32 count = 0;
    do {
        mModelResources[index] = NULL;
        count += 2;
        mModelResources[index + 1] = NULL;
        index += 2;
    } while (count < 32);
    sActorProfiles[safeIndex(id, 0x280)] = this;
    sActorArrays[safeIndex(id, 0x280)] = actionSlotNames;
}

ActorProfile::~ActorProfile()
{
}
