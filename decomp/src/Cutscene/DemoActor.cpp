#include "Actor/EventPlayerHost.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoActor_34.hpp"
#include "Types.hpp"

DemoActor::DemoActor()
    : mShadowVolume(NULL),
      mSoundSource(NULL),
      mTransModel(NULL),
      mTransAnimator(NULL),
      mPosition(),
      mEventPlayerName("Demo"),
      mSoundPrefix(""),
      mSoundSourceFactory((EventPlayerHost*)static_cast<DemoActor_34*>(this), NULL),
      mTransAnimMask(0),
      mTransNode(-1),
      mScale(1.0f),
      mIsTransPlaying(false),
      mFollowsTransNode(true),
      mFadeStart(1.0f),
      mFadeEnd(1.0f),
      mFade(1.0f),
      mFadeFrameNum(0),
      mFadeFrame(0),
      mIsFading(false)
{
    mAfterImage.mEvent = NULL;
}

DemoActor::~DemoActor()
{

}
