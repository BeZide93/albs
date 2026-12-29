#pragma once

#include "Save/SaveRequest.hpp"
#include "System/BackgroundThread.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class SaveFile;
namespace sead { class Heap; }

// Does one request at a time and then goes back to sleep. Every request ends with a commit of the save data.
// 0xb4 bytes
class SaveThread : public BackgroundThread
{
public:
    SaveThread(sead::Heap* heap); // 0025D488
    ~SaveThread(); // 0025D6E0
    virtual void execute(); // 0025C280 v48
    void saveCommon(); // 0025C32C
    s32 mount(); // 0025C4BC
    void save(); // 0025C5FC
    void commit(bool isLoad); // 0025C92C
    void load(); // 0025C9CC
    void createFiles(); // 0025CF08
    bool requestFormat(); // 0025D3D8
    bool requestMount(); // 0025D328
    bool requestLoad(); // 0025D430
    bool requestSave(); // 0025D380
    bool requestSaveCommon(); // 0025C464
    void createFile(const sead::SafeString& path, SaveFile* file); // 006522F4

    SaveRequest mRequest; // B0
};
