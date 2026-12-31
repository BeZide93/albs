#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"

void SoundSourceMgr::enableAll()
{
    SoundSource** p = mSources.ptrs();
    SoundSource** end = &p[mSources.mPtrNum];
    while (p != end) {
        SoundSource* source = *p;
        p = &p[1];
        source->unk49 = 1;
        source->unk4A = 1;
        source->mIsSEBlocked = false;
    }
}
