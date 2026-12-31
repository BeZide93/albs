#include "Actor/Player/PlayerObject.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"

void PlayerObjectMgr::save(void* out)
{
    PlayerSaveData playerSaveData;
    mPlayer->save(&playerSaveData);
    memcpy(out, &playerSaveData, 0x1A0);
}
