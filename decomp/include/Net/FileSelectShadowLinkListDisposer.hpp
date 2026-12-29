#pragma once

#include "System/Heap.hpp"

namespace sead { class Heap; }

// 0x10 bytes, as far as is known
class FileSelectShadowLinkListDisposer : public sead::IDisposer
{
public:
    FileSelectShadowLinkListDisposer(sead::Heap* heap, sead::HeapNullOption option) : sead::IDisposer(heap, option) {}
    ~FileSelectShadowLinkListDisposer(); // 0029FB90

};
