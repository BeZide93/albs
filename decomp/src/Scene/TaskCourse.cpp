#include "Scene/StrTreeMapDelegate.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorParam.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/CourseWork.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapDungeonParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerColliders.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Camera/CameraLimitAreaMgrCreateArea.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/EffectSystem.hpp"
#include "Event/FadeBgmVolumeAction.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Field/MapEntrance.hpp"
#include "Field/MapField.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrFlags.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Field/StageInfo.hpp"
#include "Field/StageLoad.hpp"
#include "Field/StageOffsetMapNode.hpp"
#include "Field/StagePlacement.hpp"
#include "Field/StrTreeMap.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/DeleteArray.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/FrameHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/UnitHeap.hpp"
#include "Hud/DungeonName.hpp"
#include "Hud/FloorNumber.hpp"
#include "Hud/ItemShortCut.hpp"
#include "Hud/MainGameScene.hpp"
#include "Layout/AnimTouchButton.hpp"
#include "Layout/DemoAButton.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/CompareText.hpp"
#include "Library/EffectEmitterSetFind.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectShaderProgramCommands.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnalogTimer.hpp"
#include "Menu/AreaMapArrow.hpp"
#include "Menu/DemoSkipButton.hpp"
#include "Menu/DestinationIcon.hpp"
#include "Menu/DungeonMap.hpp"
#include "Menu/DungeonMapTexture.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/GuideWindow.hpp"
#include "Menu/ItemGuide.hpp"
#include "Menu/ItemGuideMask.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/ItemSelectBalloon.hpp"
#include "Menu/LinkChecker.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapIcon.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MapSlits.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/Pin.hpp"
#include "Menu/PinMenuWindow.hpp"
#include "Menu/RaceGoalIcon.hpp"
#include "Menu/SRCJudge.hpp"
#include "Menu/SRCMainSystemBase.hpp"
#include "Menu/SRCMedalWindow.hpp"
#include "Menu/SRCResult.hpp"
#include "Menu/SRCResultTimeUp.hpp"
#include "Menu/SRCStart.hpp"
#include "Menu/SRCTimeUp.hpp"
#include "Menu/SelectFrame.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Menu/ShadowLinkMenuWindow.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Message/FlowMessageFile.hpp"
#include "Message/MessageFileMapNode.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/ArchiveResource.hpp"
#include "Resource/BackgroundLoadRequest.hpp"
#include "Resource/BackgroundLoadThread.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Resource/MainFileDevice.hpp"
#include "Resource/ModelResource.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/ActorCircle.hpp"
#include "Scene/AreaSceneEnv.hpp"
#include "Scene/ColorSet.hpp"
#include "Scene/FileSelectBackgroundStates.hpp"
#include "Scene/SceneEnv.hpp"
#include "Scene/SceneEnvScope.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/SharedWindowTable.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskCourse.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Sound/StageSoundKind.hpp"
#include "System/Byaml.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskMgrDestruction.hpp"
#include "System/TreeMapNodeColor.hpp"
#include "Types.hpp"

void func_001BAA38();
void func_001BAABC();
void func_002DFF6C();
void func_0063ADA0();
void func_0063ADE0();
extern u8 data_006F4F98[];
extern s32 data_006F7BF0[];
extern s32 data_006F7BFC[];

void TaskCourse::exit()
{
    sStageMgr->exitCourse();
    sWorldRenderer->mDrawables.mPtrNum = 0;
}

void TaskCourse::enter()
{
    sSoundMgr->onCourseEnter();
}

void TaskCourse::prepare()
{
    sead::TaskClassId classId;
    sSleepMgr->startScenePreparation();
    sGameResourceMgr->resetCourseHeap();
    sStageMgr->prepareCourse();
    classId.mFactory = (s32)&createTaskStage;
    classId.mType = 2;
    sead::TaskCreateArg createArg(&classId);
    createArg.mParent = this;
    mStage = (TaskStage*)createSiblingTask(&createArg);
}

TaskCourse::TaskCourse(sead::TaskConstructArg* a1)
    : sead::CalculateTask(a1, "TaskCourse")
{
    mStage = NULL;
    sSleepMgr->startScenePreparation();
}

void ShadowLinkMenu::exitCourse()
{
    SRCMainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) mainSystemBase->requestOut();
    SRCMedalWindow* medalWindow = mMedalWindow;
    if (medalWindow) medalWindow->giveUpInput();
    mJudge = NULL;
    mMainSystemBase = NULL;
    mStart = NULL;
    mResult = NULL;
    mMedalWindow = NULL;
    mTimeUp = NULL;
    unk40 = NULL;
    mResultTimeUp = NULL;
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        MenuMgr* sMenuMgr2 = sMenuMgr;
        MainSystemBase* mainSystemBase2 = sMenuMgr2->mMainSystemBase;
        s32 flags = mainSystemBase2->mFlags | 1;
        mainSystemBase2->mFlags = flags;
        sMenuMgr2->mMainSystemBase->mFlags = flags | 2;
    }
}

void ShadowLinkMenu::prepareCourse()
{
    SRCStart* start;
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        SRCJudge* judge = new SRCJudge();
        mJudge = judge;
        ((LayoutWindow*)judge)->addToDrawList(2);
        SRCMainSystemBase* mainSystemBase2 = new SRCMainSystemBase();
        mMainSystemBase = mainSystemBase2;
        ((LayoutWindow*)mainSystemBase2)->addToDrawList(4);
        mMainSystemBase->mNextState = 1;
        mResult = new SRCResult();
        mMedalWindow = new SRCMedalWindow();
        start = new SRCStart();
        ((LayoutWindow*)start)->addToDrawList(8);
        mStart = start;
        SRCTimeUp* timeUp = new SRCTimeUp();
        mTimeUp = timeUp;
        field<u8>(timeUp, 0xE) = 1;
        unk40 = new C_006F1BC0();
        mResultTimeUp = new SRCResultTimeUp();
        MenuMgr* sMenuMgr2 = sMenuMgr;
        MainSystemBase* mainSystemBase = sMenuMgr2->mMainSystemBase;
        s32 flags = mainSystemBase->mFlags & ~1;
        mainSystemBase->mFlags = flags;
        sMenuMgr2->mMainSystemBase->mFlags = flags & ~2;
    }
    unk13 = 0;
}

// Waits for new lights.
void LightMgr::exitCourse()
{
    mIsStopped = true;
}

void LightMgr::prepareCourse()
{
    mIsStopped = true;
}

void CourseInfo::exitCourse(s32 course)
{
    typedef void (sead::StrTreeMap::*ClearNode)(sead::StrTreeMapNode*);

    saveFlags(course);

    if (mStageOffsets.mWork != NULL) {
        sead::StrTreeMapDelegate clearNode;
        clearNode.unk0 = (s32)data_006F7BFC;
        clearNode.mObject = &mStageOffsets;
        (ClearNode&)clearNode.mFunction = (ClearNode)&sead::StrTreeMap::onClearNode_00687588;
        if (mStageOffsets.mRoot != NULL) mStageOffsets.mRoot->callForEach_00688160(&clearNode);
        mStageOffsets.mSize = 0;
        mStageOffsets.mRoot = NULL;

        // All nodes are free again.
        StageOffsetMapNode* nodes = (StageOffsetMapNode*)mStageOffsets.mWork;
        s32 last = mStageOffsets.mCapacity - 1;
        mStageOffsets.mFreeNodes = (sead::StrTreeMapNode*)nodes;
        for (s32 i = 0; i < last; i++) *(StageOffsetMapNode**)&nodes[i] = &nodes[i + 1];
        *(StageOffsetMapNode**)&nodes[last] = NULL;

        deleteArray(nodes);
        mStageOffsets.mCapacity = 0;
        mStageOffsets.mFreeNodes = NULL;
        mStageOffsets.mWork = NULL;
    }

    if (mIcons.mIcons != NULL) {
        deleteArray(mIcons.mIcons);
        mIcons.mIcons = NULL;
        mIcons.mNum = 0;
    }
    if (mOtherWorldIcons.mIcons != NULL) {
        deleteArray(mOtherWorldIcons.mIcons);
        mOtherWorldIcons.mIcons = NULL;
        mOtherWorldIcons.mNum = 0;
    }
    if (mClips != NULL) {
        deleteArray(mClips);
        mClips = NULL;
        mClipNum = 0;
    }
    if (mKinStaNums != NULL) {
        deleteArray(mKinStaNums);
        mKinStaNums = NULL;
        mAreaNum = 0;
    }
}

void CourseInfo::createStageInfos(s32 num)
{
    if (num > 0) {
        void* p = operator new[]((num << 5) + 8, NULL, 4);
        if (p) {
            field<s32>(p, 0x0) = 32;
            field<s32>(p, 0x4) = num;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x8, (void*)&func_001BAABC, 32, num);
            p = (u8*)p + 0x8;
        }
        if (p) {
            mStageInfos = (StageInfo*)p;
            mStageInfoNum = num;
        }
    }
    mStageNum = num;
}

// Loads the course's .byaml file: floors, offsets of the stages, clips, Maiamai and the icons of both worlds.
void CourseInfo::prepareCourse(s32 course, s32 stageNum)
{
    GameLoadArg loadArg;
    s32 b70[3];
    s32 environmentName[3];
    f32 x16;
    f32 x17;
    f32 x18;
    s32 v13;
    s32 v;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 isDarkWorld;
    sead::StrTreeMapNode* newNode;
    s8 v55;
    s32 p32;
    S_00687F18__18* offset;
    GameResource* byaml;
    loadFlags(course);
    switch (course) {
    case 1: case 3: case 5: case 13: case 14: case 15: case 16: case 17: case 19: case 20: case 21: case 23: case 24: case 25: case 26:
        isDarkWorld = 1;
        break;
    case 0: case 2: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 18: case 22: default:
        isDarkWorld = 0;
        break;
    }
    field<s32>(b70, 0x8) = isDarkWorld;
    s32 isField = (u32)course <= 5 || (u32)(course - 0x16) <= 4 ? 1 : 0;
    s32 isDungeon = (u32)(course - 9) <= 0xC ? 1 : 0;
    if (stageNum > 0) {
        void* nodes = operator new[](stageNum * 0x6C, NULL, 4);
        if (nodes) {
            mStageOffsets.mCapacity = stageNum;
            mStageOffsets.mFreeNodes = (sead::StrTreeMapNode*)nodes;
            if (stageNum - 1 > 0) {
                s32 nodeOffset = 0;
                s32 nodeCount = stageNum - 1;
                do {
                    nodeCount--;
                    field<s32>(nodes, nodeOffset * 4) = (s32)((u8*)nodes + nodeOffset * 4 + 0x6C);
                    nodeOffset += 0x1B;
                } while (nodeCount != 0);
            }
            field<s32>(nodes, stageNum * 108 - 0x6C) = 0;
            mStageOffsets.mWork = nodes;
        }
    }
    sead::FixedSafeString<256> string;
    getEnvironmentName(((sead::SafeString*)environmentName), course);
    string.format("Byaml/%s_course.byaml", ((sead::SafeString*)environmentName)->cstr());
    loadArg.mInstanceHeap = NULL;
    field<s32>(&loadArg, 0x0) = (s32)data_006F5988;
    loadArg.mLoadDataHeap = NULL;
    loadArg.mInstanceAlignment = 32;
    loadArg.mLoadDataAlignment = 0;
    loadArg.mLoadDataBufferSize = 0;
    loadArg.mLoadDataBuffer = NULL;
    loadArg.mFactory = NULL;
    loadArg.mDevice = NULL;
    loadArg.mDivSize = 0;
    new (&loadArg.mFolder) sead::SafeString("World");
    loadArg.mLevel = 7;
    loadArg.mCopiesData = false;
    loadArg.mArchive = -1;
    const char* stringTop = string.mStringTop;
    loadArg.unk36 = 0xF;
    loadArg.mPath.mStringTop = stringTop;
    loadArg.mIsUnlisted = true;
    byaml = sGameResourceMgr->load(&loadArg);
    ByamlIter root(byaml->mRawData);
    if (isField != 0) {
        loadKinSta(&root);
        field<s32>(&string, 0x28) = 0;
        field<s32>(&string, 0x2C) = 32;
        field<s32>(&string, 0x24) = 0;
        field<s32>(&string, 0x38) = 0;
        new ((void*)&string.mBuffer[16]) sead::SafeString((const char*)data_006C57E0);
        field<s32>(&string, 0x30) = 0;
        field<s32>(&string, 0x34) = 0;
        field<s32>(&string, 0x3C) = 0;
        field<s32>(&string, 0x40) = 0;
        field<s32>(&string, 0x44) = 0;
        new ((void*)&string.mBuffer[60]) sead::SafeString("World");
        string.mBuffer[68] = 7;
        string.mBuffer[70] = 0;
        string.mBuffer[71] = 0;
        string.mBuffer[72] = 0;
        s32 v16 = field<s32>(b70, 0x8);
        string.mBuffer[69] = -1;
        string.mBuffer[72] = 1;
        field<s32>(&string, 0x20) = (s32)(v16 != 0 ? (void*)"Byaml/FieldLight_course.byaml" : (void*)"Byaml/FieldDark_course.byaml");
        string.mBuffer[70] = 0xF;
        GameResource* otherWorldByaml = sGameResourceMgr->load((GameLoadArg*)&string.mBuffer[16]);
        new (&string.mBufferSize) ByamlIter(otherWorldByaml->mRawData);
        loadIcons(&mOtherWorldIcons, (ByamlIter*)&string.mBufferSize, field<s32>(b70, 0x8) ^ 1);
    }
    if (isDungeon != 0) {
        s32 escapeStage = 0x11;
        s32 v20 = v & ~0xFF;
        s32 v21 = (u32)v13 >> 16 << 16 & ~0xFF0000 | 0x10000 & 0xFF0000;
        switch (course - 9) {
        case 0:
            escapeStage = 0x13;
            goto L108;
        case 1:
            escapeStage = 0x22;
            goto L108;
        case 2:
            v22 = 3;
            v23 = (u32)v21 >> 16 << 16;
            escapeStage = 2;
            break;
        case 4:
            escapeStage = 0x13;
            v20 = v20 & ~0xFF | 1;
            v21 = (u32)v21 >> 16 << 16 | 5;
            goto L108;
        case 5:
            escapeStage = 32;
            v20 = v20 & ~0xFF | 1;
            goto L108;
        case 6:
            escapeStage = 0;
            v20 = v20 & ~0xFF | 1;
            v21 = (u32)v21 >> 16 << 16 | 0xA;
            goto L108;
        case 7:
            v22 = 5;
            escapeStage = 0xF;
            v23 = (u32)v21 >> 16 << 16;
            v20 = v20 & ~0xFF | 1;
            break;
        case 8:
            v24 = v20 & ~0xFF;
            v25 = 1;
            escapeStage = 4;
            goto L107;
        case 9:
            v22 = 2;
            v23 = (u32)v21 >> 16 << 16;
            escapeStage = 0x1E;
            break;
        case 10:
            v22 = 6;
            escapeStage = 0x22;
            v23 = (u32)v21 >> 16 << 16;
            v20 = v20 & ~0xFF | 1;
            break;
        case 11: case 12:
            v24 = v20 & ~0xFF;
            v25 = 1;
            goto L107;
        case 3: default:
            goto L108;
        }
        v21 = v23 | v22;
        goto L108;
    L107:;
        v20 = v25 | v24;
    L108:;
        StageMgr* sStageMgr2 = sStageMgr;
        field<s32>(sStageMgr2, 0x30) = v20;
        sStageMgr2->mEscapeLocation.mStage = escapeStage;
        field<s32>(sStageMgr2, 0x38) = v21;
    }
    new (b70) ByamlIter();
    bool v26 = root.tryGetIterByKey((ByamlIter*)b70, "FLR");
    if (v26) {
        field<s32>(&string, 0x0) = 1;
        bool v28 = ((ByamlIter*)b70)->tryGetIntByIndex((s32*)&string, 0);
        if (v28) mBottomFloor = field<s32>(&string, 0x0);
        bool v30 = ((ByamlIter*)b70)->tryGetIntByIndex((s32*)&string, 1);
        if (v30) mTopFloor = field<s32>(&string, 0x0);
        bool v32 = ((ByamlIter*)b70)->tryGetIntByIndex((s32*)&string, 2);
        if (v32) mMarkedFloor = field<s32>(&string, 0x0);
        bool v34 = ((ByamlIter*)b70)->tryGetIntByIndex((s32*)&string, 3);
        if (v34) mHiddenFloor = field<s32>(&string, 0x0);
        bool v36 = ((ByamlIter*)b70)->tryGetIntByIndex((s32*)&string, 4);
        if (v36) mHiddenFloorFlag = field<s32>(&string, 0x0);
    }
    ByamlIter stageSet;
    bool v38 = root.tryGetIterByKey(&stageSet, "SET");
    if (v38) {
        s32 size = stageSet.getSize();
        s32 stage = 0;
        field<s32>(&string, 0x2C) = size;
        if (size > 0) {
            field<s32>(&string, 0x1C) = (s32)data_006F4F98;
            do {
                new ((void*)&string.mBuffer[52]) ByamlIter();
                bool v40 = stageSet.tryGetIterByIndex((ByamlIter*)&string.mBuffer[52], stage);
                if (!v40) break;
                field<s32>(&string, 0x108) = 0;
                bool v42 = ((ByamlIter*)&string.mBuffer[52])->tryGetStringByKey((const char**)&string.mBuffer[252], "NME");
                if (v42) {
                    new ((void*)&string.mBuffer[44]) ByamlIter();
                    bool v44 = ((ByamlIter*)&string.mBuffer[52])->tryGetIterByKey((ByamlIter*)&string.mBuffer[44], "POS");
                    if (v44) {
                        field<f32>(&string, 0x0) = 0.0f;
                        bool v46 = ((ByamlIter*)&string.mBuffer[44])->tryGetFloatByIndex((f32*)&string, 0);
                        if (v46) x16 = field<f32>(&string, 0x0);
                        bool v48 = ((ByamlIter*)&string.mBuffer[44])->tryGetFloatByIndex((f32*)&string, 1);
                        if (v48) x17 = field<f32>(&string, 0x0);
                        bool v50 = ((ByamlIter*)&string.mBuffer[44])->tryGetFloatByIndex((f32*)&string, 2);
                        if (v50) x18 = field<f32>(&string, 0x0);
                    }
                    f32 x32 = field<f32>(&string, 0x108);
                    field<s32>(&string, 0x30) = (s32)data_006F5988;
                    field<f32>(&string, 0x34) = x32;
                    if (mStageOffsets.mCapacity <= mStageOffsets.mSize) {
                        sead::StrTreeMapNode* root2 = mStageOffsets.mRoot;
                        if (root2) {
                        L1E9:;
                            for (;;) {
                                vcall<void>((&string.mBuffer[36]), 0x8);
                                const char* p2 = ((sead::SafeString*)&string.mBuffer[36])->cstr();
                                const char* p3 = root2->mKey.cstr();
                                if (p2 == p3) break;
                                s32 v54 = field<s32>(&string, 0x34);
                                s32 j = 0;
                                for (;;) {
                                    v55 = field<s8>(v54, j);
                                    if (v55 == 0 && p3[j] == 0) goto L20D;
                                    if (v55 == 0) break;
                                    p32 = (s8)p3[j];
                                    if (p32 != 0) {
                                        if (v55 < p32) break;
                                        if (v55 <= p32) {
                                            j++;
                                            if (0x40000 > j) continue;
                                            goto L20D;
                                        }
                                    }
                                    root2 = root2->mRight;
                                L214:;
                                    if (root2) goto L1E9;
                                    goto L216;
                                }
                                root2 = root2->mLeft;
                                goto L214;
                            }
                        L20D:;
                            if (!root2) goto L219;
                            offset = &root2->unk18;
                            goto L217;
                        }
                    L216:;
                        offset = NULL;
                    L217:;
                        if (offset) {
                            (f32&)offset->unk0 = x16;
                            field<f32>(offset, 0x4) = x17;
                            field<f32>(offset, 0x8) = x18;
                        }
                    } else {
                        sead::StrTreeMapNode* freeNodes = mStageOffsets.mFreeNodes;
                        if (!freeNodes) {
                            newNode = NULL;
                        } else {
                            mStageOffsets.mFreeNodes = (sead::StrTreeMapNode*)freeNodes->unk0;
                            freeNodes->mLeft = NULL;
                            new (&freeNodes->mKey) sead::SafeString((const char*)data_006C57E0);
                            freeNodes->mRight = NULL;
                            freeNodes->mColor = cTreeMapNodeColor_Red;
                            (f32&)freeNodes->unk0 = field<f32>(&string, 0x1C);
                            (f32&)freeNodes->unk18.unk0 = x16;
                            field<f32>(freeNodes, 0x1C) = x17;
                            field<f32>(freeNodes, 0x20) = x18;
                            field<s32>(freeNodes, 0x24) = (s32)&mStageOffsets;
                            freeNodes->unk68 = 0;
                            field<s32>(&string, 0x48) = (s32)&string.mBuffer[36];
                            s32 keyLength = ((sead::SafeString*)&string.mBuffer[36])->calcLength();
                            s32 v57 = field<s32>(&string, 0x30);
                            s32 v58 = field<s32>(&string, 0x48);
                            if (0x41 <= keyLength) keyLength = 64;
                            ((void (*)(s32))field<s32>(v57, 0x8))(v58);
                            memcpy(&freeNodes->unk18.unk10, (void*)field<s32>(&string, 0x34), keyLength);
                            field<u8>(freeNodes, keyLength + 0x28) = 0;
                            newNode = freeNodes;
                            freeNodes->mKey.mStringTop = (const char*)&freeNodes->unk18.unk10;
                        }
                        mStageOffsets.mSize++;
                        sead::StrTreeMapNode* newRoot = mStageOffsets.insert(mStageOffsets.mRoot, newNode);
                        mStageOffsets.mRoot = newRoot;
                        newRoot->mColor = cTreeMapNodeColor_Black;
                    }
                }
            L219:;
                stage++;
            } while (stage < field<s32>(&string, 0x2C));
        }
    }
    ByamlIter clips;
    bool v64 = root.tryGetIterByKey(&clips, "CLP");
    if (v64) {
        s32 size3 = clips.getSize();
        if (size3 > 0) {
            void* clipsMemory = operator new[](size3 << 2, NULL, 4);
            if (clipsMemory) __aeabi_vec_ctor_nocookie_nodtor(clipsMemory, (void*)&func_002DFF6C, 4, size3);
            if (clipsMemory) {
                mClips = (DungeonMapClip*)clipsMemory;
                mClipNum = size3;
            }
        }
        for (s32 clip = 0; clip < size3; clip++) {
            new (&string.mBufferSize) ByamlIter();
            bool v68 = clips.tryGetIterByIndex((ByamlIter*)&string.mBufferSize, clip);
            if (!v68) break;
            field<s32>(&string, 0x10) = 0;
            bool v70 = ((ByamlIter*)&string.mBufferSize)->tryGetIntByIndex((s32*)&string.mBuffer[4], 0);
            if (v70) ((u32)mClipNum > (u32)clip ? &mClips[clip] : mClips)->mFloor = field<s32>(&string, 0x10);
            bool v72 = ((ByamlIter*)&string.mBufferSize)->tryGetIntByIndex((s32*)&string.mBuffer[4], 1);
            if (v72) ((u32)mClipNum > (u32)clip ? &mClips[clip] : mClips)->mIndex = field<s32>(&string, 0x10);
        }
    }
    loadIcons(&mIcons, &root, field<s32>(b70, 0x8));
}

// Counts the Maiamai that are not found yet, for each area.
void CourseInfo::loadKinSta(ByamlIter* root)
{
    s32 area[2];
    s32 index[2];
    void* numsMemory = operator new[](0x24, NULL, 4);
    if (numsMemory) {
        __aeabi_vec_ctor_nocookie_nodtor(numsMemory, (void*)&func_0013497C, 4, 9);
        if (numsMemory) {
            mKinStaNums = (s32*)numsMemory;
            mAreaNum = 9;
        }
    }
    __aeabi_memclr(mKinStaNums, mAreaNum << 2);
    ByamlIter kinStas;
    if (root->tryGetIterByKey(&kinStas, "KST")) {
        s32 size = kinStas.getSize();
        for (s32 i = 0; size > i; i++) {
            ByamlIter kinSta;
            if (!kinStas.tryGetIterByIndex(&kinSta, i)) break;
            field<s32>(index, 0x0) = 0;
            if (kinSta.tryGetIntByIndex((s32*)index, 0)) {
                field<s32>(area, 0x0) = 0;
                if (kinSta.tryGetIntByIndex((s32*)area, 1)) {
                    s32 kinStaIndex = field<s32>(index, 0x0);
                    if ((s32)(mKinStaFlags[((u32)kinStaIndex >> 5)] & lsl(1, kinStaIndex & 0x1F)) == 0) {
                        s32 areaIndex = field<s32>(area, 0x0);
                        s32* kinStaNums = mKinStaNums;
                        if ((u32)mAreaNum > (u32)areaIndex) kinStaNums = &kinStaNums[areaIndex];
                        (*kinStaNums)++;
                        mKinStaAreas[field<s32>(index, 0x0)] = field<s32>(area, 0x0);
                    }
                }
            }
        }
    }
}

void CourseInfo::loadIcons(MapIconBuffer* icons, ByamlIter* root, bool isDarkWorld)
{
    s32 b20a4;
    f32 b10a4;
    f32 ba4;
    const char* b6c;
    s32 kindFlags;
    f32 x;
    void* message;
    ByamlIter iconList;
    if (root->tryGetIterByKey(&iconList, "ICN")) {
        s32 size = iconList.getSize();
        if (size > 0) {
            void* iconsMemory = operator new[](size * 7 << 3, NULL, 4);
            if (iconsMemory) __aeabi_vec_ctor_nocookie_nodtor(iconsMemory, (void*)&func_001BAA38, 0x38, size);
            void* newIcons = iconsMemory;
            if (newIcons) icons->mIcons = (MapIcon*)iconsMemory;
            if (newIcons) icons->mNum = size;
            s32 i = 0;
            s32 v4 = i;
            do {
                MapIcon* mapIcon = &icons->mIcons[i];
                ByamlIter icon;
                if (!iconList.tryGetIterByIndex(&icon, i)) break;
                ByamlIter position;
                if (icon.tryGetIterByKey(&position, "POS")) {
                    ba4 = 0.0f;
                    if (position.tryGetFloatByIndex(&ba4, 0)) mapIcon->mPosition.x = ba4;
                    if (position.tryGetFloatByIndex(&ba4, 1)) mapIcon->mPosition.y = ba4;
                    if (position.tryGetFloatByIndex(&ba4, 2)) mapIcon->mPosition.z = ba4;
                }
                ByamlIter screenPosition;
                if (icon.tryGetIterByKey(&screenPosition, "SCR")) {
                    b10a4 = 0.0f;
                    if (screenPosition.tryGetFloatByIndex(&b10a4, 0)) mapIcon->mScreenPosition.x = b10a4;
                    if (screenPosition.tryGetFloatByIndex(&b10a4, 1)) mapIcon->mScreenPosition.y = b10a4;
                }
                ByamlIter args;
                if (icon.tryGetIterByKey(&args, "ARG")) {
                    b20a4 = v4;
                    if (args.tryGetIntByIndex(&b20a4, 0)) {
                        switch (b20a4) {
                        case 0:
                            kindFlags = 0x20000001;
                            break;
                        case 1:
                            kindFlags = 0x20000002;
                            break;
                        case 2:
                            kindFlags = 0x20000004;
                            break;
                        case 3:
                            kindFlags = 0x20000008;
                            break;
                        case 4:
                            kindFlags = 16;
                            break;
                        case 5:
                            kindFlags = 32;
                            break;
                        case 6:
                            kindFlags = 64;
                            break;
                        case 7:
                            kindFlags = 128;
                            break;
                        case 8:
                            kindFlags = 0x100;
                            break;
                        case 9:
                            kindFlags = 0x10000200;
                            break;
                        case 10:
                            kindFlags = 0x10000400;
                            break;
                        case 11:
                            kindFlags = 0x20000800;
                            break;
                        case 12:
                            kindFlags = 0x20001000;
                            break;
                        case 20:
                            kindFlags = 0x100000;
                            break;
                        case 21:
                            kindFlags = 0x200000;
                            break;
                        case 22:
                            kindFlags = 0x400000;
                            break;
                        case 13: case 14: case 15: case 16: case 17: case 18: case 19: default:
                            kindFlags = 0x40000000;
                            break;
                        }
                        mapIcon->mKindFlags = kindFlags;
                    }
                    if (args.tryGetIntByIndex(&b20a4, 1)) mapIcon->mFloor = b20a4;
                    if (args.tryGetIntByIndex(&b20a4, 2)) mapIcon->unk28 = b20a4;
                    if (args.tryGetIntByIndex(&b20a4, 3)) mapIcon->unk2C = b20a4;
                    if (args.tryGetIntByIndex(&b20a4, 4)) mapIcon->mFlagKinds[0] = b20a4;
                    if (args.tryGetIntByIndex(&b20a4, 5)) mapIcon->mFlagKinds[1] = b20a4;
                    if (args.tryGetIntByIndex(&b20a4, 6)) mapIcon->mFlagNums[0] = b20a4;
                    if (args.tryGetIntByIndex(&b20a4, 7)) mapIcon->mFlagNums[1] = b20a4;
                    if (isDarkWorld) {
                        mapIcon->mIsDarkWorld = true;
                    } else {
                        mapIcon->mIsDarkWorld = v4;
                    }
                }
                b6c = (const char*)v4;
                if (icon.tryGetStringByKey(&b6c, "MSG")) {
                    void* messageMemory = operator new(0xC);
                    if (messageMemory) {
                        message = messageMemory;
                        s32 v25 = (s32)b6c;
                        const char* p6 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v25))->cstr();
                        s32 j = 0;
                        while (p6[j] != 0) {
                            j++;
                            if (j <= 0x40000) continue;
                        L12B:;
                            j = v4;
                        L12C:;
                            s32 v26 = j + 1;
                            void* p7 = operator new[](v26, NULL, 4);
                            if (p7) memset(p7, 0, v26);
                            void* p8 = p7;
                            const char* p9 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v25))->cstr();
                            s32 k = 0;
                            while (p9[k] != 0) {
                                k++;
                                if (k <= 0x40000) continue;
                            L147:;
                                k = v4;
                            L148:;
                                field<s32>(message, 0x4) = (s32)p8;
                                s32 v29 = k + 1;
                                field<s32>(message, 0x8) = v29;
                                field<s32>(message, 0x0) = (s32)data_006F7088;
                                if (v29 > 0) {
                                    field<u8>(p8, v29 - 0x1) = v4;
                                } else {
                                    field<s32>(message, 0x4) = v4;
                                    field<s32>(message, 0x8) = v4;
                                }
                                field<s32>(message, 0x0) = (s32)data_006F6AD8;
                                void* p10 = (void*)field<s32>(message, 0x4);
                                const char* p11 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v25))->cstr();
                                s32 m = 0;
                                while (p11[m] != 0) {
                                    m++;
                                    if (m <= 0x40000) continue;
                                L166:;
                                    m = v4;
                                L167:;
                                    s32 v30 = field<s32>(message, 0x8);
                                    if (v30 <= m) m = v30 - 1;
                                    memcpy(p10, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v25))->cstr(), m);
                                    field<u8>(p10, m) = v4;
                                    goto L176;
                                }
                                if (m <= 0x40000) goto L167;
                                goto L166;
                            }
                            if (k <= 0x40000) goto L148;
                            goto L147;
                        }
                        if (j <= 0x40000) goto L12C;
                        goto L12B;
                    }
                    message = NULL;
                L176:;
                    mapIcon->mMessage = (sead::BufferedSafeString*)message;
                }
                mapIcon->mIndex = i;
                i++;
            } while (i < size);
        }
    }
}

void CourseInfo::setStage(s32 stage)
{
    StageInfo* stageInfos = mStageInfos;
    if ((u32)mStageInfoNum > (u32)stage) stageInfos = &stageInfos[stage];
    mStageInfo = stageInfos;
}

void PlayerObjectMgr::exitCourse()
{
    mPlayer->exitCourse();
}

void PlayerObject::prepareCourse()
{
    mStateMgr->prepareCourse();
    Course course = sStageMgr->mLocation.mCourse;
    Course v2 = course;
    s32 v3 = 7;
    if (v2 != v3) {
        v2 = course;
        v3 = 0x25;
    }
    mItems.enterCourse(v2 == v3 ? 1 : 0);
    mColliders->prepareCourse();
    func_003521A8(&mEventPlayer, sStageMgr->mLocation.mCourse);
}

// Kind 0 comes from the region's folder, 1 and 3 from the language's, 2 and 4 from Archive; 3 may be missing, 4 gets a heap of its own.
void GameResourceMgr::loadArchive(u8 kind, const sead::SafeString& name)
{
    s32 path6[67];
    s32 path4[67];
    s32 path3[67];
    s32 path2[67];
    s32 text[2];
    GameLoadArg loadArg;
    s32 path[67];
    sead::Heap* currentHeap2;
    sead::ExpHeap* expHeap;
    s32 level;
    const char* pathTop;
    const char* p;
    const char* p3;
    const char* stringTop2;
    bool isDone;
    const char* p6;
    loadArg.mInstanceHeap = NULL;
    new (&loadArg) sead::SafeString((const char*)data_006C57E0);
    loadArg.mLoadDataHeap = NULL;
    loadArg.mInstanceAlignment = 32;
    loadArg.mLoadDataBufferSize = 0;
    loadArg.mLoadDataAlignment = 0;
    loadArg.mLoadDataBuffer = NULL;
    loadArg.mFactory = NULL;
    loadArg.mDevice = NULL;
    loadArg.mDivSize = 0;
    new (&loadArg.mFolder) sead::SafeString("World");
    loadArg.mLevel = 7;
    loadArg.mArchive = 4;
    loadArg.unk36 = 0;
    loadArg.mCopiesData = false;
    loadArg.mIsUnlisted = false;
    sead::Heap* currentHeap = mCurrentHeap;
    switch (kind) {
    case 0:
        field<s32>(text, 0x0) = (s32)name.cstr();
        p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(sSceneMgr->mSettings.mRegionName.mStringTop))->cstr();
        new (((sead::FormatFixedSafeString<256>*)path)) sead::FormatFixedSafeString<256>("%s/%s", p, field<s32>(text, 0x0));
        pathTop = ((sead::FormatFixedSafeString<256>*)path)->mStringTop;
        break;
    case 1:
        field<s32>(text, 0x0) = (s32)name.cstr();
        p3 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(sSceneMgr->mSettings.mLanguageFolder.mStringTop))->cstr();
        new (((sead::FormatFixedSafeString<256>*)path2)) sead::FormatFixedSafeString<256>("%s/%s", p3, field<s32>(text, 0x0));
        loadArg.mPath.mStringTop = ((sead::FormatFixedSafeString<256>*)path2)->mStringTop;
        goto L9F;
    case 2:
        new (((sead::FormatFixedSafeString<256>*)path3)) sead::FormatFixedSafeString<256>("Archive/%s", name.cstr());
        pathTop = ((sead::FormatFixedSafeString<256>*)path3)->mStringTop;
        break;
    case 3:
        p6 = name.cstr();
        new (((sead::FormatFixedSafeString<256>*)path4)) sead::FormatFixedSafeString<256>("%s/%s", ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(sSceneMgr->mSettings.mLanguageFolder.mStringTop))->cstr(), p6);
        stringTop2 = ((sead::FormatFixedSafeString<256>*)path4)->mStringTop;
        field<u8>(text, 0x0) = 1;
        loadArg.mPath.mStringTop = stringTop2;
        isDone = mFileDevice->tryIsExistFile((bool*)text, *(sead::SafeString*)path4);
        if ((isDone & field<s8>(text, 0x0)) == 0) return;
        goto L9F;
    case 4:
        new (((sead::FormatFixedSafeString<256>*)path6)) sead::FormatFixedSafeString<256>("Archive/%s", name.cstr());
        loadArg.mPath.mStringTop = ((sead::FormatFixedSafeString<256>*)path6)->mStringTop;
        currentHeap2 = mCurrentHeap;
        field<s32>(text, 0x0) = 0;
        expHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("ArcHeap"), currentHeap2, 1, field<s32>(text, 0x0));
        level = mLevel;
        currentHeap = expHeap;
        mLevels[safeIndex(level, 7)].mArchiveHeap = currentHeap;
        goto L9F;
    default:
        goto L9F;
    }
    loadArg.mPath.mStringTop = pathTop;
L9F:;
    loadArg.mLoadDataHeap = currentHeap;
    loadArg.mInstanceHeap = currentHeap;
    ArchiveResource* archiveResource = loadArchive(&loadArg, NULL);
    const char* p9 = archiveResource->mName.mStringTop;
    s32 length = name.calcLength();
    s32 bufferSize = archiveResource->mName.mBufferSize;
    if (bufferSize <= length) length = bufferSize - 1;
    field<s32>(text, 0x0) = (s32)p9;
    const char* nameTop = name.cstr();
    memcpy((void*)field<s32>(text, 0x0), (void*)nameTop, length);
    ((char*)p9)[length] = 0;
    archiveResource->mLevel = mLevel;
    archiveResource->mKind = kind;
    mArchives[kind] = archiveResource;
    if (mCurrentHeap != currentHeap) {
        currentHeap->adjust();
        sead::Heap* currentHeap3 = mCurrentHeap;
        field<s32>(text, 0x0) = 0;
        sead::ExpHeap* expHeap2 = sead::ExpHeap::tryCreate(0, sead::SafeString("Sub"), currentHeap3, 1, field<s32>(text, 0x0));
        s32 level2 = mLevel;
        mLevels[safeIndex(level2, 7)].mSubHeap = expHeap2;
        s32 level3 = mLevel;
        mCurrentHeap = mLevels[safeIndex(level3, 7)].mSubHeap;
    }
}

void GameResourceMgr::resetCourseHeap()
{
    popHeaps(2);
    pushHeaps(2);
}

void PlayerItems::enterCourse(bool isCrossBattle)
{
    mSmallKeyNum = 0;
    mBossKeyNum = 0;
    mIsCrossBattle = isCrossBattle;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if ((u32)course < 64) {
            mSmallKeyNum = mCourseSmallKeyNums[course];
            mBossKeyNum = mCourseBossKeyNums[course];
        }
    }
    if (!isCrossBattle) return;
    mSavedBottleContents[0] = mBottleContents[0];
    mSavedBottleContents[1] = mBottleContents[1];
    mSavedBottleContents[2] = mBottleContents[2];
    mSavedBottleContents[3] = mBottleContents[3];
    mSavedBottleContents[4] = mBottleContents[4];
    mSavedStopFruitLevel = mLevels[17];
    mStopFruitButton = mPlayer->findItemSlot(0x11);
}

void EnvSoundMgr::onCourseExit()
{
    sSoundMgr->setFilter(0x1E, 0.0f);
    sSoundMgr->set3DFxSend(0x1E, 0.0f);
    sSoundMgr->setSourceFader(0x1E, 0.0f);
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (sceneKind != cSceneKind_Staffroll) {
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2 && sceneKind != cSceneKind_FileSelect) {
            Course course = sStageMgr2->mNextLocation.mCourse;
            if (course != cCourse_Demo && course != cCourse_TestDemo) {
                Course course2 = sStageMgr2->mLocation.mCourse;
                if (course2 != cCourse_Demo && course2 != cCourse_TestDemo) {
                    if (mKind != cStageSoundKind_ForestSwordEpilogue) {
                        sSoundMgr->unloadGroupsFrom(1);
                        return;
                    }
                    SoundMgr* sSoundMgr2 = sSoundMgr;
                    if (!sSoundMgr2->mIsGoingToFileSelect) return;
                    sSoundMgr2->unloadGroups();
                    return;
                }
            }
        }
        sSoundMgr->unloadGroups();
    }
}

void EnvSoundMgr::onCourseEnter()
{
    f32 filterValue3 = getFilterValue();
    sSoundMgr->setFilter(0, filterValue3);
    f32 fxSend3 = getFxSend();
    sSoundMgr->set3DFxSend(0, fxSend3);
    sSoundMgr->setSourceFader(0, 0.0f);
}

void FilterMgr::exitCourse()
{
    bool wasVisible;
    sead::Heap* heap = mHeap;
    heap->freeAll();
    mExtraFilters[0] = NULL;
    mExtraFilters[1] = NULL;
    mCurrentExtraFilter = NULL;
    GlassFilter* glassFilter = mGlassFilter;
    if (!glassFilter->mIsVisible) {
        wasVisible = mIsGlassFilterOff;
        if (!wasVisible) goto L11;
    }
    wasVisible = true;
L11:;
    mShowsGlassFilterAgain = wasVisible;
    glassFilter->mTargetColor[3] = 0;
    glassFilter->mFrameNum = 1;
    glassFilter->mRate = 1.0f;
    glassFilter->mFrame = 0;
    glassFilter->mIsEnabled = true;
}

void FilterMgr::prepareCourse()
{
    sead::Heap* heap = mHeap;
    heap->freeAll();
    mExtraFilters[0] = NULL;
    mExtraFilters[1] = NULL;
    mCurrentExtraFilter = NULL;
    mSuspendedExtraFilter = NULL;
    if (!sDemoMgr || !DemoMgr::isDemoStage()) {
        if (mShowsGlassFilterAgain) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2 && sPlayerMgr2->isUsingHintGlasses()) {
                hideExtraFilters(1);
                GlassFilter* glassFilter = mGlassFilter;
                s32 v3 = field<s32>(glassFilter, 0x14);
                glassFilter->mFrameNum = 1;
                field<s32>(glassFilter, 0x10) = v3;
                glassFilter->mRate = 1.0f;
                glassFilter->mFrame = 0;
                glassFilter->mIsEnabled = true;
            }
        }
    } else {
        hideGlassFilter();
    }
    mShowsGlassFilterAgain = false;
}

void SceneEnvMgr::exitCourse()
{
    mSwitchedEnvNum = 0;
    mAreaEnvNum = 0;
    sLightMgr->exitCourse();
    sFilterMgr->exitCourse();
}

void SceneEnvMgr::loadEnvs(SceneEnvScope scope, const sead::SafeString& name)
{
    s32 value;
    AreaSceneEnv* areaSceneEnv;
    ByamlIter root(mByaml->mRawData);
    ByamlIter envs;
    if (root.tryGetIterByKey(&envs, name.cstr())) {
        ByamlIter env;
        s32 i = 0;
        while (envs.tryGetIterByIndex(&env, i)) {
            if (env.tryGetIntByKey(&value, sSceneEnvScopeKeys[scope].cstr())) {
                s32 switchedEnvNum = mSwitchedEnvNum;
                if (switchedEnvNum >= mSwitchedEnvNumMax) {
                    areaSceneEnv = NULL;
                } else {
                    areaSceneEnv = &mSwitchedEnvs[switchedEnvNum];
                    mSwitchedEnvNum = switchedEnvNum + 1;
                }
                areaSceneEnv->reset();
                areaSceneEnv->mScope = scope;
                copyText_00689894(&areaSceneEnv->mName, name, -1);
                areaSceneEnv->mIndex = mSwitchedEnvNum - 1;
                areaSceneEnv->load(&env);
            }
            i++;
        }
    }
}

// Puts the lights of the current environments together.
void SceneEnvMgr::applyLights()
{
    AreaSceneEnv* areaSceneEnv;
    ColorSet* stringTop;
    s32 isReplaced;
    SceneEnv** activeEnvs = &mActiveEnvs[0];
    s32 areaEnvIndex = mAreaEnvIndex;
    if (areaEnvIndex < 0) {
        areaSceneEnv = NULL;
        isReplaced = (s32)areaSceneEnv;
    } else {
        s32 areaEnvNum = mAreaEnvNum;
        areaSceneEnv = (u32)areaEnvNum <= (u32)areaEnvIndex ? mAreaEnvs : &mAreaEnvs[areaEnvIndex];
        isReplaced = 0;
        if (areaSceneEnv) {
            SceneEnvScope scope = areaSceneEnv->mScope;
            if (scope < cSceneEnvScope_Object) {
                AreaSceneEnv* areaEnvs = mAreaEnvs;
                if ((u32)areaEnvNum > (u32)areaEnvIndex) areaEnvs = &areaEnvs[areaEnvIndex];
                areaSceneEnv = NULL;
                isReplaced = 1;
                activeEnvs[safeIndex(scope, 3)] = areaEnvs;
            }
        }
    }
    s32 i = 0;
    if (mColorSet.mMaterialColorNum > 0) {
        do {
            sead::Color4u8* color4u8 = (u32)mColorSet.mMaterialColorNum > (u32)i ? &mColorSet.mMaterialColors[i] : mColorSet.mMaterialColors;
            i++;
            field<s32>(color4u8, 0x0) = (s32)0xFF000000 | (0xFF & 0xFF >> 8) << 16 | (0xFF & 0xFF >> 16) << 8 | 0xFF >> 0x18;
        } while (mColorSet.mMaterialColorNum > i);
    }
    s32 j = 0;
    if (mColorSet.mShadeColorNum > 0) {
        do {
            sead::Color4u8* color4u82 = (u32)mColorSet.mShadeColorNum > (u32)j ? &mColorSet.mShadeColors[j] : mColorSet.mShadeColors;
            j++;
            field<s32>(color4u82, 0x0) = (s32)0xFF000000 | (0xFF & (u32)(s32)(s32)0x808080FF >> 8) << 16 | (0xFF & (u32)(s32)(s32)0x808080FF >> 16) << 8 | (u32)(s32)(s32)0x808080FF >> 0x18;
        } while (mColorSet.mShadeColorNum > j);
    }
    s32 k = 0;
    if (mColorSet.mShadowColorNum > 0) {
        do {
            sead::Color4u8* color4u83 = (u32)mColorSet.mShadowColorNum > (u32)k ? &mColorSet.mShadowColors[k] : mColorSet.mShadowColors;
            k++;
            field<s32>(color4u83, 0x0) = (s32)0xFF000000 | (0xFF & (u32)(s32)(s32)0x9999B3FF >> 8) << 16 | (0xFF & (u32)(s32)(s32)0x9999B3FF >> 16) << 8 | (u32)(s32)(s32)0x9999B3FF >> 0x18;
        } while (mColorSet.mShadowColorNum > k);
    }
    s32 m = 0;
    if (mColorSet.mDarkColorNum > 0) {
        do {
            sead::Color4u8* color4u84 = (u32)mColorSet.mDarkColorNum > (u32)m ? &mColorSet.mDarkColors[m] : mColorSet.mDarkColors;
            m++;
            field<s32>(color4u84, 0x0) = (s32)0xFF000000 | (0xFF & 0xFF >> 8) << 16 | (0xFF & 0xFF >> 16) << 8 | 0xFF >> 0x18;
        } while (mColorSet.mDarkColorNum > m);
    }
    for (s32 scope2 = 0; scope2 < 3; scope2++) {
        stringTop = (ColorSet*)*activeEnvs[safeIndex(scope2, 3)]->mColorSetName.mStringTop;
        if (stringTop) {
            stringTop = &mColorSet;
            stringTop->override(&activeEnvs[safeIndex(scope2, 3)]->mColorSet);
        }
    }
    if (areaSceneEnv) {
        stringTop = (ColorSet*)*areaSceneEnv->mColorSetName.mStringTop;
        if (stringTop) {
            stringTop = &mColorSet;
            stringTop->override(&areaSceneEnv->mColorSet);
        }
    }
    if (isReplaced != 0) {
        s32 areaEnvIndex2 = mAreaEnvIndex;
        SceneEnv** scopeEnvs = &mScopeEnvs[0];
        stringTop = (ColorSet*)((u32)mAreaEnvNum <= (u32)areaEnvIndex2 ? mAreaEnvs : &mAreaEnvs[areaEnvIndex2])->mScope;
        if ((u32)(s32)stringTop < (u32)3) {
            scopeEnvs = &scopeEnvs[(s32)stringTop];
            activeEnvs = &activeEnvs[(s32)stringTop];
        }
        *activeEnvs = *scopeEnvs;
    }
}

void SceneEnvMgr::applyFilter()
{
    s32 b38[4];
    s32 color[1];
    AreaSceneEnv* areaSceneEnv;
    s32 isReplaced;
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        s32 areaEnvIndex = mAreaEnvIndex;
        SceneEnv** activeEnvs = &mActiveEnvs[0];
        if (areaEnvIndex < 0) {
            areaSceneEnv = NULL;
            isReplaced = (s32)areaSceneEnv;
        } else {
            s32 areaEnvNum = mAreaEnvNum;
            areaSceneEnv = (u32)areaEnvNum <= (u32)areaEnvIndex ? mAreaEnvs : &mAreaEnvs[areaEnvIndex];
            isReplaced = 0;
            if (areaSceneEnv) {
                SceneEnvScope scope = areaSceneEnv->mScope;
                if (scope < cSceneEnvScope_Object) {
                    isReplaced = 1;
                    activeEnvs[safeIndex(scope, 3)] = (u32)areaEnvNum <= (u32)areaEnvIndex ? mAreaEnvs : &mAreaEnvs[areaEnvIndex];
                    areaSceneEnv = NULL;
                }
            }
        }
        s32 changeFrameNum = mChangeFrameNum;
        FilterMgr* sFilterMgr2 = sFilterMgr;
        const char* filter = "";
        const char* p3 = "";
        field<s32>(b38, 0x4) = 0x272108;
        sead::Color4f* filterColor = NULL;
        s32 isNoFilter = (s32)filterColor;
        if (areaSceneEnv) {
            AreaSceneEnv* areaSceneEnv2 = areaSceneEnv;
            u8* p4 = &areaSceneEnv->mFilterFlags;
            if ((areaSceneEnv->mFilterFlags & 1) != 0) {
                isNoFilter = 1;
            } else {
                const char* stringTop = areaSceneEnv2->mFilter.mStringTop;
                if (*stringTop != 0) {
                    filter = stringTop;
                    p3 = stringTop;
                    field<s32>(b38, 0x4) = (s32)stringTop;
                }
                if ((*p4 & 2) != 0) filterColor = &areaSceneEnv2->mFilterColor;
            }
        }
        s32 scope3 = 2;
        do {
            SceneEnv* p5 = activeEnvs[safeIndex(scope3, 3)];
            if ((p5->mFilterFlags & 1) == 0) {
                const char* stringTop2 = p5->mFilter.mStringTop;
                if (*stringTop2 != 0 && field<u8>(field<s32>(b38, 0x4), 0x0) == 0 && isNoFilter == 0) {
                    filter = stringTop2;
                    p3 = stringTop2;
                    field<s32>(b38, 0x4) = (s32)stringTop2;
                }
                if ((p5->mFilterFlags & 2) != 0 && !filterColor && isNoFilter == 0) filterColor = &p5->mFilterColor;
            } else if (field<u8>(field<s32>(b38, 0x4), 0x0) == 0) {
                isNoFilter = 1;
            }
            scope3--;
        } while (scope3 >= 0);
        if (isReplaced != 0) {
            s32 areaEnvIndex2 = mAreaEnvIndex;
            SceneEnv** scopeEnvs = &mScopeEnvs[0];
            SceneEnvScope scope2 = ((u32)mAreaEnvNum <= (u32)areaEnvIndex2 ? mAreaEnvs : &mAreaEnvs[areaEnvIndex2])->mScope;
            if ((u32)scope2 < 3) {
                scopeEnvs = &scopeEnvs[scope2];
                activeEnvs = &activeEnvs[scope2];
            }
            *activeEnvs = *scopeEnvs;
        }
        if (isNoFilter != 0 || field<u8>(field<s32>(b38, 0x4), 0x0) == 0) {
            sFilterMgr2->endExtraFilter(changeFrameNum);
            return;
        }
        if (!filterColor) {
            sead::FormatFixedSafeString<128> filterName("Environment/%s", ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(filter))->cstr());
            sFilterMgr2->startExtraFilter(filterName, NULL, changeFrameNum);
            return;
        }
        field<s32>(((sead::Color4u8*)color), 0x0) = -1;
        f32 red = filterColor->r * 255.0f;
        s32 redByte = toInt(red);
        if ((f32)redByte != red && !(0.0f <= red)) redByte--;
        ((sead::Color4u8*)color)->r = redByte;
        f32 green = filterColor->g * 255.0f;
        s32 greenByte = toInt(green);
        if ((f32)greenByte != green && !(0.0f <= green)) greenByte--;
        ((sead::Color4u8*)color)->g = greenByte;
        f32 blue = filterColor->b * 255.0f;
        s32 blueByte = toInt(blue);
        if ((f32)blueByte != blue && !(0.0f <= blue)) blueByte--;
        ((sead::Color4u8*)color)->b = blueByte;
        f32 alpha = filterColor->a * 255.0f;
        s32 alphaByte = toInt(alpha);
        if ((f32)alphaByte != alpha && !(0.0f <= alpha)) alphaByte--;
        ((sead::Color4u8*)color)->a = alphaByte;
        sead::FormatFixedSafeString<128> filterName2("Environment/%s", ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(p3))->cstr());
        sFilterMgr2->startExtraFilter(filterName2, ((sead::Color4u8*)color), changeFrameNum);
    }
}

AreaSceneEnv* SceneEnvMgr::findOrAddEnv(const sead::SafeString& name, AreaSceneEnv* like)
{
    s32* p;
    AreaSceneEnv* newEnv;
    s32 areaEnvNum = mAreaEnvNum;
    if (like) {
        s32 i = 0;
        if (areaEnvNum > 0) {
            AreaSceneEnv* areaEnvs = mAreaEnvs;
            SceneEnvScope scope = like->mScope;
            for (;;) {
                AreaSceneEnv* env = (u32)areaEnvNum <= (u32)i ? areaEnvs : &areaEnvs[i];
                if (env->mScope == scope && env->mFlagKind == like->mFlagKind && env->mFlagIndex == like->mFlagIndex) {
                    s32 areaIdNum = env->mAreaIdNum;
                    p = &env->mAreaIdNum;
                    if (areaIdNum == like->mAreaIdNum) {
                        s32 areaIndex = 0;
                        if (areaIdNum <= 0) break;
                        for (;;) {
                            s32 likeIndex = 0;
                            if (areaIdNum <= 0) break;
                            s32 areaIds2 = p[2];
                            s32 p3 = *p;
                            s16* areaIds = like->mAreaIds;
                            s32 areaIdNum2 = like->mAreaIdNum;
                            for (;;) {
                                s32 v2 = (u32)p3 > (u32)areaIndex ? areaIds2 + (areaIndex << 1) : areaIds2;
                                s16* p4 = (u32)areaIdNum2 > (u32)likeIndex ? &areaIds[likeIndex] : areaIds;
                                if (field<s16>(v2, 0x0) == *p4) break;
                                likeIndex++;
                                if (areaIdNum <= likeIndex) goto L51;
                            }
                            areaIndex++;
                            if (areaIndex >= areaIdNum) goto L47;
                        }
                    }
                }
            L51:;
                i++;
                if (areaEnvNum <= i) goto L54;
            }
        L47:;
            s32 foundIndex = i;
            if ((u32)areaEnvNum > (u32)foundIndex) p = (s32*)(i * 0x31);
            return (u32)areaEnvNum > (u32)foundIndex ? (AreaSceneEnv*)((u8*)areaEnvs + (s32)p * 32) : areaEnvs;
        }
    }
L54:;
    if (areaEnvNum >= mAreaEnvNumMax) {
        newEnv = NULL;
    } else {
        newEnv = &mAreaEnvs[areaEnvNum];
        mAreaEnvNum = areaEnvNum + 1;
    }
    newEnv->reset();
    newEnv->mScope = cSceneEnvScope_Object;
    copyText_00689894(&newEnv->mName, name, -1);
    newEnv->mIndex = mAreaEnvNum - 1;
    return newEnv;
}

void SceneEnvMgr::prepareCourse(StageLocation* location)
{
    sLightMgr->prepareCourse();
    mAreaEnvNum = 0;
    mSwitchedEnvNum = 0;
    mActiveEnvs[0] = NULL;
    mActiveEnvs[1] = NULL;
    mActiveEnvs[2] = NULL;
    sead::SafeString* fullName = &sMapMgr->getStageInfo(location->mCourse, location->mStage)->mName;
    sead::FixedSafeString<64> stageName;
    copyText_00689894(&stageName, *fullName, -1);
    const char* name = stageName.cstr();
    s32 length = 0;
    while (name[length] != 0) {
        length++;
        if (length <= 0x40000) continue;
    L50:;
        loadScopeEnv(cSceneEnvScope_Course, stageName);
        if (sSceneMgr->mSceneKind != cSceneKind_FileSelect || location->mCourse != cCourse_FieldLight) {
            stageName.append("_SW", -1);
            loadEnvs(cSceneEnvScope_Course, stageName);
        }
        mRoom = -1;
        mAreaId = -1;
        sFilterMgr->prepareCourse();
        return;
    }
    if (length > 0x40000 || length == 0) goto L50;
    s32 last = length - 1;
    if (length - 1 < 0) goto L50;
    for (;;) {
        const char* character = &name[last];
        const char* digits = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("0123456789"))->cstr();
        s32 digit = 0;
        for (;;) {
            s32 p32 = (s8)digits[digit];
            if (p32 == 0) goto L50;
            if (p32 == (s8)*character) break;
            digit++;
            if (digit > 0x40000) goto L50;
        }
        ((char*)name)[last] = 0;
        last--;
        if (last < 0) goto L50;
    }
}

void MapRooms::loadStage(s32* room)
{
    s32 loadArg[16];
    GameResource* byaml;
    s32 room3;
    sead::Vector3f* savedEntrance;
    s32 bufferSize;
    s32 v35;
    s32 v39;
    s32 v38;
    StageInfo* stageInfo = &sMapMgr->mStageInfo;
    sead::FixedSafeString<256> path;
    stageInfo->mName.assureTermination();
    path.format("Byaml/%s_stage.byaml", stageInfo->mName.mStringTop);
    field<s32>(loadArg, 0x0) = (s32)data_006F5988;
    field<s32>(loadArg, 0x8) = 0;
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x30) = (s32)"World";
    field<s32>(loadArg, 0x20) = 0;
    field<u8>(loadArg, 0x34) = 7;
    field<u8>(loadArg, 0x37) = 0;
    field<s32>(loadArg, 0x24) = 0;
    field<u8>(loadArg, 0x35) = 0xFF;
    const char* stringTop = path.mStringTop;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x2C) = (s32)data_006F5988;
    field<s32>(loadArg, 0x4) = (s32)stringTop;
    field<u8>(loadArg, 0x38) = 1;
    field<s32>(loadArg, 0x28) = 0;
    field<u8>(loadArg, 0x36) = 0xF;
    byaml = sGameResourceMgr->load((GameLoadArg*)loadArg);
    u8* rawData = byaml->mRawData;
    sead::Vector3f* vector3f = &sMapMgr->mStageOffset;
    field<s32>(loadArg, 0x3C) = (s32)&mRails;
    loadRails(&mRails, rawData, vector3f);
    placeObjects(byaml->mRawData, &sMapMgr->mStageOffset);
    StageLocation* stageLocation = &sStageMgr->mLocation;
    spawnSimpleVr(stageLocation);
    spawnColiseumAudience(stageLocation->mCourse);
    void* nodes = operator new[](0xB200, NULL, 4);
    if (nodes) {
        s32 nodeOffset = 0;
        s32 nodeCount = 0x3F;
        mFreeExtraParams = (ActorParam*)nodes;
        do {
            nodeCount--;
            field<s32>(nodes, nodeOffset * 4) = (s32)((u8*)nodes + nodeOffset * 4 + 0x2C4);
            nodeOffset += 0xB1;
        } while (nodeCount != 0);
        field<s32>(nodes, 0xAE3C) = 0;
        mExtraParamBuffer = (ActorParam*)nodes;
        ((sead::PtrArrayImpl*)&mExtraParamNum)->setBuffer(64, (u8*)nodes + 0xB100);
    }
    s32 room2 = *room;
    if (room2 >= 0) {
        if (-1 == mEntrances[room2].mPlacementId >> 0x1F) {
            s32 entrance = 0;
            s32 v17 = entrance;
            while (mEntrances[entrance].mPlacementId < 0) {
                entrance++;
                v17++;
                if (entrance != 64) continue;
            L87:;
                if (*room < 0) goto LAB;
                goto L8A;
            }
            *room = v17;
            goto L87;
        }
    L8A:;
        s32 room4 = *room;
        room3 = mEntrances[room4].mRoom;
        mCurrentRoom = room3;
        mPrevRoom = room3;
        if (room3 < 0) goto LBC;
        enterRoom(room3, false);
        Course course = stageLocation->mCourse;
        if ((u32)(course - 9) > 0xC || course == cCourse_DungeonHera || course == cCourse_DungeonIce || course == cCourse_DungeonGanon) goto LBE;
        sMapMgr->updateRecentStages(mRooms[0].mParam.mArgs[(s16)(u16)mCurrentRoom * (s16)0x143 * 2 + 2], false);
        goto LBE;
    }
LAB:;
    savedEntrance = &sMapMgr->mReturnPosition;
    room3 = (s16)field<s32>(savedEntrance, 0x10);
    mCurrentRoom = room3;
    if (field<s32>(savedEntrance, 0x10) >= 0) {
        enterRoom(room3, false);
        goto LBE;
    }
LBC:;
    spawnRoomActors(room3);
LBE:;
    sLightMgr->applyPlayerLights();
    field<s32>(&path, 0x0) = 0;
    path.mStringTop = NULL;
    path.mBufferSize = 0;
    ((sead::PtrArrayImpl*)&path)->setBuffer(64, (void*)path.mBuffer);
    for (s32 roomIndex = 0; mRoomNum > roomIndex; roomIndex++) {
        s32 v29 = field<s32>(&path, 0x0);
        MapRoom* mapRoom = &mRooms[roomIndex];
        if (v29 < (s32)path.mStringTop) {
            field<s32>(path.mBufferSize, v29 * 4) = (s32)mapRoom;
            field<s32>(&path, 0x0)++;
        }
    }
    sortPtrArray((sead::PtrArrayImpl*)&path, (void*)&compareRoomHeight);
    s32 sortedNum = field<s32>(&path, 0x0);
    s32 priority = 0;
    f32 lastHeight = -3.40282347e38f;
    s32 index = priority;
    if (sortedNum > 0) {
        do {
            if ((u32)sortedNum > (u32)index) {
                bufferSize = path.mBufferSize;
                v35 = field<s32>(bufferSize, index * 4);
            } else {
                v35 = 0;
            }
            s32 v36 = field<s32>(&path, 0x0);
            if (field<f32>(v35, 0x8) != lastHeight) {
                s32 v37 = index;
                if ((u32)v36 > (u32)v37) {
                    bufferSize = path.mBufferSize;
                    v38 = field<s32>(bufferSize, index * 4);
                } else {
                    v38 = 0;
                }
                field<u8>(v38, 0x3FD) = priority;
                if ((u32)v36 > (u32)v37) bufferSize = path.mBufferSize;
                priority = (u8)(priority + 2);
                lastHeight = field<f32>((u32)v36 > (u32)v37 ? field<s32>(bufferSize, index * 4) : 0, 0x8);
            } else {
                if ((u32)v36 > (u32)index) {
                    bufferSize = path.mBufferSize;
                    v39 = field<s32>(bufferSize, index * 4);
                } else {
                    v39 = 0;
                }
                field<u8>(v39, 0x3FD) = priority;
            }
            sortedNum = field<s32>(&path, 0x0);
            index++;
        } while (sortedNum > index);
    }
    for (s32 roomIndex2 = 0; mRoomNum > roomIndex2; roomIndex2++) {
        MapRoom* mapRoom2 = &mRooms[roomIndex2];
        mapRoom2->setCameraLimitArea(sCameraLimitAreaMgr->createArea(mapRoom2, (H3dContents*)field<s32>(loadArg, 0x3C)));
    }
    sCollisionMgr->enterStage(this);
}

void loadWorldMapModel(s32 course)
{
    s32 loadArg3[20];
    s32 loadArg2[20];
    s32 loadArg[20];
    if (course != 0x18) {
        if (course > 0x18) {
            if (course == 0x19 || course == 0x1A) goto L1B;
        } else {
            if (course == 0) {
                new (loadArg2) ModelLoadArg("");
                field<s32>(loadArg2, 0x40) = (s32)"MapActor/vr_Omote.bch";
                sModelResourceMgr->load((ModelLoadArg*)loadArg2);
                return;
            }
            if (course == 1) {
                new (loadArg3) ModelLoadArg("");
                field<s32>(loadArg3, 0x40) = (s32)"MapActor/vr_Ura.bch";
                sModelResourceMgr->load((ModelLoadArg*)loadArg3);
            }
        }
        return;
    }
L1B:;
    new (loadArg) ModelLoadArg("");
    field<s32>(loadArg, 0x40) = (s32)"Actor/ColiseumAudience.bch";
    sModelResourceMgr->load((ModelLoadArg*)loadArg);
}

void PlayerStateMgr::prepareCourse()
{
    if (DemoMgr::isDemoStage()) mIsUsingHintGlasses = false;
}

void SoundSourceMgr::onCourseEnter()
{
    mFilterFader.set(0, 1.0f);
    mFxSendFader.set(0, 0.0f);
    mFilter = 0.0f;
    (f32&)unk90 = 0.0f;
}

void MessageFlowMgr::initialize(sead::Heap* heap)
{
    mHeap = sead::ExpHeap::tryCreate(0x800, sead::SafeString("MsgFlowHeap"), heap, 1, false);
    unk18 = 0;
}

MassRemovedFlags* MassRemovedFlags::construct()
{
    mStage = -1;
    mStageNum = 0;
    mStageFlags = NULL;
    sMapMgr->addMassFlags(this);
    return this;
}

void EffectSystem::exitCourse()
{
    mSystem->clearAll();
    s32 heapEntry = field<s32>(this, 0x30);
    if ((u32)mResourceNum > 1) heapEntry += 8;
    if (field<s32>(heapEntry, 0x4) != 0) {
        mSystem->clearResource(NULL, 1);
        s32 heapEntry2 = field<s32>(this, 0x30);
        if ((u32)mResourceNum > 1) heapEntry2 += 8;
        field<s32>(heapEntry2, 0x4) = 0;
    }
}

void EffectSystem::prepareCourse(s32 course)
{
    GameLoadArg loadArg;
    s32 crossBattle = 8;
    s32 flags = unk14;
    if (course != crossBattle) crossBattle = 0x26;
    unk14 = flags & ~1;
    if (course == crossBattle && !mSystem->mResources[1]) {
        new (&loadArg) sead::SafeString((const char*)data_006C57E0);
        loadArg.mInstanceAlignment = 32;
        loadArg.mInstanceHeap = NULL;
        loadArg.mLoadDataHeap = NULL;
        loadArg.mLoadDataBuffer = NULL;
        loadArg.mLoadDataBufferSize = 0;
        loadArg.mFactory = NULL;
        loadArg.mDevice = NULL;
        loadArg.mDivSize = 0;
        new (&loadArg.mFolder) sead::SafeString("World");
        loadArg.mLevel = 7;
        loadArg.mArchive = 4;
        loadArg.mCopiesData = false;
        loadArg.mLoadDataAlignment = 128;
        loadArg.mIsUnlisted = true;
        loadArg.unk36 = 0xB;
        sead::FormatFixedSafeString<64> path("%s.ptcl", ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("Effect/Demo"))->cstr());
        const char* stringTop = path.mStringTop;
        loadArg.mFolder.mStringTop = "World";
        loadArg.mPath.mStringTop = stringTop;
        GameResource* gameResource = sGameResourceMgr->load(&loadArg);
        s32 v5 = field<s32>(this, 0x30);
        sead::Heap* currentHeap = sGameResourceMgr->mCurrentHeap;
        if ((u32)mResourceNum > 1) v5 += 8;
        field<s32>(v5, 0x4) = (s32)currentHeap;
        s32 resourceNum = mResourceNum;
        s32 v6 = resourceNum;
        if ((u32)v6 > 1) {
            resourceNum = field<s32>(this, 0x30);
        } else {
            currentHeap = (sead::Heap*)field<s32>(this, 0x30);
        }
        if ((u32)v6 > 1) currentHeap = (sead::Heap*)(resourceNum + 8);
        mSystem->entryResource((nw::eft::Heap*)currentHeap, gameResource->mRawData, 1, 0);
    }
    mFrame = 0;
}

void func_003521A8(EventPlayer* a0, s32 a1)
{
    xlink::UserInstanceELink* effects = a0->mEffects;
    if (effects) effects->mConditions[2] = a1;
}

void PlayerColliders::prepareCourse()
{
    mShieldHitAttr = mPlayer->getHitAttr(0);
    mBodyHitAttr = mPlayer->getHitAttr(1);
}

void nw::eft::System::clearResource(nw::eft::Heap* heap, s32 resourceId)
{
    nw::eft::Heap* heap2 = heap;
    nw::eft::Resource* resources = mResources[resourceId];
    if (!heap2) {
        heap2 = resources->mHeap;
        heap = heap2;
    }
    resources->finalize(heap);
    heap2->free(mResources[resourceId]);
    mResources[resourceId] = NULL;
}

void nw::eft::System::entryResource(nw::eft::Heap* heap, void* data, s32 resourceId, s32 a4)
{
    nw::eft::Resource* resources = mResources[resourceId];
    if (resources) {
        nw::eft::Heap* oldHeap = resources->mHeap;
        resources->finalize(oldHeap);
        oldHeap->free(mResources[resourceId]);
        mResources[resourceId] = NULL;
    }
    void* newResource = heap->alloc(0x3C, 128);
    if (newResource) new (newResource) nw::eft::Resource(heap, (nw::eft::ResHeader*)data, resourceId, this, (nw::eft::ResourceVramConfig*)a4);
    mResources[resourceId] = (nw::eft::Resource*)newResource;
}

void nw::eft::System::clearAll()
{
    __aeabi_memclr((void*)mEmitterGroups, 0x100);
    __aeabi_memclr((void*)mEmitterSetGroupHeads, 0x100);
    __aeabi_memclr((void*)mEmitterSetGroupTails, 0x100);
    __aeabi_memclr((void*)mStripeGroups, 0x100);
    s32 emitterNum = mEmitterNum;
    if (emitterNum > 0) {
        s32 index = emitterNum & 1;
        s32 emitter = 0;
        if (index == 1) {
            emitter = 1;
            mEmitters->mCalc = NULL;
        }
        while (mEmitterNum > index) {
            index += 2;
            mEmitters[emitter].mCalc = NULL;
            s32 v11 = (emitter + 1) * 0x2B;
            emitter += 2;
            field<s32>(mEmitters, v11 * 16 + 0xD4) = 0;
        }
    }
    s32 particleNum = mParticleNum;
    if (particleNum > 0) {
        s32 index2 = particleNum & 1;
        s32 particle = 0;
        if (index2 == 1) {
            particle = 1;
            mParticles->mData = NULL;
        }
        while (mParticleNum > index2) {
            index2 += 2;
            mParticles[particle].mData = NULL;
            s32 v14 = (particle + 1) * 0x2B;
            particle += 2;
            field<s32>(mParticles, v14 * 8 + 0x138) = 0;
        }
    }
    s32 stripeNum = mStripeNum;
    if (stripeNum > 0) {
        s32 index3 = stripeNum & 1;
        s32 stripe = 0;
        if (index3 == 1) {
            stripe = 1;
            mStripes->mData = NULL;
        }
        while (mStripeNum > index3) {
            index3 += 2;
            mStripes[stripe].mData = NULL;
            s32 v17 = (stripe + 1) * 0xB1;
            stripe += 2;
            field<s32>(mStripes, v17 * 128 + 0x5814) = 0;
        }
    }
    s32 emitterSetNum = mEmitterSetNum;
    if (emitterSetNum > 0) {
        s32 index4 = emitterSetNum & 1;
        s32 emitterSet = 0;
        if (index4 == 1) {
            emitterSet = 1;
            mEmitterSets->mEmitterNum = 0;
        }
        while (mEmitterSetNum > index4) {
            index4 += 2;
            mEmitterSets[emitterSet].mEmitterNum = 0;
            s32 v20 = emitterSet + (emitterSet + 1) * 16 + (emitterSet + 1) * 64 + 1;
            emitterSet += 2;
            field<s32>(mEmitterSets, v20 * 8 + 0x4) = 0;
        }
    }
    s32 emitterNum2 = mEmitterNum;
    mActiveEmitterSetNum = 0;
    mFreeEmitterNum = emitterNum2;
    mCurrentParticle = 0;
}

void MainSystemBase::exitCourse()
{
    f32 x;
    InOutWidget* contents = mContents;
    if (contents) {
        FieldMap* fieldMap = mFieldMap;
        if (contents != fieldMap) {
            DungeonMap* dungeonMap = mDungeonMap;
            if (contents != dungeonMap) goto L26;
            dungeonMap->exitCourse();
            mDungeonMap = NULL;
        } else {
            fieldMap->exitCourse();
            mFieldMap = NULL;
            Course course = sStageMgr->mLocation.mCourse;
            if ((u32)(course - 2) > 3 && (u32)(course - 0x16) > 1) {
                sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
                f32 x2_ = playerPosition->x;
                f32 y = playerPosition->y;
                mPlayerPosition.z = playerPosition->z;
                mPlayerPosition.x = x2_;
                mPlayerPosition.y = y;
            }
        }
        if (!mContents) goto L34;
    L26:;
        InOutWidget* contents2 = mContents;
        if ((u8)contents2->mState != 0 || (u8)contents2->mNextState != 0) {
            contents2->requestClose();
            mContents->skipOut();
        }
        removeWidget(mContents);
        mContents = NULL;
    }
L34:;
    MapSlits* mapSlits = mMapSlits;
    if (mapSlits) {
        removeWidget((LayoutWidget*)mapSlits);
        mMapSlits = NULL;
    }
    if ((u8)mStateMachine.mState == 0 && (u8)mStepMachine.mState == 1) mStepMachine.change(0);
    mItemMenu->exitCourse();
}

void MainSystemBase::prepareCourse()
{
    s32 string[2];
    InOutWidget* contents;
    sead::FixedSafeString<128> string2("Lyt_");
    getEnvironmentName(((sead::SafeString*)string), sStageMgr->mLocation.mCourse);
    string2.append((*(sead::SafeString*)string));
    string2.append(".bch");
    if (!mContents) {
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2) {
            Course course = sStageMgr2->mLocation.mCourse;
            if ((u32)(course - 9) > 0xC) {
                if (((u32)course > 5 && (u32)(course - 0x16) > 4) || course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) goto L10D;
                FieldMap* p = new FieldMap();
                mFieldMap = p;
                (p)->prepareCourse();
                Course course2 = sStageMgr2->mLocation.mCourse;
                if ((u32)(course2 - 2) <= 3 || (u32)(course2 - 0x16) <= 1 || (u32)(course2 - 0x18) <= 2) sMenuMgr->setLinkCheckerPlace(&mPlayerPosition);
                mContents = mFieldMap;
                void* p2 = operator new(0x2A0C);
                if (p2) new (p2) MapSlits();
                mMapSlits = (MapSlits*)p2;
                addWidget((Widget*)p2);
                contents = mContents;
            } else {
                DungeonMap* p3 = new DungeonMap();
                mDungeonMap = p3;
                (p3)->prepareCourse(string2);
                contents = mDungeonMap;
                mContents = contents;
            }
            if (contents) {
                s8 state = mState;
                if ((state == 1 || (state == 3 && (u8)mNextState == 3)) && (u8)contents->mState == 0 && (u8)contents->mNextState == 0) {
                    if ((state != 3 || (u8)mNextState != 3 || (u8)mStateMachine.mState != 4) && (u8)mStateMachine.mState != 5) contents->mNextState = 1;
                    addWidget(mContents);
                }
            }
        }
    }
L10D:;
    mItemMenu->prepareCourse();
    s32 itemLevel = sPlayerMgr->getItemLevel(0xF);
    AnimTouchButton* bellButton = mBellButton;
    if (itemLevel == 0) {
        bellButton->disable();
        mShownFlags &= ~1;
        mBellAnim.mLayout = mLayout;
        mBellAnim.mIndex = 6;
        mBellAnim.mMode = 0;
        setButtonWidth(160.0f);
        mCollectAnim.mLayout = mLayout;
        mCollectAnim.mIndex = 0xB;
        mCollectAnim.mMode = 0;
        mItemAnim.mLayout = mLayout;
        mItemAnim.mIndex = 0xF;
        mItemAnim.mMode = 0;
    } else {
        bellButton->enable(true);
        mShownFlags |= 1;
        mBellAnim.mLayout = mLayout;
        mBellAnim.mIndex = 7;
        mBellAnim.mMode = 0;
        setButtonWidth(132.0f);
        mCollectAnim.mLayout = mLayout;
        mCollectAnim.mIndex = 9;
        mCollectAnim.mMode = 0;
        mItemAnim.mLayout = mLayout;
        mItemAnim.mIndex = 0xD;
        mItemAnim.mMode = 0;
    }
    mBellAnim.play(1.0f);
    mBellAnim.finish();
    mCollectAnim.play(1.0f);
    mCollectAnim.finish();
    mItemAnim.play(1.0f);
    mItemAnim.finish();
}

void FieldMap::exitCourse()
{
    storePins();
}

void DungeonMap::exitCourse()
{
    DungeonMapTexture* textures = mTextures;
    mMapResource = NULL;
    if (textures) {
        mTextureNum = 0;
        mTextureNumMax = 0;
        deleteArray(textures);
        mTextures = NULL;
    }
    mHasFloors = false;
    mSelectedFloor = 0;
}

void ItemMenu::exitCourse()
{
    if (mGuideMask != NULL) {
        mGuideMask->removeFromDrawList();
        delete mGuideMask;
        mGuideMask = NULL;
    }
    if (mGuideX != NULL) {
        mGuideX->removeFromDrawList();
        delete mGuideX;
        mGuideX = NULL;
    }
    if (mGuideY != NULL) {
        mGuideY->removeFromDrawList();
        delete mGuideY;
        mGuideY = NULL;
    }
    unk310 = 0;
}

TaskCourse::~TaskCourse()
{

}

sead::TaskBase* sead::TaskBase::createSiblingTask(sead::TaskCreateArg* arg)
{
    return mTaskMgr->createTaskSync(arg);
}

void MapMgr::exitCourse()
{
    StageRemovedFlags* removedFlags = mRemovedFlags;
    if (removedFlags) {
        deleteArray(removedFlags);
        mRemovedFlags = NULL;
        mRemovedFlagsNum = 0;
    }
    mRecentStageNum = 0;
    mFirstRecentStage = 0;
    mCourseInfo->exitCourse(sStageMgr->mLocation.mCourse);
    MassRemovedFlags** massFlags = mMassFlags;
    MassRemovedFlags** massFlagsEnd = &massFlags[mMassFlagsNum];
    while (massFlags != massFlagsEnd) {
        MassRemovedFlags* massFlags2 = *massFlags;
        StageMassFlags* stageFlags = massFlags2->mStageFlags;
        if (stageFlags) {
            deleteArray(stageFlags);
            massFlags2->mStageFlags = NULL;
            massFlags2->mStageNum = 0;
        }
        massFlags = &massFlags[1];
    }
    mMassFlagsNum = 0;
    mHasVr = false;
}

void MapMgr::setRemoved(s32 serial, bool isRemoved)
{
    s32 stage = mStage;
    StageRemovedFlags* removedFlags = mRemovedFlags;
    if ((u32)mRemovedFlagsNum > (u32)stage) removedFlags = &removedFlags[stage];
    s32 word = removedFlags->mFlags[((u32)serial >> 5)];
    s32 bit = lsl(1, serial & 0x1F);
    removedFlags->mFlags[((u32)serial >> 5)] = isRemoved ? word | bit : word & ~bit;
}

void MapMgr::clearRemoved()
{
    s32 removedFlagsNum = mRemovedFlagsNum;
    StageRemovedFlags* removedFlags = mRemovedFlags;
    s32 stage = 0;
    if (removedFlagsNum != 0) {
        s32 zero_ = stage;
        do {
            s32 v3 = stage * 7;
            stage++;
            s32* stageFlags = &removedFlags->mFlags[v3 * 2];
            *stageFlags = zero_;
            stageFlags[1] = zero_;
            stageFlags[2] = zero_;
            stageFlags[3] = zero_;
            stageFlags[4] = zero_;
            stageFlags[5] = zero_;
            stageFlags[6] = zero_;
            stageFlags[7] = zero_;
            stageFlags[8] = zero_;
            stageFlags[9] = zero_;
            stageFlags[10] = zero_;
            stageFlags[11] = zero_;
            stageFlags[12] = zero_;
            stageFlags[13] = zero_;
        } while (stage != removedFlagsNum);
    }
    MassRemovedFlags** massFlags = mMassFlags;
    s32 massStage = mMassFlagsNum;
    MassRemovedFlags** massFlagsEnd = &massFlags[massStage];
    while (massFlags != massFlagsEnd) {
        s32 stageNum = (*massFlags)->mStageNum;
        massStage = 0;
        if (stageNum > 0) {
            do {
                MassRemovedFlags* massFlags2 = *massFlags;
                s32 stageNum2 = massFlags2->mStageNum;
                s32* p3 = &massFlags2->mStageNum;
                s32 v4 = stageNum2;
                s32 v5 = massStage;
                if ((u32)v4 > (u32)v5) {
                    stageNum2 = p3[1];
                    p3 = (s32*)(massStage * 3);
                }
                massStage++;
                s32 massStageFlags = (u32)v4 > (u32)v5 ? stageNum2 + ((s32)p3 << 2) : p3[1];
                field<s32>(massStageFlags, 0x0) = 0;
                field<s32>(massStageFlags, 0x4) = 0;
                field<s32>(massStageFlags, 0x8) = 0;
            } while (massStage < stageNum);
        }
        massFlags = &massFlags[1];
    }
}

void MapMgr::loadStageInfos()
{
    const char* string3;
    const char* string2;
    GameLoadArg loadArg;
    s32 soundKind;
    s32 name;
    s32 course;
    s32 stage;
    const char* string;
    loadArg.mInstanceHeap = NULL;
    loadArg.mLoadDataHeap = NULL;
    loadArg.mInstanceAlignment = 32;
    loadArg.mLoadDataAlignment = 0;
    loadArg.mLoadDataBuffer = NULL;
    loadArg.mLoadDataBufferSize = 0;
    loadArg.mFactory = NULL;
    loadArg.mDevice = NULL;
    loadArg.mDivSize = 0;
    new (&loadArg) sead::SafeString((const char*)data_006C57E0);
    loadArg.mFolder.mStringTop = "World";
    loadArg.mLevel = 7;
    field<s32>(&loadArg, 0x2C) = (s32)data_006F5988;
    loadArg.mPath.mStringTop = "Byaml/Mapdata.byaml";
    loadArg.mIsUnlisted = true;
    loadArg.unk36 = 0;
    loadArg.mCopiesData = false;
    loadArg.mArchive = 0;
    GameResource* gameResource = sGameResourceMgr->load(&loadArg);
    ByamlIter root(gameResource->mRawData);
    ByamlIter list;
    bool v2 = root.tryGetIterByKey(&list, "numeric");
    if (v2) {
        s32 size = list.getSize();
        for (s32 courseIndex = 0; courseIndex < size; courseIndex++) {
            name = 0;
            bool v4 = list.tryGetIntByIndex(&name, courseIndex);
            if (v4) mCourseInfos[courseIndex].createStageInfos(name);
        }
    }
    bool v8 = root.tryGetIterByKey(&list, "scene");
    if (v8) {
        s32 sceneNum = list.getSize();
        ByamlIter scene;
        s32 sceneIndex = 0;
        if (sceneNum > 0) {
            do {
                bool v11 = list.tryGetIterByIndex(&scene, sceneIndex);
                if (!v11) break;
                soundKind = 0;
                s32 v13 = (s32)data_006C57E0;
                s32 v14 = (s32)data_006C57E0;
                string = NULL;
                s32 v15 = (s32)data_006C57E0;
                bool v16 = scene.tryGetStringByIndex(&string, 0);
                if (v16) v13 = (s32)string;
                string2 = NULL;
                bool v18 = scene.tryGetStringByIndex(&string2, 1);
                if (v18) v14 = (s32)string2;
                string3 = NULL;
                bool v20 = scene.tryGetStringByIndex(&string3, 4);
                if (v20) v15 = (s32)string3;
                course = 0;
                scene.tryGetIntByIndex(&course, 2);
                stage = 0;
                scene.tryGetIntByIndex(&stage, 3);
                scene.tryGetIntByIndex(&soundKind, 5);
                s32 stageIndex = stage;
                sceneIndex++;
                CourseInfo* courseInfo = &mCourseInfos[course];
                StageInfo* stageInfo = (u32)courseInfo->mStageInfoNum > (u32)stageIndex ? &courseInfo->mStageInfos[stageIndex] : courseInfo->mStageInfos;
                stageInfo->mSoundKind = (StageSoundKind)soundKind;
                stageInfo->mName.mStringTop = (const char*)v13;
                field<s32>(stageInfo, 0x10) = v14;
                stageInfo->unk14.mStringTop = (const char*)v15;
            } while (sceneIndex < sceneNum);
        }
    }
}

void MapMgr::load()
{
    s32 loadArg[20];
    s32 entrance;
    s32 b38[2];
    f32 x;
    s32 oldHeap;
    f32 y;
    const char* archive;
    sead::Heap* mapHeap = sead::FrameHeap::tryCreate(0, "MapMgr", sead::Heap::getCurrent(), 1, false);
    if (!mapHeap) {
        oldHeap = 1;
    } else {
        oldHeap = (s32)sHeapMgr->setCurrentHeap(mapHeap);
    }
    sead::Heap* heap2 = (sead::Heap*)oldHeap;
    mMapFlags[0] = 0;
    mMapFlags[1] = 0;
    StageMgr* sStageMgr2 = sStageMgr;
    Course course = sStageMgr2->mLocation.mCourse;
    s32 stage = sStageMgr2->mLocation.mStage;
    if (course == cCourse_Demo) {
        field<s32>(this, 0x772C) = 0;
        const char* archiveName = (const char*)data_006C57E0;
        field<s32>(b38, 0x4) = (s32)data_006C57E0;
        if (stage == 2) {
            archive = "Course/dgn_EastCommon.bch";
        } else {
            if (stage != 4) {
                if (stage == 8) {
                    archiveName = "Course/Demo090_Common.bch";
                    field<s32>(b38, 0x4) = (s32)"Course/Demo090_Common.bch";
                }
                archive = (const char*)field<s32>(b38, 0x4);
                goto L35;
            }
            archive = "Course/Demo050_Common.bch";
        }
        archiveName = archive;
        field<s32>(b38, 0x4) = (s32)archive;
    L35:;
        if (*archive != 0) {
            new (loadArg) sead::SafeString((const char*)data_006C57E0);
            field<s32>(loadArg, 0x8) = 0;
            field<s32>(loadArg, 0xC) = 0;
            field<s32>(loadArg, 0x10) = 32;
            field<s32>(loadArg, 0x14) = 0;
            field<s32>(loadArg, 0x1C) = 0;
            field<s32>(loadArg, 0x20) = 0;
            field<s32>(loadArg, 0x30) = (s32)"World";
            field<u8>(loadArg, 0x34) = 7;
            field<u8>(loadArg, 0x35) = 4;
            field<u8>(loadArg, 0x36) = 0;
            field<u8>(loadArg, 0x37) = 0;
            s32 v4 = field<s32>(b38, 0x4);
            field<s32>(loadArg, 0x18) = 0;
            field<s32>(loadArg, 0x2C) = (s32)data_006F5988;
            field<s32>(loadArg, 0x24) = 0;
            field<s32>(loadArg, 0x40) = v4;
            field<u8>(loadArg, 0x38) = 0;
            field<u8>(loadArg, 0x4C) = 1;
            field<s32>(loadArg, 0x28) = 0;
            field<s32>(loadArg, 0x3C) = (s32)data_006F5988;
            field<s32>(loadArg, 0x44) = 0;
            field<s32>(loadArg, 0x48) = 0;
            sead::FileDevice* fileDevice = sGameResourceMgr->findWorldFileDevice(archiveName, -1);
            field<s32>(loadArg, 0x48) = (s32)fileDevice;
            if (fileDevice) field<s32>(this, 0x772C) = (s32)sModelResourceMgr->load((ModelLoadArg*)loadArg);
        }
        s32 sharedResource = field<s32>(this, 0x772C);
        if (sharedResource != 0) mSharedResource = (ModelResource*)sharedResource;
    }
    if (sPlayerMgr->isPlayerState(0xA6)) sActorMgr->mCourseWork->mWaterLevels[0] = 0;
    mCourseInfo->setStage(stage);
    if ((u32)course >= 64) course = cCourse_IndoorLight;
    mStage = stage;
    s32 stageNum = mCourseInfos[course].mStageNum;
    CourseInfo* courseInfo = &mCourseInfos[course];
    if (stage < 0 || stage >= stageNum) stage = 0;
    StageInfo* stageInfos = courseInfo->mStageInfos;
    if ((u32)courseInfo->mStageInfoNum > (u32)stage) stageInfos = &stageInfos[stage];
    mStageInfo.mSoundKind = stageInfos->mSoundKind;
    mStageInfo.mName.mStringTop = stageInfos->mName.mStringTop;
    field<s32>(this, 0x5B64) = field<s32>(stageInfos, 0x10);
    mStageInfo.unk14.mStringTop = stageInfos->unk14.mStringTop;
    addRecentStage(&sStageMgr2->mLocation);
    mCourseInfo->getStageOffset(&mStageOffset, mStageInfo.mName);
    unk3C = (s32)mRooms;
    mRooms = new MapRooms();
    entrance = sStageMgr2->mLocation.mEntrance;
    mRooms->loadStage(&entrance);
    s32 entranceIndex = entrance;
    if (entranceIndex < 0) {
        MapRooms* rooms = mRooms;
        mEntrance.mPosition = rooms->mEntrances[0].mPosition;
        mEntrance.mStartPosition = rooms->mEntrances[0].mStartPosition;
        mEntrance.mAngle = rooms->mEntrances[0].mAngle;
        mEntrance.mIsRestart = (u16)rooms->mEntrances[0].mIsRestart;
        mEntrance.mRoom = (u16)rooms->mEntrances[0].mRoom;
        mEntrance.mPlacementId = (u16)rooms->mEntrances[0].mPlacementId;
        mEntrance.mLinkId = (u16)rooms->mEntrances[0].mLinkId;
        mEntrance.mName = rooms->mEntrances[0].mName;
        if (mHasReturnPosition) {
            mHasReturnPosition = false;
            mEntrance.mAngle = mReturnAngle;
            mEntrance.mPosition.x = mReturnPosition.x;
            y = mReturnPosition.y;
            mEntrance.mPosition.y = y;
            mEntrance.mPosition.z = mReturnPosition.z;
            mEntrance.mStartPosition.x = mEntrance.mPosition.x;
            mEntrance.mStartPosition.y = y;
            mEntrance.mStartPosition.z = mEntrance.mPosition.z;
            mEntrance.mRoom = mReturnRoom;
            mEntrance.mPlacementId = -1;
        }
    } else {
        s32 entranceOffset = entranceIndex * 5;
        StageEntrance* entrances = &mRooms->mEntrances[0];
        s32 entranceData = (s32)((u8*)entrances + entranceOffset * 8);
        mEntrance.mPosition.x = field<f32>(entrances, entranceOffset * 8);
        mEntrance.mPosition.y = field<f32>(entranceData, 0x4);
        mEntrance.mPosition.z = field<f32>(entranceData, 0x8);
        mEntrance.mStartPosition.x = field<f32>(entranceData, 0xC);
        mEntrance.mStartPosition.y = field<f32>(entranceData, 0x10);
        mEntrance.mStartPosition.z = field<f32>(entranceData, 0x14);
        mEntrance.mAngle = field<s32>(entranceData, 0x18);
        mEntrance.mIsRestart = field<u16>(entranceData, 0x1C);
        mEntrance.mRoom = field<u16>(entranceData, 0x1E);
        mEntrance.mPlacementId = field<u16>(entranceData, 0x20);
        mEntrance.mLinkId = field<u16>(entranceData, 0x22);
        mEntrance.mName = (sead::SafeString*)field<s32>(entranceData, 0x24);
    }
    Course course2 = sStageMgr2->mLocation.mCourse;
    if ((u32)(course2 - 9) > 0xC && course2 < cCourse_TestLocalize) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorBase** actor = sActorMgr2->findNextActor(cActorId_MapField, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != actor) {
                ActorBase* mapField = *actor;
                if (mapField) ((MapField*)mapField)->updateLowVisibility();
                actor = sActorMgr2->findNextActor(cActorId_MapField, &actor[1]);
            }
        }
    } else if ((u16)mEntrance.mIsRestart != 1) {
        goto L12E;
    }
    sStageMgr->mLastEntrance = sStageMgr2->mLocation;
L12E:;
    mapHeap->adjust();
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap2);
}

void MapMgr::prepareCourse()
{
    s32 b90[4];
    s32 b78[21];
    const char* p15;
    s32 topFloor;
    s32 v18;
    mAnimNum = 0;
    StageMgr* sStageMgr2 = sStageMgr;
    mCourseInfo = (CourseInfo*)((u8*)this + (s16)sStageMgr2->mLocation.mCourse * (s16)0x5B * 4 + 0x44);
    if (sSceneMgr->mSceneKind == cSceneKind_FileSelect) {
        sead::TaskBase* scene = sStageMgr2->mScene;
        ((FileSelectBackground*)field<s32>(scene, 0x138))->setFlags((StageLocation*)((u8*)scene + 0xE0));
    }
    Course course = sStageMgr2->mLocation.mCourse;
    s32 v3 = field<s32>(this, (s16)course * (s16)0x5B * 4 + 0x44);
    loadWorldMapModel(course);
    if (v3 > 0) {
        void* p = operator new[](v3 * 7 << 3, NULL, 4);
        if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_0063ADA0, 0x38, v3);
        if (p) {
            mRemovedFlags = (StageRemovedFlags*)p;
            mRemovedFlagsNum = v3;
        }
    }
    mCourseInfo->prepareCourse(sStageMgr2->mLocation.mCourse, v3);
    field<s32>(b78, 0x50) = (s32)&mSharedResource;
    mSharedResource = NULL;
    MassRemovedFlags** massFlags = mMassFlags;
    MassRemovedFlags** p3 = &massFlags[mMassFlagsNum];
    Course course2 = sStageMgr2->mLocation.mCourse;
    if ((u32)(course2 - 9) > 0xC) {
        while (massFlags != p3) {
            s32* p4 = &(*massFlags)->mStageNum;
            if (v3 + 1 > 0) {
                void* p5 = operator new[]((v3 + (v3 + 1) * 2 + 1) * 4, NULL, 4);
                if (p5) __aeabi_vec_ctor_nocookie_nodtor(p5, (void*)&func_0063ADE0, 0xC, v3 + 1);
                if (p5) {
                    p4[1] = (s32)p5;
                    *p4 = v3 + 1;
                }
            }
            massFlags = &massFlags[1];
        }
    } else if (course2 == cCourse_DungeonHera || course2 == cCourse_DungeonIce || course2 == cCourse_DungeonGanon) {
        if ((u32)(sStageMgr->mLocation.mCourse - 9) <= 0xC) {
            CourseInfo* courseInfo = mCourseInfo;
            topFloor = courseInfo->mTopFloor;
            s16 bottomFloor = courseInfo->mBottomFloor;
            s32 v14 = (s16)topFloor * (s16)bottomFloor;
            if (v14 != 0) {
                if (v14 < 0) {
                    topFloor = topFloor + ((bottomFloor ^ bottomFloor >> 0x1F) - (bottomFloor >> 0x1F));
                    goto L9A;
                }
                if (topFloor > 0) goto L9A;
                topFloor = (bottomFloor ^ bottomFloor >> 0x1F) - (bottomFloor >> 0x1F);
                goto L9A;
            }
        }
        topFloor = 1;
    L9A:;
        s32 v15 = topFloor + 2;
        while (massFlags != p3) {
            s32* p10 = &(*massFlags)->mStageNum;
            if (v15 > 0) {
                void* p11 = operator new[](v15 * 0xC, NULL, 4);
                if (p11) __aeabi_vec_ctor_nocookie_nodtor(p11, (void*)&func_0063ADE0, 0xC, v15);
                if (p11) {
                    p10[1] = (s32)p11;
                    *p10 = v15;
                }
            }
            massFlags = &massFlags[1];
        }
    } else {
        while (massFlags != p3) {
            s32* p7 = &(*massFlags)->mStageNum;
            void* p8 = operator new[](0x84, NULL, 4);
            if (p8) {
                __aeabi_vec_ctor_nocookie_nodtor(p8, (void*)&func_0063ADE0, 0xC, 0xB);
                if (p8) {
                    p7[1] = (s32)p8;
                    *p7 = 0xB;
                }
            }
            massFlags = &massFlags[1];
        }
    }
    s32 stage = sStageMgr2->mLocation.mStage;
    const char* p13 = (const char*)data_006C57E0;
    const char* p14 = (const char*)data_006C57E0;
    field<s32>(b90, 0x4) = (s32)data_006C57E0;
    Course course3 = sStageMgr2->mLocation.mCourse;
    if (course3 == cCourse_DungeonHagure) {
        p15 = "Course/dgn_HagureCommon.bch";
    } else {
        if (course3 <= cCourse_DungeonHagure) {
            switch (course3) {
            case cCourse_FieldLight:
                if (stage != 0x2A) goto L16A;
                p15 = "Course/Demo090_Common.bch";
                goto L16B;
            case cCourse_FieldDark:
                goto LF2;
            case cCourse_IndoorLight:
                if (stage == 4) goto L10F;
                if (stage == 6) goto LFE;
                if (stage == 0xC) goto L10F;
                break;
            case cCourse_IndoorDark:
                switch (stage) {
                case 1: case 5: case 6: case 7: case 11:
                    goto L10F;
                case 4:
                    goto L161;
                case 0: case 2: case 3: case 8: case 9: case 10: default:
                    break;
                }
                break;
            case cCourse_CaveLight:
                goto L10F;
            case cCourse_CaveDark:
                if (stage == 0) goto L15D;
                goto L10F;
            case cCourse_CrossBattle:
                if (stage == 1) goto L16A;
                goto L16F;
            case cCourse_DungeonEast:
                p15 = "Course/dgn_EastCommon.bch";
                goto L16B;
            case cCourse_DungeonWind:
                p15 = "Course/dgn_WindCommon.bch";
                goto L16B;
            case cCourse_DungeonHera:
                p15 = "Course/dgn_HeraCommon.bch";
                goto L16B;
            case cCourse_DungeonCastle:
                goto LFE;
            case cCourse_DungeonDark:
                p15 = "Course/dgn_DarkCommon.bch";
                goto L16B;
            case cCourse_DungeonWater:
                goto L15D;
            case cCourse_DungeonDokuro:
                p15 = "Course/dgn_DokuroCommon.bch";
                goto L16B;
            case cCourse_Dummy7: case cCourse_Demo: default:
                goto L16F;
            }
            p15 = "Course/idr_Common.bch";
            goto L16B;
        LFE:;
            p15 = "Course/dgn_CastleCommon.bch";
            goto L16B;
        L15D:;
            p15 = "Course/dgn_WaterCommon.bch";
            goto L16B;
        }
        if (course3 == cCourse_TestLocalize) goto L10F;
        if (course3 <= cCourse_TestLocalize) {
            if (course3 == cCourse_DungeonGanon) goto L161;
            if (course3 > cCourse_DungeonGanon) {
                if (course3 == cCourse_DungeonBoss) goto L161;
                if (course3 != cCourse_E3Field) goto L16F;
                goto L16A;
            }
            if (course3 == cCourse_DungeonIce) {
                p15 = "Course/dgn_IceCommon.bch";
                goto L16B;
            }
            if (course3 == cCourse_DungeonSand) {
                p15 = "Course/dgn_SandCommon.bch";
                goto L16B;
            }
            if (course3 != cCourse_DungeonKame) goto L16F;
            p15 = "Course/dgn_KameCommon.bch";
            goto L16B;
        }
        if (course3 != cCourse_TestNakamura) {
            if (course3 > cCourse_TestNakamura) {
                if (course3 != cCourse_TestOkane && course3 != cCourse_TestMinato) goto L16F;
                p13 = "Course/fld_o_Common.bch";
                p14 = "Course/fld_o_Common.bch";
                field<s32>(b90, 0x4) = (s32)"Course/fld_o_Common.bch";
                goto L16F;
            }
            if (course3 == cCourse_TestCrossBattle) {
                if (stage != 2 && stage != 3) goto L16F;
                goto L16A;
            }
            if (course3 == cCourse_TestDesigner) {
                if (stage == 0xE) goto L10F;
                goto L16F;
            }
            if (course3 != cCourse_TestMouri) goto L16F;
            goto L16A;
        }
    LF2:;
        p15 = "Course/fld_u_Common.bch";
        goto L16B;
    L161:;
        p15 = "Course/dgn_GanonCommon.bch";
        goto L16B;
    L10F:;
        p15 = "Course/cave_Common.bch";
        goto L16B;
    L16A:;
        p15 = "Course/fld_o_Common.bch";
    }
L16B:;
    p13 = p15;
    p14 = p15;
    field<s32>(b90, 0x4) = (s32)p15;
L16F:;
    if (((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(p13))->isEqual("")) {
        v18 = 1;
    } else {
        v18 = 0;
    }
    sead::FileDevice* fileDevice = NULL;
    if ((v18 ^ 1) != 0) {
        field<s32>(b78, 0x8) = (s32)fileDevice;
        field<s32>(b78, 0xC) = (s32)fileDevice;
        field<s32>(b78, 0x10) = 32;
        field<s32>(b78, 0x14) = (s32)fileDevice;
        field<s32>(b78, 0x18) = (s32)fileDevice;
        field<s32>(b78, 0x1C) = (s32)fileDevice;
        field<s32>(b78, 0x20) = (s32)fileDevice;
        field<s32>(b78, 0x24) = (s32)fileDevice;
        new (b78) sead::SafeString((const char*)data_006C57E0);
        field<s32>(b78, 0x28) = (s32)fileDevice;
        new ((void*)((s32)b78 + 0x2C)) sead::SafeString("World");
        field<u8>(b78, 0x34) = 7;
        field<u8>(b78, 0x35) = 4;
        field<u8>(b78, 0x36) = (s32)fileDevice;
        field<u8>(b78, 0x37) = (s32)fileDevice;
        field<s32>(b78, 0x3C) = (s32)data_006F5988;
        s32 v19 = field<s32>(b90, 0x4);
        field<u8>(b78, 0x38) = (s32)fileDevice;
        field<s32>(b78, 0x44) = (s32)fileDevice;
        field<s32>(b78, 0x48) = (s32)fileDevice;
        field<s32>(b78, 0x40) = v19;
        field<u8>(b78, 0x4C) = 1;
        fileDevice = sGameResourceMgr->findWorldFileDevice(p14, -1);
        field<s32>(b78, 0x48) = (s32)fileDevice;
        if (fileDevice) {
            field<u8>(b78, 0x36) = 7;
            fileDevice = (sead::FileDevice*)sModelResourceMgr->load((ModelLoadArg*)b78);
            field<s32>(field<s32>(b78, 0x50), 0x0) = (s32)fileDevice;
        }
    }
}

void MapMgr::addMassFlags(MassRemovedFlags* flags)
{
    MassRemovedFlags** massFlags = mMassFlags;
    s32 massFlagsNum = mMassFlagsNum;
    MassRemovedFlags** entry = massFlags;
    MassRemovedFlags** end = &massFlags[massFlagsNum];
    if (massFlags != end) {
        do {
            if (*entry == flags) return;
            entry = &entry[1];
        } while (entry != end);
    }
    if (massFlagsNum < mMassFlagsNumMax) {
        massFlags[massFlagsNum] = flags;
        mMassFlagsNum++;
    }
}

void MessageMgr::exitCourse()
{
    typedef void (sead::StrTreeMap::*ClearNode)(sead::StrTreeMapNode*);

    if (mCourseMessageFiles.mWork == NULL) return;

    sead::StrTreeMapDelegate clearNode;
    clearNode.unk0 = (s32)data_006F7BF0;
    clearNode.mObject = &mCourseMessageFiles;
    (ClearNode&)clearNode.mFunction = (ClearNode)&sead::StrTreeMap::onClearNode;
    if (mCourseMessageFiles.mRoot != NULL) mCourseMessageFiles.mRoot->callForEach(&clearNode);
    mCourseMessageFiles.mSize = 0;
    mCourseMessageFiles.mRoot = NULL;

    // All nodes are free again.
    MessageFileMapNode* nodes = (MessageFileMapNode*)mCourseMessageFiles.mWork;
    s32 last = mCourseMessageFiles.mCapacity - 1;
    mCourseMessageFiles.mFreeNodes = (sead::StrTreeMapNode*)nodes;
    for (s32 i = 0; i < last; i++) *(MessageFileMapNode**)&nodes[i] = &nodes[i + 1];
    *(MessageFileMapNode**)&nodes[last] = NULL;

    deleteArray(nodes);
    mCourseMessageFiles.mCapacity = 0;
    mCourseMessageFiles.mFreeNodes = NULL;
    mCourseMessageFiles.mWork = NULL;
}

void MessageMgr::prepareCourse(const sead::SafeString& course)
{
    s32 oldHeap;
    sead::Heap* heap2_ = sead::FrameHeap::tryCreate(0, "MsgMgr::Course", sead::Heap::getCurrent(), 1, false);
    if (!heap2_) {
        oldHeap = 1;
    } else {
        oldHeap = (s32)sHeapMgr->setCurrentHeap(heap2_);
    }
    loadFlowFiles(course);
    loadMessageFiles(course);
    mFlowMessageFile = new FlowMessageFile();
    sead::Heap* heap2 = (sead::Heap*)oldHeap;
    if (oldHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    heap2_->adjust();
    MessageFlowMgr* flowMgr = new MessageFlowMgr();
    mFlowMgr = flowMgr;
    (flowMgr)->initialize(NULL);
}

void MessageMgr::loadMessageFiles(const sead::SafeString& course)
{
    s32 fileName[23];
    const char* name[6];
    s32 key[2];
    sead::StrTreeMapNode* newNode;
    void* file;
    if (!mCourseMessageFiles.mWork) {
        ByamlIter root(mMessageByaml->mRawData);
        ByamlIter files;
        if (root.tryGetIterByKey(&files, course.cstr())) {
            s32 size = files.getSize();
            if (size > 0) {
                void* nodes = operator new[](size * 0x54, NULL, 4);
                if (nodes) {
                    mCourseMessageFiles.mCapacity = size;
                    mCourseMessageFiles.mFreeNodes = (sead::StrTreeMapNode*)nodes;
                    if (size - 1 > 0) {
                        s32 nodeOffset = 0;
                        s32 nodeCount = size - 1;
                        do {
                            nodeCount--;
                            field<s32>(nodes, nodeOffset * 4) = (s32)((u8*)nodes + nodeOffset * 4 + 0x54);
                            nodeOffset += 0x15;
                        } while (nodeCount != 0);
                    }
                    field<s32>(nodes, size * 84 - 0x54) = 0;
                    mCourseMessageFiles.mWork = nodes;
                }
            }
            s32 i = 0;
            if (size > 0) {
                field<s32>(fileName, 0x58) = (s32)data_006F4F48;
                do {
                    name[0] = NULL;
                    if (files.tryGetStringByIndex((const char**)name, i)) {
                        new (fileName) sead::FormatFixedSafeString<64>("%s.msbt", name[0]);
                        void* memory = operator new(16, NULL, 4);
                        if (!memory) {
                            file = NULL;
                        } else {
                            initMessageFile(memory);
                            file = memory;
                        }
                        if (!loadMessageFile(file, *(sead::SafeString*)fileName, 3, NULL)) {
                            if (file) {
                                destroyMessageFile(file);
                                deleteObject(file);
                            }
                            file = NULL;
                        }
                        if (file) {
                            const char* nameTop = name[0];
                            new (((sead::SafeString*)key)) sead::SafeString(nameTop);
                            if (mCourseMessageFiles.mCapacity <= mCourseMessageFiles.mSize) {
                                sead::StrTreeMapNode* node = mCourseMessageFiles.find(mCourseMessageFiles.mRoot, nameTop);
                                if (node && &node->unk18) node->unk18.unk0 = (S_00687F18__18*)file;
                            } else {
                                sead::StrTreeMapNode* freeNodes = mCourseMessageFiles.mFreeNodes;
                                if (!freeNodes) {
                                    newNode = NULL;
                                } else {
                                    mCourseMessageFiles.mFreeNodes = (sead::StrTreeMapNode*)freeNodes->unk0;
                                    new (&freeNodes->mKey) sead::SafeString((const char*)data_006C57E0);
                                    freeNodes->mLeft = NULL;
                                    freeNodes->mRight = NULL;
                                    freeNodes->mColor = cTreeMapNodeColor_Red;
                                    freeNodes->unk0 = (S_00687F18__0*)field<s32>(fileName, 0x58);
                                    field<s32>(freeNodes, 0x1C) = (s32)&mCourseMessageFiles;
                                    freeNodes->unk18.unk0 = (S_00687F18__18*)file;
                                    name[3] = (const char*)0x31;
                                    freeNodes->unk50 = 0;
                                    name[5] = (const char*)((sead::SafeString*)key);
                                    s32 length = ((sead::SafeString*)key)->calcLength();
                                    s32 keyBufferSize = (s32)name[3];
                                    s32 name4 = (s32)name[5];
                                    name[4] = (const char*)((u8*)freeNodes + 0x20);
                                    if (keyBufferSize <= length) length = keyBufferSize - 1;
                                    ((void (*)(s32))field<s32>(field<s32>(((sead::SafeString*)key), 0x0), 0x8))(name4);
                                    memcpy((void*)name[4], (void*)((sead::SafeString*)key)->mStringTop, length);
                                    field<u8>(freeNodes, length + 0x20) = 0;
                                    newNode = freeNodes;
                                    freeNodes->mKey.mStringTop = (const char*)((u8*)freeNodes + 0x20);
                                }
                                mCourseMessageFiles.mSize++;
                                sead::StrTreeMapNode* newRoot = mCourseMessageFiles.insert(mCourseMessageFiles.mRoot, newNode);
                                mCourseMessageFiles.mRoot = newRoot;
                                newRoot->mColor = cTreeMapNodeColor_Black;
                            }
                        }
                    }
                    i++;
                } while (i < size);
            }
        }
    }
}

void MessageMgr::loadFlowFiles(const sead::SafeString& course)
{
    GameLoadArg loadArg;
    const char* name;
    ByamlIter root(mFlowChartByaml->mRawData);
    ByamlIter load;
    root.tryGetIterByKey(&load, "Load");
    ByamlIter files;
    if (load.tryGetIterByKey(&files, course.cstr())) {
        s32 size = files.getSize();
        for (s32 i = 0; i < size; i++) {
            name = NULL;
            if (files.tryGetStringByIndex(&name, i)) {
                sead::FormatFixedSafeString<64> fileName("%s.msbf", ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(name))->cstr());
                loadArg.mInstanceHeap = NULL;
                loadArg.mLoadDataHeap = NULL;
                loadArg.mInstanceAlignment = 32;
                loadArg.mLoadDataAlignment = 0;
                loadArg.mLoadDataBuffer = NULL;
                loadArg.mLoadDataBufferSize = 0;
                loadArg.mFactory = NULL;
                loadArg.mDevice = NULL;
                loadArg.mDivSize = 0;
                new (&loadArg) sead::SafeString((const char*)data_006C57E0);
                loadArg.mLevel = 7;
                loadArg.mCopiesData = false;
                loadArg.mFolder.mStringTop = "World/Flow";
                loadArg.mArchive = 3;
                const char* stringTop = fileName.mStringTop;
                loadArg.unk36 = 0xE;
                field<s32>(&loadArg, 0x2C) = (s32)data_006F5988;
                loadArg.mPath.mStringTop = stringTop;
                loadArg.mIsUnlisted = false;
                sGameResourceMgr->load(&loadArg);
            }
        }
    }
}

void ActorMgr::removeAll()
{
    mTable.forEach((void*)&removeActor, NULL);
    removeDeadActors();
    mStageWork = NULL;
    mCourseWork = NULL;
    sead::Heap* massUnitHeap = mMassUnitHeap;
    if (massUnitHeap) {
        massUnitHeap->destroy();
        mMassUnitHeap = NULL;
    }
    sead::Heap* massExpHeap = mMassExpHeap;
    if (massExpHeap) {
        massExpHeap->destroy();
        mMassExpHeap = NULL;
    }
}

void ActorMgr::createMassHeap(bool isExpHeap)
{
    void* massFlags = operator new(0x34);
    if (massFlags) {
        ((MassRemovedFlags*)massFlags)->construct();
        ((MassRemovedFlags*)((u8*)massFlags + 0xC))->construct();
        ((MassRemovedFlags*)((u8*)massFlags + 0x18))->construct();
        ((MassRemovedFlags*)((u8*)massFlags + 0x24))->construct();
        field<u16>(massFlags, 0x30) = 0;
        field<u16>(massFlags, 0x32) = 1;
    }
    mCourseWork = (CourseWork*)massFlags;
    if (!isExpHeap) {
        mMassUnitHeap = sead::UnitHeap::tryCreate(0x2A800, 8, "MassUnitHeap", 4, sGameResourceMgr->mCurrentHeap, false);
        return;
    }
    mMassExpHeap = sead::ExpHeap::tryCreate(0xB0000, sead::SafeString("MassExpHeap"), NULL, 1, false);
}

void EventMgr::exitCourse()
{
    clear();
}

void SoundMgr::onCourseExit()
{
    mEnvSoundMgr->onCourseExit();
    mSEPlayer->mIsEnabled = false;
    mSEPlayer->unk85 = 0;
    mSourceMgr->disableAll();
    mScreenBasedFlags &= ~2;
    mHasLeftStage = false;
}

void SoundMgr::onCourseEnter()
{
    if (!mHasLeftStage) unk83 = 1;
    GameAudioPlayer* player = mPlayer;
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (sceneKind == cSceneKind_FileSelect || sceneKind == cSceneKind_Staffroll) {
        player->setPlayerVolume(0x4000004, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000008, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000009, 0, 0.0f);
        mPlayer->setPlayerVolume(0x400000A, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000005, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000007, 0, 0.0f);
        mPlayer->setPlayerVolume(0x4000006, 0, 0.0f);
    } else {
        player->resetPlayerVolumes();
    }
    mSourceMgr->onCourseEnter();
    mEnvSoundMgr->onCourseEnter();
    SEPlayer* sEPlayer = mSEPlayer;
    sEPlayer->mIsEnabled = true;
    sEPlayer->unk85 = 1;
    sEPlayer->mIsTalkEnabled = true;
    mSourceMgr->enableAll();
    mBgmMgr->mCanStart = true;
    if (DemoMgr::isDemoStage() && sStageMgr->mLocation.mStage == 8) mSEPlayer->mIsTalkEnabled = false;
}

void SoundMgr::loadCourse(StageLocation* location)
{
    if (location->mCourse == cCourse_Demo) {
        sead::FixedSafeString<64> bgmName;
        mEnvSoundMgr->getBgmName(&bgmName, location, true);
        mBgmMgr->prepare(bgmName);
    }
}

void CameraMgr::prepareCourse()
{
    s32 fissure = 0;
    s32 none = fissure;
    do {
        s32* fissureIds = &mFissureIds[safeIndex(fissure, 8)];
        fissure++;
        *fissureIds = none;
    } while (fissure < 8);
    s32 area = 0;
    do {
        s32* offsetAreaIds = &mOffsetAreaIds[safeIndex(area, 8)];
        area++;
        *offsetAreaIds = none;
    } while (area < 8);
    f32 lastAddDistance = mLastAddDistance;
    mAddDistance = 0.0f;
    mIsAddDistanceChanged = lastAddDistance != 0.0f ? 1 : 0;
    field<u8>(this, 0xE2) = none;
    mIsNextFocusWaiting = none;
}

void StageMgr::exitCourse()
{
    mIsStageLoading = true;
    sSceneEnvMgr->exitCourse();
    s32 i = 0;
    ActorCircleMgr* sActorCircleMgr2 = sActorCircleMgr;
    if (sActorCircleMgr2->mCircles.mPtrNum > 0) {
        do {
            void* entry = sActorCircleMgr2->mCircles.mPtrs[i];
            i++;
            field<s32>(entry, 0x0) = (s32)sActorCircleMgr2->mFreeCircles;
            sActorCircleMgr2->mFreeCircles = (ActorCircle*)entry;
        } while (sActorCircleMgr2->mCircles.mPtrNum > i);
    }
    sActorCircleMgr2->mCircles.mPtrNum = 0;
    sActorCircleMgr2->mActiveCircles.mPtrNum = 0;
    sPlayerObjectMgr->exitCourse();
    sActorMgr->removeAll();
    sMapMgr->exitCourse();
    sMessageMgr->exitCourse();
    sEventMgr->exitCourse();
    sSoundMgr->onCourseExit();
    sMenuMgr->exitCourse();
    sSceneMgr->mLoadThread->waitUntilIdle();
    mStageHeaps[0] = NULL;
    mStageHeaps[1] = NULL;
    mPreloadedArchive = NULL;
    mPreloadedLocation.mCourse = (Course)255;
    sEffectSystem->exitCourse();
    mIsCourseLoading = true;
}

void StageMgr::prepareCourse()
{
    s32 environmentName[2];
    s32 isExpHeap;
    mIsCourseLoading = true;
    mIsStageLoading = true;
    mCourseFrame = 0;
    SceneMgr* sSceneMgr2 = sSceneMgr;
    if (mUsesStartLocation) {
        mNextLocation = sSceneMgr2->mStartLocation;
        sSceneMgr2->mStartLocation.mCourse = (Course)-1;
    }
    SceneKind sceneKind = sSceneMgr2->mSceneKind;
    if (sceneKind == cSceneKind_FileSelect) {
        sead::TaskBase* scene = mScene;
        s32 v = field<s32>(scene, 0xE0);
        s32 v2 = field<s32>(scene, 0xE4);
        field<s32>(this, 0x50) = field<s32>(scene, 0xE8);
        field<s32>(this, 0x48) = v;
        mNextLocation.mStage = v2;
    } else if (sceneKind == cSceneKind_Staffroll) {
        sead::TaskBase* scene2 = mScene;
        s32 v3 = field<s32>(scene2, 0xBC);
        s32 v4 = field<s32>(scene2, 0xC0);
        field<s32>(this, 0x50) = field<s32>(scene2, 0xC4);
        field<s32>(this, 0x48) = v3;
        mNextLocation.mStage = v4;
    }
    Course course = mNextLocation.mCourse;
    mUsesStartLocation = false;
    if (course != (Course)-1) {
        s32 stage = mNextLocation.mStage;
        s32 v5 = field<s32>(this, 0x50);
        field<s32>(this, 0x18) = field<s32>(this, 0x48);
        mLocation.mStage = stage;
        field<s32>(this, 0x20) = v5;
        mNextLocation.mCourse = (Course)-1;
        sMapMgr->getStageInfo(mLocation.mCourse, stage);
    }
    mCaptureHeap = NULL;
    Course course2 = mLocation.mCourse;
    if ((u32)(course2 - 9) <= 0xC || (u32)(course2 - 0x18) <= 2) mCaptureHeap = sead::FrameHeap::tryCreate(0x80200, "CaptureDungeon", sGameResourceMgr->mCurrentHeap, 1, false);
    getEnvironmentName(((sead::SafeString*)environmentName), mLocation.mCourse);
    sead::FormatFixedSafeString<256> archiveName("%s.szs", ((sead::SafeString*)environmentName)->cstr());
    sGameResourceMgr->loadArchive(3, archiveName);
    sEffectSystem->prepareCourse(mLocation.mCourse);
    sSceneEnvMgr->prepareCourse(&mLocation);
    if (!StageMgr::isScrolling(&mLocation)) {
        Course course3 = mLocation.mCourse;
        if (course3 != cCourse_CrossBattle && course3 != cCourse_TestCrossBattle && course3 < cCourse_TestLocalize) {
            isExpHeap = 0;
            goto L6E;
        }
    }
    isExpHeap = 1;
L6E:;
    sActorMgr->createMassHeap(isExpHeap);
    sMapMgr->prepareCourse();
    sPlayerObjectMgr->prepareCourse();
    sCameraMgr->prepareCourse();
    getEnvironmentName(((sead::SafeString*)environmentName), mLocation.mCourse);
    const char* courseName = ((sead::SafeString*)environmentName)->cstr();
    sMessageMgr->prepareCourse(courseName);
    sMenuMgr->prepareCourse();
    sSoundMgr->loadCourse(&mLocation);
    s32 course4 = field<s32>(this, 0x18);
    s32 stage2 = mLocation.mStage;
    s32 entrance = field<s32>(this, 0x20);
    field<s32>(this, 0x24) = course4;
    mLastEntrance.mStage = stage2;
    field<s32>(this, 0x2C) = entrance;
    field<s32>(this, 0x3C) = course4;
    mCourseStart.mStage = stage2;
    field<s32>(this, 0x44) = entrance;
    sWorldRenderer->mIsCullingEnabled = true;
    mIsCourseLoading = false;
}

void PlayerObjectMgr::prepareCourse()
{
    data_0070BB68 = 1;
    mPlayer->prepareCourse();
    data_0070BB68 = -1;
}

void MenuMgr::exitCourse()
{
    unk33C = 0;
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle && !DemoMgr::isDemoStage()) {
            MainSystemBase* mainSystemBase = mMainSystemBase;
            if ((u8)mainSystemBase->mState == 3 && (u8)mainSystemBase->mNextState == 3) mainSystemBase->exitCourse();
            mSelectFrame = NULL;
            mItemShortCut = NULL;
            mGuideWindow = NULL;
            if (mTopSlot.mWindow) {
                sead::Heap* heap = mTopSlot.mHeap;
                if (heap) heap->freeAll();
                mTopSlot.mWindow = NULL;
                mTopSlot.mIndex = -1;
            }
            if (mBottomSlot.mWindow) {
                sead::Heap* heap2 = mBottomSlot.mHeap;
                if (heap2) heap2->freeAll();
                mBottomSlot.mWindow = NULL;
                mBottomSlot.mIndex = -1;
            }
        }
        Course course2 = sStageMgr->mLocation.mCourse;
        if ((u32)course2 <= 5 || (u32)(course2 - 0x16) <= 4) {
            sLayoutArchiveMgr->unload(7);
            mPinMenuWindow = NULL;
            mPins[0] = NULL;
            mPins[1] = NULL;
            mPins[2] = NULL;
            mLinkChecker = NULL;
            mDestinationIcons[0] = NULL;
            mDestinationIcons[1] = NULL;
            mDestinationIcons[2] = NULL;
            mDestinationIcons[3] = NULL;
            mDestinationIcons[4] = NULL;
            mDestinationIcons[5] = NULL;
            mDestinationIcons[6] = NULL;
            mDestinationIcons[7] = NULL;
            mRaceGoalIcon = NULL;
            Course course4 = sStageMgr->mLocation.mCourse;
            if (course4 != cCourse_DungeonWind) {
                if (course4 > cCourse_DungeonWind) {
                    if (course4 == cCourse_DungeonHera || course4 == cCourse_DungeonCastle || course4 == cCourse_DungeonSand || course4 == cCourse_AttractionLight) goto L73;
                } else if (course4 == cCourse_FieldLight || course4 == cCourse_IndoorLight || course4 == cCourse_CaveLight || course4 == cCourse_DungeonEast) {
                    goto L73;
                }
                sLayoutArchiveMgr->unload(3);
                goto L62;
            }
        L73:;
            sLayoutArchiveMgr->unload(9);
        L62:;
            if ((u32)(sStageMgr->mLocation.mCourse - 0x18) <= 2) {
                sLayoutArchiveMgr->unload(5);
                mFloorNumber = NULL;
            }
        } else if ((u32)(course2 - 9) > 0xC) {
            if (!DemoMgr::isDemoStage()) {
                Course course3 = sStageMgr->mLocation.mCourse;
                if (course3 == cCourse_CrossBattle || course3 == cCourse_TestCrossBattle) sLayoutArchiveMgr->unload(0xB);
            } else {
                if (isDemo10Stage()) sLayoutArchiveMgr->unload(0xA);
                sLayoutArchiveMgr->unload(4);
                unk33C = 1;
                mDemoSkipButton = NULL;
                mDemoAButton = NULL;
            }
        } else {
            sLayoutArchiveMgr->unload(5);
            mFloorNumber = NULL;
            mDungeonName = NULL;
        }
        mShadowLinkMenu->exitCourse();
        mAnalogTimer = NULL;
    }
}

void MenuMgr::prepareCourse()
{
    DestinationIcon* destinationIcon_;
    Pin* pin_;
    AreaMapArrow* arrow;
    s32 oldHeap;
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        sead::Heap* gameHeap = sead::FrameHeap::tryCreate(0, "UIMgrGame", sead::Heap::getCurrent(), 1, false);
        if (!gameHeap) {
            oldHeap = 1;
        } else {
            oldHeap = (s32)sHeapMgr->setCurrentHeap(gameHeap);
        }
        mMainGameScene->enterStage();
        Course course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle && !DemoMgr::isDemoStage()) {
            mBottomSlot.mHeap = sead::ExpHeap::tryCreate(0x23000, sead::SafeString("UIMgrGameBtmShare"), NULL, 1, false);
            mBottomSlot.mTable = (SharedWindowTable*)&mBottomSlot.mEntryNum;
            mTopSlot.mHeap = sead::ExpHeap::tryCreate(0x6000, sead::SafeString("UIMgrGameTopShare"), NULL, 1, false);
            mTopSlot.mTable = (SharedWindowTable*)&mTopSlot.mEntryNum;
            SelectFrame* selectFrame_ = new SelectFrame();
            mSelectFrame = selectFrame_;
            ((LayoutWindow*)selectFrame_)->addToDrawList(4);
            ItemSelectBalloon* itemSelectBalloon_ = new ItemSelectBalloon();
            mItemSelectBalloon = itemSelectBalloon_;
            ((LayoutWindow*)itemSelectBalloon_)->addToDrawList(4);
            ItemShortCut* itemShortCut_ = new ItemShortCut();
            mItemShortCut = itemShortCut_;
            ((LayoutWindow*)itemShortCut_)->addToDrawList(2);
            GuideWindow* guideWindow_ = new GuideWindow();
            mGuideWindow = guideWindow_;
            ((LayoutWindow*)guideWindow_)->addToDrawList(2);
        }
        Course course2 = sStageMgr->mLocation.mCourse;
        if ((u32)course2 <= 5 || (u32)(course2 - 0x16) <= 4) {
            sLayoutArchiveMgr->load(7, NULL);
            LinkChecker* linkChecker_ = new LinkChecker();
            mLinkChecker = linkChecker_;
            ((LayoutWindow*)linkChecker_)->addToDrawList(4);
            for (s32 i = 0; i < 8; i++) {
                destinationIcon_ = new DestinationIcon();
                mDestinationIcons[safeIndex(i, 8)] = destinationIcon_;
                mDestinationIcons[safeIndex(i, 8)]->addToDrawList(4);
            }
            RaceGoalIcon* raceGoalIcon_ = new RaceGoalIcon();
            mRaceGoalIcon = raceGoalIcon_;
            ((LayoutWindow*)raceGoalIcon_)->addToDrawList(4);
            PinMenuWindow* pinMenuWindow_ = new PinMenuWindow();
            mPinMenuWindow = pinMenuWindow_;
            ((LayoutWindow*)pinMenuWindow_)->addToDrawList(4);
            for (s32 j = 0; j < 3; j++) {
                pin_ = new Pin();
                mPins[safeIndex(j, 3)] = pin_;
                mPins[safeIndex(j, 3)]->addToDrawList(4);
            }
            for (s32 k = 0; k < 4; k++) {
                arrow = new AreaMapArrow((u8)k);
                mAreaMapArrows[safeIndex(k, 4)] = arrow;
                mAreaMapArrows[safeIndex(k, 4)]->addToDrawList(4);
            }
            Course course3 = sStageMgr->mLocation.mCourse;
            if (course3 != cCourse_DungeonWind) {
                if (course3 > cCourse_DungeonWind) {
                    if (course3 == cCourse_DungeonHera || course3 == cCourse_DungeonCastle || course3 == cCourse_DungeonSand || course3 == cCourse_AttractionLight) goto L12C;
                } else if (course3 == cCourse_FieldLight || course3 == cCourse_IndoorLight || course3 == cCourse_CaveLight || course3 == cCourse_DungeonEast) {
                    goto L12C;
                }
                sLayoutArchiveMgr->load(3, NULL);
                goto L10E;
            }
        L12C:;
            sLayoutArchiveMgr->load(9, NULL);
        L10E:;
            if ((u32)(sStageMgr->mLocation.mCourse - 0x18) <= 2) {
                sLayoutArchiveMgr->load(5, NULL);
                FloorNumber* floorNumber_ = new FloorNumber();
                mFloorNumber = floorNumber_;
                ((LayoutWindow*)floorNumber_)->addToDrawList(2);
                mFloorNumber->reset();
            }
        } else if ((u32)(course2 - 9) > 0xC) {
            bool v50 = DemoMgr::isDemoStage();
            if (!v50) {
                Course course4 = sStageMgr->mLocation.mCourse;
                if (course4 == cCourse_CrossBattle || course4 == cCourse_TestCrossBattle) sLayoutArchiveMgr->load(0xB, NULL);
            } else {
                sLayoutArchiveMgr->load(4, NULL);
                DemoAButton* demoAButton_ = new DemoAButton();
                mDemoAButton = demoAButton_;
                ((LayoutWindow*)demoAButton_)->addToDrawList(2);
                DemoSkipButton* demoSkipButton_ = new DemoSkipButton();
                mDemoSkipButton = demoSkipButton_;
                ((LayoutWindow*)demoSkipButton_)->addToDrawList(4);
                mDemoSkipButton->updateVisibility();
                bool v63 = isDemo10Stage();
                if (v63) sLayoutArchiveMgr->load(0xA, NULL);
            }
        } else {
            sLayoutArchiveMgr->load(5, NULL);
            FloorNumber* floorNumber2_ = new FloorNumber();
            mFloorNumber = floorNumber2_;
            ((LayoutWindow*)floorNumber2_)->addToDrawList(2);
            mFloorNumber->reset();
            DungeonName* dungeonName_ = new DungeonName();
            mDungeonName = dungeonName_;
            ((LayoutWindow*)dungeonName_)->addToDrawList(2);
            if (unk33C == 0) mDungeonName->requestShow();
        }
        mAnalogTimer = new AnalogTimer();
        mCreateFlags &= ~2;
        Course course5 = sStageMgr->mLocation.mCourse;
        if (course5 != cCourse_CrossBattle && course5 != cCourse_TestCrossBattle) mMainSystemBase->prepareCourse();
        mShadowLinkMenu->prepareCourse();
        gameHeap->adjust();
        sead::Heap* heap2 = (sead::Heap*)oldHeap;
        if (oldHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
}

// The place of a stage in its course; zero if it has none.
void CourseInfo::getStageOffset(sead::Vector3f* out, const sead::SafeString& name)
{
    s32 stringTop2;
    s32 p22;
    f32 x;
    if (!out) return;
    S_00687F18__18* offset = NULL;
    sead::StrTreeMapNode* root = mStageOffsets.mRoot;
    if (root) {
    L9:;
        for (;;) {
            vcall<void>(&name, 0x8);
            const char* nameTop = name.cstr();
            const char* keyTop = root->mKey.cstr();
            if (nameTop == keyTop) break;
            const char* stringTop = name.mStringTop;
            s32 i = 0;
            for (;;) {
                stringTop2 = (s8)stringTop[i];
                if (stringTop2 == 0 && keyTop[i] == 0) goto L2D;
                if (stringTop2 == 0) break;
                p22 = (s8)keyTop[i];
                if (p22 != 0) {
                    if (stringTop2 < p22) break;
                    if (stringTop2 <= p22) {
                        i++;
                        if (0x40000 > i) continue;
                        goto L2D;
                    }
                }
                root = root->mRight;
            L3C:;
                if (root) goto L9;
                goto L30;
            }
            root = root->mLeft;
            goto L3C;
        }
    L2D:;
        if (!root) goto L3F;
        offset = &root->unk18;
    }
L30:;
    if (offset) {
        out->x = flt((s32)offset->unk0);
        out->y = field<f32>(offset, 0x4);
        out->z = field<f32>(offset, 0x8);
        return;
    }
L3F:;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

void sead::StrTreeMap::onClearNode(sead::StrTreeMapNode* node)
{

}

void sead::StrTreeMap::onClearNode_00687588(sead::StrTreeMapNode* node)
{

}

// Puts a node into the tree and returns the new root of the part below.
static bool isRed(sead::StrTreeMapNode* node)
{
    return node != NULL && node->mColor == cTreeMapNodeColor_Red;
}

static sead::StrTreeMapNode* rotateLeft(sead::StrTreeMapNode* node)
{
    sead::StrTreeMapNode* top = node->mRight;
    node->mRight = top->mLeft;
    top->mLeft = node;
    top->mColor = node->mColor;
    node->mColor = cTreeMapNodeColor_Red;
    return top;
}

static sead::StrTreeMapNode* rotateRight(sead::StrTreeMapNode* node)
{
    sead::StrTreeMapNode* top = node->mLeft;
    node->mLeft = top->mRight;
    top->mRight = node;
    top->mColor = node->mColor;
    node->mColor = cTreeMapNodeColor_Red;
    return top;
}

static void flipColor(sead::StrTreeMapNode* node)
{
    node->mColor = node->mColor == cTreeMapNodeColor_Black ? cTreeMapNodeColor_Red : cTreeMapNodeColor_Black;
}

sead::StrTreeMapNode* sead::StrTreeMap::insert(sead::StrTreeMapNode* root, sead::StrTreeMapNode* node)
{
    if (root == NULL) {
        node->mColor = cTreeMapNodeColor_Red;
        node->mLeft = NULL;
        node->mRight = NULL;
        return node;
    }

    s32 order = compareText(node->mKey, root->mKey, SafeString::cMaximumLength);
    if (order < 0) {
        root->mLeft = insert(root->mLeft, node);
    } else if (order > 0) {
        root->mRight = insert(root->mRight, node);
    } else {
        if (root != node) {
            node->mRight = root->mRight;
            node->mLeft = root->mLeft;
            node->mColor = root->mColor;
            vcall<void>(root, 0x8);                                         // erase()
        }
        root = node;
    }

    if (isRed(root->mRight) && !isRed(root->mLeft)) root = rotateLeft(root);
    if (isRed(root->mLeft) && isRed(root->mLeft->mLeft)) root = rotateRight(root);
    if (isRed(root->mLeft) && isRed(root->mRight)) {
        flipColor(root);
        flipColor(root->mLeft);
        flipColor(root->mRight);
    }
    return root;
}

void sead::StrTreeMapNode::callForEach(sead::StrTreeMapDelegate* callback)
{
    sead::StrTreeMapNode* left = mLeft;
    if (left) left->callForEach(callback);
    sead::StrTreeMap* object = callback->mObject;
    if (object) {
        if (callback->mFunction == 0) {
            s32 adjust = callback->mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) goto L1A;
        }
        pcall<void>(object, &callback->mFunction, (s32)this);
    }
L1A:;
    sead::StrTreeMapNode* right = mRight;
    if (right) right->callForEach(callback);
}

void sead::StrTreeMapNode::callForEach_00688160(sead::StrTreeMapDelegate* callback)
{
    sead::StrTreeMapNode* left = mLeft;
    if (left) left->callForEach_00688160(callback);
    sead::StrTreeMap* object = callback->mObject;
    if (object) {
        if (callback->mFunction == 0) {
            s32 adjust = callback->mAdjust;
            if ((adjust & 1) == 0 || adjust == 0) goto L1A;
        }
        pcall<void>(object, &callback->mFunction, (s32)this);
    }
L1A:;
    sead::StrTreeMapNode* right = mRight;
    if (right) right->callForEach_00688160(callback);
}
