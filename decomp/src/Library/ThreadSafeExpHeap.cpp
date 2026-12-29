#include "Library/ThreadSafeExpHeap.hpp"

#include "Library/ExpHeapAllocator.hpp"
#include "Library/UnitHeap.hpp"
#include "System/RuntimeDivide.hpp"

nn::fnd::ThreadSafeExpHeap::~ThreadSafeExpHeap()
{
    ((nn::fnd::ExpHeap*)this)->finalize();
    destroyHeapBase((nn::fnd::UnitHeap*)this);
}
