#pragma once

#include "Raw.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ArchiveResource;
class GameLoadArg;
class GameResource;
class GameResourceMgr;
struct S_001E06AC__1FA0;
struct S_001E06AC__1FAC;
struct S_001E06AC__1FAC_0;
struct S_001E06AC__1FAC_8;
class VramHeapSet;
namespace sead { class FileDevice; }
namespace sead { class Heap; }

// Loads the archives and resources into a stack of heaps: root, game, course, stage head, and two for the stage and the one after it.
// 0x1ff4 bytes, as far as is known
class GameResourceMgr
{
public:
    GameResourceMgr(); // 00103E9C
    GameResource* find(const sead::SafeString& path, s32 level); // 001E1064
    static void createInstance(sead::Heap* heap); // 00101E6C
    void pushHeaps(s32 level); // 001E0C5C
    void popHeaps(s32 level); // 001E0F00
    void loadArchive(u8 kind, const sead::SafeString& name); // 001E06D0
    void prepareStageHeaps(bool isDouble); // 001E18A8
    void switchStageHeap(); // 001E1D44
    void freeOtherStageHeap(); // 001E0AF4
    void resetCourseHeap(); // 001E0C38
    void popSceneHeap(); // 001E0EF8
    void resetSceneHeap(); // 001E1750
    GameResource* load(GameLoadArg* arg); // 001E1EDC
    ArchiveResource* loadArchive(GameLoadArg* arg, sead::Heap* workHeap); // 001E1228
    ArchiveResource* loadStageArchive(GameLoadArg* arg, bool isCancelable); // 001E1A88
    sead::FileDevice* findWorldFileDevice(const sead::SafeString& name, s32 archive); // 001E2444
    ArchiveResource* exchangeArchive(s32 index, ArchiveResource* archive); // 001E06AC
    sead::FileDevice* findDevice(const sead::SafeString& path, s32 index); // 001E0B94
    sead::Heap* getOtherStageHeap(); // 001E0EB0
    sead::Heap* resetGetItemHeap(); // 001E1040
    sead::Heap* resetLinkAnimHeap(); // 001E1E84
    sead::Heap* resetPlayerItemHeap(); // 001E1EA8
    sead::Heap* getPlayerItemHeap(); // 001E1ECC
    ArchiveResource* loadArchiveCancelable(GameLoadArg* arg); // 001E14F8

    u8 unk0[0x10];
    ResourceLevel mLevels[7]; // 10
    ResourceLevel mGetItemLevel; // 1628
    ResourceLevel mPlayerItemLevel; // 1950
    ResourceLevel mLinkAnimLevel; // 1C78
    s32 mStageSide; // 1FA0
    s32 mLevel; // 1FA4
    sead::Heap* mCurrentHeap; // 1FA8
    sead::PtrArrayImpl* mCurrentResources; // 1FAC
    VramHeapSet* mVramHeaps; // 1FB0
    sead::CriticalSection mCriticalSection; // 1FB4
    u8 unk1FC8[0x8];
    sead::FileDevice* mFileDevice; // 1FD0
    ArchiveResource* mArchives[7]; // 1FD4
    bool mIsCancelRequested; // 1FF0
    u8 unk1FF1[0x3];
};

// 0x4 bytes, as far as is known
struct S_001E06AC__1FA0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E06AC__1FAC_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E06AC__1FAC_0
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001E06AC__1FAC
{
    S_001E06AC__1FAC_0* unk0; // 0
    u8 unk4[0x4];
    S_001E06AC__1FAC_8* unk8; // 8
};
