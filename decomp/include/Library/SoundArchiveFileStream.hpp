#pragma once

#include "Sound/EnvGenerator.hpp"
#include "Types.hpp"

struct S_C_006F0508_0;
namespace nw { namespace snd { namespace internal { class ArchiveFileStream; } } }
namespace nw { namespace ut { class FilePosition; } }

// 0x8 bytes, as far as is known
class nw::ut::FilePosition
{
public:
    void seek(s32 offset, s32 origin); // 003E655C
    s32 skip(s32 offset); // 003E65BC

    s32 mFileSize; // 0
    s32 mPosition; // 4
};

// 0x58 bytes, as far as is known
struct S_C_006F0508_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x14];
    s32 unk24; // 24
    u8 unk28[0x10];
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    u8 unk44[0x8];
    s32 unk4C; // 4C
    u8 unk50[0x4];
    s32 unk54; // 54
};

// One sound's piece of the sound archive's file, or of a file of its own, read as a stream.
// 0x54 bytes, as far as is known
class nw::snd::internal::ArchiveFileStream
{
public:
    ArchiveFileStream(const char* path, s32 offset, s32 size, bool isErrorAllowed, void* errorCallback, void* errorCallbackArg); // 0040F74C
    ArchiveFileStream(nw::snd::internal::FileInputStream* file, s32 offset, s32 size, void* errorCallback, void* errorCallbackArg); // 0040F8D4
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool canRead(); // 0056A1EC v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 read(void* buffer, s32 size); // 0040F5CC v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual void close(); // 0040F6FC v38
    virtual s32 getSize(); // 0056A1FC v3C
    virtual void seek(s32 offset, s32 origin); // 0040F698 v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual bool canSeek(); // 0056A1F4 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 getPosition(); // 0056A1DC v54
    bool setPriority(s32 priority); // 0040F54C

    u8 unk4; // 4
    u8 unk5[0x7];
    s32 unkC; // C
    s32 unk10; // 10
    nw::snd::internal::FileInputStream mOwnFile; // 14
    nw::snd::internal::FileInputStream* mFile; // 34
    nw::ut::FilePosition mFilePosition; // 38
    s32 mOffset; // 40
    s32 mSize; // 44
    void* mErrorCallback; // 48
    void* mErrorCallbackArg; // 4C
    bool mIsOpen; // 50
    bool mClosesFile; // 51
    u8 unk52; // 52
    u8 unk53[0x1];
};

extern s32 data_006EF950;
extern s32 data_006EF95C;
