#include "Menu/SharedWindowCreate.hpp"

#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Menu/CollectMenu.hpp"
#include "Menu/CollectTutorial.hpp"
#include "Menu/ItemSlideTutorial.hpp"
#include "Menu/KMapDark.hpp"
#include "Menu/KMapLight.hpp"
#include "Menu/MainSystemItemTutorial.hpp"
#include "Menu/MessageWindowBoard.hpp"
#include "Menu/MessageWindowRBoard.hpp"
#include "Menu/MessageWindowStone.hpp"
#include "Menu/RentalShopTutorial.hpp"
#include "Menu/SelectWarpPoint.hpp"
#include "Menu/ShopTutorial.hpp"
#include "Menu/StoryDemo.hpp"
#include "Menu/WarpChoices.hpp"
#include "Message/GetWindowBronze.hpp"
#include "Message/GetWindowGold.hpp"
#include "Message/GetWindowSilver.hpp"
#include "Message/MessageWindowHilda.hpp"
#include "Message/MessageWindowKenja.hpp"
#include "Message/MessageWindowMedium.hpp"
#include "Message/MessageWindowNenwa.hpp"
#include "Message/MessageWindowNormal.hpp"
#include "Message/MessageWindowObake.hpp"
#include "Message/MessageWindowShadowLink.hpp"
#include "Message/MessageWindowSystem.hpp"
#include "Message/MessageWindowYousei.hpp"
#include "Message/MessageWindowZelda.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F1148[];
extern u8 data_006F11F4[];
extern u8 data_006F1204[];
extern u8 data_006F12B0[];
extern u8 data_006F12C0[];
extern u8 data_006F136C[];
extern u8 data_006F1C24[];
extern u8 data_006F1CD0[];
extern u8 data_006F230C[];
extern u8 data_006F23B8[];
extern u8 data_006F29D8[];
extern u8 data_006F2A84[];
extern u8 data_006F2A94[];
extern u8 data_006F2B40[];
extern u8 data_006F2B50[];
extern u8 data_006F2BFC[];
extern u8 data_006F2F18[];
extern u8 data_006F2FC4[];
extern u8 data_006F387C[];
extern u8 data_006F3928[];

CollectMenu* createCollectMenu(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) CollectMenu();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (CollectMenu*)window;
}

CollectTutorial* createCollectTutorial(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) CollectTutorial();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (CollectTutorial*)window;
}

GetWindowBronze* createGetWindowBronze(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) GetWindowBronze(2);
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (GetWindowBronze*)window;
}

GetWindowGold* createGetWindowGold(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) GetWindowGold(0);
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (GetWindowGold*)window;
}

GetWindowSilver* createGetWindowSilver(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) GetWindowSilver(1);
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (GetWindowSilver*)window;
}

WarpChoices* createWarpChoices(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) WarpChoices();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (WarpChoices*)window;
}

MessageWindowRBoard* createMessageWindowRBoard(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MessageWindowRBoard(2);
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowRBoard*)window;
}

SelectWarpPoint* createSelectWarpPoint(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) SelectWarpPoint();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (SelectWarpPoint*)window;
}

KMapDark* createKMapDark(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) KMapDark();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (KMapDark*)window;
}

MessageWindowStone* createMessageWindowStone(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MessageWindowStone(1);
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowStone*)window;
}

MessageWindowKenja* createMessageWindowKenja(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MessageWindowKenja();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowKenja*)window;
}

KMapLight* createKMapLight(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) KMapLight();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (KMapLight*)window;
}

MessageWindowYousei* createMessageWindowYousei(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MessageWindowYousei();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowYousei*)window;
}

MessageWindowObake* createMessageWindowObake(sead::Heap* heap)
{
    void* window;
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* memory = operator new(0x154, heap, 4);
    if (!memory) {
        window = NULL;
    } else {
        new (memory) TalkWindow(6);
        window = memory;
        field<s32>(window, 0x0) = (s32)data_006F29D8;
        field<s32>(window, 0x38) = (s32)data_006F2A84;
        ((TalkWindow*)window)->TalkWindow::setNameByLabel("npc_name_hintghost");
    }
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowObake*)window;
}

MessageWindowHilda* createMessageWindowHilda(sead::Heap* heap)
{
    void* window;
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* memory = operator new(0x154, heap, 4);
    if (!memory) {
        window = NULL;
    } else {
        new (memory) TalkWindow(2);
        window = memory;
        field<s32>(window, 0x0) = (s32)data_006F2A94;
        field<s32>(window, 0x38) = (s32)data_006F2B40;
        ((TalkWindow*)window)->TalkWindow::setNameByLabel("npc_name_darkzelda");
    }
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowHilda*)window;
}

MessageWindowZelda* createMessageWindowZelda(sead::Heap* heap)
{
    void* window;
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* memory = operator new(0x154, heap, 4);
    if (!memory) {
        window = NULL;
    } else {
        new (memory) TalkWindow(1);
        window = memory;
        field<s32>(window, 0x0) = (s32)data_006F2B50;
        field<s32>(window, 0x38) = (s32)data_006F2BFC;
        ((TalkWindow*)window)->TalkWindow::setNameByLabel("npc_name_zelda");
    }
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowZelda*)window;
}

ItemSlideTutorial* createItemSlideTutorial(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) ItemSlideTutorial();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (ItemSlideTutorial*)window;
}

MessageWindowNormal* createMessageWindowNormal(sead::Heap* heap)
{
    void* window;
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* memory = operator new(0x154, heap, 4);
    if (!memory) {
        window = NULL;
    } else {
        new (memory) TalkWindow(0);
        window = memory;
        field<s32>(window, 0x0) = (s32)data_006F2F18;
        field<s32>(window, 0x38) = (s32)data_006F2FC4;
        ((TalkWindow*)window)->TalkWindow::hideName();
    }
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowNormal*)window;
}

MessageWindowShadowLink* createMessageWindowShadowLink(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MessageWindowShadowLink();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowShadowLink*)window;
}

MessageWindowSystem* createMessageWindowSystem(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MessageWindowSystem();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowSystem*)window;
}

MessageWindowMedium* createMessageWindowMedium(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MessageWindowMedium();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowMedium*)window;
}

MessageWindowNenwa* createMessageWindowNenwa(sead::Heap* heap)
{
    void* window;
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* memory = operator new(0x154, heap, 4);
    if (!memory) {
        window = NULL;
    } else {
        new (memory) TalkWindow(8);
        window = memory;
        field<s32>(window, 0x0) = (s32)data_006F387C;
        field<s32>(window, 0x38) = (s32)data_006F3928;
        ((TalkWindow*)window)->TalkWindow::hideName();
    }
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowNenwa*)window;
}

MainSystemItemTutorial* createMainSystemItemTutorial(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MainSystemItemTutorial();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MainSystemItemTutorial*)window;
}

ShopTutorial* createShopTutorial(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) ShopTutorial();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (ShopTutorial*)window;
}

MessageWindowBoard* createMessageWindowBoard(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) MessageWindowBoard(0);
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (MessageWindowBoard*)window;
}

RentalShopTutorial* createRentalShopTutorial(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) RentalShopTutorial();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (RentalShopTutorial*)window;
}

StoryDemo* createStoryDemo(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    void* window = new (heap, 4) StoryDemo();
    sead::Heap* restoredHeap = (sead::Heap*)previousHeap;
    if (previousHeap != 1) sHeapMgr->setCurrentHeap(restoredHeap);
    return (StoryDemo*)window;
}
