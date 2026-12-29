#include "Actor/ActorBase.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameSound3DEngine.hpp"

void GameAudio3DMgr::setPlayer(ActorBase* player)
{
    mPlayer = player;
}

void GameAudio3DMgr::startScreenBased()
{
    mEngine->startScreenBased();
    setListenerParam(mDefaultParam);
    mIsScreenBased = true;
}
