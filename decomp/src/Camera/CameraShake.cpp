#include "Camera/CameraShake.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

CameraShake::CameraShake()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mActiveWaves = 0;
}

CameraShake::~CameraShake()
{

}
