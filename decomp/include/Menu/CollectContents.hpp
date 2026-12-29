#pragma once

#include "Layout/WidgetGroup.hpp"
#include "Menu/CollectContentsLoadDelegate.hpp"
#include "Menu/CollectLoadState.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class BackgroundThread;
class CollectContents;
class CollectIcon;
struct S_00556B70;
struct S_0058D768;
struct S_C_006F252C_134;
struct S_C_006F252C_134_0;
namespace sead { class Heap; }

// 0x18 bytes, as far as is known
struct S_00556B70
{
    u8 unk0[0x18];
};

// 0x8 bytes, as far as is known
struct S_C_006F252C_134_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x110 bytes, as far as is known
struct S_C_006F252C_134
{
    S_C_006F252C_134_0* unk0; // 0
    u8 unk4[0x108];
    u8 unk10C; // 10C
    u8 unk10D[0x3];
};

// 0xf bytes, as far as is known
struct S_0058D768
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// The collection of the lower screen: 26 things, from the sword to the paintings of the sages, that tell about themselves when touched.
// 0x150 bytes, as far as is known
class CollectContents : public WidgetGroup
{
public:
    CollectContents() : WidgetGroup(), mSelected(-1), mLoadThread(NULL), mHeap(NULL) {}
    SEAD_RTTI_OVERRIDE(CollectContents, WidgetGroup);
    virtual void update(); // 00463B68 v0C
    virtual void startIn(); // 0046308C v14
    virtual void updateWait(); // 00462E04 v28
    virtual void startOut(); // 00463920 v2C
    virtual void onHidden(); // 00463B98 v34
    void createLayout(); // 004639BC
    void startLoad(); // 00463C68
    void load(); // 00463B34

    CollectIcon* mIcons[26]; // C8
    s32 mSelected; // 130
    BackgroundThread* mLoadThread; // 134
    CollectContentsLoadDelegate mLoadDelegate; // 138
    sead::Heap* mHeap; // 148
    CollectLoadState mLoadState; // 14C
};

extern sead::SafeString sCollectContentsLayoutName;
extern sead::SafeString sCollectRupeePaneName;
extern sead::SafeString sCollectKinstaPaneName;
extern sead::SafeString sCollectKimoBluePaneName;
extern sead::SafeString sCollectKimoYellowPaneName;
extern sead::SafeString sCollectKimoPurplePaneName;
extern sead::SafeString sCollectKousekiPaneName;
