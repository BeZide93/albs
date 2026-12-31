#pragma once

#include "Types.hpp"

struct S_001020C4;
struct S_003C9544;
struct S_003C9544_0;
struct S_003CDD84;
struct S_003DB6A0;
namespace nn { namespace fs { class ExtSaveDataPath; } }
namespace nn { namespace fs { class FileStream; } }
namespace nn { namespace fs { class IStream; } }
namespace nn { namespace pl { class GameCoinData; } }

// 0x10 bytes, as far as is known
struct S_003C9544_0
{
    s32 unk0; // 0
    S_001020C4* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_003C9544
{
    S_003C9544_0* unk0; // 0
};

// What the file of the Play Coins holds: at most 300 coins, 10 new ones a day, one for each 100 steps.
// 0x14 bytes, as far as is known
class nn::pl::GameCoinData
{
public:
    s32 mMagic; // 0
    u16 mCoinNum; // 4
    u16 mTodayCoinNum; // 6
    s32 mTotalStepNum; // 8
    s32 mTodayStepNum; // C
    s16 mYear; // 10
    s8 mMonth; // 12
    s8 mDay; // 13
};

// 0x4 bytes, as far as is known
struct S_003DB6A0
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class nn::fs::ExtSaveDataPath
{
public:
    void set(u8 mediaType, s32 idLow, s32 idHigh); // 003C7DD4

    u8 mMediaType; // 0
    u8 unk1; // 1
    u16 unk2; // 2
    s32 mIdLow; // 4
    s32 mIdHigh; // 8
};

// 0x30 bytes, as far as is known
struct S_003CDD84
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x26];
    u16 unk2E; // 2E
};

namespace nn { namespace fs { s32 mountSharedExtSaveData(const char* archiveName, s32 id); } } // 003C7E50
namespace nn { namespace fs { s32 openSharedExtSaveData(void** outArchive, void* path); } } // 003C9544
namespace nn { namespace pl { s32 useGameCoins(u16* outCoinNum, s32 num); } } // 003CDC80
namespace nn { namespace pl { void getStepHistory(u16* outSteps, s32 hourNum, s32 timeLow, s32 timeHigh); } } // 003CDD84
namespace nn { namespace pl { void finalizeGameCoin(); } } // 003CDDA0
namespace nn { namespace pl { s32 getGameCoinNum(u16* outCoinNum); } } // 003CDDC8
namespace nn { namespace pl { s32 getTotalStepCount(); } } // 003CDE88
namespace nn { namespace pl { void initializeGameCoin(); } } // 003CDEA4
namespace nn { namespace pl { void mountGameCoinArchive(); } } // 003CDED0
namespace nn { namespace pl { void unmountGameCoinArchive(); } } // 003CDF08
namespace nn { namespace pl { bool openGameCoinFile(nn::fs::FileStream* file); } } // 003CDF3C
namespace nn { namespace pl { void updateGameCoins(nn::pl::GameCoinData* data); } } // 003CE0B4
namespace nn { namespace pl { bool readGameCoinFile(nn::fs::IStream* file, nn::pl::GameCoinData* data); } } // 003CE480
namespace nn { namespace pl { void writeGameCoinFile(nn::fs::IStream* file, nn::pl::GameCoinData* data); } } // 003CE5EC
namespace nn { namespace pl { void createGameCoinFile(); } } // 003CE6EC
namespace nn { namespace err { void throwFatalErrorAndBreak(s32 result, s32 address); } } // 003D302C
namespace nn { namespace ptm { s32 getStepHistory(u16* outSteps, s32 hourNum, s32 timeLow, s32 timeHigh); } } // 003DB654
namespace nn { namespace ptm { s32 getTotalStepCount(s32* outStepNum); } } // 003DB6A0

extern s32 data_006EF848;
extern s32 data_006EF868;
extern s32 data_006EF86C;
extern u8 data_006EFB60[];
extern s32 sPtmSession;
