#pragma once

#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class RenderViewport;
namespace sead { class Camera; }
namespace sead { class Color4f; }
namespace sead { class DirectTextureCtr; }
namespace sead { class Heap; }
namespace sead { class PrimitiveRenderer; }
namespace sead { class PrimitiveRendererCtr; }
namespace sead { class Projection; }
namespace sead { class QuadArg; }
namespace sead { class UVArg; }

// This is sead::PrimitiveRenderer's own table; its struct has that name already.
// 0x54 bytes, as far as is known
class sead::PrimitiveRenderer : public sead::IDisposer
{
public:
    PrimitiveRenderer() : sead::IDisposer(), mRenderer(NULL) {}
    ~PrimitiveRenderer(); // 004952D0
    sead::Matrix34f* setModelMatrix(sead::Matrix34f* matrix); // 00495028
    void setProjection(const sead::Projection& projection); // 00494F50
    void setCamera(const sead::Camera& camera); // 004952C0
    void begin(); // 00495090
    void end(); // 00495080
    void drawQuad(sead::QuadArg* arg); // 00495130
    void setViewport(RenderViewport* viewport); // 00580CDC
    static void createInstance(sead::Heap* heap); // 00494F60
    void prepare(sead::Heap* heap, const sead::SafeString& shaderPath); // 004950E8
    void drawTexturedQuad(sead::DirectTextureCtr* texture, sead::QuadArg* arg, sead::UVArg* uv); // 004951F0
    void drawSphere8x16(sead::Color4f* color0, sead::Color4f* color1); // 00494FFC

    u8 unk10[0x10];
    sead::PrimitiveRendererCtr* mRenderer; // 20
    sead::Matrix34f mModelMatrix; // 24
};
