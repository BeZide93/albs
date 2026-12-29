#include "Actor/Actor.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Library/CompareText.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/Fader.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern const char* sBgmNameFieldLight;
extern const char* sBgmNameFieldDark;
extern const char* sBgmNameDungeonGanon;
extern const char* sBgmNameFieldKakariko;

void GameSound3DEngine::update()
{
    mFxSend.Fader::update();
    mBaseFxSend = mFxSend.mValue;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        sead::Vector3f* position = sCameraMgr2->getPosition();
        mCenterHeight = position->y;
    }
}

void Bgm::setUp(s32 soundId)
{
    s32 name[19];
    bool isDark;
    s32 newFlags;
    s32 isLight;
    const char* soundName = sSoundMgr->getSoundName(soundId);
    field<s32>(name, 0x4) = (s32)name + 0xC;
    field<s32>(name, 0x8) = 64;
    u32 playingSoundId = 0;
    field<u8>(name, 0x4B) = playingSoundId;
    void* p = (void*)field<s32>(name, 0x4);
    field<s32>(name, 0x0) = (s32)data_006F6C44;
    const char* chars = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(soundName))->cstr();
    u32 length = 0;
    while (chars[length] != 0) {
        length = (s32)length + 1;
        if ((s32)length <= 0x40000) continue;
    L24:;
        length = playingSoundId;
    L25:;
        s32 v = field<s32>(name, 0x8);
        if (v <= (s32)length) length = v - 1;
        memcpy(p, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(soundName))->cstr(), length);
        field<u8>(p, length) = playingSoundId;
        field<s32>(name, 0x0) = (s32)data_006F5C98;
        if (!containsText(*(sead::SafeString*)name, sBgmNameFieldLight)) {
            const char* sBgmNameFieldKakariko2 = sBgmNameFieldKakariko;
            if (mHandle.isAttachedSound()) {
                nw::snd::internal::BasicSound* sound = mHandle.mSound;
                if (sound) playingSoundId = sound->mSoundId;
                SoundMgr* sSoundMgr2 = sSoundMgr;
                if (!sound) playingSoundId = -1;
                if ((s32)playingSoundId == sSoundMgr2->getSoundId(sBgmNameFieldKakariko2)) goto L50;
            }
            isLight = 0;
            goto L53;
        }
    L50:;
        isLight = 1;
    L53:;
        if (isLight == 0) {
            if (!containsText(*(sead::SafeString*)name, sBgmNameFieldDark)) {
                isDark = containsText(*(sead::SafeString*)name, sBgmNameDungeonGanon);
                if (!isDark) goto L6D;
            }
            isDark = true;
        L6D:;
            if (isDark) {
                newFlags = mFlags | 2;
            } else if (containsText(*(sead::SafeString*)name, "BATTLE_ROOM_FIN")) {
                newFlags = mFlags | 8;
            } else if (containsText(*(sead::SafeString*)name, "BATTLE_ROOM")) {
                newFlags = mFlags | 4;
            } else {
                if (!containsText(*(sead::SafeString*)name, "BOSS")) {
                    if (!containsText(*(sead::SafeString*)name, "BARD")) goto LAD;
                    mFlags |= 64;
                    mKeepsVolumeInTalk = true;
                    mTrackMask = 3;
                    goto LAD;
                }
                mFlags |= 16;
                if (!containsText(*(sead::SafeString*)name, "BOSS_CLEAR")) goto LAD;
                newFlags = mFlags | 32;
            }
            mFlags = newFlags;
        } else {
            mFlags |= 1;
        }
    LAD:;
        if (DemoMgr::isDemoStage() || sSceneMgr->mSceneKind == cSceneKind_Staffroll) mFlags |= 128;
        s32 soundFlags = sSoundMgr->getSoundFlags(soundId);
        if ((soundFlags & 0xC00000) != 0) {
            mKeepsVolumeInTalk = true;
            if ((soundFlags & 0x800000) != 0) mFlags |= 0x200;
        }
        if (mKeepsVolumeInTalk) mMgr->restoreAfterTalk();
        setTrackVolume(mTrackMask, 0, 1.0f);
        setTrackVolume((u16)~mTrackMask, 0, 0.0f);
        mTrackMask = 1;
        return;
    }
    if ((s32)length <= 0x40000) goto L25;
    goto L24;
}
