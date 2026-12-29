#include "Actor/Enemy/EnemyJellyGiibo.hpp"
#include "Actor/EventPlayer.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

// Dies because its nucleus has died.
void EnemyJellyGiibo::dieWithNucleus()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if (!mIsNucleusFrozen) changeAnim(7, -1, 0);
    s8 state = mStateMachine.mState;
    if (state != 3) {
        if (state != -1) {
            StateMachine<EnemyJellyGiibo>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 v3 = field<s32>(exit, state * 8 + 0x4);
                if ((v3 & 1) == 0 || v3 == 0) goto L26;
            }
            (mStateMachine.mOwner->*exit[state])(3);
        }
    L26:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 state2 = (u8)mStateMachine.mState;
        mStateMachine.mState = 3;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = state2;
        if (events) {
            const char* p = ((u32)field<s32>(this, 0x8C4) > 3 ? (sead::SafeString*)(field<s32>(this, 0x8C8) + 0x6C) : (sead::SafeString*)field<s32>(this, 0x8C8))->cstr();
            mStateMachine.mEvents->start(p);
        }
        s8 state3 = mStateMachine.mState;
        StateMachine<EnemyJellyGiibo>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 v8 = field<s32>(enter, state3 * 8 + 0x4);
            if ((v8 & 1) == 0 || v8 == 0) return;
        }
        (mStateMachine.mOwner->*enter[state3])();
    }
}
