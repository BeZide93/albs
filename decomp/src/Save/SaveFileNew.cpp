#include "Save/SaveFileLocation.hpp"
#include "Save/SaveFilePlayer.hpp"

// A new file starts with the first cutscene.
bool SaveFile::isNew()
{
    return mCourse != 8 || mStage != 0 ? 0 : 1;
}

bool SaveFilePlayer::isNameEmpty()
{
    return mName[0] == 0 ? 1 : 0;
}
