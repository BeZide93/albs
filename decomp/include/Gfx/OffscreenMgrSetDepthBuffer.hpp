#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class ModelTexture;
class UraTexture;
namespace sead { class Heap; }
namespace sead { class RenderBuffer; }

// Lets parts of the world be drawn into textures before the screen itself is drawn.
// 0x28 bytes, as far as is known
class OffscreenMgr
{
public:
    OffscreenMgr(); // 002C3304
    void clear(); // 002C2FFC
    static void createInstance(sead::Heap* heap); // 002C3034
    void draw(s32 screen); // 002C30E8
    void calc(); // 002C329C
    void remove(UraTexture* renderer); // 002C32C8
    void add(ModelTexture* texture); // 002C2F88
    void setDepthBuffer(sead::RenderBuffer* renderBuffer, s32 width, s32 height); // 002C3098

    u8 unk0[0x10];
    sead::ListImpl mRenderers; // 10
    void* mDepthBuffer; // 1C
    u32* mStateCommands; // 20
    s32 mStateCommandNum; // 24
};
