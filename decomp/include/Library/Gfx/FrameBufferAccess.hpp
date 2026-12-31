#pragma once


namespace nn { namespace gr { class FrameBufferAccess; } }
namespace nn { namespace gr { class RenderState; } }

// 0x4 bytes, as far as is known
class nn::gr::FrameBufferAccess
{
public:
    nn::gr::RenderState* mParent; // 0
};
