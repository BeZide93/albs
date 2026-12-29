#pragma once

#include "System/Heap.hpp"

/// A heap of an actor's own, made inside one of the actor manager's when the actor needs it and given back with the actor.
class ActorHeap
{
public:
    ActorHeap() : mHeap(NULL) {}
    ~ActorHeap() { destroy(); }

    void destroy();

    void create(bool isLate);

    sead::Heap* mHeap;  // 0
};
