#pragma once

#include "System/CriticalSectionTypes.hpp"
#include "System/MethodType.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class MethodTreeMgr; }
namespace sead { class MethodTreeNode; }

// Nintendo's sead::MethodTreeMgr: the trees of functions that are called in every frame, to calculate and to draw each screen.
// 0x18 bytes, as far as is known
class sead::MethodTreeMgr
{
public:
    SEAD_RTTI_BASE(sead::MethodTreeMgr);
    MethodTreeMgr(); // 0048E8AC
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void attachMethod(MethodType methodType, sead::MethodTreeNode* node) = 0; // v10
    virtual sead::MethodTreeNode* getRootMethodTreeNode(MethodType methodType) = 0; // v14
    virtual void pauseAll(bool isPaused) = 0; // v18

    sead::CriticalSection mCriticalSection; // 4
};
