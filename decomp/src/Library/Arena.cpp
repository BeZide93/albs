#include "Heap/HeapMgrInitialize.hpp"
#include "Types.hpp"

sead::Arena::Arena()
{
    mStart = NULL;
    mSize = 0;
    mIsInitialized = false;
}

sead::Arena::~Arena()
{

}
