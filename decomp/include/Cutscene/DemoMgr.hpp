#pragma once

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoAnimKind.hpp"
#include "Cutscene/DemoLightFade.hpp"
#include "Cutscene/DemoLightKind.hpp"
#include "Cutscene/DemoLink.hpp"
#include "Cutscene/DemoMessagePosition.hpp"
#include "Cutscene/DemoMgrRead.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Event/EventReceiver.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoAnimSetting;
class DemoScript;
class Event;
class ModelResource;
namespace sead { class Heap; }

// Plays the cutscenes.
// 0x2428 bytes
class DemoMgr : public sead::IDisposer
{
public:
    DemoMgr(); // 004B8D94
    ~DemoMgr(); // 004B91B8
    void onEventCalc(Event* event); // 004B3948
    static bool isDemoStage(); // 004B083C
    static void createInstance(sead::Heap* heap); // 004B1A6C
    void prepareStage(); // 004B0A0C
    void clear(); // 004B759C
    void loadScript(); // 004B79BC
    void finish(); // 00122DC0
    void update(); // 004B77C4
    DemoActor* getActor(s32 index); // 004B201C
    sead::Matrix34f* getActorNodeMatrix(s32 index, s32 node); // 00582DA4
    f32 getActorFade(s32 index); // 00582C90
    void calcPlaying(); // 004B08FC
    void start(); // 004B1ADC
    void runCommands(); // 004B7810
    static void skip(); // 004B086C
    DemoAnimKind cutAnimKind(sead::BufferedSafeString* name); // 00582DD4
    void readCamera(DemoScript* script, sead::TokenIterator* token); // 004B0DB4
    void readCreate(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B0F04
    void readFinish(DemoScript* script, sead::TokenIterator* token); // 004B144C
    void readSetPos(DemoScript* script, sead::TokenIterator* token); // 004B1580
    void readStopSe(DemoScript* script, sead::TokenIterator* token); // 004B1700
    void readToFlat(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B18A0
    void readEndFlat(DemoScript* script, sead::TokenIterator* token); // 004B1B28
    void readMessage(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B1C20
    void readSetAnim(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B1C34
    void readStartSe(DemoScript* script, sead::TokenIterator* token); // 004B1E7C
    void readMessageCommon(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end, bool isPausing); // 004B5024
    void readAnimEnd(DemoAnimSetting* setting, sead::TokenIterator* token, sead::TokenIterator* end); // 004B55CC
    void readStopEffect(DemoScript* script, sead::TokenIterator* token); // 004B37A8
    void fadeActorEffect(s32 actorIndex, const sead::SafeString& name); // 004B0730
    void showMessage(const sead::SafeString& file, const sead::SafeString& label, s32 speaker, DemoMessagePosition position, s32 frameNum, bool isPausing); // 004B0B3C
    void readBgmStart(DemoScript* script, sead::TokenIterator* token); // 004B2034
    void readFogSetup(DemoScript* script, sead::TokenIterator* token); // 004B21F8
    void readSetPushA(DemoScript* script); // 004B2304
    void readSetScale(DemoScript* script, sead::TokenIterator* token); // 004B23A4
    void readBgmFinish(DemoScript* script, sead::TokenIterator* token); // 004B28BC
    void readStartFade(DemoScript* script, sead::TokenIterator* token); // 004B29B4
    static void readWaitFrame(); // 004B2B84
    void readCameraStop(DemoScript* script, sead::TokenIterator* token); // 004B2BD8
    void readCreateItem(DemoScript* script, sead::TokenIterator* token); // 004B2CF8
    void readSetBasePos(DemoScript* script, sead::TokenIterator* token); // 004B32FC
    void readSetFlatDir(DemoScript* script, sead::TokenIterator* token); // 004B3428
    void readSetItemPos(DemoScript* script, sead::TokenIterator* token); // 004B35D4
    void readChangeAlpha(DemoScript* script, sead::TokenIterator* token); // 004B3B70
    void readChangeUseTR(DemoScript* script, sead::TokenIterator* token); // 004B3D38
    void readMessageWait(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B3EE4
    void readSetFlatAnim(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B3EF8
    void readSetItemAnim(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B4210
    void readSetLightPos(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B449C
    void readStartEffect(DemoScript* script, sead::TokenIterator* token); // 004B44B0
    void readAngleSetting(DemoScript* script, sead::TokenIterator* token); // 004B4650
    void readChangeVolume(DemoScript* script, sead::TokenIterator* token); // 004B47FC
    void readForceCulling(DemoScript* script); // 004B4914
    void readMessageClose(DemoScript* script); // 004B49B4
    void readSetAnimSpeed(DemoScript* script, sead::TokenIterator* token); // 004B4A54
    static void readSetEventFlag(DemoMgr* mgr, DemoScript* script, sead::TokenIterator* token); // 004B4B88
    void readSetFlatParam(DemoScript* script, sead::TokenIterator* token); // 004B4C08
    void readSetNearParam(DemoScript* script, sead::TokenIterator* token); // 004B4DE8
    void readChangeGAParam(DemoScript* script, sead::TokenIterator* token); // 004B4EDC
    void readSetLightPosBg(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B58B4
    void readChangeFogColor(DemoScript* script, sead::TokenIterator* token); // 004B58C8
    void readSetStereoParam(DemoScript* script, sead::TokenIterator* token); // 004B5A7C
    void readSkyColorChange(DemoScript* script, sead::TokenIterator* token); // 004B5BF4
    void readCreateFlatActor(DemoScript* script, sead::TokenIterator* token); // 004B5D70
    void readSetLightPosChar(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end); // 004B6318
    void readChangeLightParam(DemoScript* script, sead::TokenIterator* token); // 004B632C
    void readChangeMapVisible(DemoScript* script, sead::TokenIterator* token); // 004B64B0
    void readSetFlatAnimSpeed(DemoScript* script, sead::TokenIterator* token); // 004B6674
    void readSetFlatMoveSpeed(DemoScript* script, sead::TokenIterator* token); // 004B67A8
    void readSetItemConstrain(DemoScript* script, sead::TokenIterator* token); // 004B68DC
    void readSetLinkEquipment(DemoScript* script, sead::TokenIterator* token); // 004B6B68
    void readSetShadowVisible(DemoScript* script, sead::TokenIterator* token); // 004B7024
    void readChangeTrackVolume(DemoScript* script, sead::TokenIterator* token); // 004B71D0
    void readSetLightDirection(DemoScript* script, sead::TokenIterator* token); // 004B7324
    void setPaintingVisible(s32 paintingIndex, bool isVisible, bool hasPosition, sead::Vector3f* position); // 004B250C
    static void setMapVisible(DemoMgr* mgr, const sead::SafeString& modelName, bool isVisible); // 004B262C
    void readSetLightPosCommon(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end, DemoLightKind lights); // 004B7460
    void setLightPosition(sead::Vector3f* position, s32 lights); // 00582A60
    void setLightDirection(s32 light, f32 angleX, f32 angleY); // 00582CD0

    u8 unk10[0x10];
    sead::Heap* mHeap; // 20
    sead::Heap* mWaitHeap; // 24
    ModelResource* mResource; // 28
    EventReceiver mEventReceiver; // 2C
    sead::FixedSafeString<11> mName; // 68
    DemoLink mLink; // 80
    DemoActor mActorBuffer[15]; // 1D0
    DemoActor* mActors[16]; // 1418
    DemoModel mProps[6]; // 1458
    DemoPainting mLinkPainting; // 1620
    s32 unk16C0; // 16C0
    DemoPainting mPaintingBuffer[3]; // 16C4
    DemoPainting* mPaintings[4]; // 18A4
    sead::PtrArrayImpl mCommands; // 18B4
    void* mCommandBuffer[512]; // 18C0
    sead::PtrArrayImpl mWaitCommands; // 20C0
    void* mWaitCommandBuffer[40]; // 20CC
    CameraAnimPlayer mCameraAnim; // 216C
    DemoLightFade mLightFades[6]; // 2204
    sead::Color4f mActorLightStart; // 2384
    sead::Color4f mActorLightEnd; // 2394
    s32 mActorLightFrameNum; // 23A4
    s32 mActorLightFrame; // 23A8
    bool mIsActorLightFading; // 23AC
    u8 unk23AD[0x3];
    DemoFogFade mFogFade; // 23B0
    u8 mState; // 23C4
    u8 unk23C5[0x3];
    sead::Vector3f mOffset; // 23C8
    s32 mTotalFrame; // 23D4
    s32 mFrame; // 23D8
    s32 mActorNum; // 23DC
    s32 mPropNum; // 23E0
    s32 mPaintingNum; // 23E4
    s32 mNextCourse; // 23E8
    s32 mNextStage; // 23EC
    s32 mNextEntrance; // 23F0
    s32 mMessageFrame; // 23F4
    s32 mForceCullingFrame; // 23F8
    s32 mNumber; // 23FC
    u8 mMessageState; // 2400
    bool mIsPaused; // 2401
    bool mIsFinished; // 2402
    bool mIsSkipped; // 2403
    DemoScreenFade mScreenFade; // 2404
    bool mIsScreenFading; // 2414
    u8 unk2415[0x3];
    sead::Color4f mScreenColor; // 2418
};
