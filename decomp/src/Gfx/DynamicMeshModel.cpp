#include "Gfx/DynamicMeshBuffer.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Collision/ClipTriangle.hpp"
#include "Collision/DynamicMeshTexCoords.hpp"
#include "Collision/DynamicMeshTriangle.hpp"
#include "Effect/Emitter.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/DynamicMeshDrawable.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/ShaderType.hpp"
#include "Gfx/SymbolType.hpp"
#include "Gfx/Vector4f.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Library/Applet.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sDynamicMeshUniformsGuard;
extern sead::Vector4f sDynamicMeshUniforms[2];

ActorModel* DynamicMeshModel::initialize(ModelData* model, H3dMaterialStates* materials, H3dSkeletonState* skeleton, ModelCreateArg* arg)
{
    CommandReader reader;
    ActorModel::initialize(model, materials, skeleton, arg);
    setLightSet((u16)sLightMgr->getSlot3Index(), false, false);
    for (s32 i = 0; field<u16>(model->mModel, 0x38) > (u32)i; i++) {
        H3dMaterialParams* params = model->mModel->mMaterials[i].mParams;
        if (params->mPolygonOffset == 0.0f) params->mPolygonOffset = -3.0f;
        s32 v3 = i * 0x11;
        s32 materialState = (s32)((u8*)mMaterialStates->mStates + v3 * 20);
        if (field<s32>(materialState, 0x140) != 0) field<u16>(materialState, 0x0) |= 0x1000;
        if (field<s32>(materialState, 0x148) != 0) field<u16>(materialState, 0x0) |= 0x2000;
        if (field<s32>(materialState, 0x150) != 0) field<u16>(materialState, 0x0) |= 0x4000;
    }
    H3dSubMesh* subMeshes = model->mModel->mMeshes->mSubMeshes;
    reader.mStart = subMeshes->mCommands;
    reader.mNum = subMeshes->mCommandNum;
    reader.mCurrent = subMeshes->mCommands;
    reader.next();
    if (reader.mIsValid) {
        while (reader.mRegister != 0x2B0) {
            reader.next();
            if (!reader.mIsValid) goto L53;
        }
        mBoolUniforms = reader.mValue;
    }
L53:;
    mTextureSize = NULL;
    mTextureAddress = NULL;
    H3dTexture* textures = model->mModel->mMaterials->mTextures[0];
    reader.mStart = textures->mUnit0Commands;
    reader.mNum = textures->mUnit0CommandNum;
    reader.mCurrent = textures->mUnit0Commands;
    reader.next();
    while (reader.mIsValid) {
        if (reader.mRegister == 0x85) mTextureAddress = reader.mValue;
        if (reader.mRegister == 0x82) mTextureSize = reader.mValue;
        if (mTextureAddress && mTextureSize) break;
        reader.next();
    }
    return this;
}

Drawable* DynamicMeshModel::createDrawable(H3dMesh* mesh)
{
    DynamicMeshDrawable* drawable = new DynamicMeshDrawable(this, mesh);
    if (drawable == NULL) return NULL;
    drawable->mOwner = sead::DynamicCast<DynamicMeshModel>(drawable->mModel);
    return drawable;
}

void ActorModel::setTextureScaleU(f32 scale)
{
    for (s32 i = 0; (u32)mMaterialStates->mNum > (u32)i; i++) {
        s32 v = i * 0x11;
        s32 materialState = (s32)((u8*)mMaterialStates->mStates + v * 20);
        if (field<s32>(materialState, 0x140) != 0) {
            s32 scaleV0 = field<s32>(materialState, 0xF0);
            field<f32>(materialState, 0xEC) = scale;
            field<s32>(materialState, 0xF0) = scaleV0;
        }
        if (field<s32>(materialState, 0x148) != 0) {
            s32 scaleV1 = field<s32>(materialState, 0x108);
            field<f32>(materialState, 0x104) = scale;
            field<s32>(materialState, 0x108) = scaleV1;
        }
        if (field<s32>(materialState, 0x150) != 0) {
            s32 scaleV2 = field<s32>(materialState, 0x120);
            field<f32>(materialState, 0x11C) = scale;
            field<s32>(materialState, 0x120) = scaleV2;
        }
    }
}

void ActorModel::setTextureOffsetU(f32 offset)
{
    for (s32 i = 0; (u32)mMaterialStates->mNum > (u32)i; i++) {
        s32 v = i * 0x11;
        s32 materialState = (s32)((u8*)mMaterialStates->mStates + v * 20);
        if (field<s32>(materialState, 0x140) != 0) {
            s32 offsetV0 = field<s32>(materialState, 0xFC);
            field<f32>(materialState, 0xF8) = offset;
            field<s32>(materialState, 0xFC) = offsetV0;
        }
        if (field<s32>(materialState, 0x148) != 0) {
            s32 offsetV1 = field<s32>(materialState, 0x114);
            field<f32>(materialState, 0x110) = offset;
            field<s32>(materialState, 0x114) = offsetV1;
        }
        if (field<s32>(materialState, 0x150) != 0) {
            s32 offsetV2 = field<s32>(materialState, 0x12C);
            field<f32>(materialState, 0x128) = offset;
            field<s32>(materialState, 0x12C) = offsetV2;
        }
    }
}

DynamicMesh* DynamicMeshModel::swapBuffers()
{
    s32 r1;
    s32 currentBuffer = mCurrentBuffer;
    DynamicMeshBuffer* dynamicMeshBuffer = &mBuffers[0];
    DynamicMeshBuffer* dynamicMeshBuffer2 = &mBuffers[0];
    if ((u32)currentBuffer < 2) r1 = currentBuffer * 5;
    if ((u32)currentBuffer < 2) dynamicMeshBuffer = (DynamicMeshBuffer*)((u8*)dynamicMeshBuffer + r1 * 8);
    s32 triangleNumMax = dynamicMeshBuffer->mTriangleNumMax;
    DynamicMeshTriangle* triangles = dynamicMeshBuffer->mTriangles;
    if ((u32)(1 - currentBuffer) < 2) dynamicMeshBuffer2 = &dynamicMeshBuffer2[currentBuffer * -1 + 1];
    memcpy(dynamicMeshBuffer2->mTriangles, triangles, triangleNumMax * 0x24);
    s32 texCoordNumMax = dynamicMeshBuffer->mTexCoordNumMax;
    memcpy(dynamicMeshBuffer2->mTexCoords, dynamicMeshBuffer->mTexCoords, texCoordNumMax * 0x18);
    s32 normalNumMax = dynamicMeshBuffer->mNormalNumMax;
    memcpy(dynamicMeshBuffer2->mNormals, dynamicMeshBuffer->mNormals, normalNumMax * 0x24);
    DynamicMesh* mesh = mMesh;
    s32 nextBuffer = 1 - mCurrentBuffer;
    s32 triangleNum = mesh->mTriangleNum;
    mCurrentBuffer = nextBuffer;
    DynamicMeshBuffer* dynamicMeshBuffer3 = &mBuffers[safeIndex(nextBuffer, 2)];
    mesh->set(dynamicMeshBuffer3->mTriangles, dynamicMeshBuffer3->mNormals, dynamicMeshBuffer3->mTexCoords, 0x5A, triangleNum);
    return mMesh;
}

DynamicMesh* DynamicMeshBuffer::getMesh(DynamicMesh* outMesh, s32 triangleNum)
{
    outMesh->set(mTriangles, mNormals, mTexCoords, 0x5A, triangleNum);
    return outMesh;
}

enum { cTriangleNumMax = 90, cIndexNum = cTriangleNumMax * 3 };
enum { cAttribute_Position = 0, cAttribute_Normal = 1, cAttribute_TexCoord = 4 };
enum { cDataType_Vector2f = 7, cDataType_Vector3f = 11 };
enum { cRegister_VertexNum = 0x228, cRegister_BoolUniforms = 0x2B0 };

static inline void setAttribute(nn::gr::BindSymbol* symbol, u8 attribute)
{
    symbol->mStart = attribute;
    symbol->mEnd = attribute;
}

// The shader's vectors 6 to 8, and its switches.
static u32* writeUniforms(u32* command)
{
    *command++ = 0x80000006;
    *command++ = 0x804F02C0;
    for (s32 i = 0; i < 4; i++) *command++ = 0;

    if ((sDynamicMeshUniformsGuard & 1) == 0 && __cxa_guard_acquire(&sDynamicMeshUniformsGuard) != 0) {
        sDynamicMeshUniforms[0].x = 1.0f;
        sDynamicMeshUniforms[0].y = 1.0f;
        sDynamicMeshUniforms[0].z = 0.0f;
        sDynamicMeshUniforms[0].w = 0.0f;
        sDynamicMeshUniforms[1].x = 1.0f;
        sDynamicMeshUniforms[1].y = 0.0f;
        sDynamicMeshUniforms[1].z = 0.0f;
        sDynamicMeshUniforms[1].w = 0.0f;
    }
    *command++ = 0x80000007;
    *command++ = 0x000F02C0;
    *command++ = (u32&)sDynamicMeshUniforms[0].w;
    *command++ = 0x007F02C1;
    *command++ = (u32&)sDynamicMeshUniforms[0].z;
    *command++ = (u32&)sDynamicMeshUniforms[0].y;
    *command++ = (u32&)sDynamicMeshUniforms[0].x;
    *command++ = (u32&)sDynamicMeshUniforms[1].w;
    *command++ = (u32&)sDynamicMeshUniforms[1].z;
    *command++ = (u32&)sDynamicMeshUniforms[1].y;
    *command++ = (u32&)sDynamicMeshUniforms[1].x;
    *command++ = 0;

    *command++ = 0x7FFF0000;
    *command++ = 0x000F02B0;
    return command;
}

// Turns the vertices' attributes off again.
static u32* writeDisableCommands(u32* command, const nn::gr::Vertex& vertex)
{
    for (s32 i = 0; i < 12; i++) {
        *command++ = 0;
        if (vertex.mInterleaveInfos[i].mAddress == 0) {
            *command++ = 0x000F0205 + i * 3;
        } else {
            *command++ = 0x802F0203 + i * 3;
            *command++ = 0;
            *command++ = 0;
        }
        if (vertex.mConstAttributes[i].mDimension != 0) {
            *command++ = i;
            *command++ = 0x803F0232;
            for (s32 j = 0; j < 4; j++) *command++ = 0;
        }
    }
    return command;
}

DynamicMeshModel::DynamicMeshModel()
    : mMesh(new DynamicMesh()),
      mCurrentBuffer(0),
      mIndexNum(0),
      mIndices(NULL)
{
    sead::Heap* const cUnchanged = (sead::Heap*)1;

    mMeshMatrix = sIdentityMatrix;
    mFlags |= 0x90000;

    sead::Heap* heap = sGameResourceMgr->mCurrentHeap;
    sead::Heap* previousHeap = heap != NULL ? sHeapMgr->setCurrentHeap(heap) : cUnchanged;

    u16* indices = new (heap, 16) u16[cIndexNum];
    if (indices != NULL) {
        mIndices = indices;
        mIndexNum = cIndexNum;
    }
    for (s32 i = 0; i < cIndexNum; i++) mIndices[i < mIndexNum ? i : 0] = i;
    mIndexStream.mCount = 0;
    mIndexStream.mIsByte = false;
    mIndexStream.mAddress = nngxGetPhysicalAddr(mIndices);

    for (s32 i = 0; i < 2; i++) {
        DynamicMeshBuffer* buffer = &mBuffers[i];
        DynamicMeshTriangle* triangles = new (heap, 16) DynamicMeshTriangle[cTriangleNumMax];
        if (triangles != NULL) {
            buffer->mTriangles = triangles;
            buffer->mTriangleNumMax = cTriangleNumMax;
        }
        DynamicMeshTriangle* normals = new (heap, 16) DynamicMeshTriangle[cTriangleNumMax];
        if (normals != NULL) {
            buffer->mNormals = normals;
            buffer->mNormalNumMax = cTriangleNumMax;
        }
        DynamicMeshTexCoords* texCoords = new (heap, 16) DynamicMeshTexCoords[cTriangleNumMax];
        if (texCoords != NULL) {
            buffer->mTexCoords = texCoords;
            buffer->mTexCoordNumMax = cTriangleNumMax;
        }

        nn::gr::BindSymbol symbol(cShaderType_Vertex, cSymbolType_Input);
        nn::gr::Vertex vertex;
        setAttribute(&symbol, cAttribute_Position);
        vertex.enableAttribute(symbol, nngxGetPhysicalAddr(buffer->mTriangles), cDataType_Vector3f);
        setAttribute(&symbol, cAttribute_TexCoord);
        vertex.enableAttribute(symbol, nngxGetPhysicalAddr(buffer->mTexCoords), cDataType_Vector2f);
        setAttribute(&symbol, cAttribute_Normal);
        vertex.enableAttribute(symbol, nngxGetPhysicalAddr(buffer->mNormals), cDataType_Vector3f);
        if (vertex.mCommandSize == 0) vertex.mCommandSize = vertex.makeFullCommand(vertex.mCommand) - vertex.mCommand;

        // Put together here first; its size is known only afterwards.
        u32 commands[512];
        memcpy(commands, vertex.mCommand, vertex.mCommandSize * sizeof(u32));
        u32* command = writeUniforms(&commands[vertex.mCommandSize]);
        command = vertex.makeDrawCommand(command, mIndexStream);
        command = writeDisableCommands(command, vertex);
        while ((command - commands + 2) % 4 != 0) *command++ = 0;
        buffer->mCommandNum = writeCommandJump(command, true) - commands;
        buffer->mCommands = (u32*)new (heap, 16) u8[buffer->mCommandNum * sizeof(u32)];
        memcpy(buffer->mCommands, commands, buffer->mCommandNum * sizeof(u32));

        // The words that change with each frame.
        CommandReader reader;
        reader.mStart = buffer->mCommands;
        reader.mNum = buffer->mCommandNum;
        reader.mCurrent = buffer->mCommands;
        for (reader.next(); reader.mIsValid; reader.next()) {
            if (reader.mRegister == cRegister_BoolUniforms) buffer->mBoolUniforms = reader.mValue;
            if (reader.mRegister == cRegister_VertexNum) {
                buffer->mVertexNum = reader.mValue;
                break;
            }
        }
    }

    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    mMesh->set(mBuffers[0].mTriangles, mBuffers[0].mNormals, mBuffers[0].mTexCoords, cTriangleNumMax, 0);
}

void CommandReader::next()
{
    u32* current = mCurrent;
    u32* start = mStart;
    u32* end = &start[mNum];
    if (current == end) {
        mIsValid = false;
    } else {
        mIsValid = true;
        mValue = current;
        mCurrent = &current[2];
        u32 current2 = current[1];
        mRegister = current2;
        mByteMask = current2 << 0xC >> 0x1C;
        s32 isConsecutive = current2 >> 0x1F;
        s32 extraNum = current2 << 4 >> 0x18;
        if (isConsecutive != 0) isConsecutive = 1;
        mExtraNum = extraNum;
        mIsConsecutive = isConsecutive;
        u32* nextCommand = &current[extraNum + 2];
        mCurrent = nextCommand;
        if (nextCommand >= end) nextCommand = end;
        mExtraValues = extraNum == 0 ? NULL : &current[2];
        mCurrent = nextCommand;
        if (nextCommand != end) {
            s32 v3 = (s32)((u8*)nextCommand + -(s32)start) * 0x20000000;
            if ((s32)((u32)v3 >> 0x1F) != 0) mCurrent = &nextCommand[1];
        }
    }
}

void DynamicMesh::set(DynamicMeshTriangle* triangles, DynamicMeshTriangle* normals, DynamicMeshTexCoords* texCoords, s32 numMax, s32 num)
{
    if (numMax > 0 && triangles) {
        mTriangles = triangles;
        mTriangleNum = 0;
        mTriangleNumMax = numMax;
    }
    if (numMax > 0 && normals) {
        mNormals = normals;
        mNormalNum = 0;
        mNormalNumMax = numMax;
    }
    if (numMax > 0 && texCoords) {
        mTexCoords = texCoords;
        mTexCoordNum = 0;
        mTexCoordNumMax = numMax;
    }
    if ((u32)mTriangleNumMax >= (u32)num) mTriangleNum = num;
    if ((u32)mNormalNumMax >= (u32)num) mNormalNum = num;
    if ((u32)mTexCoordNumMax >= (u32)num) mTexCoordNum = num;
}

void ActorModel::setLightSet(s32 index, bool isForAllMaterials, bool isForced)
{
    s32 lightSetIndex;
    if (mLightSetIndex == index && !isForced) return;
    if ((unk160 & 0x40000000) == 0) {
        s32 i = 0;
        if (mMaterialStates->mNum != 0) {
            do {
                s32 v = i * 0x11;
                s32 materialState = (s32)((u8*)mMaterialStates->mStates + v * 20);
                if (isForAllMaterials) {
                    lightSetIndex = 0;
                } else {
                    lightSetIndex = mModelData->mModel->mMaterials[i].mParams->mLightSetIndex;
                }
                i++;
                field<u16>(materialState, 0x20) = lightSetIndex + index;
                field<u16>(materialState, 0x0) |= 0x100;
            } while ((u32)mMaterialStates->mNum > (u32)i);
        }
    } else {
        ModelData* modelData = mModelData;
        s32 freeSlot = 0;
        s32 v4 = freeSlot;
        for (;;) {
            s32 slot = (s32)((u8*)modelData + v4 * 12 + 0xC);
            s32 slotLightSet = field<s32>(slot, 0x8);
            if (slotLightSet == index) break;
            if (slotLightSet < 0) {
                field<u8>(modelData, 0x100) = v4;
                freeSlot = slot;
            }
            v4++;
            if (v4 >= 2) {
                if (freeSlot == 0) {
                    s32 otherSlot = (u8)(1 - field<u8>(modelData, 0x100));
                    field<u8>(modelData, 0x100) = otherSlot;
                    s32 v8 = (s32)((u8*)modelData + otherSlot * 12);
                    freeSlot = v8 + 0xC;
                    if (v8 + 0xC == 0) break;
                }
                field<s32>(freeSlot, 0x8) = index;
                s32 j = 0;
                if (field<s32>(freeSlot, 0x4) == 0) break;
                for (;;) {
                    s32 v9 = j * 0x11;
                    s32 baseIndex = !isForAllMaterials ? modelData->mModel->mMaterials[j].mParams->mLightSetIndex : 0;
                    j++;
                    field<u16>(field<s32>(freeSlot, 0x0), v9 * 20 + 0x20) = baseIndex + index;
                    if ((u32)field<s32>(freeSlot, 0x4) <= (u32)j) goto L3B;
                }
            }
        }
    L3B:;
        ModelData* modelData2 = mModelData;
        for (s32 k = 0; k < 2; k++) {
            if (field<s32>(modelData2, k * 12 + 0x14) == index) {
                modelData2->mCurrentMaterialStates = (H3dMaterialStates*)((u8*)modelData2 + k * 12 + 0xC);
                break;
            }
        }
        mMaterialStates = mModelData->mCurrentMaterialStates;
    }
    mLightSetIndex = index;
}

DynamicMeshModel::~DynamicMeshModel()
{

}
