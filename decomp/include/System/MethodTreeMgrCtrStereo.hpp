#pragma once

#include "System/MethodTreeMgrCtr.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/MethodType.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_006F6A34_3DC;
struct S_C_006F6A34_42C;
struct S_C_006F6A34_47C;
struct S_C_006F6A34_4CC;
namespace sead { class MethodTreeMgrCtrStereo; }

// 0x4 bytes, as far as is known
struct S_C_006F6A34_3DC
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F6A34_42C
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F6A34_47C
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F6A34_4CC
{
    s32* unk0; // 0
};

// The trees of sead::MethodTreeMgrCtr and one more for the right eye's picture; the upper screen's own is the left eye's.
// 0x4d4 bytes
class sead::MethodTreeMgrCtrStereo : public sead::MethodTreeMgrCtr
{
public:
    SEAD_RTTI_OVERRIDE(sead::MethodTreeMgrCtrStereo, sead::MethodTreeMgrCtr);
    MethodTreeMgrCtrStereo(); // 0049546C
    virtual void attachMethod(MethodType methodType, sead::MethodTreeNode* node); // 00499E80 v10
    virtual void pauseAll(bool isPaused); // 004953F8 v18
    void drawRight(); // 00490B58

    sead::MethodTreeNode mRightRootDrawNode; // 394
    sead::MethodTreeNode mRightSysDrawNode; // 3E4
    sead::MethodTreeNode mRightAppDrawNode; // 434
    sead::MethodTreeNode mRightAppDrawFinalNode; // 484
};
