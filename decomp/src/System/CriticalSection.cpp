#include "Heap/Heap.hpp"
#include "Library/OsConfigDsp.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"

sead::CriticalSection::CriticalSection()
{
    unk10 = 0;
    ((nn::os::CriticalSection*)&unk10)->initialize();
}

sead::CriticalSection::CriticalSection(sead::Heap* a1)
    : sead::IDisposer(a1, sead::HeapNullOption_FindContainHeap)
{
    unk10 = 0;
    ((nn::os::CriticalSection*)&unk10)->initialize();
}

sead::CriticalSection::~CriticalSection()
{

}
