#pragma once

#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class Graphics; }
namespace sead { class Thread; }

// 0x38 bytes, as far as is known
class sead::Graphics : public sead::IDisposer
{
public:
    Graphics(); // 0049F3DC
    ~Graphics(); // 0049F414
    virtual void initializeImpl() = 0; // v08
    virtual void setViewportImpl(f32 x, f32 y, f32 width, f32 height) = 0; // v0C
    virtual void setScissorImpl(f32 x, f32 y, f32 width, f32 height) = 0; // v10
    virtual void setDepthTestEnableImpl(bool isEnabled) = 0; // v14
    virtual void setDepthWriteEnableImpl(bool isEnabled) = 0; // v18
    virtual s32 vf1C() = 0; // v1C
    virtual s32 vf20() = 0; // v20
    virtual s32 vf24() = 0; // v24
    virtual void setBlendEnableImpl(bool isEnabled) = 0; // v28
    virtual s32 vf2C() = 0; // v2C
    virtual s32 vf30() = 0; // v30
    virtual s32 vf34() = 0; // v34
    virtual s32 vf38() = 0; // v38
    virtual s32 vf3C() = 0; // v3C
    virtual s32 vf40() = 0; // v40
    virtual void vf44() = 0; // v44
    virtual void vf48() = 0; // v48
    virtual void waitForVBlankImpl() = 0; // v4C
    virtual void setColorMaskImpl(bool r, bool g, bool b, bool a) = 0; // v50
    virtual s32 vf54() = 0; // v54
    virtual s32 vf58() = 0; // v58
    virtual s32 vf5C() = 0; // v5C
    virtual void setStencilTestEnableImpl(bool isEnabled) = 0; // v60
    virtual void setStencilTestFuncImpl(u8 function, s32 reference, u32 mask) = 0; // v64
    virtual void setStencilTestOpImpl(u8 failOperation, u8 depthFailOperation, u8 passOperation) = 0; // v68
    void initialize(); // 0049F2C4
    void lockDrawContext(); // 0010E0E0
    void unlockDrawContext(); // 0010E15C

    sead::Thread* mLockThread; // 10
    s32 mLockCount; // 14
    sead::CriticalSection mCriticalSection; // 18
    u8 unk2C[0x8];
    void* mLockCallback; // 34
};
