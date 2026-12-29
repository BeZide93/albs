#pragma once

#include "Gfx/WorldCapture.hpp"
#include "Types.hpp"

class CaptureTexture;
class MosaicCapture;
struct S_001E0EB0;
struct S_001E0EB0_0;
struct S_00231C00;
struct S_C_006DE82C_4;
struct S_C_006DE82C_4_0;
namespace nngx { class Cmdlist; }
namespace sead { class ExpHeap; }
namespace sead { class Heap; }

// 0x38 bytes, as far as is known
struct S_C_006DE82C_4_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_00231C00
{
    CaptureTexture* unk0; // 0
};

// 0x40 bytes, as far as is known
struct S_001E0EB0_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_001E0EB0
{
    S_001E0EB0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006DE82C_4
{
    S_C_006DE82C_4_0* unk0; // 0
};

// A picture of a capture, 16 bits a pixel.
// 0xc bytes, as far as is known
class CaptureTexture
{
public:
    s32 mWidth; // 0
    s32 mHeight; // 4
    u16* mPixels; // 8
};

// Shows the captured world as a mosaic whose cells grow or shrink while it fades to black or to white.
// 0x98 bytes, as far as is known
class MosaicCapture : public WorldCapture
{
public:
    MosaicCapture() : mMosaicHeap(NULL), mStepNum(4), mIsFadeIn(false), mFadesToBlack(true) {}
    virtual sead::ExpHeap* start(s32 timing, u8 kind, bool allocates); // 002FE1B4 v00
    virtual void enterSleep(); // 002FE3D0 v04
    virtual void enterReady(); // 002FE2DC v0C
    virtual void executeReady(); // 002FE0A4 v10
    void drawMosaic(CaptureTexture* to, CaptureTexture* from, s32 startLine, f32 brightness, s32 endLine, s32 cellSizeX, s32 cellSizeY); // 002FE3E8
    void showStep(); // 002FE72C
    s32 getFrameNum(); // 00549C10

    CaptureTexture* mMosaicTextures[2]; // 84
    sead::Heap* mMosaicHeap; // 8C
    u8 mStep; // 90
    s8 mStripsLeft; // 91
    u8 mStepNum; // 92
    bool mIsFadeIn; // 93
    bool mFadesToBlack; // 94
    u8 unk95[0x3];
};

void nngxAddL2BTransfer(nngx::Cmdlist* cmdlist, s32 source, s32 destination, s32 width, s32 height, s32 format, s32 blockSize); // 005FF2A8
void nngxAddL2BTransferCommand(nngx::Cmdlist* cmdlist, s32 source, s32 destination, s32 width, s32 height, s32 format, s32 blockSize); // 00601D98
