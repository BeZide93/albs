#pragma once

#include "Layout/WidgetTypes.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutTextSearcher;
class LayoutWidget;
struct S_00576874;
class SoundHandle;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }

// 0xf bytes, as far as is known
struct S_00576874
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// A widget that shows a layout.
// 0x20 bytes
class LayoutWidget : public Widget
{
public:
    SEAD_RTTI_OVERRIDE(LayoutWidget, Widget);
    LayoutWidget(); // 00232540
    virtual void updateLayout(); // 00232384 v08
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 0023248C v10
    virtual void startIn(); // 00232478 v14
    virtual void startWait(); // 00232468 v24
    virtual void onHidden(); // 0023251C v34
    virtual void init(const sead::SafeString& name, LayoutTextSearcher* textSearcher); // 0016739C v38
    void requestOut(); // 0012C718
    s32 playSE(const sead::SafeString& name, SoundHandle* handle); // 00533078
    bool playOwnSE(const sead::SafeString& name, SoundHandle* handle, s32 playsPlainSound); // 00532F70
    void holdSE(s32 soundId, SoundHandle* handle); // 00533060
    void playSE(s32 soundId, SoundHandle* handle); // 00533090
    bool holdSE(const sead::SafeString& name, SoundHandle* handle); // 00533048

    AnimLayout* mLayout; // 1C
};

s32 func_00576874(S_00576874* a0); // 00576874
