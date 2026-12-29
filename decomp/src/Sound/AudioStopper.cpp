#include "Layout/LayoutAllocator.hpp"
#include "Raw.hpp"
#include "Sound/AudioStopper.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

sead::AudioStopper* sead::AudioStopper::initialize(sead::AudioSystem* system)
{
    mSystem = system;
    return this;
}

sead::AudioStopper::AudioStopper()
{
    mSystem = NULL;
}

void sead::AudioStopper::vf04()
{
    deleteObject(this);
}

bool sead::AudioStopper::isStopping()
{
    sead::AudioSystem* system = mSystem;
    if (system->mModules.mCount != 0) {
        s32 modulesOffset = system->mModulesOffset;
        s32 module = (s32)((u8*)system->mModules.mStartEnd.mNext + -modulesOffset);
        for (;;) {
            sead::ListImpl* listImpl = &mSystem->mModules;
            if (module == (s32)((u8*)listImpl + -field<s32>(listImpl, 0xC))) return false;
            if (vcall<s32>(module, 0x2C) != 0) break;
            module = field<s32>(module, modulesOffset + 0x4) - modulesOffset;
        }
        return true;
    }
    return false;
}
