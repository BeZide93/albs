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
    unit->mAddress = nngxGetPhysicalAddr(data);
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
