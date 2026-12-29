#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/TaskThread.hpp"
#include "Types.hpp"

nw::snd::internal::TaskThread* nw::snd::internal::TaskThread::destruct()
{
    s32 v6;
    if (mIsCreated) destroy();
    ((nn::os::Thread*)this)->join();
    s32 handle = mThread.mHandle;
    if (handle != 0) {
        s32 v5 = svc<0x23, 0x1>(v6, handle);
        mThread.mHandle = 0;
    }
    return this;
}
