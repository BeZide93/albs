#include "Sound/HardwareManagerSoftwareEffects.hpp"

#include "Library/LinkListConstructors.hpp"
#include "Library/SndAuxReturnVolume.hpp"
#include "Library/SndSequenceTrackParam.hpp"
#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::HardwareManager::appendSoftwareReverb(s32 bus, nn::snd::SoftwareReverb* reverb)
{
    s32 busSlot = (s32)((u8*)this + bus * 16);
    if (field<s32>(busSlot, 0x20) < field<s32>(busSlot, 0x1C)) finalizeEffects(bus);
    ((nw::snd::internal::MoveValue*)(busSlot + 0x14))->setTarget(0, 1.0f);
    nn::snd::setAuxReturnVolume((s8)bus, 1.0f);
    nn::snd::setAuxReverb((s8)bus, reverb);
}

bool nw::snd::internal::driver::HardwareManager::appendEffect(s32 bus, nw::snd::FxBase* effect)
{
    s32 busSlot = (s32)((u8*)this + bus * 16);
    if (field<s32>(busSlot, 0x20) < field<s32>(busSlot, 0x1C)) finalizeEffects(bus);
    ((nw::snd::internal::MoveValue*)(busSlot + 0x14))->setTarget(0, 1.0f);
    nn::snd::setAuxReturnVolume((s8)bus, 1.0f);
    s32 effectListSlot = (s32)((u8*)this + bus * 12);
    if (field<s32>(effectListSlot, 0x54) == 0) nn::snd::registerAuxCallback((s8)bus, (s32)&nw::snd::internal::driver::HardwareManager::auxCallback, bus);
    ((nw::ut::internal::LinkListImpl*)(effectListSlot + 0x54))->insert((nw::ut::internal::LinkListNode*)(effectListSlot + 0x58), &effect->mLink);
    return true;
}

nw::snd::internal::driver::HardwareEffectSlot::HardwareEffectSlot()
{
    mEffect = NULL;
    mIsUsed = false;
}
