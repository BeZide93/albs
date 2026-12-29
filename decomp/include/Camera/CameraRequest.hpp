#pragma once

#include "Types.hpp"

/// What something asks of the camera for as long as it exists; the camera goes back in mFrames frames.
class CameraRequest
{
public:
    CameraRequest() {}
    explicit CameraRequest(s32 frames);
    ~CameraRequest() { end(); }
    bool end();

    s32 mId;            // 0, 0 without one
    u16 unk4;           // 4
    u16 mFrames;        // 6
};
