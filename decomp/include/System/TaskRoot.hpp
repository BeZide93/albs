#pragma once

#include "Sound/AudioFxSoftwareReverb.hpp"
#include "System/Heap.hpp"
#include "System/Language.hpp"
#include "System/SafeString.hpp"
#include "System/Task.hpp"
#include "Types.hpp"

class ConsoleSettings;
struct S_0014A6A4_10CC;
struct S_0014A6A4_1108;
struct S_0014A6A4_14;
struct S_0014AE80_10D0;
struct S_00493800;
struct S_00493800_0;
struct S_004C4268;
struct S_00588054;
struct S_00588078;
struct S_00588078_0;
class SceneMgr;
class TaskRoot;
namespace nn { namespace cfg { class SimpleAddress; } }
namespace nn { namespace cfg { class UserName; } }
namespace nn { namespace swkbd { class Config; } }
namespace sead { class AssertEventSlot; }
namespace sead { class TaskConstructArg; }

// 0x10d bytes, as far as is known
struct S_0014A6A4_14
{
    u8 unk0[0x10c];
    u8 unk10C; // 10C
};

// 0x10 bytes, as far as is known
struct S_0014AE80_10D0
{
    s32 unk0; // 0
    SceneMgr* unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x1008 bytes, as far as is known
class nn::cfg::SimpleAddress
{
public:
    u32 mId; // 0
    u16 mCountryNames[1024]; // 4
    u16 mAreaNames[1024]; // 804
    u16 mLatitude; // 1004
    u16 mLongitude; // 1006
};

// 0x18 bytes, as far as is known
class nn::cfg::UserName
{
public:
    char16 mUserName[11]; // 0
    bool mIsNgUserName; // 16
    u8 unk17[0x1];
};

// What the game needs from the console's system settings.
// 0x1084 bytes, as far as is known
class ConsoleSettings
{
public:
    ConsoleSettings(); // 00297C44
    void load(); // 00297AD8

    u8 unk0[0x1];
    Language mLanguage; // 1
    bool mIsEulaAgreed; // 2
    bool mIsStreetPassRestricted; // 3
    u8 unk4[0x4];
    sead::FixedSafeString<32> mRegionName; // 8
    sead::FixedSafeString<32> mLanguageFolder; // 34
    u8 mRegion; // 60
    u8 unk61[0x1];
    u16 mCountry; // 62
    nn::cfg::SimpleAddress mAddress; // 64
    nn::cfg::UserName mUserName; // 106C
};

// 0x28 bytes, as far as is known
struct S_00493800
{
    S_00493800_0* unk0; // 0
    nn::snd::ReverbParam unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00493800_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x1604 bytes, as far as is known
struct S_004C4268
{
    u8 unk0[0x14];
    s32 unk14; // 14
    u8 unk18[0x9a4];
    s32 unk9BC; // 9BC
    u8 unk9C0[0xc44];
};

// 0x64 bytes, as far as is known
struct S_00588054
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x48];
    s32 unk58; // 58
    u8 unk5C[0x4];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_00588078
{
    S_00588078_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00588078_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// What the software keyboard is asked for, and what it answers. Offsets are in the buffer shared with it.
// 0x400 bytes, as far as is known
class nn::swkbd::Config
{
public:
    s32 mType; // 0
    s32 mLastButton; // 4
    s32 mValidInput; // 8
    s32 mPasswordMode; // C
    s32 mIsParentalScreen; // 10
    s32 mIsTopScreenDarkened; // 14
    s32 mFilterFlags; // 18
    s32 mSaveStateFlags; // 1C
    u16 mMaxTextLength; // 20
    u16 mNumDictionaryWords; // 22
    u16 mMaxDigits; // 24
    u16 mButtonTexts[51]; // 26
    u16 mNumpadKeys[2]; // 8C
    u16 mHintText[65]; // 90
    bool mHasPrediction; // 112
    bool mIsMultiline; // 113
    bool mIsFixedWidth; // 114
    bool mIsHomeAllowed; // 115
    bool mIsResetAllowed; // 116
    bool mIsPowerAllowed; // 117
    u8 unk118[0x1];
    bool mIsQwertyFirst; // 119
    bool mButtonSubmitsText[4]; // 11A
    u16 unk11E; // 11E
    s32 mInitialTextOffset; // 120
    s32 mDictionaryOffset; // 124
    s32 mInitialStatusOffset; // 128
    s32 mInitialLearningDataOffset; // 12C
    s32 mBufferSize; // 130
    u16 mVersion; // 134
    u16 unk136; // 136
    s32 mResult; // 138
    u8 unk13C[0x8];
    s32 mTextOffset; // 144
    u16 mTextLength; // 148
    u16 unk14A; // 14A
    s32 mCheckResult; // 14C
    u16 mCheckMessage[257]; // 150
    u16 unk352; // 352
    u8 unk354[0xac];
};

// 0xc bytes, as far as is known
struct S_0014A6A4_1108
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0014A6A4_10CC
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// The first task: creates the game's managers and updates scenes and sound every frame.
// 0x110 bytes, as far as is known
class TaskRoot : public sead::Task
{
public:
    TaskRoot(sead::TaskConstructArg* a1, const char* a2) : sead::Task(a1, a2) {}
    ~TaskRoot(); // 0049BA38
    virtual void prepare(); // 004ECA48 v28
    virtual void enter(); // 004ECA20 v30
    virtual void calc(); // 004EC9F8 v58

};

namespace nn { namespace cfg { u8 getCountry(); } } // 003D2360
namespace nn { namespace cfg { u8 getLanguage(); } } // 003D239C
namespace nn { namespace cfg { void getUserName(nn::cfg::UserName* out); } } // 003D23D8
namespace nn { namespace cfg { bool isEulaAgreed(); } } // 003D2410
namespace nn { namespace cfg { void getSimpleAddress(nn::cfg::SimpleAddress* out); } } // 003D2490
namespace nn { namespace cfg { bool isStreetPassRestricted(); } } // 003D252C
namespace nn { namespace swkbd { void initializeConfig(nn::swkbd::Config* config); } } // 003E40F4
namespace nn { namespace swkbd { s32 getBufferSize(nn::swkbd::Config* config, bool hasInitialStatus, bool hasInitialLearningData); } } // 003E41D0
namespace sead { namespace AssertConfig { void registerCallback(sead::AssertEventSlot* slot); } } // 0048BD40
void initializeCrc32Table(); // 004A13D4

extern sead::IDisposer* sSaveMgrDisposer;
extern sead::IDisposer* sSceneMgrDisposer;
extern sead::IDisposer* sPadMgrDisposer;
extern bool sIsCrc32TableReady;
extern sead::IDisposer* sPrimitiveRendererDisposer;
extern u32 sGeneratedCrc32Table[256];
extern s32 sRootHeapNum;
