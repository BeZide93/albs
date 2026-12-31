#include "Sound/GameSound3DEngineAmbient.hpp"

#include "Math/Vector.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/Sound3DActorFinalize.hpp"
#include "Sound/SoundArchiveSoundInfo.hpp"
#include "Sound/SoundSource.hpp"
#include "Types.hpp"

void GameAudio3DMgr::calculateAmbientParam(s32 soundId, SoundSource* source, nw::snd::SoundAmbientParam* ambientParam)
{
    mEngine->calculateAmbientParam(soundId, source, ambientParam);
}

void GameSound3DEngine::calculateAmbientParam(s32 soundId, SoundSource* source, nw::snd::SoundAmbientParam* ambientParam)
{
    nw::snd::Sound3DInfo soundInfo;
    f32 x;
    nw::snd::Sound3DParam param;
    sead::Vector3f* position = source->getPosition();
    f32 positionX = position->x;
    f32 positionY = position->y;
    param.mPosition.z = position->z;
    param.mPosition.x = positionX;
    param.mPosition.y = positionY;
    sead::Vector3f* velocity = source->getVelocity();
    f32 velocityX = velocity->x;
    f32 velocityY = velocity->y;
    param.mVelocity.z = velocity->z;
    param.mVelocity.x = velocityX;
    param.mVelocity.y = velocityY;
    param.mActorUserParam = source->getUserParam();
    if (sSoundMgr->readSound3DInfo(soundId, &soundInfo)) {
        param.mControlFlags = soundInfo.mFlags;
        param.mDecayRatio = soundInfo.mDecayRatio;
        param.mDopplerFactor = soundInfo.mDopplerFactor;
        u8 decayCurve = soundInfo.mDecayCurve;
        if (decayCurve != 1 && decayCurve == 2) {
            param.mDecayCurve = 2;
        } else {
            param.mDecayCurve = 1;
        }
    }
    s32 soundFlags = sSoundMgr->getSoundFlags(soundId);
    s32 controlFlags = param.mControlFlags;
    param.mSoundUserParam = soundFlags;
    s32 newControlFlags = 0x40000000;
    s32 controlFlags2 = param.mControlFlags;
    if ((controlFlags & 1) != 0) newControlFlags = 0x40000001;
    s32 controlFlags3 = param.mControlFlags;
    if ((controlFlags2 & 4) != 0) newControlFlags |= 4;
    GameAudio3DMgr* mgr = mMgr;
    if ((controlFlags3 & 8) != 0) newControlFlags |= 8;
    updateAmbientParam(mgr->mManager, &param, soundId, newControlFlags, ambientParam);
}
