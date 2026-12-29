#pragma once

#include "Types.hpp"

namespace nn { namespace fs { class ServerFile; } }

// A file that the system's file server has opened.
// 0x8 bytes, as far as is known
class nn::fs::ServerFile
{
public:
    virtual s32 read(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size); // 003C90F8 v00
    virtual s32 write(s32* outSize, s32 positionLow, s32 positionHigh, void* buffer, s32 size, bool isFlushed); // 003C91C0 v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 getSize(s32* outSize); // 00561334 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 flush(s32 a1); // 003C9138 v14
    virtual s32 setPriority(s32 priority); // 003C9038 v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 openLinkFile(s32* outFile); // 003C9018 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual void destroy(); // 003C9058 v30
    virtual void close(); // 003C9250 v34
    s32 getHandle(); // 00561354

    s32 mHandle; // 4
};
