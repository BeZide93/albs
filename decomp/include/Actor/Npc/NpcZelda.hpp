#pragma once

#include "Actor/Npc/NpcZeldaStateBase.hpp"
#include "Camera/CameraRequest.hpp"
#include "Scene/ColorFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CameraParam;
class NpcBase;
class NpcZelda;
struct S_00246844;
struct S_NpcZelda_990;
struct S_NpcZelda_994;

// 0x4 bytes, as far as is known
struct S_NpcZelda_994
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_NpcZelda_990
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00246844
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// Zelda in person: the scenes of her talks move the camera, her picture (ObjPictureZelda) and the Bow of Light.
// 0x9f0 bytes
class NpcZelda : public NpcZeldaStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcZelda, NpcZeldaStateBase);
    NpcZelda(ActorParam* a1); // 004DFBCC
    ~NpcZelda(); // 004DFFF0
    virtual void init(); // 004DE094 v14
    virtual bool updateTalkAction(s32 action); // 004DDBD0 v54
    virtual void updateNpc(); // 004DE2F0 v90
    virtual void playAnim(u8 anim, s32 blendFrames); // 004DE8E0 vAC
    bool updateDemoCamera(); // 004DE944
    bool startTriForceCamera(); // 004DEB70
    void waitForPlayer(); // 004DECDC
    bool updatePictureFlash(); // 004DEE88
    bool updateBowOfLight(); // 004DF164
    bool updatePictureRevert(); // 004DF62C
    bool updatePictureCamera(); // 004DF890
    f32 interpolate(s32 action, f32 from, f32 to, f32 rate); // 004DFA60
    void showDemo(bool isShown); // 004DFB2C
    void enterWait(); // 00636A9C
    void executeWait(); // 00637044
    void enterWalk(); // 00636B3C
    void executeWalk(); // 00637054
    void enterEvent(); // 00636CC4
    void executeEvent(); // 006363C8
    void enterEventEnd(); // 00636ED8
    void executeEventEnd(); // 006369E4
    void exitEventEnd(s32 next); // 00636ED4
    void enterHide(); // 00636A50
    void executeHide(); // 00637040
    void exitHide(s32 next); // 00636A28
    static void calcCameraParam(CameraParam* out, NpcZelda* npc, s32 action, f32 rate); // 004DE3E0

    s32 mPrevActionStep; // 98C
    s32 mActionStep; // 990
    s32 mActionTimer; // 994
    s32 unk998; // 998
    ColorFade mColorFade; // 99C
    CameraRequest mCameraRequest; // 9D4
    NpcBase* mDemoZelda; // 9DC
    bool mIsDemoShown; // 9E0
    u8 unk9E1[0x3];
    s32 mPlayerBehindTimer; // 9E4
    s32 mSavedLookTurnMax; // 9E8
    s32 mSavedLookTurnMin; // 9EC
};

extern s32 cActorId_ObjPictureZelda;
extern s32 cActorId_ObjTriForce;
extern s32 cActorId_ObjBowOfLight;
