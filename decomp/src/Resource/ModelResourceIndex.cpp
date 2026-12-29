#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void LayoutWidget::playSE(s32 soundId, SoundHandle* handle)
{
    sSoundMgr->playSEAtWidget(soundId, this, handle);
}

s32 ActorBase::findModelIndex(s32 resource, const sead::SafeString& name)
{
    return mProfile->mModelResources[resource]->findModelIndex(name);
}

s32 ModelResource::findModelIndex(const sead::SafeString& name)
{
    s32 isFound;
    s32 i = 0;
    ModelResource** current = mModels.ptrs();
    ModelResource** end = &current[mModels.mPtrNum];
    if (current != end) {
        for (;;) {
            if (name.isEqual((const char*)field<s32>((*current)->mListNode.mNext, 0x84))) {
                isFound = 1;
            } else {
                isFound = 0;
            }
            if (isFound != 0) break;
            current = &current[1];
            i++;
            if (current == end) return -1;
        }
        return i;
    }
    return -1;
}
