#include "Gfx/DynamicMeshDrawable.hpp"

#include "Collision/ClipTriangle.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool DynamicMeshDrawable::draw(s32 pass, CommandWriter* writer)
{
    u32* sizeAddress;
    bool v = isDrawnIn(pass);
    if (v) {
        s32 triangleNum = mOwner->mMesh->mTriangleNum;
        if (triangleNum * 3 != 0) {
            applyMaterial(writer, true);
            u32* current = writer->mCurrent;
            sead::Matrix34f* viewMatrix = &mOwner->mMeshMatrix;
            *current = mShader->mUniversal.mStart | (s32)0x80000000;
            current[1] = 0xF02C0;
            writeMatrixUniform(&current[2], viewMatrix, 0xBF02C1);
            writer->mCurrent = &current[16];
            DynamicMeshModel* owner = mOwner;
            s32 bufferIndex = owner->mCurrentBuffer;
            DynamicMeshBuffer* buffer = &owner->mBuffers[safeIndex(bufferIndex, 2)];
            s32 drawnTriangleNum = owner->mMesh->mTriangleNum;
            *buffer->mVertexNum = drawnTriangleNum * 3;
            *buffer->mBoolUniforms = *owner->mBoolUniforms;
            u32* commands = buffer->mCommands;
            s32 commandSize = buffer->mCommandNum << 2;
            if (commands) {
                u32* current2 = writer->mCurrent;
                u32* paddedEnd = padCommands(current2, ((s32)((u8*)current2 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                writer->mCurrent = paddedEnd;
                u32* callEnd = writeCommandCall(paddedEnd, &sizeAddress, commands, commandSize);
                u32* blockSizeAddress = writer->mBlockSizeAddress;
                writer->mCurrent = callEnd;
                if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)callEnd + -(s32)writer->mBlockStart) >> 3;
                u32* blockStart = writer->mCurrent;
                s32 nextSizeAddress = (s32)sizeAddress;
                s32 firstBlockSize = writer->mFirstBlockSize;
                writer->mBlockStart = blockStart;
                writer->mBlockSizeAddress = (u32*)nextSizeAddress;
                if (firstBlockSize == 0) writer->mFirstBlockSize = (s32)((u8*)blockStart + -(s32)writer->mStart) & ~3;
            }
            return true;
        }
    }
    return false;
}
