#pragma once

#include "Hud/NumberCounter.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutWindow;
namespace nw { namespace lyt { class Pane; } }

// 0x64 bytes, as far as is known
class LiverNumberCounter : public NumberCounter
{
public:
    LiverNumberCounter() : NumberCounter(2, 99, 5, 60), mPane(NULL) { extern sead::SafeString sLiverCounterSEName; setSounds(sLiverCounterSEName); }
    virtual s32 isHeld(); // 005702BC v10
    virtual void playEndSE(s32 soundId); // 005399F0 v14
    virtual sead::SafeString* getOwnPaneName() = 0; // v1C
    void playEndSEAtPane(s32 soundId, nw::lyt::Pane* pane); // 005399F8
    void initializeWithPane(AnimLayout* layout, LayoutWindow* window); // 00428B0C
    void place(s32 isAtOwnPlace); // 00428B84
    void hide(); // 00428B64
    void show(); // 00428BEC

    nw::lyt::Pane* mPane; // 54
    sead::Vector3f mPosition; // 58
};
