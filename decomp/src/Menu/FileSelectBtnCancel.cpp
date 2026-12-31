#include "Menu/FileSelectBtn.hpp"

void FileSelectBtn::executeCancel()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_Wait);
}

void FileSelectBtn::executeDecide()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_Selected);
}

void FileSelectBtn::executeCopyDest()
{

}
