#include "Library/EmptySingleton.hpp"

#include "Heap/Heap.hpp"
#include "Library/EmptySingletonDisposer.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F5124[];

// Makes a singleton of sead::GameFramework that has nothing left in the released game but its disposer.
sead::IDisposer* func_0048C19C(sead::Heap* a0)
{
    if (!data_00716638) {
        void* p = operator new[](16, a0, 4);
        void* p2 = p;
        if (p2) {
            new (p) C_006F5124(a0, sead::HeapNullOption_UseCurrentHeap);
        }
        data_0071663C = (sead::IDisposer*)p;
        data_00716638 = (sead::IDisposer*)p2;
    }
    return data_00716638;
}
