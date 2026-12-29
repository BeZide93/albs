#pragma once

#include "Types.hpp"

class CollectMenu;
class CollectTutorial;
class GetWindowBronze;
class GetWindowGold;
class GetWindowSilver;
class ItemSlideTutorial;
class KMapDark;
class KMapLight;
class MainSystemItemTutorial;
class MessageWindowBoard;
class MessageWindowHilda;
class MessageWindowKenja;
class MessageWindowMedium;
class MessageWindowNenwa;
class MessageWindowNormal;
class MessageWindowObake;
class MessageWindowRBoard;
class MessageWindowShadowLink;
class MessageWindowStone;
class MessageWindowSystem;
class MessageWindowYousei;
class MessageWindowZelda;
class RentalShopTutorial;
struct S_00680A34;
struct S_00680AB0;
struct S_00680B2C;
struct S_00680C08;
struct S_00680D44;
struct S_00680EE0;
struct S_00680F98;
struct S_00681050;
struct S_00681164;
struct S_00681308;
class SelectWarpPoint;
class ShopTutorial;
class StoryDemo;
class WarpChoices;
namespace sead { class Heap; }
namespace sead { class HeapMgr; }

// 0x3c bytes, as far as is known
struct S_00680A34
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00680AB0
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00680B2C
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00680C08
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00680D44
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00680EE0
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00680F98
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00681050
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00681164
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

// 0x3c bytes, as far as is known
struct S_00681308
{
    s32 unk0; // 0
    u8 unk4[0x34];
    s32 unk38; // 38
};

CollectMenu* createCollectMenu(sead::Heap* heap); // 00680974
CollectTutorial* createCollectTutorial(sead::Heap* heap); // 006809D4
GetWindowBronze* createGetWindowBronze(sead::Heap* heap); // 00680A34
GetWindowGold* createGetWindowGold(sead::Heap* heap); // 00680AB0
GetWindowSilver* createGetWindowSilver(sead::Heap* heap); // 00680B2C
WarpChoices* createWarpChoices(sead::Heap* heap); // 00680BA8
MessageWindowRBoard* createMessageWindowRBoard(sead::Heap* heap); // 00680C08
SelectWarpPoint* createSelectWarpPoint(sead::Heap* heap); // 00680C84
KMapDark* createKMapDark(sead::Heap* heap); // 00680CE4
MessageWindowStone* createMessageWindowStone(sead::Heap* heap); // 00680D44
MessageWindowKenja* createMessageWindowKenja(sead::Heap* heap); // 00680DC0
KMapLight* createKMapLight(sead::Heap* heap); // 00680E20
MessageWindowYousei* createMessageWindowYousei(sead::Heap* heap); // 00680E80
MessageWindowObake* createMessageWindowObake(sead::Heap* heap); // 00680EE0
MessageWindowHilda* createMessageWindowHilda(sead::Heap* heap); // 00680F98
MessageWindowZelda* createMessageWindowZelda(sead::Heap* heap); // 00681050
ItemSlideTutorial* createItemSlideTutorial(sead::Heap* heap); // 00681104
MessageWindowNormal* createMessageWindowNormal(sead::Heap* heap); // 00681164
MessageWindowShadowLink* createMessageWindowShadowLink(sead::Heap* heap); // 006811E8
MessageWindowSystem* createMessageWindowSystem(sead::Heap* heap); // 00681248
MessageWindowMedium* createMessageWindowMedium(sead::Heap* heap); // 006812A8
MessageWindowNenwa* createMessageWindowNenwa(sead::Heap* heap); // 00681308
MainSystemItemTutorial* createMainSystemItemTutorial(sead::Heap* heap); // 0068138C
ShopTutorial* createShopTutorial(sead::Heap* heap); // 006813EC
MessageWindowBoard* createMessageWindowBoard(sead::Heap* heap); // 0068144C
RentalShopTutorial* createRentalShopTutorial(sead::Heap* heap); // 006814AC
StoryDemo* createStoryDemo(sead::Heap* heap); // 0068150C

extern sead::HeapMgr* sHeapMgr;
