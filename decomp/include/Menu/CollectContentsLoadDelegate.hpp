#pragma once

#include "Types.hpp"

class CollectContents;
class GameLoadArg;

// Loads the layout of the collection on the thread for loading.
// 0x10 bytes, as far as is known
class CollectContentsLoadDelegate
{
public:
    CollectContentsLoadDelegate() {}
    CollectContentsLoadDelegate(CollectContents* owner, void (CollectContents::*function)(GameLoadArg*)) : mOwner(owner) { (void (CollectContents::*&)(GameLoadArg*))mFunction = function; }
    virtual void invoke(GameLoadArg* arg); // 0068BBCC v00

    CollectContents* mOwner; // 4
    s32 mFunction[2]; // 8
};
