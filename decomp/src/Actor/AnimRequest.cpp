#include "Actor/AnimRequestTrack.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

AnimRequest::AnimRequest(s32 anim, s32 blendFrames, bool keepsPrevMoving)
{
    mTrackNumMax = 3;
    mTrackNum = 0;
    mTracks = NULL;
    if (mTrackBuffer) mTracks = &mTrackBuffer[0];
    mBlendFrames = blendFrames;
    mKeepsPrevMoving = keepsPrevMoving;
    s32 trackNum = mTrackNum;
    if (trackNum < mTrackNumMax) {
        AnimRequestTrack* tracks = mTracks;
        s32 v = trackNum * 3;
        mTrackNum = trackNum + 1;
        field<s32>(tracks, v * 8) = anim;
        s32 track = (s32)((u8*)tracks + v * 8);
        field<f32>(track, 0x4) = 0.0f;
        field<f32>(track, 0x8) = 1.0f;
        field<f32>(track, 0xC) = -1.0f;
        field<f32>(track, 0x10) = 1.0f;
        field<s8>(track, 0x14) = -1;
    }
}

DynamicMeshBuffer::DynamicMeshBuffer()
{
    mTriangleNumMax = 0;
    mTriangles = NULL;
    mTexCoordNumMax = 0;
    mTexCoords = NULL;
    mNormalNumMax = 0;
    mNormals = NULL;
    mCommands = NULL;
    mCommandNum = 0;
}
