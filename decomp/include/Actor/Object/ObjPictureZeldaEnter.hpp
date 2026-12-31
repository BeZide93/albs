#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CameraParam;
class ObjPictureZelda;

void calcEventCamera(CameraParam* out, ObjPictureZelda* picture, f32 rate); // 002CEA4C

extern s32 sObjPictureZeldaCameraStartAngleX;
extern s32 sObjPictureZeldaCameraStartAngleY;
extern s32 sObjPictureZeldaCameraEndAngleX;
extern s32 sObjPictureZeldaCameraEndAngleY;
extern sead::Vector3f sObjPictureZeldaCameraStartOffset;
extern sead::Vector3f sObjPictureZeldaCameraEndOffset;
