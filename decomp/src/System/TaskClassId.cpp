#include "System/TaskClassId.hpp"

#include "Sound/SoundPlayer.hpp"
#include "System/TaskBase.hpp"
#include "Types.hpp"

extern s32 sTaskIdCreator;
extern s32 sTaskNameCreator;

bool nw::snd::SoundHandle::isAttachedSound()
{
    s32 sound = (s32)mSound;
    if (sound != 0) sound = 1;
    return sound;
}

// The class is given by a number, a function that makes the task, or a name; the game sets no functions for numbers and names.
sead::TaskBase* sead::TaskClassId::create(sead::TaskConstructArg* arg)
{
    s32 creator;
    s32 task;
    u8 type = mType;
    s32 result = 0;
    if (type == 1) {
        creator = sTaskIdCreator;
        if (creator == 0) return (sead::TaskBase*)result;
    } else {
        if (type == 2) {
            task = ((s32 (*)(s32, s32))mFactory)((s32)arg, (s32)arg);
            goto L18;
        }
        if (type != 3) return (sead::TaskBase*)result;
        creator = sTaskNameCreator;
        if (creator == 0) return (sead::TaskBase*)result;
    }
    task = ((s32 (*)(s32, s32, s32))creator)(mFactory, (s32)arg, result);
L18:;
    result = task;
    return (sead::TaskBase*)result;
}
