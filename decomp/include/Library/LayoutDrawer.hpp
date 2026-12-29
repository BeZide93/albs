#pragma once

#include "Library/FontStringDrawer.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/TexEnvKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class GameLayout;
namespace nw { namespace font { class RectDrawer; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class Picture; } }
namespace nw { namespace lyt { class TexCoordQuad; } }
namespace nw { namespace lyt { class TextBox; } }
namespace nw { namespace lyt { class Window; } }
namespace nw { namespace lyt { class WindowFrameSize; } }
namespace sead { class Color4u8; }

// Writes the drawing commands of panes.
// 0x694 bytes, as far as is known
class nw::lyt::Drawer : public nw::font::StringDrawer
{
public:
    Drawer(); // 00403FCC
    virtual nngx::Command* drawBegin(nngx::Command* command, nw::lyt::DrawInfo* drawInfo, s32 flags); // 00403F7C v20
    virtual nngx::Command* drawLayout(nngx::Command* command, GameLayout* layout, nw::lyt::DrawInfo* drawInfo); // 00403E34 v24
    virtual nngx::Command* drawTextBox(nngx::Command* command, nw::lyt::TextBox* textBox, nw::lyt::DrawInfo* drawInfo); // 00400C80 v28
    virtual nngx::Command* drawPicture(nngx::Command* command, nw::lyt::Picture* picture, nw::lyt::DrawInfo* drawInfo); // 00400AB4 v2C
    virtual nngx::Command* drawWindow(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo); // 00400748 v30
    nngx::Command* drawPane(nngx::Command* command, nw::lyt::Pane* pane, nw::lyt::DrawInfo* drawInfo); // 00403DDC
    void initialize(nw::font::RectDrawer* rectDrawer); // 00400A64
    nngx::Command* drawEnd(nngx::Command* command, nw::lyt::DrawInfo* drawInfo, s32 flags); // 00403F18
    nngx::Command* flushRectsIfAny(nngx::Command* command); // 004010C8
    nngx::Command* flushRects(nngx::Command* command); // 00401D90
    nngx::Command* setUpTexEnv(nngx::Command* command, nw::lyt::Material* material); // 00401160
    void setRectFlags(s32 flags); // 00401434
    void setVtxColors(sead::Color4u8* colors, u8 alpha); // 00401498
    nngx::Command* setUpBlend(nngx::Command* command, nw::lyt::Material* material); // 004016FC
    nngx::Command* writeBlendMode(nngx::Command* command, nw::lyt::Material* material); // 00401A98
    nngx::Command* setUpTextures(nngx::Command* command, nw::lyt::Material* material); // 004018A8
    nngx::Command* setUpTexCoords(nngx::Command* command, nw::lyt::DrawInfo* drawInfo, nw::lyt::Pane* pane, nw::lyt::Material* material, nw::lyt::TexCoordQuad* texCoords); // 00401C98
    nngx::Command* resetTextures(nngx::Command* command, bool clearsCache); // 00401E14
    nngx::Command* setUpTexEnvTwoTextures(nngx::Command* command, nw::lyt::Material* material); // 00401E44
    nngx::Command* setUpTexEnvThreeTextures(nngx::Command* command, nw::lyt::Material* material); // 00402110
    nngx::Command* reserveRects(nngx::Command* command, s32 rectNum, s32 sharedUniformNum, s32 rectUniformNum, bool resetsShared); // 004030E4
    nngx::Command* setTexEnvColors(nngx::Command* command, u32 white, u32 black, bool isForced); // 004032F0
    void calculateTexCoords(nw::lyt::DrawInfo* drawInfo, nw::lyt::Pane* pane, nw::lyt::Material* material, nw::lyt::TexCoordQuad* texCoords); // 00568BD8
    void setModelViewMtx(sead::Matrix34f* mtx); // 00403EA0
    nngx::Command* drawFrameOneTexture(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize); // 00402470
    nngx::Command* drawFrameFourTextures(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize); // 0040279C
    nngx::Command* drawFrameEightTextures(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize); // 00402B98
    nngx::Command* drawWindowContent(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize); // 00402F68
    nngx::Command* drawAroundWindow(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition); // 00403154
    nngx::Command* setUpFrameTextures(nngx::Command* command, nw::lyt::Material* material); // 00403360
    nngx::Command* setUpFrameTexCoords(nngx::Command* command, nw::lyt::DrawInfo* drawInfo, nw::lyt::Window* window, nw::lyt::Material* material); // 00403444
    nngx::Command* drawHorizontalWindow(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition); // 00403534
    nngx::Command* drawHorizontalFrameOneTexture(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize); // 00403694
    nngx::Command* drawHorizontalFrameTwoTextures(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize); // 00403848
    nngx::Command* drawFilledFrameOneTexture(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize); // 00403A38
    nngx::Command* drawFilledFrameTwoTextures(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize); // 00403BEC
    void setRect(sead::Vector2f* size, sead::Vector2f* position); // 00403F40
    virtual nngx::Command* drawEnd(nngx::Command* command, s32 flags); // 0041FFA0
    virtual nngx::Command* drawBegin(nngx::Command* command, s32 flags); // 00420028

    u8 unk61C[0x8];
    s32 mTexCoordNum; // 624
    bool mIsDefaultBlend; // 628
    bool mIsAlphaTestOff; // 629
    TexEnvKind mTexEnvKind; // 62A
    u8 unk62B[0x1];
    u32 mWhiteColor; // 62C
    u32 mBlackColor; // 630
    nngx::Command mTextureCommands[12]; // 634
};
