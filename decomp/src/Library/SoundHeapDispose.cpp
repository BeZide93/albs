#include "Library/SoundHeap.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

void nw::snd::SoundHeap::disposeCallback(void* start, u32 size)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_Dispose;
    field<s32>(command, 0x10) = (s32)start;
    command->unk14 = size;
    instance->pushCommand(command);
}
