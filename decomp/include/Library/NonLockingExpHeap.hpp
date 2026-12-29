#pragma once


namespace nn { namespace fnd { class NonLockingExpHeap; } }

// The table of an ExpHeap without a lock; only one unused heap has it.
// 0x4 bytes, as far as is known
class nn::fnd::NonLockingExpHeap
{
public:
    virtual ~NonLockingExpHeap(); // 00676730 v00

};
