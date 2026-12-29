#include "Library/CameraActivate.hpp"

#include "Actor/ActorModel.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/NewSoundListIsPlaying.hpp"
#include "Sound/Sound3DManager.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

s32 nn::camera::cmdActivate(u8 cameras)
{
    s32 v2;
    field<s32>(tls(), 0x80) = (s32)&func_00130040;
    field<u8>(tls(), 0x84) = cameras;
    s32 v = ::svc<0x32, 0x1>(v2, sCameraSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

NewSoundList::NewSoundList()
{
    mList.mStartEnd.mNext = &mList.mStartEnd;
    mList.mCount = 0;
    mOffset = 16;
    mList.mStartEnd.mPrev = &mList.mStartEnd;
}

void* sead::allocatePtrArrayBuffer(sead::PtrArrayImpl* array, s32 capacity, sead::Heap* heap, s32 alignment)
{
    if (capacity <= 0) return array;
    void* p = operator new[](capacity << 2, heap, alignment);
    if (p) {
        array->mPtrs = (void**)p;
        array->mPtrNum = 0;
        array->mPtrNumMax = capacity;
    }
    return p;
}

bool sead::isRoomInPtrArray(sead::PtrArrayImpl* array, s32 position, s32 num)
{
    s32 v;
    if (position >= 0) {
        s32 ptrNum = array->mPtrNum;
        if (array->mPtrNumMax >= num + ptrNum && ptrNum >= position) {
            v = 1;
            return v;
        }
    }
    v = 0;
    return v;
}

void sead::PtrArrayImpl::setBuffer(s32 max, void* buffer)
{
    if (max > 0 && buffer) {
        mPtrNum = 0;
        mPtrNumMax = max;
        mPtrs = (void**)buffer;
    }
}

// In units per frame.
void GameAudio3DMgr::setSonicVelocity(f32 velocity)
{
    mManager->mSonicVelocity = velocity;
}
