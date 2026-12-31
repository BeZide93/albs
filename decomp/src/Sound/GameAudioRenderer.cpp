#include "Sound/GameAudioRenderer.hpp"

#include "Library/SndDspInterface.hpp"
#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Library/SndOutputMode.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Types.hpp"

extern u8 data_006E0844[];

GameAudioRenderer::GameAudioRenderer()
{
    unk4 = (s32)data_006E0844;
    setThreadPriorities(4, 3);
    mSoundThreadCore = 1;
}

void sead::AudioRenderer::setThreadPriorities(s32 soundThreadPriority, s32 taskThreadPriority)
{
    mSoundThreadPriority = soundThreadPriority;
    mTaskThreadPriority = taskThreadPriority;
}

// Sets the output mode to the one that the console's settings have.
void GameAudioRenderer::initialize()
{
    sead::AudioRenderer::initialize();
    nn::snd::setSurroundDepth(1.0f);
    nn::snd::setSpeakerPosition(0);
    SndOutputMode v7 = nn::snd::getOutputMode();
    if (v7 == cSndOutputMode_Mono) {
        nw::snd::SequenceSoundHandle::writeGlobalVariable(0, 0);
        return;
    }
    if (v7 == cSndOutputMode_Stereo) {
        nw::snd::SequenceSoundHandle::writeGlobalVariable(0, 1);
        return;
    }
    if (v7 != cSndOutputMode_Surround) return;
    nw::snd::SequenceSoundHandle::writeGlobalVariable(0, 2);
}

GameAudioRenderer::~GameAudioRenderer()
{

}

void nn::snd::MasterSettings::setSurroundDepth(f32 depth)
{
    mSurroundDepth = depth;
    sDspMasterSettings.setSurroundDepth(depth);
}

void nn::snd::MasterSettings::setSpeakerPosition(u8 position)
{
    mSpeakerPosition = position;
    sDspMasterSettings.setSpeakerPosition(position);
}

void nn::snd::setSurroundDepth(f32 depth)
{
    sMasterSettings.setSurroundDepth(depth);
}

void nn::snd::DspMasterSettings::setSurroundDepth(f32 depth)
{
    if (depth < 0.0f) {
        depth = 0.0f;
    } else if (depth > 1.0f) {
        depth = 1.0f;
    }
    s32 v = (u16)toUInt(depth * 32767.0f);
    mSurroundDepth = v;
    sDspInterface.setSurroundDepth(v);
}

bool nn::snd::DspMasterSettings::setSpeakerPosition(u8 position)
{
    if (position != 0 && position != 1) return false;
    mSpeakerPosition = position;
    return sDspInterface.setSurroundSpeakerPosition(position);
}

void nn::snd::setSpeakerPosition(u8 position)
{
    sMasterSettings.setSpeakerPosition(position);
}
