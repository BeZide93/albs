#include "Library/NonLockingExpHeap.hpp"

#include "Library/ExpHeapAllocator.hpp"
#include "Library/UnitHeap.hpp"
#include "System/RuntimeDivide.hpp"

nn::fnd::NonLockingExpHeap::~NonLockingExpHeap()
{
    ((nn::fnd::ExpHeap*)this)->finalize();
    destroyHeapBase((nn::fnd::UnitHeap*)this);
}
