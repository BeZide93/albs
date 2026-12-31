#include "Sound/SoundInfoRecord.hpp"

#include "Library/Sound/Sound3DInfoRecord.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sUserParamOptions[4];

u8 nw::snd::internal::SoundInfoRecord::getPanMode()
{
    u32 option;
    s32 value = mOptions.getValue(&option, 1);
    if (value != 0) value = (u8)option;
    return value;
}

u8 nw::snd::internal::SoundInfoRecord::getPanCurve()
{
    u32 option;
    s32 value = mOptions.getValue(&option, 1);
    if (value != 0) value = option << 16 >> 0x18;
    return value;
}

s32 nw::snd::internal::SoundInfoRecord::getSoundType()
{
    s32 type = field<u16>(this, 0xC) - 0x2201;
    return type == 0 ? 2 : (type == 1 ? 3 : (type != 2 ? 0 : 1));
}

u32 nw::snd::internal::SoundInfoRecord::getUserParam()
{
    u32 option;
    s32 userParam;
    if (mOptions.getValue(&option, 0x1F)) {
        userParam = option;
    } else {
        userParam = -1;
    }
    return userParam;
}

bool nw::snd::internal::SoundInfoRecord::isFrontBypass()
{
    u32 option;
    s32 value = mOptions.getValue(&option, 0x11);
    if (value != 0) value = option & 1;
    return value;
}

bool nw::snd::internal::SoundInfoRecord::readUserParam(s32 index, u32* out)
{
    return mOptions.getValue(out, sUserParamOptions[index]);
}

nw::snd::internal::Sound3DInfoRecord* nw::snd::internal::SoundInfoRecord::getSound3DInfo()
{
    u32 option;
    s32 value = mOptions.getValue(&option, 8);
    if (value != 0) value = (s32)((u8*)this + option);
    return (nw::snd::internal::Sound3DInfoRecord*)value;
}

s32 nw::snd::internal::SoundInfoRecord::getActorPlayerId()
{
    u32 option;
    s32 value = mOptions.getValue(&option, 2);
    if (value != 0) value = option << 16 >> 0x18;
    return value;
}
