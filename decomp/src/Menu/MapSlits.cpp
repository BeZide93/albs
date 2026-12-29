#include "Menu/CtpkFile.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFixedPoint.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/ShaderType.hpp"
#include "Gfx/SymbolType.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/TextureType.hpp"
#include "Gfx/Vector4f.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/Crc32.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/Shader.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LongDivision.hpp"
#include "Library/NngxMoveCommandbufferPointer.hpp"
#include "Library/ThreadStart.hpp"
#include "Math/Angle.hpp"
#include "Math/Crc.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapSlitPosition.hpp"
#include "Menu/MapSlits.hpp"
#include "Raw.hpp"
#include "Resource/CtpkResource.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u32 sCrc32Table[256];

s32 findCtpkTexture(CtpkFile* file, const char* path)
{
    s32 args[3];
    if (file) {
        if (!path) return -1;
    } else if (!file) {
        return -1;
    }
    s32 stringLength = getStringLength(path);
    u32 hash = calcCrc32(path, stringLength);
    s32 hashTableOffset = file->mHashTableOffset;
    field<s32>(args, 0x8) = (s32)file;
    field<s32>(args, 0x0) = (s32)path;
    field<s32>(args, 0x4) = stringLength;
    s32 hashIndex = findCtpkHash((u8*)file + hashTableOffset, file->mTextureNum, 8, hash, args);
    if (hashIndex >= 0) return (s16)field<s32>(file, hashTableOffset + hashIndex * 8 + 0x4);
    return -1;
}

namespace {

enum { cTextureFormat_La4 = 9 };
enum { cDataType_Vector2f = 7, cDataType_Vector3f = 11 };

// Up to 29 slits, two triangles each.
struct MapSlitMesh {
    enum { cVertexNum = 174 };

    MapSlitMesh();

    sead::Vector3f mPositions[cVertexNum];
    sead::Vector2f mTexCoords[cVertexNum];
    u8 mIndices[cVertexNum];
    nn::gr::Vertex mVertex;
    nn::gr::IndexStream mIndexStream;
    s32 unk15E4;
};

MapSlitMesh::MapSlitMesh() : unk15E4(0)
{
    for (s32 i = 0; i < cVertexNum; i++) mIndices[i] = i;
    for (s32 i = 0; i < cVertexNum; i++) {
        s32 corner = i % 6;
        mTexCoords[i].x = corner == 0 || corner == 1 || corner == 3 ? 1.0f : 0.0f;
        mTexCoords[i].y = corner == 0 || corner == 3 || corner == 5 ? 1.0f : 0.0f;
    }
}

void setTexture(nn::gr::TextureUnit* unit, const void* data, s32 width, s32 height)
{
    unit->mType = cTextureType_2D;
    unit->mAddress = nngxGetPhysicalAddr((void*)data);
    unit->mWidth = width;
    unit->mHeight = height;
    unit->mFormat = cTextureFormat_La4;
}

void copyProjection(sead::OrthoProjection* to, sead::OrthoProjection* from)
{
    to->mIsDirty = from->mIsDirty;
    to->mIsDeviceDirty = from->mIsDeviceDirty;
    copyMatrix(&to->mMatrix, &from->mMatrix);
    copyMatrix(&to->mDeviceMatrix, &from->mDeviceMatrix);
    to->mDevicePosture = from->mDevicePosture;
    to->mDeviceZScale = from->mDeviceZScale;
    to->mDeviceZOffset = from->mDeviceZOffset;
    to->mNear = from->mNear;
    to->mFar = from->mFar;
    to->mTop = from->mTop;
    to->mBottom = from->mBottom;
    to->mLeft = from->mLeft;
    to->mRight = from->mRight;
}

void copyCamera(sead::LookAtCamera* to, sead::LookAtCamera* from)
{
    copyMatrix(&to->mMatrix, &from->mMatrix);
    to->mPosition = from->mPosition;
    to->mAt = from->mAt;
    to->mUp = from->mUp;
}

} // namespace

void MapSlits::initialize()
{
    GameLoadArg loadArg;
    loadArg.mPath = "Layout/Field.ctpk";
    CtpkFile* file = (CtpkFile*)sGameResourceMgr->load(&loadArg)->mRawData;

    s32 mipLevelNum = 0;
    s32 mipSizes = 0;
    s32 smallTexture = findCtpkTexture(file, "SlitS.tga");
    s32 largeTexture = findCtpkTexture(file, "SlitL.tga");
    setTexture(&mTextureUnits[0], getCtpkTextureData(&mipLevelNum, &mipSizes, file, smallTexture), 8, 8);
    setTexture(&mTextureUnits[1], getCtpkTextureData(&mipLevelNum, &mipSizes, file, largeTexture), 8, 16);

    nn::gr::BindSymbol positionSymbol(cShaderType_Vertex, cSymbolType_Input);
    nn::gr::BindSymbol texCoordSymbol(cShaderType_Vertex, cSymbolType_Input);
    nn::gr::Shader* shader = &sDefaultShaderMgr->mShaders[2];
    shader->searchBindSymbol(&positionSymbol, "Position");
    shader->searchBindSymbol(&mColorSymbol, "Color");
    shader->searchBindSymbol(&texCoordSymbol, "TexCoord0");

    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 2; j++) {
            MapSlitMesh* mesh = new MapSlitMesh();
            ((sead::PtrArray<MapSlitMesh>&)mMeshes[i]).pushBack(mesh);

            flushDataCache(mesh->mPositions, sizeof(mesh->mPositions));
            flushDataCache(mesh->mTexCoords, sizeof(mesh->mTexCoords));
            flushDataCache(mesh->mIndices, sizeof(mesh->mIndices));
            mesh->mVertex.enableAttribute(positionSymbol, nngxGetPhysicalAddr(mesh->mPositions), cDataType_Vector3f);
            mesh->mVertex.enableAttribute(texCoordSymbol, nngxGetPhysicalAddr(mesh->mTexCoords), cDataType_Vector2f);
            mesh->mVertex.enableAttribute(mColorSymbol, 4, (sead::Vector4f&)mColors[j]);
            mesh->mIndexStream.mAddress = nngxGetPhysicalAddr(mesh->mIndices);
            mesh->mIndexStream.mCount = 0;
            mesh->mIndexStream.mIsByte = true;
        }
    }

    mWorldMatrixSymbol = &sDefaultShaderMgr->mUserSymbol;

    sead::OrthoProjection projection(0.0f, 10.0f, 0.0f, 240.0f, 0.0f, 320.0f);
    copyProjection(&mProjection, &projection);

    sead::Vector3f position = {0.0f, 0.0f, -2.0f};
    sead::Vector3f at = {0.0f, 0.0f, 0.0f};
    sead::Vector3f up = {0.0f, 1.0f, 0.0f};
    sead::LookAtCamera camera(&position, &at, &up);
    camera.doUpdateMatrix(&camera.mMatrix);
    copyCamera(&mCamera, &camera);
}

void MapSlits::updateLayout()
{
    if (mSlitNum != 0) {
        f32 phase = mPhase + 0.003f;
        mPhase = phase;
        s32 angle = radToAngle(3.1415927f * phase);
        s32 i = 0;
        f32* redSin = &sSinCosTable[((u32)angle >> 0x18) * 4];
        f32 red = *redSin + redSin[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f);
        f32* greenSin = &sSinCosTable[((u32)(angle + 0x55555555) >> 0x18) * 4];
        f32* blueSin = &sSinCosTable[((u32)(angle + (s32)(s32)0xAAAAAAAA) >> 0x18) * 4];
        f32 green = *greenSin + greenSin[1] * ((f32)(u32)(angle + 0x55555555 & 0xFFFFFF) * 5.9604645e-8f);
        f32 smallAlpha = mSmallAlpha;
        f32 blue = *blueSin + blueSin[1] * ((f32)(u32)(angle + (s32)(s32)0xAAAAAAAA & 0xFFFFFF) * 5.9604645e-8f);
        mColors[0].r = red;
        mColors[0].g = green;
        mColors[0].b = blue;
        mColors[0].a = smallAlpha;
        f32 largeAlpha = 1.0f - mSmallAlpha;
        mColors[1].r = red;
        mColors[1].g = green;
        mColors[1].b = blue;
        mColors[1].a = largeAlpha;
        s32 bufferIndex = mBufferIndex;
        s32 meshes = (s32)((u8*)this + bufferIndex * 20);
        s32 mesh = field<s32>(meshes, 0x24);
        s32 meshEnd = mesh + (field<s32>(meshes, 0x1C) << 2);
        while (mesh != meshEnd) {
            ((nn::gr::Vertex*)(field<s32>(mesh, 0x0) + 0xE48))->enableAttribute(mColorSymbol, 4, *(sead::Vector4f*)&mColors[i]);
            mesh += 4;
            i++;
        }
    }
}

void MapSlits::clear()
{
    sead::ListNode* next2;
    sead::ListNode* next = mSlits.mNext;
    if (next != &mSlits) {
        do {
            next2 = next->mNext;
            next->erase();
            mSlitNum--;
            field<s32>(next, -0x4C) = (s32)mFreeSlits;
            mFreeSlits = (MapSlit*)((u8*)next + -0x4C);
            next = next2;
        } while (next2 != &mSlits);
    }
}

void MapSlits::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    s32 bufferAddress;
    u32* writer[5];
    s32 b20;
    s32 b1c[2];
    s32 slitNum = mSlitNum;
    if (slitNum != 0) {
        slitNum = mFlags;
        if ((slitNum & 2) != 0) {
            setCurrentCommand(drawer->drawEnd(getCurrentCommand(), drawInfo, 0));
            u32* firstPart = drawer->mFirstPart;
            b20 = 0;
            if (!firstPart) {
                nngxFlush3DCommandNoCacheFlush();
            } else {
                nngxFlush3DCommandPartially((s32)((u8*)firstPart + -(s32)sLayoutMgr->mCommandStart));
                nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b20);
                endCommandPart(drawer, (u32*)b20);
                nngxFlush3DCommandNoCacheFlush();
            }
            nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
            beginCommands((u32**)writer, (u32*)bufferAddress);
            writeCommands((u32**)writer);
            s32 size = (s32)((u8*)writer[0] + -(s32)writer[1]) & ~3;
            if (size != 0) {
                nngxMoveCommandbufferPointer(size);
                s32 writer2 = (s32)writer[4];
                if (writer2 != 0) nngxFlush3DCommandPartially(writer2);
                nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)b1c);
                restartCommands((u32**)writer, (u32*)field<s32>(b1c, 0x0));
            }
            nngxFlush3DCommandNoCacheFlush();
            nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &bufferAddress);
            sLayoutMgr->mCommandStart = (u32*)bufferAddress;
            setCurrentCommand(drawer->drawBegin(getCurrentCommand(), drawInfo, 0));
            slitNum = (s32)writer;
        }
    }
}

void MapSlits::update()
{

}

// What the engine's own constructor without arguments makes: a camera on the z axis that looks at the origin.
static sead::LookAtCamera makeDefaultCamera()
{
    sead::LookAtCamera camera;
    nn::math::MTX34Copy(&camera.mMatrix, &sIdentityMatrix);
    camera.mPosition.x = 0.0f;
    camera.mPosition.y = 0.0f;
    camera.mPosition.z = 10.0f;
    camera.mAt.x = 0.0f;
    camera.mAt.y = 0.0f;
    camera.mAt.z = 0.0f;
    camera.mUp.x = 0.0f;
    camera.mUp.y = 1.0f;
    camera.mUp.z = 0.0f;
    return camera;
}

static void setWhite(sead::Color4f* color)
{
    color->r = 1.0f;
    color->g = 1.0f;
    color->b = 1.0f;
    color->a = 1.0f;
}

MapSlits::MapSlits()
    : mSlitNum(0),
      mFreeSlits((MapSlit*)mSlitBuffer),
      mSlitBufferStart((MapSlit*)mSlitBuffer),
      mSlitMax(116),
      mWorldMatrixSymbol(NULL),
      mCamera(makeDefaultCamera()),
      mPhase(0.0f),
      mSmallAlpha(1.0f),
      mBufferIndex(0)
{
    mSlits.mPrev = &mSlits;
    mSlits.mNext = &mSlits;
    for (s32 i = 0; i < 115; i++) *(MapSlit**)&mSlitBufferStart[i] = &mSlitBufferStart[i + 1];
    *(MapSlit**)&mSlitBufferStart[115] = NULL;

    mColorSymbol.mSymbolType = cSymbolType_Input;
    mCombiner.mUnits[0].setModulate();
    mRenderState.mIsBlendEnabled = true;
    mRenderState.mCullingTest.mIsEnabled = false;
    mRenderState.mAlphaTest.mIsEnabled = false;
    mRenderState.mDepthTest.mIsEnabled = false;
    mRenderState.mDepthTest.mIsWriting = false;
    mRenderState.mWBuffer.mIsPolygonOffsetEnabled = false;
    mRenderState.mWBuffer.mScale = 0.0f;
    setWhite(&mColors[0]);
    setWhite(&mColors[1]);
    mPriority = 25;
    initialize();
}

// Tells the call that leads to this part of the commands how long it is.
void endCommandPart(nw::lyt::Drawer* drawer, u32* commands)
{
    u32* partSizeWord = drawer->mPartSizeWord;
    if (partSizeWord) {
        *partSizeWord = (s32)((u8*)commands + -(s32)drawer->mCurrentPart) >> 3;
        drawer->mPartSizeWord = NULL;
    }
}

void MapSlits::writeCommands(u32** writer)
{
    u32* b2028;
    u32* b1028;
    u32* b28;
    u32* p17;
    DefaultShaderMgr* sDefaultShaderMgr2 = sDefaultShaderMgr;
    u32* stateCommands = sDefaultShaderMgr2->mStateCommands;
    s32 v = sDefaultShaderMgr2->mStateCommandNum << 2;
    if (stateCommands) {
        u32* writer2 = *writer;
        u32* p = padCommands(writer2, ((s32)((u8*)writer2 + -(s32)writer[2]) & ~3) + 0x18);
        *writer = p;
        u32* p2 = writeCommandCall(p, &b28, stateCommands, v);
        u32* writer3 = writer[3];
        *writer = p2;
        if (writer3) *writer3 = (u32)(s32)((u8*)p2 + -(s32)writer[2]) >> 3;
        s32 v4 = (s32)b28;
        u32* p3 = writer[4];
        writer[2] = *writer;
        writer[3] = (u32*)v4;
        if (!p3) writer[4] = (u32*)((s32)((u8*)*writer + -(s32)writer[1]) & ~3);
    }
    u32* commands = sDefaultShaderMgr2->mProgramCommands[2].mCommands;
    s32 v5 = sDefaultShaderMgr2->mProgramCommands[2].mCommandNum << 2;
    if (commands) {
        u32* writer4 = *writer;
        u32* p4 = padCommands(writer4, ((s32)((u8*)writer4 + -(s32)writer[2]) & ~3) + 0x18);
        *writer = p4;
        u32* p5 = writeCommandCall(p4, &b1028, commands, v5);
        u32* writer5 = writer[3];
        *writer = p5;
        if (writer5) *writer5 = (u32)(s32)((u8*)p5 + -(s32)writer[2]) >> 3;
        s32 v8 = (s32)b1028;
        u32* p6 = writer[4];
        writer[2] = *writer;
        writer[3] = (u32*)v8;
        if (!p6) writer[4] = (u32*)((s32)((u8*)*writer + -(s32)writer[1]) & ~3);
    }
    RenderViewport* viewport = sTaskRender->mViewport;
    u32* commands2 = viewport->mCommands;
    s32 v9 = viewport->mCommandNum << 2;
    if (commands2) {
        u32* writer6 = *writer;
        u32* p7 = padCommands(writer6, ((s32)((u8*)writer6 + -(s32)writer[2]) & ~3) + 0x18);
        *writer = p7;
        u32* p8 = writeCommandCall(p7, &b2028, commands2, v9);
        u32* writer7 = writer[3];
        *writer = p8;
        if (writer7) *writer7 = (u32)(s32)((u8*)p8 + -(s32)writer[2]) >> 3;
        s32 v12 = (s32)b2028;
        u32* p9 = writer[4];
        writer[2] = *writer;
        writer[3] = (u32*)v12;
        if (!p9) writer[4] = (u32*)((s32)((u8*)*writer + -(s32)writer[1]) & ~3);
    }
    sead::Matrix44f* deviceProjectionMatrix = mProjection.getDeviceProjectionMatrix();
    u32* p10 = sWorldRenderer->writeCameraUniforms(*writer, &mCamera.mMatrix, deviceProjectionMatrix);
    *writer = p10;
    u32* p11 = writeRenderState(&mRenderState, p10, true);
    *writer = p11;
    u32* p12 = mCombiner.makeCommand(p11);
    *writer = p12;
    *p12 = mWorldMatrixSymbol->mStart | (s32)0x80000000;
    p12[1] = 0xF02C0;
    writeMatrixUniform(&p12[2], &sIdentityMatrix, 0xBF02C1);
    *writer = &p12[16];
    s32 i = 0;
    s32 bufferIndex = mBufferIndex;
    s32 meshes = (s32)((u8*)this + bufferIndex * 20);
    s32 mesh = field<s32>(meshes, 0x24);
    s32 meshEnd = mesh + (field<s32>(meshes, 0x1C) << 2);
    while (mesh != meshEnd) {
        if (field<s32>(field<s32>(mesh, 0x0), 0x15DC) != 0) {
            u32* p13 = mTextureUnits[i].makeFullCommand(*writer, true);
            *writer = p13;
            s32 v21 = field<s32>(mesh, 0x0);
            s32 v22 = field<s32>(v21, 0xE48);
            if (v22 == 0) {
                v22 = (s32)((u8*)((nn::gr::Vertex*)(v21 + 0xE48))->makeFullCommand((u32*)(v21 + 0xE4C)) + -v21 - 0xE4C) >> 2;
                field<s32>(v21, 0xE48) = v22;
            }
            memcpy(p13, (void*)(v21 + 0xE4C), v22 << 2);
            u32* p15 = &p13[field<s32>(v21, 0xE48)];
            *writer = p15;
            s32 v25 = field<s32>(mesh, 0x0);
            u32* p16 = ((nn::gr::Vertex*)(v25 + 0xE48))->makeDrawCommand(p15, *(nn::gr::IndexStream*)(v25 + 0x15D8));
            *writer = p16;
            s32 v27 = field<s32>(mesh, 0x0) + 0xE48;
            for (s32 j = 0; j < 0xC; j++) {
                s32 v28 = j * 3;
                if (field<s32>(v27, j * 112 + 0x160) == 0) {
                    *p16 = 0;
                    p16[1] = v28 + 0x205 | 0xF0000;
                    p17 = &p16[1];
                } else {
                    *p16 = 0;
                    p16[1] = v28 + 0x203 | (s32)0x802F0000;
                    p16[2] = 0;
                    p17 = &p16[3];
                    *p17 = 0;
                }
                p16 = &p17[1];
                if (field<u8>(v27, j * 20 + 0x6A0) != 0) {
                    *p16 = j;
                    p16[1] = (s32)(s32)0x803F0232;
                    p16[2] = 0;
                    p16[3] = 0;
                    p16[4] = 0;
                    p16[5] = 0;
                    p16 = &p16[6];
                }
            }
            *writer = p16;
        }
        mesh += 4;
        i++;
    }
}

u32 calcCrc32(const char* data, s32 size)
{
    s32 crc = -1;
    if (size != 0) {
        const char* bytes = &data[-1];
        if ((size & 1) != 0) {
            char p2 = bytes[1];
            bytes = &bytes[1];
            crc = sCrc32Table[(p2 ^ 0xFF)] ^ (u32)crc >> 8;
        }
        s32 pairNum = (u32)size >> 1;
        if (pairNum != 0) {
            do {
                char p3 = bytes[1];
                char p4 = bytes[2];
                bytes = &bytes[2];
                pairNum--;
                s32 v3 = sCrc32Table[(p3 ^ (u8)crc)] ^ (u32)crc >> 8;
                crc = sCrc32Table[(p4 ^ (u8)v3)] ^ (u32)v3 >> 8;
            } while (pairNum != 0);
        }
    }
    return ~crc;
}

// The table is sorted by the hash of the path; among equal hashes the path decides.
s32 findCtpkHash(void* table, s32 num, s32 entrySize, u32 hash, void* args)
{
    s32 middle;
    s32 high = num - 1;
    s32 low = 0;
    if (num - 1 >= 0) {
        for (;;) {
            middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
            s32 middleHash = field<s32>(table, entrySize * middle);
            if ((u32)middleHash > hash) {
                high = middle - 1;
            } else {
                low = middle + 1;
                if (middleHash == (s32)hash) break;
            }
            if (low > high) return -1;
        }
        s32 i = 1;
        if (low > 1) {
            while (field<s32>(table, entrySize * (middle - 1)) == (s32)hash) {
                i++;
                middle--;
                if (i >= low) break;
            }
        }
        if (middle >= 0 && num > middle) {
            for (;;) {
                s32 entry = (s32)((u8*)table + entrySize * middle);
                if (field<s32>(entry, 0x0) != (s32)hash) return -1;
                s32 file = field<s32>(args, 0x8);
                if (compareStrings((const char*)(file + field<s32>(file, field<s32>(entry, 0x4) * 32 + 0x20)), (const char*)field<s32>(args, 0x0), field<s32>(args, 0x4)) == 0) break;
                middle++;
                if (middle >= num) return -1;
            }
            return middle;
        }
    }
    return -1;
}
