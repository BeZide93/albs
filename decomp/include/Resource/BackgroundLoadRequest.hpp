#pragma once

#include "Resource/GameResourceMgrFind.hpp"
#include "Types.hpp"

class BackgroundLoadCallback;
class BackgroundLoadRequest;
class BackgroundThreadMgr;
struct S_003AE7C4_0;

// 0x18 bytes, as far as is known
struct S_003AE7C4_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x40 bytes, as far as is known
class BackgroundLoadRequest
{
public:
    GameLoadArg mLoadArg; // 0
    BackgroundLoadCallback* mCallback; // 3C
};

extern BackgroundThreadMgr* sBackgroundThreadMgr;
