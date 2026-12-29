#include "Menu/FileSelectB.hpp"
#include "Menu/FileSelectBStartButton.hpp"
#include "Menu/FileSelectBTypes.hpp"
#include "Types.hpp"

s32 FileSelectB::getDecidedFile()
{
    s32 selectedFile;
    if ((u8)mStateMachine.mState == 8 && !mStartButton->mDecideAnim.isPlaying()) {
        selectedFile = mSelectedFile;
    } else {
        selectedFile = -1;
    }
    return selectedFile;
}
