#include "Menu/FileSelectT.hpp"
#include "Types.hpp"

void FileSelectT::executeChangeEnd()
{
    if (!mChangeAnim.isPlaying()) mStateMachine.change(0);
}

void FileSelectT::executeScrollOut()
{
    if (!mAttentionTextAnim.isPlaying()) mTelopStateMachine.change(3);
}

void FileSelectT::enterInWait()
{

}

void FileSelectT::enterScroll()
{

}

void FileSelectT::executeScrollNone()
{

}

void FileSelectT::executeScrollWait()
{
    if (mTelopStateMachine.mTimer < 0xA0) return;
    mTelopStateMachine.change(1);
}

void FileSelectT::executeChangeStart()
{
    if ((s32)mStateMachine.mTimer < 4) return;
    mStateMachine.change(2);
}

void FileSelectT::enterOutWait()
{
    mInOutAnim.mLayout = mLayout;
    mInOutAnim.mIndex = 0;
    mInOutAnim.mMode = 0;
    mInOutAnim.showFirstFrame();
}
