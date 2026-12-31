#pragma once

#include "Gfx/ModelTexture.hpp"
#include "Types.hpp"

class CommandWriter;

// The world behind the cracks, drawn for one eye before the frame and then copied into the top screen as the background. Really a ModelTexture.
// 0x190 bytes, as far as is known
class UraTexture : public ModelTexture
{
public:
    UraTexture() : ModelTexture(), mIsLeftEye(true), mIsEnabled(false), mIsDrawRequested(false) {}
    ~UraTexture(); // 003C1EA0
    virtual void clear(bool isByCpu); // 003C1C08 v10
    virtual void draw(CommandWriter* writer); // 003C1D1C v14
    void copyToFrameBuffer(); // 003C1C74

    bool mIsLeftEye; // 18C
    bool mIsEnabled; // 18D
    bool mIsDrawRequested; // 18E
    u8 unk18F[0x1];
};
