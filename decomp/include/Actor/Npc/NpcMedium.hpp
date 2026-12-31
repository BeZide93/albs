#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Npc/NpcMediumStateBase.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Math/Vector.hpp"
#include "Scene/ColorFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class ActorParam;
class EnemyMedium;
class NpcAnimEntry;
class NpcMedium;
class NpcParam;
class ObjPictureZelda;
struct S_002CF064;
struct S_002CF114;
struct S_00389584;

// 0x4 bytes, as far as is known
struct S_002CF064
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002CF114
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00389584
{
    s32 unk0; // 0
};

// Yuga in events; mArgs[1] picks the scene: 0 carries off Zelda's picture, 1 takes the place of the beaten boss, 2 is the scene with the pupil and the girl of Sahasrahla.
// 0xa1c bytes
class NpcMedium : public NpcMediumStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
    };

    SEAD_RTTI_OVERRIDE(NpcMedium, NpcMediumStateBase);
    NpcMedium(ActorParam* param); // 0050F5CC
    ~NpcMedium(); // 0050FC60
    virtual void init(); // 0050E298 v14
    virtual bool updateTalkAction(s32 action); // 0050E260 v54
    virtual void onTalkEnd(); // 0050E4E8 v74
    virtual void updateNpc(); // 0050E2EC v90
    virtual void initJoints(); // 0050F564 v94
    void findSahasGirl(); // 0050E5B8
    bool updateZeldaAction(s32 action); // 0050E674
    bool updateAfterBattleAction(s32 action); // 0050E868
    void updateAfterBattle(); // 0050ECC8
    bool updateSahasPupilAction(s32 action); // 0050EEEC
    void findZeldaPicture(); // 0050F444
    void findSahasPupilPicture(); // 0050F4A8
    f32 getAnimFrame(); // 00583BC8
    bool updateWaitAnim(bool isLooking); // 006393F8
    void enterWait(); // 0063974C
    void executeWait(); // 00639CF4
    void enterWalk(); // 006397EC
    void executeWalk(); // 00639D04
    void enterEvent(); // 00639974
    void executeEvent(); // 00639078
    void enterEventEnd(); // 00639B88
    void executeEventEnd(); // 00639694
    void exitEventEnd(s32 next); // 00639B84
    void enterHide(); // 00639700
    void executeHide(); // 00639CF0
    void exitHide(s32 next); // 006396D8

    CameraRequest mCameraRequest; // 98C
    CameraParam mCameraParam; // 994
    ActorHeap unk9C0; // 9C0
    xlink::HandleELink mFireEffect; // 9C4
    ColorFade mFade; // 9CC
    u16 unkA04; // A04
    u16 mLeftHandJoint; // A06
    s32 mPictureId; // A08
    s32 mSahasGirlId; // A0C
    s32 mStep; // A10
    s32 mSubModelRootJoint; // A14
    bool mIsPictureEventStarted; // A18
    u8 unkA19[0x3];
};

EnemyMedium* findMedium(); // 0015C274
bool hideMediums(); // 0015C580
bool startMediums(f32 animFrame); // 00160398
ObjPictureZelda* castToObjPictureZelda(ActorBase* actor); // 00687E28

extern bool sIsMediumFound;
extern sead::SafeString sNpcMediumHandJointName;
extern NpcAnimEntry sNpcMediumSubModelAnimTable[13];
extern NpcParam sNpcMediumParam;
extern sead::Vector3f sNpcMediumCameraTarget;
