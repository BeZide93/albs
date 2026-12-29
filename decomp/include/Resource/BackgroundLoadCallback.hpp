#pragma once


class GameLoadArg;

// Gets the load argument when it is the thread's turn, and does the loading.
// 0x4 bytes, as far as is known
class BackgroundLoadCallback
{
public:
    virtual void invoke(GameLoadArg* arg) = 0; // v00

};
