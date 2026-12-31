#include "Sound/SoundSourceMainSendSetter.hpp"

#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "Types.hpp"

void SoundSourceMainSendSetter::set(f32 value)
{
    SoundSourceMgr* mgr = mMgr;
    SoundSource** p = mgr->mSources.ptrs();
    SoundSource** end = &p[mgr->mSources.mPtrNum];
    while (p != end) {
        (*p)->setMainSend(value);
        p = &p[1];
    }
}
