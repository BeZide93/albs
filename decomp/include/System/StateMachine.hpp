// What an actor is doing: numbered states, each with a function for its beginning, for every frame and for its end.
#pragma once

#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Actor/EventPlayer.hpp"

class StateMachineBase
{
public:
    typedef sead::FixedSafeString<24> Name;

    StateMachineBase();

    void setName(s32 state, const sead::SafeString& name) { mNames[state] = name; }

    void setState(s8 state)
    {
        mPrevState = mState;
        mState = state;
        mTimer = 0;
        if (mEvents != NULL) mEvents->start(mNames[mState].cstr());
    }

    u32 mTimer;               // 0  frames since the state began
    s8 mState;                // 4
    s8 mPrevState;            // 5
    u8 mStateNum;             // 6
    sead::Buffer<Name> mNames; // 8
    EventPlayer* mEvents;     // 10 plays the effects and sounds that belong to a state's name
};

template <class T>
class StateMachine : public StateMachineBase
{
public:
    typedef void (T::*Enter)();
    typedef void (T::*Execute)();
    typedef void (T::*Exit)(s32 next);

    StateMachine() : mOwner(NULL), mEnter(NULL), mExecute(NULL), mExit(NULL) {}

    void initialize(T* owner, const u8& num)
    {
        mOwner = owner;
        mStateNum = num;
        Enter* functions = new Enter[num * 2];
        mEnter = functions;
        mExecute = &functions[mStateNum];
        for (s32 i = num * 2; i > 0; i--) *functions++ = NULL;
        s32 exits = mStateNum;
        Exit* exit = new Exit[exits];
        mExit = exit;
        for (s32 i = 0; i < exits; i++) exit[i] = NULL;
        mNames.allocBuffer(num);
    }

    void registerState(s32 state, const sead::SafeString& name, Enter enter, Execute execute, Exit exit)
    {
        setName(state, name);
        mEnter[state] = enter;
        mExecute[state] = execute;
        mExit[state] = exit;
    }

    void change(s32 state)
    {
        if (mState != -1 && mExit[mState] != NULL) (mOwner->*mExit[mState])(state);
        setState(state);
        if (mEnter[mState] != NULL) (mOwner->*mEnter[mState])();
    }

    /// Changes if it is in another state, and says whether it was.
    bool changeTo(s32 state)
    {
        if (mState == state) return false;
        change(state);
        return true;
    }

    void execute()
    {
        (mOwner->*mExecute[mState])();
        mTimer++;
        if (mEvents != NULL) mEvents->update(true, (f32)mTimer);
    }

    T* mOwner;         // 14
    Enter* mEnter;     // 18
    Execute* mExecute; // 1C
    Exit* mExit;       // 20
};
