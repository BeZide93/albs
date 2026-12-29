sead::PrimitiveRendererCtr::PrimitiveRendererCtr()
    : mCommand(NULL),
      mCommandSize(0),
      mVertexSymbol(cShaderType_Vertex, cSymbolType_Input),
      mTexCoordSymbol(cShaderType_Vertex, cSymbolType_Input),
      mColorRateSymbol(cShaderType_Vertex, cSymbolType_Input),
      mLineCommand(NULL),
      mLineCommandSize(0),
      mLineVertexSymbol(cShaderType_Vertex, cSymbolType_Input),
      mLineTexCoordSymbol(cShaderType_Vertex, cSymbolType_Input),
      mLineColorRateSymbol(cShaderType_Vertex, cSymbolType_Input),
      mLineWidthSymbol(cShaderType_Geometry, cSymbolType_Float),
      mDrawMode(cPrimitiveDrawMode_None)
{
}
