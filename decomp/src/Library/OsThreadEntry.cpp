#include "Library/OsThreadEntry.hpp"

#include "Library/Svc.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Types.hpp"

void nn::os::runThread(nn::os::ThreadStartInfo* info)
{
    nn::os::clearThreadLocalStorage();
    nn::os::initializeThreadLibrary();
    nn::os::initializeFpu();
    ((void (*)(s32, s32))info->mFunction)(info->mArg, info->mObject);
    ((void (*)(s32))info->mDestructor)(info->mObject);
    s32 autoStack = info->mAutoStack;
    if (autoStack != 0) nn::os::destructAutoStack(autoStack);
    nn::svc::exitThread();
}

s32 nn::svc::exitThread()
{
    s32 v2;
    s32 v = ::svc<0x9, 0x0>(v2);
    return v;
}
