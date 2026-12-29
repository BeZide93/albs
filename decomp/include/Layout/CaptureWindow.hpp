#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Types.hpp"

class WorldCapture;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }

// Shows the last picture of the world behind a menu, while the world itself is hidden.
// 0x90 bytes
class CaptureWindow : public LayoutWindow
{
public:
    CaptureWindow(); // 0026E134
    virtual void updateLayout(); // 0026DE94 v08
    virtual void update(); // 0026E08C v0C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 0026E088 v10
    virtual void startIn(); // 0026DF10 v14
    virtual bool isInDone(); // 0026DE98 v18
    virtual void startOut(); // 0026DFF4 v2C
    virtual bool isOutDone(); // 0026DF90 v30
    virtual void onHidden(); // 0026E108 v34
    void drawPicture(bool isLeftEye); // 0026DEB0
    void startFrame(); // 0026E034

    WorldCapture* mCapture; // 74
    u8 unk78[0x4];
    s32 mFrame; // 7C
    s32 mFrameNum; // 80
    f32 mFrameStep; // 84
    f32 mAlpha; // 88
    u8 mShownNum; // 8C
    u8 unk8D[0x1];
    bool mFreesCaptureHeap; // 8E
    u8 unk8F[0x1];
};
