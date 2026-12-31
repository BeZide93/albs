#include "Layout/LayoutWidget.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "Types.hpp"

void LayoutWidget::holdSE(s32 soundId, SoundHandle* handle)
{
    sSoundMgr->holdSEAtWidget(soundId, this, handle);
}
