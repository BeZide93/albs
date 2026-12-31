#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class MemoryFileStream; } } }

// Reads memory as if it were a file.
// 0x20 bytes, as far as is known
class nw::snd::internal::MemoryFileStream
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool canRead(); // 00569DD0 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 read(void* buffer, s32 size); // 00409D30 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual void close(); // 00409D98 v38
    virtual s32 getSize(); // 00569DE0 v3C
    virtual void seek(s32 offset, s32 origin); // 00409D68 v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual bool canSeek(); // 00569DD8 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 getPosition(); // 00569DC8 v54

    u8 unk4[0x10];
    u8* mData; // 14
    u32 mSize; // 18
    u32 mPosition; // 1C
};
