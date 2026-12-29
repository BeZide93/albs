#include "Sound/SoundMgrDisposer.hpp"

#include "Library/Applet.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

SoundMgrDisposer::~SoundMgrDisposer()
{
    if (this == sSoundMgrDisposer) {
        sSoundMgrDisposer = NULL;
        sSoundMgr = NULL;
    }
}
