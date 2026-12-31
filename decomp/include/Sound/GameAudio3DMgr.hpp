#pragma once

#include "Gfx/LookAtCamera.hpp"
#include "Math/Vector.hpp"
#include "Sound/Audio3DMgr.hpp"
#include "Types.hpp"

class ActorBase;
class GameSound3DEngine;
class MainCamera;
class SoundListenerParam;
class SoundSource;
namespace nw { namespace snd { class Sound3DListener; } }
namespace nw { namespace snd { class SoundAmbientParam; } }

// Places the game's sounds around a listener who looks at the screen from the front.
// 0xa4 bytes
class GameAudio3DMgr : public sead::Audio3DMgr
{
public:
    GameAudio3DMgr(); // 001064F8
    void setListenerParam(SoundListenerParam* param); // 0010C58C
    void attachEngine(); // 001064D0
    void update(); // 00257128
    void calculateAmbientParam(s32 soundId, SoundSource* source, nw::snd::SoundAmbientParam* ambientParam); // 002568B4
    void setFxSend(s32 frames, f32 send); // 002569EC
    void reset(); // 00149D44
    void setSonicVelocity(f32 velocity); // 0010B40C
    void setCamera(MainCamera* camera); // 00149D98
    nw::snd::Sound3DListener* resetListener(); // 004091F8
    void stopScreenBased(); // 0014A098
    void startScreenBased(); // 0014A0FC
    void setFxSend_00256870(s32 frames, f32 value); // 00256870
    void setListenerMatrix(sead::Matrix34f* matrix); // 00409250
    void setPlayer(ActorBase* player); // 0014A0F4
    void restoreFxSend(s32 frames); // 002570DC
    void stopScreenBasedInStage(); // 0014A0C0

    GameSound3DEngine* mEngine; // 18
    SoundListenerParam* mDefaultParam; // 1C
    SoundListenerParam* unk20; // 20
    SoundListenerParam* unk24; // 24
    sead::LookAtCamera mCamera; // 28
    sead::Vector3f mViewDirection; // 80
    ActorBase* mPlayer; // 8C
    f32 mFieldOfView; // 90
    f32 mCameraHeight; // 94
    f32 unk98; // 98
    f32 mCameraDistance; // 9C
    bool mIsScreenBased; // A0
    u8 unkA1; // A1
    bool mIsCameraKnown; // A2
    u8 unkA3[0x1];
};
