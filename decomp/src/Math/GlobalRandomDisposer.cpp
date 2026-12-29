#include "Math/GlobalRandomDisposer.hpp"

#include "Actor/Object/KokkoParts.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "Types.hpp"

sead::GlobalRandomDisposer::~GlobalRandomDisposer()
{
    if (this == sGlobalRandomDisposer) {
        sGlobalRandomDisposer = NULL;
        sGlobalRandom = NULL;
    }
}
