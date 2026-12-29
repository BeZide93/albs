#include "Library/FaderTaskBase.hpp"
#include "Scene/FaderNoneTypes.hpp"

void FaderNone::startFade()
{
    setFadeFrames(1, 1, 1);
}

void FaderNone::drawFade(FaderDrawInfo* info)
{

}

FaderNone::~FaderNone()
{

}
