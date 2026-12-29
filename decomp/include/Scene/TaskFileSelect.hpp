#pragma once

#include "Actor/AreaLoad.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Event/EventReceiver.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/FileSelectCamera.hpp"
#include "Scene/FileSelectStep.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class CameraAnimPlayer;
class Event;
class FileSelectBackground;
class FileSelectBackgroundFlags;
class FileSelectBgmInfo;
class H3dAnimElement;
class H3dCameraAnimation;
class ModelResource;
struct S_00122688_0_C;
struct S_0029BCE4_0;
struct S_0029BD08_0;
struct S_0029BD88_0;
struct S_0029C430_4;
struct S_0029C5C8_0;
struct S_004AC884_7684;
struct S_004AC884_768C;
struct S_004AC884_76A0;
struct S_004AC884_76B4;
struct S_004AC884_76B4_0;
struct S_004AC884_76B4_0_8;
struct S_004CDA94_1C;
struct S_C_006DAA14_118;
struct S_C_006DAA14_BC;
class TaskFileSelect;
class TitleTriforce;
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_00122688_0_C
{
    H3dAnimElement* unk0; // 0
};

// An animation of a camera. The numbers of the elements are 0xFF for what isn't animated.
// 0x24 bytes, as far as is known
class H3dCameraAnimation
{
public:
    u8 unk0[0x4];
    u8 mFlags; // 4
    u8 unk5[0x3];
    f32 mFrameNum; // 8
    H3dAnimElement** mElements; // C
    u8 unk10[0x8];
    u8 mViewType; // 18
    u8 unk19[0x1];
    u8 mPositionElement; // 1A
    u8 mTargetElement; // 1B
    u8 mTwistElement; // 1C
    u8 unk1D[0x1];
    u8 mRotationElement; // 1E
    u8 unk1F[0x2];
    u8 mFovyElement; // 21
    u8 unk22[0x2];
};

// Moves the main camera by a camera animation of a model file.
// 0x98 bytes, as far as is known
class CameraAnimPlayer
{
public:
    CameraAnimPlayer() : mAnimation(NULL), mRequest(0), mSteepness(1.0f), mFrame(0.0f), mSpeed(1.0f), mIsPaused(true), mIsStarted(false) { memset(&mParam, 0, sizeof(mParam)); memset(mBaseView, 0, sizeof(mBaseView)); mBasePosition = mAt = mUp = mOffset = sead::Vector3f(); memset(mBaseProjection, 0, sizeof(mBaseProjection)); mParam.mStereoParam.mLevelDistance = 4.0f; mParam.mStereoParam.mFactor = 0.5f; }
    void setAnimation(s32 index, ModelResource* resource); // 001224C8
    void setDemoAnimation(s32 index); // 001223FC
    void startDemoAnimation(s32 index); // 00122588
    void rewind(); // 00122670
    void updateParam(); // 00122688
    void calc(); // 00122C78
    void stop(); // 00122E08
    bool isFinished(); // 0051D5CC

    H3dCameraAnimation* mAnimation; // 0
    CameraRequest mRequest; // 4
    CameraParam mParam; // C
    f32 mBaseView[4]; // 38
    sead::Vector3f mBasePosition; // 48
    sead::Vector3f mAt; // 54
    sead::Vector3f mUp; // 60
    sead::Vector3f mOffset; // 6C
    f32 mBaseProjection[4]; // 78
    f32 mSteepness; // 88
    f32 mFrame; // 8C
    f32 mSpeed; // 90
    bool mIsPaused; // 94
    bool mIsStarted; // 95
    u8 unk96[0x2];
};

// 0x4 bytes, as far as is known
struct S_C_006DAA14_BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0029C430_4
{
    u8 unk0[0x4];
};

// 0xc1 bytes, as far as is known
struct S_0029BCE4_0
{
    u8 unk0[0xc0];
    s8 unkC0; // C0
};

// 0xf8 bytes, as far as is known
struct S_0029BD08_0
{
    u8 unk0[0xf0];
    u8 unkF0; // F0
    u8 unkF1[0x3];
    CameraAnimPlayer* unkF4; // F4
};

// 0x140 bytes, as far as is known
struct S_0029BD88_0
{
    u8 unk0[0x13c];
    s32 unk13C; // 13C
};

// 0xf8 bytes, as far as is known
struct S_0029C5C8_0
{
    u8 unk0[0xc0];
    s8 unkC0; // C0
    u8 unkC1[0x2f];
    u8 unkF0; // F0
    u8 unkF1[0x3];
    CameraAnimPlayer* unkF4; // F4
};

// 0x4 bytes, as far as is known
struct S_004AC884_7684
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004AC884_768C
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
struct S_004AC884_76A0
{
    S_004AC884_768C* unk0; // 0
    S_004AC884_768C* unk4; // 4
    S_004AC884_768C* unk8; // 8
    S_004AC884_768C* unkC; // C
    S_004AC884_768C* unk10; // 10
    S_004AC884_768C* unk14; // 14
    S_004AC884_768C* unk18; // 18
    S_004AC884_768C* unk1C; // 1C
    S_004AC884_768C* unk20; // 20
    S_004AC884_768C* unk24; // 24
    S_004AC884_768C* unk28; // 28
    S_004AC884_768C* unk2C; // 2C
    S_004AC884_768C* unk30; // 30
    S_004AC884_768C* unk34; // 34
};

// 0xc bytes, as far as is known
struct S_C_006DAA14_118
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_004AC884_76B4
{
    S_004AC884_76B4_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_004AC884_76B4_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_004AC884_76B4_0_8* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_004AC884_76B4_0_8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_004CDA94_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x158 bytes
class TaskFileSelect : public TaskMainGame
{
public:
    enum State {
        cState_Stanby = 0,
        cState_TriForce = 1,
        cState_Wait = 2,
        cState_LogoFadeOut = 3,
        cState_FileSelect = 4,
    };

    SEAD_RTTI_OVERRIDE(TaskFileSelect, TaskMainGame);
    TaskFileSelect(sead::TaskConstructArg* a1); // 0029D43C
    ~TaskFileSelect(); // 0029D990
    virtual void enterScene(); // 0029B930 v60
    virtual void calcScene(); // 0029B698 v64
    virtual void exitScene(); // 0029B8D0 v68
    virtual void prepareGame(); // 0029D1F4 v6C
    void executeStanby(); // 0029B99C
    void startCameraAnimation(); // 0029B9CC
    void enterStanby(); // 0029D0DC
    void requestStage(Event* event); // 0029D164
    void enterTriForce(); // 0029D104
    void executeTriForce(); // 0029CC38
    void enterWait(); // 0029CBF8
    void executeWait(); // 0029D438
    void enterLogoFadeOut(); // 0029D1C0
    void executeLogoFadeOut(); // 0029D0E0
    void enterFileSelect(); // 0029D1B4
    void executeFileSelect(); // 0029CC88

    StateMachine<TaskFileSelect> mStateMachine; // BC
    StageLocation mLocation; // E0
    TitleTriforce* mTriForce; // EC
    FileSelectStep mStep; // F0
    u8 unkF1[0x3];
    CameraAnimPlayer* mCameraAnim; // F4
    ModelResource* mCameraResource; // F8
    EventReceiver mReceiver; // FC
    FileSelectBackground* mBackground; // 138
    s32 mFile; // 13C
    u8 unk140; // 140
    FileSelectCamera mCameraKind; // 141
    u16 unk142; // 142
    bool mIsStageRequested; // 144
    bool mIsFileChanged; // 145
    u8 unk146[0xa];
    u8 mFaderKind; // 150
    u8 unk151[0x3];
    void* mFader; // 154
};

s32 getFieldStage(s32 screen); // 004AC854
bool isLargeFieldStage(s32 stage); // 004ACBFC

extern FileSelectBgmInfo sFileSelectBgmInfo;
extern FileSelectBackgroundFlags sFileSelectBackgroundFlags[27];
extern sead::IDisposer* sFileSelectLayoutMgrDisposer;
