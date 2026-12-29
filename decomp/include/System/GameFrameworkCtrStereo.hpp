#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "System/TripleBufferFramework.hpp"
#include "Types.hpp"

namespace sead { class FrameBuffer; }
namespace sead { class GameFrameworkCtrStereo; }
namespace sead { class Heap; }

// The frame of a game whose top screen shows a picture for each eye.
// 0x168 bytes, as far as is known
class sead::GameFrameworkCtrStereo : public sead::GameFrameworkCtrTriple
{
public:
    SEAD_RTTI_OVERRIDE(sead::GameFrameworkCtrStereo, sead::GameFrameworkCtrTriple);
    GameFrameworkCtrStereo(s32 a1); // 00105C64
    virtual sead::FrameBuffer* getMethodFrameBuffer(s32 methodType); // 0057FEF0 v18
    virtual sead::MethodTreeMgr* createMethodTreeMgr(sead::Heap* heap); // 0049AE90 v30
    virtual void procDraw(); // 0049AEB4 v68
    virtual void swapDisplayBuffers(); // 0049AD90 v78
    virtual void copyLeftToDisplay(); // 0049AE4C v90
    virtual void copyRightToDisplay(); // 0049AE58 v94

    s32 mTopRightDisplayBuffers[3]; // 15C
};
