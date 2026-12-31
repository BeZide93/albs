#include "Actor/Npc/NpcShopManItemStateBase.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void func_0010BDF0();
extern s32 data_006A035C;
extern s32 data_006A0360;
extern s32 data_006A0364;
extern s32 data_006A0368;
extern s32 data_006A036C;
extern s32 data_006A0370;
extern s32 data_006A0374;
extern s32 data_006A0378;
extern s32 data_006A037C;
extern s32 data_006A0380;
extern s32 data_006A0384;
extern s32 data_006A0388;
extern s32 data_006A038C;
extern s32 data_006A0390;
extern f32 data_006A0394;
extern f32 data_006A0398;
extern f32 data_006A039C;
extern f32 data_006A03A0;
extern f32 data_006A03A4;
extern f32 data_006A03A8;
extern s32 data_006A03AC;
extern s32 data_006A03B0;
extern s32 data_006A03B4;
extern s32 data_006A03B8;
extern s32 data_006A03BC;
extern s32 data_006A03C0;
extern u8 data_006A03C4[];
extern s32 data_006A03CC;
extern s32 data_006A03D0;
extern u8 data_006A03D4[];

void NpcShopManItemStateBase::initStates()
{
    mStateMachine.mOwner = this;
    mStateMachine.mStateNum = 6;
    void* p = operator new[](0x60);
    s32 v2 = (s32)((u8*)p + mStateMachine.mStateNum * 8);
    mStateMachine.mEnter = (StateMachine<NpcShopManItemStateBase>::Enter*)p;
    mStateMachine.mExecute = (StateMachine<NpcShopManItemStateBase>::Execute*)v2;
    s32 v3 = (s32)((u8*)p + -0x8);
    s32 i = 6;
    do {
        s32 v4 = v3 + 8;
        v3 += 16;
        i--;
        copy<2>((void*)v4, (void*)data_006A03D4);
        copy<2>((void*)v3, (void*)data_006A03D4);
    } while (i != 0);
    u8 stateNum = mStateMachine.mStateNum;
    void* p2 = operator new[](stateNum << 3);
    mStateMachine.mExit = (StateMachine<NpcShopManItemStateBase>::Exit*)p2;
    if (stateNum > 0) {
        s32 v6 = (s32)((u8*)p2 + -0x8);
        if ((stateNum & 1) != 0) {
            s32 v7 = data_006A0370;
            field<s32>(v6, 0x8) = data_006A036C;
            v6 += 8;
            field<s32>(v6, 0x4) = v7;
        }
        s32 v8 = stateNum >> 1;
        if (v8 != 0) {
            do {
                s32 v9 = v6 + 8;
                v6 += 16;
                v8--;
                copy<2>((void*)v9, (void*)&data_006A036C);
                copy<2>((void*)v6, (void*)&data_006A036C);
            } while (v8 != 0);
        }
    }
    if (6 > 0) {
        void* p3 = operator new[](0xE0, NULL, 4);
        if (p3) {
            field<s32>(p3, 0x0) = 0x24;
            field<s32>(p3, 0x4) = 6;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p3 + 0x8, (void*)&func_0010BDF0, 0x24, 6);
            p3 = (u8*)p3 + 0x8;
        }
        if (p3) {
            field<s32>(this, 0x968) = 6;
            field<s32>(this, 0x96C) = (s32)p3;
        }
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    ((StateMachineBase*)&mStateMachine)->setName(0, "cState_Wait");
    StateMachine<NpcShopManItemStateBase>::Enter* enter = mStateMachine.mEnter;
    s32 v14 = data_006A0364;
    s32 v15 = data_006A035C;
    s32 v16 = data_006A0368;
    f32 x21 = (f32&)data_006A036C;
    f32 x22 = (f32&)data_006A0370;
    field<s32>(enter, 0x4) = data_006A0360;
    field<s32>(enter, 0x0) = v15;
    StateMachine<NpcShopManItemStateBase>::Execute* execute = mStateMachine.mExecute;
    field<s32>(execute, 0x0) = v14;
    field<s32>(execute, 0x4) = v16;
    StateMachine<NpcShopManItemStateBase>::Exit* exit = mStateMachine.mExit;
    field<f32>(exit, 0x0) = x21;
    field<f32>(exit, 0x4) = x22;
    ((StateMachineBase*)&mStateMachine)->setName(1, "cState_Walk");
    StateMachine<NpcShopManItemStateBase>::Enter* enter2 = mStateMachine.mEnter;
    s32 v19 = data_006A0378;
    s32 v20 = data_006A037C;
    s32 v21 = data_006A0380;
    field<s32>(enter2, 0x8) = data_006A0374;
    field<s32>(enter2, 0xC) = v19;
    StateMachine<NpcShopManItemStateBase>::Execute* execute2 = mStateMachine.mExecute;
    field<s32>(execute2, 0x8) = v20;
    field<s32>(execute2, 0xC) = v21;
    StateMachine<NpcShopManItemStateBase>::Exit* exit2 = mStateMachine.mExit;
    field<f32>(exit2, 0x8) = x21;
    field<f32>(exit2, 0xC) = x22;
    ((StateMachineBase*)&mStateMachine)->setName(2, "cState_Event");
    StateMachine<NpcShopManItemStateBase>::Enter* enter3 = mStateMachine.mEnter;
    s32 v24 = data_006A0388;
    s32 v25 = data_006A038C;
    s32 v26 = data_006A0390;
    field<s32>(enter3, 0x10) = data_006A0384;
    field<s32>(enter3, 0x14) = v24;
    StateMachine<NpcShopManItemStateBase>::Execute* execute3 = mStateMachine.mExecute;
    field<s32>(execute3, 0x10) = v25;
    field<s32>(execute3, 0x14) = v26;
    StateMachine<NpcShopManItemStateBase>::Exit* exit3 = mStateMachine.mExit;
    field<f32>(exit3, 0x10) = x21;
    field<f32>(exit3, 0x14) = x22;
    ((StateMachineBase*)&mStateMachine)->setName(3, "cState_EventEnd");
    StateMachine<NpcShopManItemStateBase>::Enter* enter4 = mStateMachine.mEnter;
    f32 x35 = data_006A0398;
    f32 x36 = data_006A039C;
    f32 x37 = data_006A03A0;
    f32 x38 = data_006A03A4;
    f32 x39 = data_006A03A8;
    field<f32>(enter4, 0x18) = data_006A0394;
    field<f32>(enter4, 0x1C) = x35;
    StateMachine<NpcShopManItemStateBase>::Execute* execute4 = mStateMachine.mExecute;
    field<f32>(execute4, 0x18) = x36;
    field<f32>(execute4, 0x1C) = x37;
    StateMachine<NpcShopManItemStateBase>::Exit* exit4 = mStateMachine.mExit;
    field<f32>(exit4, 0x18) = x38;
    field<f32>(exit4, 0x1C) = x39;
    ((StateMachineBase*)&mStateMachine)->setName(4, "cState_Hide");
    StateMachine<NpcShopManItemStateBase>::Enter* enter5 = mStateMachine.mEnter;
    s32 v32 = data_006A03B0;
    s32 v31 = data_006A03B4;
    s32 v33 = data_006A03B8;
    s32 v34 = data_006A03BC;
    s32 v35 = data_006A03C0;
    field<s32>(enter5, 0x20) = data_006A03AC;
    field<s32>(enter5, 0x24) = v32;
    StateMachine<NpcShopManItemStateBase>::Execute* execute5 = mStateMachine.mExecute;
    field<s32>(execute5, 0x20) = v31;
    field<s32>(execute5, 0x24) = v33;
    StateMachine<NpcShopManItemStateBase>::Exit* exit5 = mStateMachine.mExit;
    field<s32>(exit5, 0x20) = v34;
    field<s32>(exit5, 0x24) = v35;
    ((StateMachineBase*)&mStateMachine)->setName(5, "cState_ShopBaseWait");
    s32 v38 = data_006A03CC;
    s32 v39 = data_006A03D0;
    s32 v40 = data_006A0370;
    s32 v41 = data_006A036C;
    copy<2>(&mStateMachine.mEnter[5], (void*)data_006A03C4);
    StateMachine<NpcShopManItemStateBase>::Execute* execute6 = mStateMachine.mExecute;
    field<s32>(execute6, 0x28) = v38;
    field<s32>(execute6, 0x2C) = v39;
    StateMachine<NpcShopManItemStateBase>::Exit* exit6 = mStateMachine.mExit;
    field<s32>(exit6, 0x28) = v41;
    field<s32>(exit6, 0x2C) = v40;
    changeState(mFirstState, 0);
    updateModel();
}
