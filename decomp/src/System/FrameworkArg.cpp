#include "System/FrameworkArg.hpp"

#include "Library/Applet.hpp"
#include "System/SystemInitialize.hpp"
#include "System/SystemStart.hpp"
#include "Types.hpp"

sead::HeapPolicy::HeapPolicy()
{
    mParent = NULL;
    mSize = 0;
    mFreeSizeLeft = 0;
    mAdjustMargin = 0;
    mIsAdjusted = false;
    mIsReversed = false;
    mIsOmitted = false;
}

void sead::initializeFramework(sead::SystemInitializeArg* arg)
{
    sead::initializeFrameworkCore(arg);
}

void sead::initializeFrameworkCore(sead::SystemInitializeArg* arg)
{
    sead::initializeSystem(arg);
}
