#pragma once


namespace xlink { class EventArgELink; }

// What Nintendo's effect link tells the game: starts the sound that belongs to an effect, and lights effects like the place they are in.
// 0x4 bytes, as far as is known
class EffectCallback
{
public:
    virtual void onEvent(xlink::EventArgELink* arg); // 0035229C v00
    virtual bool preCreate(xlink::EventArgELink* arg); // 004A274C v04
    virtual void postCreate(xlink::EventArgELink* arg); // 004A2748 v08
    virtual void applySceneLight(xlink::EventArgELink* arg); // 0020029C v0C
    virtual void applyLight(xlink::EventArgELink* arg); // 001FFE2C v10

};
