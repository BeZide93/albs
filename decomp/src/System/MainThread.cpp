#include "System/MainThread.hpp"

#include "Heap/Arena.hpp"
#include "Types.hpp"

void sead::MainThread::quitAndDestroySingleThread(bool isJam)
{

}

void sead::MainThread::quit(bool isJam)
{

}

void sead::MainThread::calc(s32 message)
{

}

void sead::MainThread::waitDone()
{

}

sead::MainThread::~MainThread()
{
    mState = 3;
    unk18 = (s32)data_006F4F04;
}
