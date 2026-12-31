#include "Event/LMS_Color.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/TagCameraTrail.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/CameraShake.hpp"
#include "Camera/CameraShakeWave.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/FlowEventKind.hpp"
#include "Event/FlowEventResult.hpp"
#include "Event/FlowNodeType.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Event/TalkFlowPlayerParts.hpp"
#include "Field/Course.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/FindText.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/FlowFileEntryCreate.hpp"
#include "Message/FlowMessageFile.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "Minigame/MiniGameEnd.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/EventSoundCommands.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern f32 data_0069E8F4;
extern f32 data_0069E8F8;
extern u8 data_0069E8FC[];
extern u8 data_006EC888[];
extern u8 data_006F7B24[];
extern s32 data_0070D5D0;
extern u8 sFlowCameraParams[50];
extern u16 sFlowCountedFlags[7];
extern sead::Heap* sFlowchartHeap;
extern void* sLmsAlloc;
extern void* sLmsFree;

// The nodes that a branch node leads to, one for each of its results.
u16* LMS_GetBranchNodes(LMS_Flowchart* flowchart, s32 nodeIndex)
{
    s32 flowBlock = flowchart->mFlowBlock;
    LMS_Block* lMS_Block = &flowchart->mBlocks[flowBlock];
    if (flowBlock == -1) {
    } else {
        u16 v = field<u16>(lMS_Block->mData, 0x0);
        LMS_BlockData* data = lMS_Block->mData;
        s32 v2 = (nodeIndex << 4) + 16;
        if ((s32)((u8*)data + v2) != 0 && field<u8>(data, v2) == 2) return (u16*)((u8*)data + field<u16>(data, v2 + 0xE) * 2 + v * 16 + 0x10);
    }
    return NULL;
}

s32 LMS_GetColor(LMS_Project* project, s32 index, LMS_Color* color)
{
    s32 v;
    s32 colorBlock = project->mColorBlock;
    if (colorBlock == -1) {
        v = -5;
    } else {
        LMS_BlockData* data = project->mBlocks[colorBlock].mData;
        if (data->mNum <= index) {
            v = -1;
        } else {
            s32 v2 = (index << 2) + 4;
            color->mR = field<u8>(data, v2);
            color->mG = field<u8>(data, v2 + 0x1);
            color->mB = field<u8>(data, v2 + 0x2);
            color->mA = field<u8>(data, v2 + 0x3);
            v = 0;
        }
    }
    return v;
}

s32 LMS_GetColorNum(LMS_Project* project)
{
    s32 colorBlock = project->mColorBlock;
    return colorBlock != -1 ? project->mBlocks[colorBlock].mData->mNum : 0;
}

const char* LMS_GetContentPath(LMS_Project* project, s32 index)
{
    s32 contentsBlock = project->mContentsBlock;
    if (contentsBlock != -1) {
        LMS_BlockData* data = project->mBlocks[contentsBlock].mData;
        if (data->mNum > index) return (const char*)((u8*)data + data[index + 1].mNum);
    }
    return NULL;
}

s32 LMS_GetContentNum(LMS_Project* project)
{
    s32 contentsBlock = project->mContentsBlock;
    return contentsBlock != -1 ? project->mBlocks[contentsBlock].mData->mNum : -1;
}

s32 LMS_GetEntryNodeByLabel(LMS_Flowchart* flowchart, const char* label)
{
    u8 entryLength;
    s32 node;
    s32 labelLength = 0;
    s32 entryBlock = flowchart->mEntryBlock;
    if (entryBlock != -1) {
        if (*label != 0) {
            do {
                labelLength++;
            } while (label[labelLength] != 0);
        }
        LMS_Block* lMS_Block = &flowchart->mBlocks[entryBlock];
        s32 slot = LMSi_GetHashTableIndexFromLabel(label, lMS_Block->mData->mNum);
        LMS_BlockData* data = lMS_Block->mData;
        s32 entryNum = data[slot * 2 + 1].mNum;
        s32 entryOffset = data[slot * 2 + 2].mNum;
        s32 j = 0;
        if (entryNum != 0) {
            for (;;) {
                LMS_BlockData* data2 = lMS_Block->mData;
                entryLength = field<u8>(data2, entryOffset);
                if (entryLength == labelLength && LMSi_MemCmp(label, (const char*)((u8*)data2 + entryOffset + 0x1), entryLength) != 0) break;
                j++;
                entryOffset = entryOffset + entryLength + 5;
                if ((u32)j >= (u32)entryNum) return -1;
            }
            node = field<s32>(lMS_Block->mData, entryOffset + entryLength + 0x1);
            return node;
        }
        return -1;
    }
    node = -0xA;
    return node;
}

const char* LMS_GetFlowString(LMS_Flowchart* flowchart, s32 offset)
{
    LMS_Block* lMS_Block = &flowchart->mBlocks[flowchart->mFlowBlock];
    return offset >= 0 && (u32)lMS_Block->mSize > (u32)offset ? (const char*)((u8*)lMS_Block->mData + offset) : NULL;
}

s32 LMS_GetStyleFontIndex(LMS_Project* project, s32 index)
{
    s32 styleBlock = project->mStyleBlock;
    if (styleBlock != -1) {
        LMS_BlockData* data = project->mBlocks[styleBlock].mData;
        if ((u32)data->mNum > (u32)index) {
            s32 v = (index << 4) + 4;
            if ((s32)((u8*)data + v) != 0) {
                s32 v2 = field<s32>(data, v + 0x8);
                if (v2 == -1) v2 = -0xB;
                return v2;
            }
        }
    }
    return -1;
}

s32 LMS_GetStyleLineNum(LMS_Project* project, s32 index)
{
    s32 v2;
    s32 styleBlock = project->mStyleBlock;
    if (styleBlock != -1) {
        LMS_BlockData* data = project->mBlocks[styleBlock].mData;
        if ((u32)data->mNum > (u32)index) {
            s32 v = (index << 4) + 4;
            if ((s32)((u8*)data + v) != 0) {
                v2 = field<s32>(data, v + 0x4);
                return v2;
            }
        }
    }
    v2 = -1;
    return v2;
}

LMS_FlowNode* LMS_GetNode(LMS_Flowchart* flowchart, s32 nodeIndex)
{
    s32 flowBlock = flowchart->mFlowBlock;
    return flowBlock == -1 ? NULL : (LMS_FlowNode*)&flowchart->mBlocks[flowBlock].mData[nodeIndex * 4 + 4];
}

s32 LMS_GetNodeNum(LMS_Flowchart* flowchart)
{
    s32 flowBlock = flowchart->mFlowBlock;
    return flowBlock != -1 ? field<u16>(flowchart->mBlocks[flowBlock].mData, 0x0) : -4;
}

s32 LMS_GetStyleRegionWidth(LMS_Project* project, s32 index)
{
    s32 v2;
    s32 styleBlock = project->mStyleBlock;
    if (styleBlock != -1) {
        LMS_BlockData* data = project->mBlocks[styleBlock].mData;
        if ((u32)data->mNum > (u32)index) {
            s32 v = (index << 4) + 4;
            if ((s32)((u8*)data + v) != 0) {
                v2 = field<s32>(data, v);
                return v2;
            }
        }
    }
    v2 = -1;
    return v2;
}

s32 LMS_GetStyleNum(LMS_Project* project)
{
    s32 styleBlock = project->mStyleBlock;
    return styleBlock != -1 ? project->mBlocks[styleBlock].mData->mNum : 0;
}

const char* LMS_GetText(LMS_Message* message, s32 index)
{
    s32 textBlock = message->mTextBlock;
    if (textBlock != -1) {
        LMS_BlockData* data = message->mBlocks[textBlock].mData;
        if (data->mNum > index) return (const char*)((u8*)data + data[index + 1].mNum);
    }
    return NULL;
}

s32 MessageFile::getTextIndex(const sead::SafeString& label)
{
    return LMS_GetTextIndexByLabel(mSet.mMessage, label.cstr());
}

s32 LMS_GetTextIndexByLabel(LMS_Message* message, const char* label)
{
    u8 entryLength;
    s32 textIndex;
    s32 labelLength = 0;
    s32 labelBlock = message->mLabelBlock;
    if (labelBlock != -1) {
        if (*label != 0) {
            do {
                labelLength++;
            } while (label[labelLength] != 0);
        }
        LMS_Block* lMS_Block = &message->mBlocks[labelBlock];
        s32 slot = LMSi_GetHashTableIndexFromLabel(label, lMS_Block->mData->mNum);
        LMS_BlockData* data = lMS_Block->mData;
        s32 entryNum = data[slot * 2 + 1].mNum;
        s32 entryOffset = data[slot * 2 + 2].mNum;
        s32 j = 0;
        if (entryNum != 0) {
            for (;;) {
                LMS_BlockData* data2 = lMS_Block->mData;
                entryLength = field<u8>(data2, entryOffset);
                if (entryLength == labelLength && LMSi_MemCmp(label, (const char*)((u8*)data2 + entryOffset + 0x1), entryLength) != 0) break;
                j++;
                entryOffset = entryOffset + entryLength + 5;
                if ((u32)j >= (u32)entryNum) return -1;
            }
            textIndex = field<s32>(lMS_Block->mData, entryOffset + entryLength + 0x1);
            return textIndex;
        }
        return -1;
    }
    textIndex = -2;
    return textIndex;
}

s32 LMS_GetTextNum(LMS_Message* message)
{
    s32 textBlock = message->mTextBlock;
    return textBlock != -1 ? message->mBlocks[textBlock].mData->mNum : -1;
}

// In bytes; a tag (0E or 0F) counts with its parameters.
s32 LMS_GetTextSize(LMS_Message* message, s32 index)
{
    s32 start;
    s32 textBlock = message->mTextBlock;
    if (textBlock != -1) {
        LMS_BlockData* data = message->mBlocks[textBlock].mData;
        if (data->mNum > index) {
            s32 num = data[index + 1].mNum;
            s32 pos = (s32)((u8*)data + num);
            if ((s32)((u8*)data + num) != 0) {
                u8 encoding = message->mEncoding;
                if (encoding == 0) {
                    start = pos;
                    for (;;) {
                        u8 c = field<u8>(pos, 0x0);
                        if (c == 0) break;
                        pos = c == 0xE ? field<u16>(pos, 0x5) + pos + 7 : (c != 0xF ? pos + 1 : pos + 6);
                    }
                } else if (encoding == 1) {
                    start = pos;
                    for (;;) {
                        u16 c16 = field<u16>(pos, 0x0);
                        if (c16 == 0) break;
                        pos = c16 == 0xE ? field<u16>(pos, 0x6) + pos + 8 : (c16 != 0xF ? pos + 2 : pos + 6);
                    }
                } else {
                    if (encoding != 2) return -1;
                    start = pos;
                    for (;;) {
                        s32 c32 = field<s32>(pos, 0x0);
                        if (c32 == 0) break;
                        pos = c32 == 0xE ? field<u16>(pos, 0x8) + pos + 0xA : (c32 != 0xF ? pos + 4 : pos + 6);
                    }
                }
                return pos - start;
            }
        }
    }
    return -1;
}

LMS_Flowchart* LMS_InitFlowchart(void* data)
{
    void* p = LMSi_Malloc(0x1C);
    field<s32>(p, 0x0) = (s32)data;
    LMSi_AnalyzeMessageBinary((LMS_Project*)p);
    field<s32>(p, 0x10) = LMSi_SearchBlockByName((LMS_Project*)p, "FLW3");
    field<s32>(p, 0x14) = LMSi_SearchBlockByName((LMS_Project*)p, "FEN1");
    field<s32>(p, 0x18) = LMSi_SearchBlockByName((LMS_Project*)p, "REF1");
    return (LMS_Flowchart*)p;
}

LMS_Message* LMS_InitMessage(void* data)
{
    void* p = LMSi_Malloc(32);
    field<s32>(p, 0x0) = (s32)data;
    LMSi_AnalyzeMessageBinary((LMS_Project*)p);
    field<s32>(p, 0x10) = LMSi_SearchBlockByName((LMS_Project*)p, "LBL1");
    field<s32>(p, 0x14) = LMSi_SearchBlockByName((LMS_Project*)p, "TXT2");
    field<s32>(p, 0x18) = LMSi_SearchBlockByName((LMS_Project*)p, "ATR1");
    field<s32>(p, 0x1C) = LMSi_SearchBlockByName((LMS_Project*)p, "TSY1");
    return (LMS_Message*)p;
}

LMS_Project* LMS_InitProject(void* data)
{
    void* p = LMSi_Malloc(64);
    field<s32>(p, 0x0) = (s32)data;
    LMSi_AnalyzeMessageBinary((LMS_Project*)p);
    field<s32>(p, 0x14) = LMSi_SearchBlockByName((LMS_Project*)p, "CLR1");
    field<s32>(p, 0x10) = LMSi_SearchBlockByName((LMS_Project*)p, "CLB1");
    field<s32>(p, 0x1C) = LMSi_SearchBlockByName((LMS_Project*)p, "ATI2");
    field<s32>(p, 0x18) = LMSi_SearchBlockByName((LMS_Project*)p, "ALB1");
    field<s32>(p, 0x20) = LMSi_SearchBlockByName((LMS_Project*)p, "ALI2");
    field<s32>(p, 0x24) = LMSi_SearchBlockByName((LMS_Project*)p, "TGG2");
    field<s32>(p, 0x28) = LMSi_SearchBlockByName((LMS_Project*)p, "TAG2");
    field<s32>(p, 0x2C) = LMSi_SearchBlockByName((LMS_Project*)p, "TGP2");
    field<s32>(p, 0x30) = LMSi_SearchBlockByName((LMS_Project*)p, "TGL2");
    field<s32>(p, 0x34) = LMSi_SearchBlockByName((LMS_Project*)p, "SYL3");
    field<s32>(p, 0x38) = LMSi_SearchBlockByName((LMS_Project*)p, "SLB1");
    field<s32>(p, 0x3C) = LMSi_SearchBlockByName((LMS_Project*)p, "CTI1");
    return (LMS_Project*)p;
}

void LMS_SetMemFuncs(void* alloc, void* free)
{
    sLmsAlloc = alloc;
    sLmsFree = free;
}

// Lists the blocks of a file. Messages, flowcharts and projects begin alike, so this serves all three.
s32 LMSi_AnalyzeMessageBinary(LMS_Project* file)
{
    s32 i;
    for (i = 0; i < 8; i++) {
    }
    void* data = file->mData;
    file->mEncoding = field<u8>(data, i + 0x4);
    s32 offset = i + 8;
    void* p = (void*)field<u16>(data, i + 0x6);
    file->mBlockNum = (s32)p;
    if (p) p = LMSi_Malloc((s32)p << 4);
    file->mBlocks = (LMS_Block*)p;
    s32 j = 0;
    file->mDataSize = field<s32>(file->mData, offset + 0x2);
    s32 blockOffset = 32;
    if (file->mBlockNum > 0) {
        do {
            LMS_Block* blocks = file->mBlocks;
            blocks[j].mData = (LMS_BlockData*)((u8*)file->mData + blockOffset + 0x10);
            LMS_Block* lMS_Block = &blocks[j];
            j++;
            lMS_Block->mName[0] = field<u8>(file->mData, blockOffset);
            lMS_Block->mName[1] = field<u8>(file->mData, blockOffset + 0x1);
            lMS_Block->mName[2] = field<u8>(file->mData, blockOffset + 0x2);
            lMS_Block->mName[3] = field<u8>(file->mData, blockOffset + 0x3);
            s32 blockSize = field<s32>(file->mData, blockOffset + 0x4);
            lMS_Block->mSize = blockSize;
            field<u16>(lMS_Block, 0xC) = field<u16>(file->mData, blockOffset + 0x8);
            blockOffset = blockSize + blockOffset + 0x1F & ~0xF;
        } while (file->mBlockNum > j);
    }
    return blockOffset;
}

void LMS_CloseFlowchart(LMS_Flowchart* flowchart)
{
    LMS_Block* blocks = flowchart->mBlocks;
    if (blocks) LMSi_Free(blocks);
    LMSi_Free(flowchart);
}

void LMSi_Free(void* memory)
{
    ((void (*)(s32))sLmsFree)((s32)memory);
}

s32 LMSi_GetHashTableIndexFromLabel(const char* label, s32 num)
{
    s32 hash = 0;
    s32 i = hash;
    for (;;) {
        s32 c = (s8)label[i];
        if (c == 0) break;
        s32 v3 = hash * 0x41;
        i++;
        hash = c + v3 * 0x12;
    }
    return (u32)hash % (u32)num;
}

void* LMSi_Malloc(s32 size)
{
    return (void*)((s32 (*)(s32))sLmsAlloc)(size);
}

s32 LMSi_MemCmp(const char* a, const char* b, s32 size)
{
    s32 r3;
    if (size <= 0) r3 = 0;
    if (size > 0) {
        r3 = size & 1;
        for (s32 i = 0; i < r3; i++) {
            if ((s8)a[i] != (s8)b[i]) return 0;
        }
    }
    while (r3 < size) {
        if ((s8)a[r3] != (s8)b[r3] || (s8)a[r3 + 1] != (s8)b[r3 + 1]) return 0;
        r3 += 2;
    }
    return 1;
}

s32 LMSi_SearchBlockByName(LMS_Project* file, const char* name)
{
    s32 v = 0;
    if (file->mBlockNum != 0) {
        while (LMSi_MemCmp(&file->mBlocks[v].mName[0], name, 4) == 0) {
            v = (u16)(v + 1);
            if (file->mBlockNum <= (u32)v) return -1;
        }
        return v;
    }
    return -1;
}

void MiniGameMgr::cancel()
{
    if (mKind == cMiniGameKind_None) return;
    end(cMiniGameEnd_Cancel);
}

bool PlayerMgr::isWalkingOnRail()
{
    return mStateMgr->isWalkingOnRail();
}

void PlayerMgr::startTelepathy(bool holdsSword)
{
    mStateMgr->startTelepathy(holdsSword);
}

void FlowPlayer::start(const sead::SafeString& label)
{
    mMessagePosition = 0;
    mStartNode = 0;
    mNodeIndex = 0;

    FlowFileEntry file;
    sMessageMgr->findFlowFile(&file, label);
    sead::FormatFixedSafeString<64> fileName("%s.msbf", file.mName->cstr());
    mFlowData = sGameResourceMgr->find(fileName, file.mArchive)->mRawData;
    if (createFlowchart(mFlowData, sMessageMgr->mFlowMgr->mHeap)) mHasFlowchart = true;

    mNextScene = -1;
    mIsSceneChangeRequested = false;
    mIsSceneChangeStarted = false;
    if (mFlowData != NULL && label.cstr() != NULL) {
        u16 node = LMS_GetEntryNodeByLabel(mFlowchart, label.cstr());
        mStartNode = node;
        mNodeIndex = node;
        mNode = (u32)mNodeNum > node ? LMS_GetNode(mFlowchart, node) : NULL;
    }
    mIsStarted = false;
}

bool FlowPlayer::leaveMessage()
{
    return true;
}

CameraMgr* FlowPlayer::startCamera(sead::Vector3f* position, s32 paramIndex, CameraRequest* request)
{
    sead::Vector3f vector;
    sead::Vector3f at;
    f32 x;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        MainCamera* camera = sCameraMgr2->mCamera;
        if (camera) {
            if (request->mId != 0) request->~CameraRequest();
            mCameraPosition = *position;
            if (paramIndex == 0) {
                mCameraFrames = 0xA;
                sCameraMgr->getCurrentParam(&mCameraParam);
            } else {
                CameraParam* param = &sCameraParams[paramIndex];
                mCameraParam.mFovy = param->mFovy;
                mCameraParam.mAngleX = param->mAngleX;
                mCameraParam.mAngleY = param->mAngleY;
                mCameraParam.mDistance = param->mDistance;
                mCameraParam.mStereoParam = param->mStereoParam;
                mCameraParam.mAtOffset = param->mAtOffset;
                mCameraParam.mStartFrames = param->mStartFrames;
                mCameraParam.mEndFrames = param->mEndFrames;
                mCameraFrames = mCameraParam.mStartFrames;
            }
            request->mFrames = mCameraFrames;
            f32 x_ = mCameraPosition.x;
            f32 y = mCameraPosition.y;
            f32 z = mCameraPosition.z;
            at.x = x_;
            at.y = y;
            at.z = z;
            at.x = x_ + mCameraOffsetX;
            at.z = z + mCameraOffsetZ;
            vector.x = -1.0f;
            vector.y = 0.0f;
            vector.z = -1.0f;
            sCameraMgr2 = (CameraMgr*)camera->moveTo(request, &at, &mCameraParam, mCameraFrames, 0, &vector);
        }
    }
    return sCameraMgr2;
}

bool FlowPlayer::showSingleMessage(const sead::SafeString& fileName, const sead::SafeString& label)
{
    MessageInfo messageInfo;
    if (!mIsSingleMessageShown) {
        messageInfo.mIndex = -1;
        messageInfo.mText = NULL;
        messageInfo.mFile = NULL;
        messageInfo.mSize = 0;
        MessageMgr* sMessageMgr2 = sMessageMgr;
        if (sMessageMgr2 && sMessageMgr2->getMessage(&messageInfo, fileName, label)) {
            MenuMgr* sMenuMgr2 = sMenuMgr;
            if (sMenuMgr2) {
                sMenuMgr2->showMessage(&messageInfo);
                sMenuMgr->setMessagePosition(mMessagePosition);
            }
            mIsSingleMessageShown = true;
        }
    } else {
        MenuMgr* sMenuMgr3 = sMenuMgr;
        if (sMenuMgr3 && sMenuMgr3->isMessageDone()) {
            mIsSingleMessageShown = false;
            return true;
        }
    }
    return false;
}

// Runs nodes until one has to wait: a message being read, a question not answered yet, or an event that takes time.
void FlowPlayer::update()
{
    s32 branch;
    s32 result;
    if (!mIsStarted) {
        MenuMgr* sMenuMgr2 = sMenuMgr;
        if (sMenuMgr2 && !sMenuMgr2->isMessageClosed()) {
            closeMessage();
            return;
        }
        mIsStarted = true;
    }
    u16 nodeIndex = mNodeIndex;
    mNodeFrames++;
    if (nodeIndex != 0xFFFF) {
        for (;;) {
            switch (mNode->mType) {
            case cFlowNodeType_Message:
                goto L25;
            case cFlowNodeType_Branch:
                branch = evaluateBranch();
                if (branch >= 0) {
                    goToNextNode((u16)branch);
                    goto L47;
                }
                break;
            case cFlowNodeType_Event:
                result = executeEvent();
                if (result == 0) goto L44;
                if (result == 1) goto L40;
                break;
            case cFlowNodeType_Entry: case cFlowNodeType_Jump:
                goto L44;
            case 0: default:
                goto L47;
            }
            return;
        L40:;
            goToNextNode(0);
            return;
        L44:;
            goToNextNode(0);
        L47:;
            if (mNodeIndex == 0xFFFF) goto L4A;
        }
    L25:;
        if (isMessageDone()) goto L40;
        return;
    }
L4A:;
    finish();
}

void FlowPlayer::requestSceneChange(s8 scene, s32 a2, s32 a3, u8 a4)
{
    if (mIsSceneChangeStarted) return;
    mIsSceneChangeRequested = true;
    unk144 = a4;
    mNextScene = scene;
    mNextSceneArg1 = a2;
    mNextSceneArg2 = a3;
    unk142 = (a3 >> 0x1F) + 1;
}

// The low byte or half of the node's argument is mostly a number of an actor, rail or flag, the bytes above are its options. Map flags of kind 1, 2 and 3 are written as 1000, 2000 and 3000 plus the number.
static bool isDarkCourse(Course course)
{
    switch (course) {
    case cCourse_FieldDark:
    case cCourse_IndoorDark:
    case cCourse_CaveDark:
    case cCourse_DungeonDark:
    case cCourse_DungeonWater:
    case cCourse_DungeonDokuro:
    case cCourse_DungeonHagure:
    case cCourse_DungeonIce:
    case cCourse_DungeonKame:
    case cCourse_DungeonGanon:
    case cCourse_DungeonBoss:
    case cCourse_AttractionDark:
    case cCourse_EnemyAttackS:
    case cCourse_EnemyAttackM:
    case cCourse_EnemyAttackL:
        return true;
    default:
        return false;
    }
}

// Flags of the other kinds may be written as 1000, 2000 and 3000 plus the number.
static void setMapFlag(s32 number, s32 kind, bool isOn)
{
    s32 first = kind * 1000;
    if (kind != 0 && number > first && number < first + 1000) number -= first;
    sMapMgr->setFlag(number, kind, isOn);
}

static bool isCameraBlending()
{
    return sCameraMgr == NULL || sCameraMgr->mCamera == NULL || sCameraMgr->mCamera->mBlendFrames >= 0;
}

s32 FlowPlayer::executeEvent()
{
    u32 param = mNode->mParam;
    switch (mNode->mKind) {
    case cFlowEventKind_SetEventFlag:
    case cFlowEventKind_SetEventFlag2:
        sEventMgr->setFlagByIndex((u16)param, true);
        break;
    case cFlowEventKind_ClearEventFlag:
        sEventMgr->setFlagByIndex((u16)param, false);
        break;
    case cFlowEventKind_TalkerString:
        if (mSpeaker != NULL && !mEventTalker->playAnimByName(LMS_GetFlowString(mFlowchart, param))) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_TalkerNumber:
        if (mEventHandler != NULL && vcall<s32>(mEventHandler, 0, param) == 0) return cFlowEventResult_Wait;
        if (mSpeaker != NULL && !mEventTalker->updateAction(mNode->mParam)) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_WalkOnRail:
        mWalkParam = param;
        if (!walkOnRail(param & 0xFF, param >> 8 & 0xFF, param >> 16 & 0xFF, param >> 24)) return cFlowEventResult_Wait;
        if (!mIsTrailWaitSkipped) mCameraFollowsWalk = false;
        mWalkSpeed = -1.0f;
        return cFlowEventResult_DoneThisFrame;
    case cFlowEventKind_WaitForWalk:
        param = mWalkParam;
        if (!walkOnRail(param & 0xFF, param >> 8 & 0xFF, param >> 16 & 0xFF, false)) return cFlowEventResult_Wait;
        if (!mIsTrailWaitSkipped) mCameraFollowsWalk = false;
        return cFlowEventResult_DoneThisFrame;
    case cFlowEventKind_WarpToRail:
        warpToRail((u16)param, param >> 16 & 0xFF, param >> 24);
        return cFlowEventResult_DoneThisFrame;
    case cFlowEventKind_GiveItem:
        if (sMenuMgr != NULL && !sMenuMgr->isMessageClosed()) {
            closeMessage();
            return cFlowEventResult_Wait;
        }
        if (mIsItemGiven) {
            mIsItemRequested = false;
            mIsItemGiven = false;
            return cFlowEventResult_DoneThisFrame;
        }
        if (!mIsItemRequested) mIsItemRequested = true;
        return cFlowEventResult_Wait;
    case cFlowEventKind_TakeItem:
        if (param == 0) {
            sPlayerMgr->setItemLevel(cItem_PackageSword, 0);
        } else if (param == 1) {
            for (s32 i = 0; i < 5; i++) {
                if (sPlayerMgr->getBottleContent(i) == cBottleContent_MilkMatured) sPlayerMgr->setItemLevel(cItem_Bottle0 + i, 0);
            }
        } else if (param == 2) {
            sPlayerMgr->setItemLevel(cItem_SandRod, 0);
        }
        break;
    case cFlowEventKind_SetMapDestination:
        sEventMgr->setFlagByIndex((u16)param, true);
        if (sMenuMgr != NULL) sMenuMgr->onMapDestinationSet();
        switch (mNode->mParam) {
        case 0x41:
        case 0x59:
        case 0x91:
        case 0x129:
        case 0x169:
            break;
        default:
            sSoundMgr->playSE("SE_S_MAP_DEST_ICON_SET", NULL);
            break;
        }
        break;
    case cFlowEventKind_Wait:
        if (mNodeFrames < param) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_CloseMessage:
        if (sMenuMgr != NULL && !sMenuMgr->isMessageClosed()) {
            closeMessage();
            return cFlowEventResult_Wait;
        }
        break;
    case cFlowEventKind_CameraToActor:
        if (!mIsCameraWaitSkipped && !mIsTrailWaitSkipped && isCameraBlending()) return cFlowEventResult_Wait;
        mIsCameraWaitSkipped = false;
        break;
    case cFlowEventKind_CameraFollowsWalk:
        mCameraFollowsWalk = (param & 0xFF) != 0;
        break;
    case cFlowEventKind_CameraTrail:
        if (!mIsTrailWaitSkipped && sActorMgr->mTable.findById(mCameraTrailId) != NULL) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_DontWaitForTrail:
        mIsTrailWaitSkipped = true;
        break;
    case cFlowEventKind_WaitForTrail:
        mIsTrailWaitSkipped = false;
        break;
    case cFlowEventKind_ReleaseCamera:
        if (isCameraBlending()) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_ShakeCamera:
        if (sCameraMgr->mCamera->isShaking()) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_SetMapFlag0:
        setMapFlag(param, 0, true);
        break;
    case cFlowEventKind_ClearMapFlag0:
        setMapFlag(param, 0, false);
        break;
    case cFlowEventKind_SetMapFlag1:
        setMapFlag(param, 1, true);
        break;
    case cFlowEventKind_ClearMapFlag1:
        setMapFlag(param, 1, false);
        break;
    case cFlowEventKind_SetMapFlag2:
        setMapFlag(param, 2, true);
        break;
    case cFlowEventKind_ClearMapFlag2:
        setMapFlag(param, 2, false);
        break;
    case cFlowEventKind_SetMapFlag3:
        setMapFlag(param, 3, true);
        break;
    case cFlowEventKind_ClearMapFlag3:
        setMapFlag(param, 3, false);
        break;
    case cFlowEventKind_SceneChange:
        if (!mIsSceneChangeStarted) mIsSceneChangeRequested = true;
        return cFlowEventResult_Wait;
    case cFlowEventKind_SceneChangeTo:
        requestSceneChange((s8)param, (s8)(param >> 8), (s8)(param >> 16), param >> 24);
        return cFlowEventResult_Wait;
    case cFlowEventKind_DontWaitForCamera:
        mIsCameraWaitSkipped = param != 0;
        break;
    case cFlowEventKind_AddRupees:
        sPlayerMgr->addRupees(param);
        break;
    case cFlowEventKind_OpenItemTutorial:
        if (sMenuMgr != NULL) sMenuMgr->openItemTutorial(param & 0xFF);
        break;
    case cFlowEventKind_CloseItemTutorial:
        if (sMenuMgr != NULL) sMenuMgr->closeItemTutorial();
        break;
    case cFlowEventKind_TelepathyStart:
        if (mNodeFrames < 180) {
            sSoundMgr->holdSE("SE_S_TELEPATHY_CALL", NULL);
            return cFlowEventResult_Wait;
        }
        sPlayerMgr->startTelepathy(false);
        if (sCameraMgr->mCamera != NULL) startCamera(&sCameraMgr->mCamera->mAt, 39, &mCameraRequest);
        sSoundMgr->playSE("SE_S_TELEPATHY", NULL);
        sSoundMgr->playLocationBgm(isDarkCourse(sStageMgr->mLocation.mCourse) ? 60 : 15, true);
        break;
    case cFlowEventKind_TelepathyEnd:
        if (mNodeFrames == 0) sPlayerMgr->endTelepathy(true);
        if (mNodeFrames < 190) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_Sound:
        sSoundMgr->runFlowSound((u16)param, param >> 16);
        break;
    case cFlowEventKind_MenuFade:
        if (sMenuMgr == NULL) break;
        if (param >> 24 != 0 ? sMenuMgr->isWipeShown() : !sMenuMgr->isWipeClosed()) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_Fade:
        if (param >> 24 != 0 ? !mIsFadeDone : mFade.mInFrames != 0 || mFade.mHoldFrames == 0) return cFlowEventResult_Wait;
        break;
    case 46: // where the next messages appear
        if (sMenuMgr != NULL && !sMenuMgr->isMessageClosed()) {
            closeMessage();
            return cFlowEventResult_Wait;
        }
        mMessagePosition = mNode->mParam;
        break;
    case 47: // gives the race up
        if (sMiniGameMgr->mKind == cMiniGameKind_Race) sMiniGameMgr->cancel();
        break;
    case cFlowEventKind_SetWalkSpeed:
        mWalkSpeed = param * 0.001f;
        break;
    case 50: // the counter of livers stays on the screen, or goes
        if (sMenuMgr == NULL || sMenuMgr->mCounterDisplay == NULL) break;
        if (param != 0) {
            sMenuMgr->mCounterDisplay->holdLivers(3);
        } else {
            sMenuMgr->mCounterDisplay->endHold();
        }
        break;
    }
    return cFlowEventResult_Done;
}

void FlowPlayer::finish()
{
    closeMessage();
    MessageFlowMgr* flowMgr = sMessageMgr->mFlowMgr;
    if (flowMgr->mPlayer == this) flowMgr->mPlayer = NULL;
}

s32 FlowPlayer::evaluateItemBranch()
{
    s32 b28[6];
    s32 itemLevel7;
    s32 itemLevel8;
    s32 itemLevel9;
    s32 itemLevel10;
    s32 itemLevel11;
    s32 itemLevel12;
    s32 itemLevel13;
    s32 itemLevel14;
    s32 i;
    PlayerMgr* sPlayerMgr2;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    s32 v;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 itemLevel15;
    s32 itemLevel16;
    s32 itemLevel17;
    s32 itemLevel18;
    s32 itemLevel19;
    s32 itemLevel20;
    s32 itemLevel21;
    s32 itemLevel22;
    s32 itemLevel23;
    s32 itemLevel24;
    s32 itemLevel25;
    s32 itemLevel26;
    s32 itemLevel27;
    s32 itemLevel28;
    s32 itemLevel;
    s32 itemLevel2;
    s32 itemLevel3;
    s32 itemLevel4;
    s32 itemLevel5;
    s32 itemLevel6;
    switch (mNode->mKind - 0x11) {
    case 0:
        itemLevel = sPlayerMgr->getItemLevel(2);
        if (itemLevel == mNode->mParam) return 1;
        break;
    case 1:
        itemLevel2 = sPlayerMgr->getItemLevel(3);
        if (itemLevel2 == mNode->mParam) return 1;
        break;
    case 2:
        itemLevel3 = sPlayerMgr->getItemLevel(4);
        if (itemLevel3 == mNode->mParam) return 1;
        break;
    case 3:
        itemLevel4 = sPlayerMgr->getItemLevel(6);
        if (itemLevel4 == mNode->mParam) return 1;
        break;
    case 4:
        itemLevel5 = sPlayerMgr->getItemLevel(7);
        if (itemLevel5 == mNode->mParam) return 1;
        break;
    case 5:
        itemLevel6 = sPlayerMgr->getItemLevel(8);
        if (itemLevel6 == mNode->mParam) return 1;
        break;
    case 6:
        itemLevel7 = sPlayerMgr->getItemLevel(9);
        if (itemLevel7 == mNode->mParam) return 1;
        break;
    case 7:
        itemLevel8 = sPlayerMgr->getItemLevel(0xA);
        if (itemLevel8 == mNode->mParam) return 1;
        break;
    case 8:
        itemLevel9 = sPlayerMgr->getItemLevel(0xB);
        if (itemLevel9 == mNode->mParam) return 1;
        break;
    case 9:
        itemLevel10 = sPlayerMgr->getItemLevel(1);
        if (itemLevel10 == mNode->mParam) return 1;
        break;
    case 10:
        itemLevel11 = sPlayerMgr->getItemLevel(0xC);
        if (itemLevel11 == mNode->mParam) return 1;
        break;
    case 11:
        itemLevel12 = sPlayerMgr->getItemLevel(0xD);
        if (itemLevel12 == mNode->mParam) return 1;
        break;
    case 12:
        itemLevel13 = sPlayerMgr->getItemLevel(0xE);
        if (itemLevel13 == mNode->mParam) return 1;
        break;
    case 13:
        itemLevel14 = sPlayerMgr->getItemLevel(0xF);
        if (itemLevel14 == mNode->mParam) return 1;
        break;
    case 14:
        i = 0;
        copy<5>(b28, (void*)data_0069E8FC);
        sPlayerMgr2 = sPlayerMgr;
        for (;;) {
            if (sPlayerMgr2->getItemLevel(b28[i]) != 0) {
                s32 bottleContent = sPlayerMgr2->getBottleContent(i);
                if (bottleContent != 0xB && bottleContent != 0xD) break;
            }
            i++;
            if (i >= 5) return 1;
        }
        break;
    case 15:
        j = 0;
        while (sPlayerMgr->getBottleContent(j) != 1) {
            j++;
            if (j >= 5) return 1;
        }
        break;
    case 16:
        k = 0;
        while (sPlayerMgr->getBottleContent(k) != 2) {
            k++;
            if (k >= 5) return 1;
        }
        break;
    case 17:
        m = 0;
        while (sPlayerMgr->getBottleContent(m) != 5) {
            m++;
            if (m >= 5) return 1;
        }
        break;
    case 18:
        n = 0;
        while (sPlayerMgr->getBottleContent(n) != 6) {
            n++;
            if (n >= 5) return 1;
        }
        break;
    case 19:
        v = 0;
        while (sPlayerMgr->getBottleContent(v) != 7) {
            v++;
            if (v >= 5) return 1;
        }
        break;
    case 21:
        v2 = 0;
        while (sPlayerMgr->getBottleContent(v2) != 9) {
            v2++;
            if (v2 >= 5) return 1;
        }
        break;
    case 22:
        v3 = 0;
        while (sPlayerMgr->getBottleContent(v3) != 0xA) {
            v3++;
            if (v3 >= 5) return 1;
        }
        break;
    case 23:
        v4 = 0;
        while (sPlayerMgr->getBottleContent(v4) != 0xB) {
            v4++;
            if (v4 >= 5) return 1;
        }
        break;
    case 24:
        v5 = 0;
        while (sPlayerMgr->getBottleContent(v5) != 0xD) {
            v5++;
            if (v5 >= 5) return 1;
        }
        break;
    case 25:
        v6 = 0;
        while (sPlayerMgr->getBottleContent(v6) != 0xC) {
            v6++;
            if (v6 >= 5) return 1;
        }
        break;
    case 26:
        itemLevel15 = sPlayerMgr->getItemLevel(0x11);
        if (itemLevel15 == mNode->mParam) return 1;
        break;
    case 27:
        itemLevel16 = sPlayerMgr->getItemLevel(16);
        if (itemLevel16 == mNode->mParam) return 1;
        break;
    case 28:
        itemLevel17 = sPlayerMgr->getItemLevel(0);
        if (itemLevel17 == mNode->mParam) return 1;
        break;
    case 29:
        itemLevel18 = sPlayerMgr->getItemLevel(0x17);
        if (itemLevel18 == mNode->mParam) return 1;
        break;
    case 30:
        itemLevel19 = sPlayerMgr->getItemLevel(0x18);
        if (itemLevel19 == mNode->mParam) return 1;
        break;
    case 31:
        itemLevel20 = sPlayerMgr->getItemLevel(0x19);
        if (itemLevel20 == mNode->mParam) return 1;
        break;
    case 32:
        itemLevel21 = sPlayerMgr->getItemLevel(0x1A);
        if (itemLevel21 == mNode->mParam) return 1;
        break;
    case 33:
        itemLevel22 = sPlayerMgr->getItemLevel(32);
        if (itemLevel22 == mNode->mParam) return 1;
        break;
    case 34:
        itemLevel23 = sPlayerMgr->getItemLevel(0x1C);
        if (itemLevel23 == mNode->mParam) return 1;
        break;
    case 35:
        itemLevel24 = sPlayerMgr->getItemLevel(0x1D);
        if (itemLevel24 == mNode->mParam) return 1;
        break;
    case 36:
        itemLevel25 = sPlayerMgr->getItemLevel(0x1E);
        if (itemLevel25 == mNode->mParam) return 1;
        break;
    case 37:
        itemLevel26 = sPlayerMgr->getItemLevel(0x1F);
        if (itemLevel26 == mNode->mParam) return 1;
        break;
    case 38:
        itemLevel27 = sPlayerMgr->getItemLevel(0x21);
        if (itemLevel27 == mNode->mParam) return 1;
        break;
    case 39:
        itemLevel28 = sPlayerMgr->getItemLevel(0x24);
        if (itemLevel28 == mNode->mParam) return 1;
        break;
    case 40:
        if ((u32)sPlayerMgr->getItemLevel(0x2C) >= 3) return 1;
        break;
    case 20: default:
        return -1;
    }
    return 0;
}

s32 FlowPlayer::evaluateBranch()
{
    s32 choice;
    s32 result;
    s32 rupeeNum;
    u32 random;
    u32 random2;
    s32 param;
    u32 random3;
    s32 param2;
    s32 secondNum;
    s32 i;
    s32 flagIndex;
    FlowBranchHandler* branchHandler;
    s32 param3;
    s32 param4;
    s32 param5;
    MenuMgr* sMenuMgr2;
    LMS_FlowNode* node = mNode;
    switch (node->mKind) {
    case 0: case 1: case 2:
        branchHandler = mBranchHandler;
        if (!branchHandler) return evaluateItemBranch();
        return vcall<s32>(branchHandler, 0x0, (u8)node->mBranchNum, (u16)node->mParam, (s32)branchHandler);
    case 3: case 4: case 5:
        choice = 0;
        sMenuMgr2 = sMenuMgr;
        if (sMenuMgr2) {
            s32 messageChoice = sMenuMgr2->getMessageChoice();
            choice = messageChoice >= 0 ? messageChoice : mNode->mKind - 2;
            MenuMgr* sMenuMgr3 = sMenuMgr;
            if (sMenuMgr3) sMenuMgr3->clearMessageChoice();
        }
        result = choice;
        return result;
    case 6:
        rupeeNum = sPlayerMgr->getRupeeNum();
        if ((u32)rupeeNum >= (u32)mNode->mParam) return 0;
        return 1;
    case 7:
        random = sPadMgr->mRandom.getU32(0x64);
        if ((u32)mNode->mParam > random) return 0;
        return 1;
    case 8:
        random2 = sPadMgr->mRandom.getU32(0x64);
        param = mNode->mParam;
        if ((u16)param > random2) return 0;
        if ((u16)param + ((u32)param >> 16) > random2) return 1;
        break;
    case 9:
        random3 = sPadMgr->mRandom.getU32(0x64);
        param2 = mNode->mParam;
        if ((u16)param2 > random3) return 0;
        secondNum = (u32)(param2 << 8) >> 0x18;
        if ((u32)((u16)param2 + secondNum) > random3) return 1;
        if (random3 >= secondNum + (u16)param2 + ((u32)param2 >> 0x18)) {
            result = 3;
            return result;
        }
        break;
    case 10:
        result = sEventMgr->isFlagOnByIndex((u16)node->mParam);
        if (result == 0) return result;
        return 1;
    case 11:
        result = sMapMgr->isFlagOn(node->mParam, 0);
        if (result == 0) return result;
        return 1;
    case 12:
        param3 = node->mParam;
        if ((u32)(param3 - 0x3E9) < 0x3E7) param3 -= 0x3E8;
        result = sMapMgr->isFlagOn(param3, 1);
        if (result == 0) return result;
        return 1;
    case 13:
        param4 = node->mParam;
        if ((u32)(param4 - 0x7D1) < 0x3E7) param4 -= 0x7D0;
        result = sMapMgr->isFlagOn(param4, 2);
        if (result == 0) return result;
        return 1;
    case 14:
        param5 = node->mParam;
        if ((u32)(param5 - 0xBB9) < 0x3E7) param5 -= 0xBB8;
        result = sMapMgr->isFlagOn(param5, 3);
        if (result == 0) return result;
        return 1;
    case 15:
        i = 0;
        flagIndex = i;
        do {
            bool v16 = sEventMgr->isFlagOn(sFlowCountedFlags[flagIndex]);
            if (v16) i++;
            flagIndex++;
        } while ((u32)flagIndex < 7);
        if (mNode->mParam == i) return 0;
        return 1;
    case 16:
        if (sMiniGameMgr->mKind == cMiniGameKind_Race) return 1;
        return 0;
    default:
        return evaluateItemBranch();
    }
    return 2;
}

bool FlowPlayer::isMessageDone()
{
    return true;
}

void FlowPlayer::closeMessage()
{
    MenuMgr* sMenuMgr2 = sMenuMgr;
    if (!sMenuMgr2) return;
    sMenuMgr2->closeMessage();
}

CameraMgr* FlowPlayer::startTalkCamera(sead::Vector3f* position)
{
    return startCamera(position, 0x18, &mStartCameraRequest);
}

// A branch goes on at the answer's node; 0xFFFF is the end of the flowchart.
void FlowPlayer::goToNextNode(s32 branch)
{
    u16* p;
    LMS_FlowNode* lMS_FlowNode;
    LMS_FlowNode* node = mNode;
    FlowNodeType type = node->mType;
    if (type == cFlowNodeType_Message) {
        leaveMessage();
    } else if (type == cFlowNodeType_Jump) {
        jumpToFlow(node->mKind, node->mNextNode);
        return;
    }
    LMS_FlowNode* node2 = mNode;
    FlowNodeType type2 = node2->mType;
    s32 r0_7 = 0xFFFF;
    if (type2 != cFlowNodeType_Message) {
        if (type2 == cFlowNodeType_Branch) {
            if (node2->mBranchNum <= (u32)branch) goto L2C;
            u16 nodeIndex = mNodeIndex;
            if ((u32)mNodeNum > nodeIndex) {
                p = LMS_GetBranchNodes(mFlowchart, nodeIndex);
            } else {
                p = NULL;
            }
            r0_7 = p[branch];
            goto L2C;
        }
        if (type2 != cFlowNodeType_Event && type2 != cFlowNodeType_Entry) goto L2C;
    }
    r0_7 = node2->mNextNode;
L2C:;
    mNodeIndex = r0_7;
    if (r0_7 != 0xFFFF) {
        if ((u32)mNodeNum > (u32)r0_7) {
            lMS_FlowNode = LMS_GetNode(mFlowchart, r0_7);
        } else {
            lMS_FlowNode = NULL;
        }
        mNode = lMS_FlowNode;
    }
    if (isAtEnd()) return;
    if (mNodeIndex != 0xFFFF && mNode->mType == cFlowNodeType_Message) showMessage();
    beginNode();
}

// The file's name is cut out of the path of the .msflow file it was made from.
void FlowPlayer::jumpToFlow(s32 fileIndex, u16 node)
{
    s32 b58[2];
    s32 b40[4];
    const char* path;
    LMS_FlowNode* lMS_FlowNode;
    if (mHasFlowchart) {
        destroyFlowchart();
        mHasFlowchart = false;
    }
    MessageProject* project = sMessageMgr->mProject;
    if ((u32)project->unk20 > (u32)fileIndex) {
        path = LMS_GetContentPath(project->unk4, fileIndex);
    } else {
        path = NULL;
    }
    const char* p2 = path;
    const char* p3 = path;
    field<s32>(b58, 0x4) = (s32)path;
    sead::FixedSafeString<100> fileName;
    s32 extensionPos = rfindText(path, ".msflow");
    if (extensionPos >= 0) {
        s32 slashPos = rfindText(p2, "/");
        if (extensionPos - slashPos > 0) {
            s32 pos = slashPos + 1;
            while (slashPos + (extensionPos - slashPos) > pos) {
                const char* p4 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(p3))->cstr();
                s32 v9 = sead::SafeString::calcLength(p4);
                s32 v10 = pos;
                s32 v11 = 0;
                if (v10 >= v11) {
                    v10 = v9;
                    v11 = pos;
                    if (v10 >= v11) p4 = (const char*)field<s32>(b58, 0x4);
                }
                s32 v12 = (s8)*(v10 < v11 ? (const char*)data_006C57E0 : &p4[pos]);
                s32 length = fileName.calcLength();
                if (fileName.mBufferSize - 1 > length) {
                    const char* stringTop = fileName.mStringTop;
                    ((char*)stringTop)[length] = v12;
                    ((char*)stringTop)[length + 1] = 0;
                }
                pos++;
            }
            const char* stringTop2 = fileName.mStringTop;
            s32 nameLength = fileName.calcLength();
            s32 v15 = nameLength;
            if (v15 < 0) v15 = 0;
            s32 copyLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(".msbf"))->calcLength();
            s32 v17 = fileName.mBufferSize - v15;
            if (v17 <= copyLength) copyLength = v17 - 1;
            if (copyLength > 0) {
                field<s32>(b40, 0x8) = (s32)&stringTop2[v15];
                const char* p5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(".msbf"))->cstr();
                memcpy((void*)field<s32>(b40, 0x8), (void*)p5, copyLength);
                s32 end = v15 + copyLength;
                if (end > nameLength) ((char*)stringTop2)[end] = 0;
            }
        }
    }
    GameResource* gameResource = sGameResourceMgr->find(fileName, 7);
    u8* rawData = gameResource->mRawData;
    mFlowData = rawData;
    bool isCreated = createFlowchart(rawData, sMessageMgr->mFlowMgr->mHeap);
    if (isCreated) {
        mHasFlowchart = true;
        sMessageMgr->mFlowMgr->mPlayer = this;
    }
    if (mFlowData) {
        mStartNode = node;
        mNodeIndex = node;
        if ((u32)mNodeNum > node) {
            lMS_FlowNode = LMS_GetNode(mFlowchart, node);
        } else {
            lMS_FlowNode = NULL;
        }
        mNode = lMS_FlowNode;
    }
}

void FlowPlayer::beginNode()
{
    sead::Vector3f at2;
    f32 x;
    f32 z;
    LMS_FlowNode* node = mNode;
    CameraMgr* type = (CameraMgr*)node->mType;
    mNodeFrames = 0;
    if ((u32)(s32)type == (u32)3) {
        u16 kind = node->mKind;
        type = sCameraMgr;
        if (kind == 0x17) {
            type->mCamera->shake((u8)node->mParam);
            return;
        }
        if (kind > 0x17) {
            if (kind == 0x29) {
                sPlayerMgr->setHeldItemRaised(false);
                type = (CameraMgr*)sSoundMgr->isBgmPlayingOrPrepared((const char*)data_0070D5D0);
                if (((s32)type ^ 1) != 0) {
                    sSoundMgr->stopStageBgm();
                    switch (sStageMgr->mLocation.mCourse) {
                    case cCourse_FieldDark: case cCourse_IndoorDark: case cCourse_CaveDark: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonKame: case cCourse_DungeonGanon: case cCourse_DungeonBoss: case cCourse_AttractionDark: case cCourse_EnemyAttackS: case cCourse_EnemyAttackM: case cCourse_EnemyAttackL:
                        sSoundMgr->playLocationBgm(0x3C, true);
                        return;
                    case cCourse_FieldLight: case cCourse_IndoorLight: case cCourse_CaveLight: case cCourse_Dummy7: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonEast: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonCastle: case cCourse_DungeonSand: case cCourse_AttractionLight: default:
                        sSoundMgr->playLocationBgm(0xF, true);
                        return;
                    }
                }
            } else if (kind == 0x2C) {
                type = (CameraMgr*)sMenuMgr;
                if (type) {
                    s32 param = node->mParam;
                    ((MenuMgr*)type)->startWipeOut(false, true, (f32)(u32)(u8)param, (f32)(u32)((u32)(param << 16) >> 0x18), (f32)(u32)((u32)(param << 8) >> 0x18));
                }
            } else if (kind == 0x2D) {
                s32 param2 = node->mParam;
                mFade.start((u8)param2, (u32)(param2 << 16) >> 0x18, (u32)(param2 << 8) >> 0x18, cColorFadeColor_Black, 3, true);
                mIsFadeDone = false;
            }
        } else if (kind != 0xF) {
            if (kind == 0x11) {
                s32 param3 = node->mParam;
                mCameraOffsetX = (f32)(s8)((u32)param3 >> 8) * 0.1f;
                mCameraOffsetZ = (f32)(s8)((u32)param3 >> 16) * 0.1f;
                mCameraActor = findActor((u8)param3);
                MainCamera* camera = sCameraMgr->mCamera;
                f32 atX = camera->mAt.x;
                f32 y = camera->mAt.y;
                at2.z = camera->mAt.z;
                at2.x = atX;
                at2.y = y;
                Actor* cameraActor = mCameraActor;
                if (cameraActor) {
                    z = cameraActor->mPosition.z;
                    f32 targetX = cameraActor->mPosition.x;
                    f32 y2 = cameraActor->mPosition.y;
                    at2.z = z;
                    at2.x = targetX;
                    at2.y = y2;
                    at2.x = targetX + mCameraOffsetX;
                    at2.z = z + mCameraOffsetZ;
                }
                startCamera(&at2, sFlowCameraParams[(s8)((u32)param3 >> 0x18)], &mCameraRequest);
                return;
            }
            if (kind == 0x13) {
                mCameraTrailId = type->startTrail((u8)node->mParam);
                return;
            }
            if (kind == 0x16) mCameraRequest.~CameraRequest();
        }
    }
}

void FlowPlayer::updateItemRequest()
{
    if (mIsItemRequested && !sPlayerMgr->isGetDemoRunning() && sPlayerMgr->startGetDemo((GetItem)mNode->mParam, NULL)) {
        mIsItemRequested = false;
        mIsItemGiven = true;
    }
}

// 0 is the speaker, 0x64 the player, 0x65 Zelda, 0xC8 to 0xCA the three NpcAttention, 1 to 0x4F a row of the table of actor kinds. Of several actors of a kind the one nearest to the player.
Actor* FlowPlayer::findActor(s32 number)
{
    s32* namedId;
    s32 actorId;
    f32 x;
    if (number == 0) return getSpeakerActor();
    if (number == 0x64) {
        actorId = cActorId_PlayerObject;
    } else {
        if (number == 0x65) {
            namedId = &cActorId_NpcZelda;
        } else if (number == 0xC8) {
            namedId = &cActorId_NpcAttention1;
        } else if (number == 0xC9) {
            namedId = &cActorId_NpcAttention2;
        } else {
            if (number != 0xCA) {
                actorId = (u32)(number - 1) < 0x4F ? sFlowActorIds[number] : 0xFFFF;
                goto L20;
            }
            namedId = &cActorId_NpcAttention3;
        }
        actorId = *namedId;
    }
L20:;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** first = sActorMgr2->findNextActor(actorId, sActorMgr2->mTable.mActors);
    ActorBase* nearest = *first;
    ActorBase** it = first;
    f32 nearestDistance = 10000.0f;
    nearest = sead::DynamicCast<Actor>(nearest);
    while (sActorMgr->mTable.mEnd != it) {
        ActorBase* actor = *it;
        actor = sead::DynamicCast<Actor>(actor);
        if (actor && ((ActorParam*)&actor->mParamProfile)->isAppearFlagOn()) {
            sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
            f32 dx = playerPosition->x - field<f32>(actor, 0x3D0);
            f32 dz = playerPosition->z - field<f32>(actor, 0x3D8);
            f32 distance = dx * dx + dz * dz;
            if (nearestDistance > distance) {
                nearestDistance = distance;
                nearest = actor;
            }
        }
        it = sActorMgr->findNextActor(actorId, &it[1]);
    }
    return (Actor*)nearest;
}

void FlowPlayer::end()
{
    mStartCameraRequest.~CameraRequest();
    mCameraRequest.~CameraRequest();
    MessageMgr* sMessageMgr2 = sMessageMgr;
    if (sMessageMgr2) {
        MessageFlowMgr* flowMgr = sMessageMgr2->mFlowMgr;
        if (flowMgr) {
            if (flowMgr->mPlayer == this) flowMgr->mPlayer = NULL;
            if (mHasFlowchart && sMessageMgr2->mFlowMgr->unk18 == 0) {
                destroyFlowchart();
                mHasFlowchart = false;
            }
        }
    }
    mSpeaker = NULL;
    mMainTalker = NULL;
    mEventTalker = NULL;
}

bool FlowPlayer::walkOnRail(s32 rail, s32 isReversed, s32 actor, s32 isWaitSkipped)
{
    bool isDone;
    mWalkActor = actor;
    if (actor == 0x64) {
        if (mCameraFollowsWalk) moveCamera(sPlayerMgr->mPlayerPosition);
        if (isWaitSkipped == 0 && sPlayerMgr->isWalkingOnRail()) {
            isDone = false;
            return isDone;
        }
    } else {
        Actor* walker = findActor(actor);
        TalkActor* talkActor = sead::DynamicCast<TalkActor>(walker);
        if (talkActor) {
            if (mCameraFollowsWalk) moveCamera(&talkActor->mPosition);
            if (isWaitSkipped != 0) {
                talkActor->startRailWalk((u8)rail, isReversed != 0 ? 1 : 0);
                isDone = true;
                return isDone;
            }
            isDone = vcall<s32>(talkActor, 0x7C, (u8)rail, isReversed != 0 ? 1 : 0) != 0;
            if (!isDone) return isDone;
        }
    }
    return true;
}

void FlowPlayer::warpToRail(s32 rail, s32 isAtEnd, s32 actor)
{
    if (actor == 100) {
        if (!sMapMgr->hasRails()) return;
        Rail* railData = ((sead::PtrArray<Rail>*)sMapMgr->getRails())->at(rail);
        if (railData == NULL || railData->mPoints.mPtrs == NULL) return;
        s32 index = isAtEnd ? railData->mPoints.mPtrNum - 1 : 0;
        RailPoint* point = railData->mPoints.at(index);
        if (point == NULL) return;
        sead::Vector3f position = point->mPosition;
        sPlayerMgr->setPosition(&position, *sPlayerMgr->mPlayerAngle);
    } else {
        TalkActor* talkActor = sead::DynamicCast<TalkActor>(findActor(actor));
        if (talkActor != NULL) talkActor->warpToRail((u8)rail, isAtEnd != 0);
    }
}

bool FlowPlayer::moveCamera(sead::Vector3f* position)
{
    sead::Vector3f at;
    s32 isThere;
    f32 x;
    if (!sCameraMgr) {
        isThere = 1;
    } else {
        chaseRate(&mCameraPosition, *position, 0.05f, 0.02f, 3.40282347e38f);
        f32 x_ = mCameraPosition.x;
        f32 y = mCameraPosition.y;
        f32 z = mCameraPosition.z;
        at.x = x_;
        at.y = y;
        at.z = z;
        at.x = x_ + mCameraOffsetX;
        at.z = z + mCameraOffsetZ;
        MainCamera* camera = sCameraMgr->mCamera;
        camera->updateMove(&mCameraRequest, &at, &mCameraParam);
        isThere = (u32)camera->mBlendFrames >> 0x1F;
    }
    return isThere;
}

bool FlowPlayer::showMessage()
{
    s32 b78[2];
    const char* path;
    u16 kind = mNode->mKind;
    MessageProject* project = sMessageMgr->mProject;
    if ((u32)project->unk20 > kind) {
        path = LMS_GetContentPath(project->unk4, kind);
    } else {
        path = NULL;
    }
    const char* p2 = path;
    const char* p3 = path;
    field<s32>(b78, 0x4) = (s32)path;
    sead::FixedSafeString<50> fileName;
    s32 extensionPos = rfindText(path, ".mstxt");
    if (extensionPos >= 0) {
        s32 slashPos = rfindText(p2, "/");
        if (extensionPos - slashPos > 0) {
            s32 pos = slashPos + 1;
            while (slashPos + (extensionPos - slashPos) > pos) {
                const char* p4 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(p3))->cstr();
                s32 v7 = sead::SafeString::calcLength(p4);
                s32 v8 = pos;
                s32 v9 = 0;
                if (v8 >= v9) {
                    v8 = v7;
                    v9 = pos;
                    if (v8 >= v9) p4 = (const char*)field<s32>(b78, 0x4);
                }
                s32 v10 = (s8)*(v8 < v9 ? (const char*)data_006C57E0 : &p4[pos]);
                s32 length = fileName.calcLength();
                if (fileName.mBufferSize - 1 > length) {
                    const char* stringTop = fileName.mStringTop;
                    ((char*)stringTop)[length] = v10;
                    ((char*)stringTop)[length + 1] = 0;
                }
                pos++;
            }
        }
    }
    sMessageMgr->mFlowMessageFile->mFile = sMessageMgr->getMessageFile(fileName);
    return true;
}

FlowPlayer::FlowPlayer()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap), mSpeaker(NULL), mMainTalker(NULL), mEventTalker(NULL),
      mStartCameraRequest(0), mCameraRequest(0), mFade(3)
{
    mFlowchart = NULL;
    mNodeNum = 0;
    mCameraParam.mFovy = 0.0f;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mCameraParam.mDistance = 0.0f;
    mCameraParam.mStereoParam.mLevelDistance = 0.0f;
    mCameraParam.mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x5C) = 0;
    mCameraParam.mAtOffset.x = 0.0f;
    mCameraParam.mAtOffset.y = 0.0f;
    mCameraParam.mAtOffset.z = 0.0f;
    field<s32>(this, 0x6C) = 0;
    mCameraFrames = 0;
    mCameraOffsetX = 0.0f;
    mCameraOffsetZ = 0.0f;
    mNodeFrames = 0;
    unk7E = 0;
    mCameraActor = NULL;
    mWalkSpeed = -1.0f;
    mWalkParam = 0;
    mMessagePosition = 0;
    field<s32>(this, 0x94) = (s32)data_006EC888;
    mIsFadeDone = false;
    mCameraTrailId = 0;
    mCameraFollowsWalk = false;
    mIsCameraWaitSkipped = false;
    mIsTrailWaitSkipped = false;
    mIsItemRequested = false;
    mIsItemGiven = false;
    mHasFlowchart = false;
    mIsSceneChangeRequested = false;
    mIsSceneChangeStarted = false;
    mIsSingleMessageShown = false;
    mIsStarted = false;
    unkE0 = 0;
    unkE4 = 0;
    mFlowData = NULL;
    mStartNode = 0;
    mNodeIndex = 0;
    f32 x5 = data_0069E8F4;
    f32 x6 = data_0069E8F8;
    mEventReceiver.mListNode.mPrev = NULL;
    mEventReceiver.mListNode.mNext = NULL;
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mDelegate = NULL;
    mEventReceiver.mIsRegistered = false;
    if (&mEventReceiver.mDefaultDelegate) {
        mEventReceiver.mDefaultDelegate.mObject = (ActorBase*)this;
        (f32&)mEventReceiver.mDefaultDelegate.mFunction = x5;
        (f32&)mEventReceiver.mDefaultDelegate.mAdjust = x6;
        field<s32>(this, 0x118) = (s32)data_006F7B24;
    }
    mEventReceiver.mDelegate = &mEventReceiver.mDefaultDelegate;
    mBranchHandler = NULL;
    mEventHandler = NULL;
    mNextScene = 0;
    mNextSceneArg1 = 0;
    mNextSceneArg2 = 0;
    unk142 = 0;
    unk144 = 0;
    mNode = NULL;
    sEventMgr->addReceiver(&mEventReceiver);
}

FlowPlayer::~FlowPlayer()
{
    mStartCameraRequest.end();
    mCameraRequest.end();
    if (sMessageMgr != NULL && sMessageMgr->mFlowMgr != NULL) {
        if (sMessageMgr->mFlowMgr->mPlayer == this) sMessageMgr->mFlowMgr->mPlayer = NULL;
        if (mHasFlowchart && sMessageMgr->mFlowMgr->unk18 == 0) {
            destroyFlowchart();
            mHasFlowchart = false;
        }
    }
    mSpeaker = NULL;
    mMainTalker = NULL;
    mEventTalker = NULL;
}

void SoundMgr::runFlowSound(s32 kind, s32 param)
{
    mEventSoundCommands->run(kind, param);
}

// Does nothing in scenes 9 to 21 or while another page of the map is open.
void MainSystemBase::onMapDestinationSet()
{
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2 && (u32)(sStageMgr2->mLocation.mCourse - 9) > 0xC) {
        FieldMap* fieldMap = mFieldMap;
        if (mContents == fieldMap) {
            fieldMap->onMapDestinationSet();
            mItemMenu->hide(false);
            u16* p = &sMenuMgr->mFlags;
            *p &= ~0x218;
        }
    }
}

void MessageWindow::clearChoice()
{
    if ((u8)mStateMachine.mState != cState_cBaseState_WaitChoice) mChoice = 0xFF;
}

void FieldMap::onMapDestinationSet()
{
    s8 state = mStateMachine.mState;
    if (state != 2 && state != 1) {
        if (state == 6) mStateMachine.change(cState_EndKinsta);
        return;
    }
    if (!mMapResource) loadMapResources();
    setMapTexture(1, mSmallMapPicture, 0);
    setMapTexture(0, mLargeMapPicture, 0);
    mNeedsSlitSearch = true;
    mStateMachine.change(cState_FieldAnim);
}

bool FlowPlayer::createFlowchart(void* data, sead::Heap* heap)
{
    sFlowchartHeap = heap;
    LMS_SetMemFuncs((void*)&allocateForFlowchart, (void*)&freeForFlowchart);
    LMS_Flowchart* lMS_Flowchart = LMS_InitFlowchart(data);
    mFlowchart = lMS_Flowchart;
    s32 v2 = LMS_GetNodeNum(lMS_Flowchart);
    if (v2 >= 0) {
        mNodeNum = v2;
    } else {
        LMS_CloseFlowchart(mFlowchart);
        mFlowchart = NULL;
        mNodeNum = 0;
    }
    LMS_SetMemFuncs(NULL, NULL);
    sFlowchartHeap = NULL;
    return (v2 >> 0x1F) + 1;
}

void freeForFlowchart(void* memory)
{
    deleteArray(memory);
}

void* allocateForFlowchart(s32 size)
{
    return operator new[](size, sFlowchartHeap, 4);
}

void FlowPlayer::destroyFlowchart()
{
    LMS_SetMemFuncs(NULL, (void*)&freeForFlowchart);
    LMS_CloseFlowchart(mFlowchart);
    mFlowchart = NULL;
    mNodeNum = 0;
    LMS_SetMemFuncs(NULL, NULL);
}

void EventMgr::setFlagByIndex(s32 index, bool isOn)
{
    if (index != 0) {
        u32 flags = mFlags[((u32)index >> 5)];
        s32 v = lsl(1, index & 0x1F);
        mFlags[((u32)index >> 5)] = !isOn ? (s32)(flags & ~v) : (s32)(v | flags);
    }
}

// The trail is the actor TagCameraTrail that stands at the first point of the rail; 0 if there is none.
s32 CameraMgr::startTrail(s32 rail)
{
    s32 r6;
    ActorBase* trail;
    s32 id;
    MapMgr* sMapMgr2 = sMapMgr;
    if ((sMapMgr2->hasRails() ^ 1) == 0) {
        sead::PtrArrayImpl* rails = sMapMgr2->getRails();
        if ((u32)rails->mPtrNum > (u32)rail) {
            void* railData = rails->mPtrs[rail];
            if (railData) {
                s32 points = field<s32>(railData, 0x28);
                s32 pointNum = points;
                s32 v3 = 0;
                if (pointNum != v3) {
                    pointNum = field<s32>(railData, 0x20);
                    v3 = 0;
                }
                ActorMgr* sActorMgr2 = sActorMgr;
                if ((u32)pointNum > (u32)v3) r6 = field<s32>(points, 0x0);
                s32 cActorId_TagCameraTrail2 = cActorId_TagCameraTrail;
                if ((u32)pointNum <= (u32)v3) r6 = 0;
                ActorBase** it = sActorMgr2->findNextActor(cActorId_TagCameraTrail2, sActorMgr2->mTable.mActors);
                if (sActorMgr->mTable.mEnd != it) {
                    for (;;) {
                        trail = *it;
                        trail = sead::DynamicCast<TagCameraTrail>(trail);
                        if (field<s32>(field<s32>(trail, 0x350), 0x0) == r6) break;
                        it = sActorMgr->findNextActor(cActorId_TagCameraTrail, &it[1]);
                        if (sActorMgr->mTable.mEnd == it) goto L51;
                    }
                    id = trail->mId;
                    goto L44;
                }
            }
        }
    }
L51:;
    id = 0;
L44:;
    mTrailId = id;
    return id;
}

void MenuMgr::onMapDestinationSet()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->onMapDestinationSet();
}

void MenuMgr::clearMessageChoice()
{
    MessageWindow* window = mMessageSlot.mWindow;
    if (!window) return;
    window->clearChoice();
}

bool MainCamera::isShaking()
{
    return (mShake->mActiveWaves == 0 ? 1 : 0) ^ 1;
}

bool FlowPlayer::isAtEnd()
{
    return mNodeIndex - 0xFF00 == 0xFF ? 1 : 0;
}

Actor* FlowPlayer::getSpeakerActor()
{
    return mSpeaker->getActor();
}

bool EventMgr::isFlagOnByIndex(s32 index)
{
    s32 v = mFlags[((u32)index >> 5)] & lsl(1, index & 0x1F);
    if (v != 0) v = 1;
    return v;
}

// Is an event that moves the camera waiting or suspended? Then the one that ends does not wait until the camera is back.
bool EventMgr::isCameraEventPending()
{
    sead::ListNode* waiting = mWaiting.mStartEnd.mNext;
    s32 waitingOffset = mWaitingOffset;
    for (;;) {
        s32 event = (s32)((u8*)waiting + -waitingOffset);
        if (event == (s32)((u8*)this + -mWaitingOffset + 0x14)) break;
        if (field<u8>(event, 0x10) == 0) {
            waiting = (sead::ListNode*)field<s32>(event, waitingOffset + 0x4);
            continue;
        }
        return true;
    }
    sead::ListNode* suspended = mSuspended.mStartEnd.mNext;
    s32 suspendedOffset = mSuspendedOffset;
    for (;;) {
        s32 event2 = (s32)((u8*)suspended + -suspendedOffset);
        if (event2 == (s32)((u8*)this + -mSuspendedOffset + 0x24)) break;
        if (field<u8>(event2, 0x10) != 0) return true;
        suspended = (sead::ListNode*)field<s32>(event2, suspendedOffset + 0x4);
    }
    return false;
}

bool EventMgr::isActorActive(ActorBase* actor)
{
    Event* current = mCurrent;
    s32 v = current ? 1 : 0;
    if ((-v & (s32)actor) == 0 || actor->mIsDead) return false;
    if ((s32)(actor->mFlags & 2) == 0) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2 || *sPlayerMgr2->mCarriedId != actor->mId) return current->isActorActive(actor);
    }
    return true;
}

bool EventMgr::isFlagOn(u16 flag)
{
    s32 eventFlagIndex = getEventFlagIndex(flag);
    s32 v = mFlags[((u32)eventFlagIndex >> 5)] & lsl(1, eventFlagIndex & 0x1F);
    if (v != 0) v = 1;
    return v;
}

s32 MenuMgr::getMessageChoice()
{
    MessageWindow* window = mMessageSlot.mWindow;
    return window ? window->mChoice : -1;
}

FlowFileEntry* MessageMgr::findFlowFile(FlowFileEntry* out, const sead::SafeString& label)
{
    s32 entry = (s32)mFlowEntries.find(mFlowEntries.mRoot, label);
    if (entry != 0) entry += 0x18;
    s32 fileIndex = field<s32>(entry, 0x0);
    void* flowFiles = mFlowFiles;
    if ((u32)mFlowFileNum > (u32)fileIndex) flowFiles = (u8*)flowFiles + fileIndex * 8;
    out->copyFrom((S_004FC5F8*)flowFiles);
    return out;
}
