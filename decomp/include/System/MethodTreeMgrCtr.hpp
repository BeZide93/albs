#pragma once

#include "System/MethodTreeMgr.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/MethodType.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_006F71BC_108;
struct S_C_006F71BC_158;
struct S_C_006F71BC_1A8;
struct S_C_006F71BC_1F8;
struct S_C_006F71BC_248;
struct S_C_006F71BC_298;
struct S_C_006F71BC_2E8;
struct S_C_006F71BC_338;
struct S_C_006F71BC_388;
struct S_C_006F71BC_68;
struct S_C_006F71BC_B8;
namespace sead { class MethodTreeMgrCtr; }

// 0x4 bytes, as far as is known
struct S_C_006F71BC_68
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_158
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_B8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_108
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_1A8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_1F8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_248
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_2E8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_338
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_388
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F71BC_298
{
    s32* unk0; // 0
};

// Nintendo's sead::MethodTreeMgrCtr: the roots of what is calculated and of what is drawn on each screen in a frame.
// 0x394 bytes
class sead::MethodTreeMgrCtr : public sead::MethodTreeMgr
{
public:
    SEAD_RTTI_OVERRIDE(sead::MethodTreeMgrCtr, sead::MethodTreeMgr);
    MethodTreeMgrCtr(); // 0049A188
    virtual void attachMethod(MethodType methodType, sead::MethodTreeNode* node); // 00499EF4 v10
    virtual void pauseAll(bool isPaused); // 0049A02C v18
    void calc(); // 0049A010
    void drawTop(); // 0049A024
    void drawBottom(); // 0049A018
    static void callDrawTop(sead::MethodTreeMgrCtr* mgr); // 0049A020
    virtual sead::MethodTreeNode* getRootMethodTreeNode(MethodType methodType) { return NULL; } // never called: not in the game, v14

    u8 unk18[0x8];
    sead::MethodTreeNode mRootCalc; // 20
    sead::MethodTreeNode mSysCalc; // 70
    sead::MethodTreeNode mAppCalc; // C0
    sead::MethodTreeNode mTopRootDraw; // 110
    sead::MethodTreeNode mTopSysDraw; // 160
    sead::MethodTreeNode mTopAppDraw; // 1B0
    sead::MethodTreeNode mTopAppDrawFinal; // 200
    sead::MethodTreeNode mBtmRootDraw; // 250
    sead::MethodTreeNode mBtmSysDraw; // 2A0
    sead::MethodTreeNode mBtmAppDraw; // 2F0
    sead::MethodTreeNode mBtmAppDrawFinal; // 340
    u8 mSysDrawScreen; // 390
    u8 mAppDrawScreen; // 391
    u8 unk392[0x2];
};
