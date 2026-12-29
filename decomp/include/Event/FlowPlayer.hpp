#pragma once

#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Event/EventReceiver.hpp"
#include "Event/FlowPlayerBase.hpp"
#include "Math/Vector.hpp"
#include "Message/SpeakerKind.hpp"
#include "Scene/ColorFade.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class CameraMgr;
class FlowBranchHandler;
class LMS_FlowNode;
class Talker;
namespace sead { class Heap; }

// Plays a flowchart of a .msbf file node by node: messages, questions, and events such as setting a flag, walking an actor or moving the camera.
// 0x148 bytes, as far as is known
class FlowPlayer : public FlowPlayerBase, public sead::IDisposer
{
public:
    SEAD_RTTI_BASE(FlowPlayer);
    FlowPlayer(); // 0030CE3C
    ~FlowPlayer(); // 0030D010
    virtual void start(const sead::SafeString& label); // 0030A0A4 v10
    virtual void end(); // 0030C88C v14
    virtual bool isMessageDone(); // 0030BC78 v18
    virtual s32 executeEvent(); // 0030A5B4 v1C
    virtual s32 evaluateBranch(); // 0030B934 v20
    virtual void beginNode(); // 0030C144 v24
    virtual bool isAtEnd(); // 0054B2D4 v28
    virtual void finish(); // 0030B0F8 v2C
    virtual void closeMessage(); // 0030BCAC v30
    virtual bool showMessage(); // 0030CC80 v34
    virtual bool leaveMessage(); // 0030A1D8 v38
    virtual void updateItemRequest(); // 0030C474 v3C
    virtual Actor* getSpeakerActor(); // 00556060 v44
    virtual bool showSingleMessage(const sead::SafeString& fileName, const sead::SafeString& label); // 0030A370 v48
    CameraMgr* startCamera(sead::Vector3f* position, s32 paramIndex, CameraRequest* request); // 0030A200
    s32 evaluateItemBranch(); // 0030B1D0
    Actor* findActor(s32 number); // 0030C4D0
    bool walkOnRail(s32 rail, s32 isReversed, s32 actor, s32 isWaitSkipped); // 0030C908
    void warpToRail(s32 rail, s32 isAtEnd, s32 actor); // 0030CA68
    bool moveCamera(sead::Vector3f* position); // 0030CBE4
    bool createFlowchart(void* data, sead::Heap* heap); // 00494104
    void destroyFlowchart(); // 00494194
    void requestSceneChange(s8 scene, s32 a2, s32 a3, u8 a4); // 0030A578
    void update(); // 0030A434
    CameraMgr* startTalkCamera(sead::Vector3f* position); // 0030BCC8
    void goToNextNode(s32 branch); // 0030BCD4
    void jumpToFlow(s32 fileIndex, u16 node); // 0030BE08
    void calc(); // 0030C78C

    Talker* mSpeaker; // 1C
    Talker* mMainTalker; // 20
    Talker* mEventTalker; // 24
    CameraRequest mStartCameraRequest; // 28
    CameraRequest mCameraRequest; // 30
    sead::Vector3f mCameraPosition; // 38
    CameraParam mCameraParam; // 44
    u16 mCameraFrames; // 70
    u8 unk72[0x2];
    f32 mCameraOffsetX; // 74
    f32 mCameraOffsetZ; // 78
    u16 mNodeFrames; // 7C
    u16 unk7E; // 7E
    Actor* mCameraActor; // 80
    f32 mWalkSpeed; // 84
    s32 mWalkParam; // 88
    s32 mWalkActor; // 8C
    u8 mMessagePosition; // 90
    u8 unk91[0x3];
    ColorFade mFade; // 94
    bool mIsFadeDone; // CC
    u8 unkCD[0x3];
    s32 mCameraTrailId; // D0
    bool mCameraFollowsWalk; // D4
    bool mIsCameraWaitSkipped; // D5
    bool mIsTrailWaitSkipped; // D6
    bool mIsItemRequested; // D7
    bool mIsItemGiven; // D8
    bool mHasFlowchart; // D9
    bool mIsSceneChangeRequested; // DA
    bool mIsSceneChangeStarted; // DB
    bool mIsSingleMessageShown; // DC
    bool mIsStarted; // DD
    u8 unkDE[0x2];
    s32 unkE0; // E0
    s32 unkE4; // E4
    void* mFlowData; // E8
    u16 mStartNode; // EC
    u16 mNodeIndex; // EE
    LMS_FlowNode* mNode; // F0
    EventReceiver mEventReceiver; // F4
    FlowBranchHandler* mBranchHandler; // 130
    void* mEventHandler; // 134
    s8 mNextScene; // 138
    u8 unk139[0x3];
    s32 mNextSceneArg1; // 13C
    u16 mNextSceneArg2; // 140
    u8 unk142; // 142
    u8 unk143[0x1];
    u8 unk144; // 144
    SpeakerKind mSpeakerKind; // 145
    bool mShowsNumbers; // 146
    bool mReplacesMainTalker; // 147
};
