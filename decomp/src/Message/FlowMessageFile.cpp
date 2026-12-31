#include "Message/FlowMessageFile.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

FlowMessageFile::FlowMessageFile()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mFile = NULL;
}

FlowMessageFile::~FlowMessageFile()
{

}
