#include "Message/DefaultPlayerName.hpp"

#include "Actor/ActorModelKind.hpp"
#include "Actor/ActorModelNum.hpp"
#include "Actor/ActorProfile.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

const char16* getDefaultPlayerName()
{
    MessageInfo info;
    MessageMgr* sMessageMgr2 = sMessageMgr;
    const char16* text = (const char16*)data_007124F8;
    if (sMessageMgr2) {
        info.mSize = 0;
        info.mIndex = -1;
        info.mText = NULL;
        info.mFile = NULL;
        if (sMessageMgr2->getMessage(&info, "Common", "cmn_initial_playername")) text = info.mText;
    }
    return text;
}

ModelResource* ActorProfile::findModelResource_00527934(const sead::SafeString& name)
{
    ModelResource* modelResources;
    sead::SafeString* safeString = getActorModelFileNames(mId);
    if (safeString) {
        s32 actorModelNum = getActorModelNum(mId);
        s32 i = 0;
        if (actorModelNum != 0) {
            while (!safeString->isEqual(name)) {
                i++;
                safeString = (sead::SafeString*)((u8*)safeString + 0x8);
                if ((u32)i >= (u32)actorModelNum) goto L30;
            }
            if (i >= 0) {
                modelResources = mModelResources[i];
                return modelResources;
            }
        }
    }
L30:;
    modelResources = NULL;
    return modelResources;
}
