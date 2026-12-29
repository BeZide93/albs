#include "Sound/AudioFxObject.hpp"
#include "Types.hpp"

sead::AudioFxObject::AudioFxObject()
{
    mFx = NULL;
    mBuffer = NULL;
    mHeap = NULL;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
}
