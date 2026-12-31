#pragma once

#include "Math/Vector.hpp"
#include "Sound/PanParam.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DEngine; } }
namespace nw { namespace snd { class Sound3DListener; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class Sound3DParam; } }
namespace nw { namespace snd { class SoundAmbientParam; } }

// Volume, priority, pan, pitch and filter of a sound from its place and speed around the listener.
// 0x14 bytes, as far as is known
class nw::snd::Sound3DEngine
{
public:
    Sound3DEngine(); // 0010C4E4
    virtual void vf00(); // 00408EA4 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void updateAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, nw::snd::SoundAmbientParam* ambientParam); // 00408E40 v08
    virtual s32 getAmbientPriority(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId); // 00408BD8 v0C
    virtual void updateAmbientParam(nw::snd::Sound3DManager* manager, nw::snd::Sound3DParam* param, u32 soundId, s32 updateFlags, nw::snd::SoundAmbientParam* ambientParam); // 00408C50 v10
    static void calculateVolumeAndPriority(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, f32 distance, f32* volume, s32* priority); // 00409940
    static void calculatePanFromAngle(sead::Vector3f* position, f32* outPan, f32* outSurroundPan, f32 interiorSize, f32 distance, f32 panRange, f32 frontAngle, f32 rearAngle, f32 surroundOffset); // 00409610
    static void calculateAngleAndDistance(sead::Vector3f* position, f32* outAngle, f32* outDistanceRatio, f32 distance, f32 interiorSize); // 00409838
    static void calculateBiquadFilterValue(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, f32* outValue, f32 distance); // 004098FC
    static void calculatePan(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, nw::snd::PanParam* panParam, f32* outPan, f32* outSurroundPan); // 00409A00
    static void calculatePitch(nw::snd::Sound3DManager* manager, nw::snd::Sound3DListener* listener, nw::snd::Sound3DParam* param, sead::Vector3f* direction, f32 distance, f32* outPitch); // 00409A64

    nw::snd::PanParam mPanParam; // 4
};
