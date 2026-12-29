#pragma once


// Told of every error of the effect link; does nothing in the finished game.
// 0x4 bytes, as far as is known
class EffectErrorCallback
{
public:
    virtual void onError(void* error); // 0035971C v00

};
