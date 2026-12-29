#pragma once

#include "Raw.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KclResource;
class KclResourceFactory;
class ModelLoadArg;
struct S_004A8BFC;
namespace sead { class FileDevice; }
namespace sead { class Heap; }

// 0x18 bytes, as far as is known
struct S_004A8BFC
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
};

// A GameLoadArg with the name of the model.
// 0x50 bytes, as far as is known
class ModelLoadArg : public GameLoadArg
{
public:
    ModelLoadArg() : mHeap(NULL), mModelDevice(NULL), mLoadsToVram(false) {}
    ModelLoadArg(const sead::SafeString& name); // 00504BC4

    sead::SafeString mName; // 3C
    sead::Heap* mHeap; // 44
    sead::FileDevice* mModelDevice; // 48
    bool mLoadsToVram; // 4C
    u8 unk4D[0x3];
};

KclResource* loadKclResourceByArg(ModelLoadArg* arg); // 004A8D80

extern KclResourceFactory* sKclResourceFactory;
