#pragma once


namespace nn { namespace fnd { class ThreadSafeExpHeap; } }

// The table of an ExpHeap with a lock, as the program's own heap and that of StreetPass have; their struct is ExpHeap.
// 0x4 bytes, as far as is known
class nn::fnd::ThreadSafeExpHeap
{
public:
    virtual ~ThreadSafeExpHeap(); // 006767E4 v00

};
