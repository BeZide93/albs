#include "Sound/BgmMgrBattleRoom.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BgmMgrIsStarting.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void func_00408920();
extern const char* sBgmNameDungeonCastlePlain;
extern const char* sBgmNameBattleRoom;
extern const char* sBgmNameBossDark;
extern const char* sBgmNameEnemyAttack;
extern const char* sBgmNameEscape;

// The music while the doors of a room are shut until all monsters are beaten: 0 and 1 the usual one, 2 the long one; some dungeon music changes to its second track instead.
void BgmMgr::startDoorBattle(s32 kind)
{
    s32 streamInfo[23];
    bool isEnemyBgm;
    s32 usesTracks;
    u32 soundId;
    if (kind >= 3) return;
    if (mCanStart && (s32)(mFlags & 32) == 0 && kind >= 0) {
        if (isPlaying(sead::SafeString(sBgmNameDungeonCastlePlain)) || (isPlayingNameWith(sBgmNameDungeonGanonPlain) && kind == 0)) {
            usesTracks = 1;
        } else {
            usesTracks = 0;
        }
        if (usesTracks == 0) {
            if (!isPlaying(sead::SafeString(sBgmNameEnemyAttack))) {
                isEnemyBgm = isPlaying(sead::SafeString(sBgmNameEscape));
                if (!isEnemyBgm) goto L76;
            }
            isEnemyBgm = true;
        L76:;
            if (!isEnemyBgm) {
                if ((u32)(sStageMgr->mLocation.mCourse - 0x18) > 2) {
                    if (!isPlayingNameWith(sBgmNameDungeonGanonPlain)) {
                        field<s32>(streamInfo, 0x8) = (s32)streamInfo + 16;
                        field<s32>(streamInfo, 0xC) = 32;
                        field<u8>(streamInfo, 0x2F) = 0;
                        field<u8>(streamInfo, 0x10) = 0;
                        field<s32>(streamInfo, 0x4) = (s32)data_006F5BF8;
                        field<s32>(streamInfo, 0x34) = (s32)streamInfo + 0x3C;
                        field<s32>(streamInfo, 0x38) = 32;
                        field<u8>(streamInfo, 0x5B) = 0;
                        field<u8>(streamInfo, 0x3C) = 0;
                        field<s32>(streamInfo, 0x30) = (s32)data_006F5BF8;
                        ((sead::BufferedSafeString*)((s32)streamInfo + 4))->format(sBgmNameBattleRoom);
                        ((sead::BufferedSafeString*)((s32)streamInfo + 0x30))->format(sBgmNameBattleRoomFin);
                        if (kind >= 2) {
                            s32 v12 = field<s32>(streamInfo, 0x8);
                            s32 v13 = ((sead::SafeString*)((s32)streamInfo + 4))->calcLength();
                            s32 v14 = v13;
                            if (v14 < 0) v14 = 0;
                            s32 v15 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_L"))->calcLength();
                            s32 v16 = field<s32>(streamInfo, 0xC) - v14;
                            if (v16 <= v15) v15 = v16 - 1;
                            if (v15 > 0) {
                                field<s32>(streamInfo, 0x0) = v12 + v14;
                                const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_L"))->cstr();
                                memcpy((void*)field<s32>(streamInfo, 0x0), (void*)p, v15);
                                s32 v19 = v14 + v15;
                                if (v19 > v13) field<u8>(v12, v19) = 0;
                            }
                            s32 v20 = field<s32>(streamInfo, 0x34);
                            s32 length = ((sead::SafeString*)((s32)streamInfo + 0x30))->calcLength();
                            s32 appendAt = length;
                            if (appendAt < 0) appendAt = 0;
                            s32 appendNum = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_L"))->calcLength();
                            s32 room = field<s32>(streamInfo, 0x38) - appendAt;
                            if (room <= appendNum) appendNum = room - 1;
                            if (appendNum > 0) {
                                memcpy((void*)(v20 + appendAt), (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("_L"))->cstr(), appendNum);
                                s32 newLength = appendAt + appendNum;
                                if (newLength > length) field<u8>(v20, newLength) = 0;
                            }
                        }
                        pausePlaying(0xF);
                        field<s32>(streamInfo, 0x0) = 1;
                        play(*(sead::SafeString*)((s32)streamInfo + 4), 0xA, false, field<s32>(streamInfo, 0x0));
                        prepare(*(sead::SafeString*)((s32)streamInfo + 0x30));
                    } else {
                        pausePlaying(0xF);
                        const char* sBgmNameBossDark2 = sBgmNameBossDark;
                        field<s32>(streamInfo, 0x0) = 1;
                        play(sBgmNameBossDark2, 0xA, false, field<s32>(streamInfo, 0x0));
                    }
                } else {
                    const char* sBgmNameEnemyAttack2 = sBgmNameEnemyAttack;
                    field<s32>(streamInfo, 0x0) = 1;
                    play(sBgmNameEnemyAttack2, 0xA, false, field<s32>(streamInfo, 0x0));
                }
            }
        } else if (mPlaying.mCount != 0) {
            s32 offset = mPlaying.mOffset;
            s32 end = (s32)((u8*)this + -offset + 0x14);
            Bgm* bgm_ = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
            while ((u32)(s32)bgm_ != (u32)end) {
                field<u16>(streamInfo, 0x0) = 0;
                field<u16>(streamInfo, 0x2) = 0;
                __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)streamInfo + 4), (void*)&func_00408920, 0xD, 4);
                field<f32>(streamInfo, 0x38) = 1.0f;
                field<u8>(streamInfo, 0x3C) = 0x7F;
                field<u8>(streamInfo, 0x3F) = 0;
                field<u16>(streamInfo, 0x3D) = 0;
                nw::snd::internal::BasicSound* sound = bgm_->mHandle.mSound;
                if (sound) soundId = sound->mSoundId;
                SoundMgr* soundMgr = sSoundMgr;
                if (!sound) soundId = -1;
                if (soundMgr->readStreamSoundInfo(soundId, (nw::snd::StreamSoundInfo*)streamInfo) && (field<u16>(streamInfo, 0x0) & 2) != 0) {
                    bgm_->setTrackVolume(1, 0x1E, 0.0f);
                    bgm_->setTrackVolume(2, 0x1E, 1.0f);
                    mFlags |= 64;
                }
                bgm_ = (Bgm*)(field<s32>(bgm_, offset + 0x4) - offset);
            }
        }
        mFlags |= 32;
    }
}
