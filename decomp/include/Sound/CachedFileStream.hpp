#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class ArchiveFileStream; } } }
namespace nw { namespace snd { namespace internal { class CachedFileStream; } } }

// Puts a buffer in front of another stream, so that small reads don't each go to the card.
// 0x28 bytes, as far as is known
class nw::snd::internal::CachedFileStream
{
public:
    CachedFileStream(nw::snd::internal::ArchiveFileStream* stream); // 00410AB8
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool canRead(); // 0056AD78 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 read(void* buffer, s32 size); // 004108E4 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual void close(); // 00410AA8 v38
    virtual s32 getSize(); // 0056AD98 v3C
    virtual void seek(s32 offset, s32 origin); // 00410A30 v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual bool canSeek(); // 0056AD88 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 getPosition(); // 0056AD4C v54
    void setCacheBuffer(void* buffer, u32 size); // 004108D0

    u8 unk4; // 4
    u8 unk5[0x7];
    s32 unkC; // C
    s32 unk10; // 10
    nw::snd::internal::ArchiveFileStream* mStream; // 14
    void* mCacheBuffer; // 18
    u32 mCacheSize; // 1C
    s32 mCachePosition; // 20
    s32 mPosition; // 24
};
