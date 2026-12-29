#pragma once

#include "Message/MessageSetLoad.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class Event;
class EventMgr;
class EventReceiver;
class LMS_Block;
class LMS_BlockData;
class LMS_Color;
class LMS_FlowNode;
class LMS_Flowchart;
class LMS_Message;
class LMS_Project;
class MessageFile;
class MessageMgr;
struct S_0030C4D0;
struct S_00440F00;

// 0x4 bytes, as far as is known
class LMS_Color
{
public:
    u8 mR; // 0
    u8 mG; // 1
    u8 mB; // 2
    u8 mA; // 3
};

// One of the parts a file consists of, found by the four letters of its name. The index -1 stands for a missing one.
// 0x10 bytes, as far as is known
class LMS_Block
{
public:
    LMS_BlockData* mData; // 0
    char mName[4]; // 4
    s32 mSize; // 8
    u8 unkC[0x4];
};

// 0x4 bytes, as far as is known
class LMS_BlockData
{
public:
    s32 mNum; // 0
};

// Runs one event at a time by priority, lets actors watch it, and keeps the flags of the story.
// 0x178 bytes, as far as is known
class EventMgr
{
public:
    void calc(); // 004CDBEC
    void clear(); // 004CD4D4
    bool request(Event* event, bool canInterrupt); // 004CDDEC
    bool cancel(Event* event); // 004CDB2C
    bool end(Event* event); // 004CD6A4
    bool endAndStartNext(Event* event); // 004CDA44
    void remove(Event* event); // 004CD668
    bool startNext(); // 004CD960
    bool isFlagOn(u16 flag); // 00584B94
    void setFlag(u16 flag, bool isOn); // 004CDF40
    bool isAnyFlagOn(u16 first, u16 last); // 004CDF88
    void setFlagByIndex(s32 index, bool isOn); // 004CDA10
    bool isActorActive(ActorBase* actor); // 00584B1C
    void addReceiver(EventReceiver* receiver); // 004CD7C8
    void removeReceiver(EventReceiver* receiver); // 004CD878
    bool isFlagOnByIndex(s32 index); // 00584A80
    bool isCameraEventPending(); // 00584AA0
    void exitStage(); // 004CE004
    void exitCourse(); // 004CD4D0
    static bool requestEvent(Event* event); // 002FDB08
    void forceAddReceiver(EventReceiver* receiver); // 004CDA94
    bool isUnused(Event* event); // 00584A38

    s32 unk0; // 0
    u8 unk4[0xc];
    bool mIsCalculating; // 10
    u8 unk11[0x3];
    sead::ListImpl mWaiting; // 14
    s32 mWaitingOffset; // 20
    sead::ListImpl mSuspended; // 24
    s32 mSuspendedOffset; // 30
    s32 unk34; // 34
    sead::ListImpl mReceivers; // 38
    Event* mCurrent; // 44
    u32 mFlags[32]; // 48
    u8 unkC8[0xb0];
};

// One file of texts, as the message manager keeps it.
// 0x10 bytes, as far as is known
class MessageFile
{
public:
    s32 getTextIndex(const sead::SafeString& label); // 0011EB7C
    const char* getText(s32 index); // 00582858
    s32 getTextSize(s32 index); // 00582888

    void* mData; // 0
    MessageSet mSet; // 4
};

// 0x3dc bytes, as far as is known
struct S_0030C4D0
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
};

// 0x91 bytes, as far as is known
struct S_00440F00
{
    u8 unk0[0x8a];
    u8 unk8A; // 8A
    u8 unk8B[0x5];
    u8 unk90; // 90
};

// A file of flowcharts (.msbf): which message, branch or event follows which.
// 0x1c bytes, as far as is known
class LMS_Flowchart
{
public:
    void* mData; // 0
    s32 mDataSize; // 4
    u8 mEncoding; // 8
    u8 unk9[0x1];
    u16 mBlockNum; // A
    LMS_Block* mBlocks; // C
    s32 mFlowBlock; // 10
    s32 mEntryBlock; // 14
    s32 mReferenceBlock; // 18
};

// A file with what all texts of a game share (.msbp): colors, styles, tags, attributes.
// 0x40 bytes, as far as is known
class LMS_Project
{
public:
    void* mData; // 0
    s32 mDataSize; // 4
    u8 mEncoding; // 8
    u8 unk9[0x1];
    u16 mBlockNum; // A
    LMS_Block* mBlocks; // C
    s32 mColorLabelBlock; // 10
    s32 mColorBlock; // 14
    s32 mAttributeLabelBlock; // 18
    s32 mAttributeBlock; // 1C
    s32 mAttributeListBlock; // 20
    s32 mTagGroupBlock; // 24
    s32 mTagBlock; // 28
    s32 mTagParameterBlock; // 2C
    s32 mTagListBlock; // 30
    s32 mStyleBlock; // 34
    s32 mStyleLabelBlock; // 38
    s32 mContentsBlock; // 3C
};

u16* LMS_GetBranchNodes(LMS_Flowchart* flowchart, s32 nodeIndex); // 0011E770
s32 LMS_GetColor(LMS_Project* project, s32 index, LMS_Color* color); // 0011E7CC
s32 LMS_GetColorNum(LMS_Project* project); // 0011E824
const char* LMS_GetContentPath(LMS_Project* project, s32 index); // 0011E840
s32 LMS_GetContentNum(LMS_Project* project); // 0011E87C
s32 LMS_GetEntryNodeByLabel(LMS_Flowchart* flowchart, const char* label); // 0011E898
const char* LMS_GetFlowString(LMS_Flowchart* flowchart, s32 offset); // 0011E974
s32 LMS_GetStyleFontIndex(LMS_Project* project, s32 index); // 0011E9A4
s32 LMS_GetStyleLineNum(LMS_Project* project, s32 index); // 0011EA68
LMS_FlowNode* LMS_GetNode(LMS_Flowchart* flowchart, s32 nodeIndex); // 0011EAA4
s32 LMS_GetNodeNum(LMS_Flowchart* flowchart); // 0011EACC
s32 LMS_GetStyleRegionWidth(LMS_Project* project, s32 index); // 0011EAE8
s32 LMS_GetStyleNum(LMS_Project* project); // 0011EB24
const char* LMS_GetText(LMS_Message* message, s32 index); // 0011EB40
s32 LMS_GetTextIndexByLabel(LMS_Message* message, const char* label); // 0011EBA8
s32 LMS_GetTextNum(LMS_Message* message); // 0011EC80
s32 LMS_GetTextSize(LMS_Message* message, s32 index); // 0011EC9C
LMS_Flowchart* LMS_InitFlowchart(void* data); // 0011EDA4
LMS_Message* LMS_InitMessage(void* data); // 0011EE2C
LMS_Project* LMS_InitProject(void* data); // 0011EED0
void LMS_SetMemFuncs(void* alloc, void* free); // 0011F054
s32 LMSi_AnalyzeMessageBinary(LMS_Project* file); // 0011F064
void LMS_CloseFlowchart(LMS_Flowchart* flowchart); // 0011F168
void LMSi_Free(void* memory); // 0011F188
s32 LMSi_GetHashTableIndexFromLabel(const char* label, s32 num); // 0011F198
void* LMSi_Malloc(s32 size); // 0011F1D8
s32 LMSi_MemCmp(const char* a, const char* b, s32 size); // 0011F1E8
s32 LMSi_SearchBlockByName(LMS_Project* file, const char* name); // 0011F2BC
void freeForFlowchart(void* memory); // 0049417C
void* allocateForFlowchart(s32 size); // 00494180

extern MessageMgr* sMessageMgr;
extern u8 data_007269A4[];
