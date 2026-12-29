#pragma once

#include "Math/Vector.hpp"
#include "Sound/Fader.hpp"
#include "Sound/Sound3DEngine.hpp"
#include "Types.hpp"

class GameAudio3DMgr;
class SoundSource;
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { class SoundAmbientParam; } }

// Volume, pan and pitch of a sound: by its place on the screen where the camera looks down, else around the listener.
// 0x4c bytes
class GameSound3DEngine : public nw::snd::Sound3DEngine
{
public:
    GameSound3DEngine(GameAudio3DMgr* mgr, sead::Vector3f* viewDirection); // 00109D78
    virtual void updateAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, s32 updateFlags, nw::snd::SoundAmbientParam* ambientParam); // 002569FC v10
    void startScreenBased(); // 00109D6C
    void stopScreenBased(); // 002569E0
    void update(); // 00257130
    void setHalfSizePerHeight(f32 size); // 002568A8
    void setFxSend(s32 frames, f32 send); // 002569F4
    void reset(); // 002570F0
    void calculateAmbientParam(s32 soundId, SoundSource* source, nw::snd::SoundAmbientParam* ambientParam); // 002568BC
    void restoreFxSend(s32 frames); // 002570E4
    void setDefaultFxSend(s32 frames, f32 send); // 00256878

    GameAudio3DMgr* mMgr; // 14
    sead::Vector3f* mViewDirection; // 18
    f32 mCenterHeight; // 1C
    f32 mHalfWidthPerHeight; // 20
    f32 mHalfDepthPerHeight; // 24
    Fader mFxSend; // 28
    f32 mDefaultFxSend; // 40
    f32 mBaseFxSend; // 44
    bool mIsScreenBased; // 48
    u8 unk49[0x3];
};
