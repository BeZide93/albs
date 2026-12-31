#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class MessageWindowSystem;
namespace sead { class Heap; }

// The window with the messages about preparing and deleting the save data.
// 0x18 bytes, as far as is known
class FileFormatLayoutMgr
{
public:
    virtual void vf00(); // 002DFB34 v00
    static FileFormatLayoutMgr* createInstance(sead::Heap* heap); // 002DF790
    void createLayouts(); // 004B9930
    void clearChoice(); // 00440EF8
    void showSaveIcon(); // 002DF63C
    void hideSaveIcon(); // 002DF6D8
    void close(); // 002DF678
    void showPreparing(); // 002DFA3C
    void showPrepared(); // 002DFABC
    void openAsk(); // 002DF710
    void showAsk(); // 002DF94C
    void showConfirm(); // 002DF80C
    void showFormatting(); // 002DF9C4
    void showFormatted(); // 002DF884
    bool isSaveIconShown(); // 005473D0
    bool isMessageDone(); // 005473E0
    s32 getChoice(); // 005473F8

    sead::IDisposer mDisposer; // 4
    MessageWindowSystem* mWindow; // 14
};
