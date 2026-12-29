#include "Gfx/H3dCurve.hpp"

#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/Billboard.hpp"
#include "Gfx/H3dAnimTarget.hpp"
#include "Gfx/H3dCullingNode.hpp"
#include "Gfx/H3dCurveCacheHermite.hpp"
#include "Gfx/H3dCurveRepeat.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Math/FloatFunctions.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Types.hpp"

extern void* sH3dCurveEvaluators[24];
extern void* sH3dCurveCacheFillers[8];
extern void* sH3dCurveCacheAdvancers[8];

void initModelBounds(H3dBuildResult* out, H3dModel* model, ModelBounds* bounds, s32 buffer, H3dModelBufferSizes* sizes)
{
    WorkBuffer work;
    WorkBlock block;
    s32 boxes;
    s32 boundsBufferSize = sizes->mBoundsBufferSize;
    work.mPosition = buffer;
    work.mEnd = boundsBufferSize + buffer;
    takeWork(&block, &work, sizes->mCullingSize, 4);
    s32 address = block.mAddress;
    s32 partNum = (u32)block.mSize >> 3;
    bounds->mPartNum = partNum;
    bounds->mParts = (PartBounds*)address;
    s32 index = 0;
    if (partNum != 0) {
        do {
            PartBounds* parts = bounds->mParts;
            PartBounds* part = &parts[index];
            s32 v2 = index << 3;
            index++;
            if ((s32)((u8*)parts + v2) != 0) {
                part->mBoxes = NULL;
                part->mBoxNum = 0;
            }
            partNum = bounds->mPartNum;
        } while ((u32)partNum > (u32)index);
    }
    PartBounds* current = bounds->mParts;
    s32 mesh = 0;
    PartBounds* end = &current[partNum];
    while (current != end) {
        s32 nodeNum = model->mCullings[mesh].mNodeNum;
        s32 v3 = nodeNum * 3;
        if (v3 << 3 == 0) {
            boxes = 0;
        } else {
            boxes = work.mPosition + 3 & ~3;
            work.mPosition = boxes + (v3 << 3);
        }
        current->mBoxes = (sead::BoundBox3f*)boxes;
        s32 boxNum = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)(v3 << 3))) >> 32) >> 4;
        current->mBoxNum = boxNum;
        for (s32 j = 0; (u32)boxNum > (u32)j; j++) {
        }
        current = (PartBounds*)((u8*)current + 0x8);
        mesh++;
    }
    out->mPosition = work.mPosition;
    out->mResult = 0;
}

void initModelVisibleRuns(H3dBuildResult* out, H3dModel* model, ModelVisibleRuns* runs, s32 buffer, H3dModelBufferSizes* sizes)
{
    WorkBuffer work;
    WorkBlock block;
    s32 indexRuns;
    s32 runsBufferSize = sizes->mRunsBufferSize;
    work.mPosition = buffer;
    work.mEnd = runsBufferSize + buffer;
    takeWork(&block, &work, sizes->mVisibleRunsSize, 4);
    s32 count = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)block.mSize)) >> 32) >> 3;
    runs->mParts = (VisibleRuns*)block.mAddress;
    runs->mPartNum = count;
    s32 index = 0;
    if (count != 0) {
        do {
            VisibleRuns* parts = runs->mParts;
            s32 v3 = index * 3;
            s32 part = (s32)((u8*)parts + v3 * 4);
            if ((s32)((u8*)parts + v3 * 4) != 0) {
                field<s32>(part, 0x0) = 0;
                field<s32>(part, 0x4) = 0;
                field<u8>(part, 0x8) = 0;
            }
            index++;
        } while ((u32)runs->mPartNum > (u32)index);
    }
    s32 partNum = runs->mPartNum;
    VisibleRuns* current = runs->mParts;
    s32 mesh = 0;
    VisibleRuns* end = &current[partNum];
    while (current != end) {
        s32 nodeNum = field<s32>(model->mCullings, mesh * 28 + 0x14);
        s32 v6 = (u8)((u32)nodeNum >> 1);
        if ((nodeNum & 1) != 0) v6++;
        s32 size = (u32)(v6 << 0x18) >> 0x15;
        if (size == 0) {
            indexRuns = 0;
        } else {
            indexRuns = work.mPosition + 3 & ~3;
            work.mPosition = size + indexRuns;
        }
        s32 v9 = (u8)((u32)nodeNum >> 1);
        if ((nodeNum & 1) != 0) v9++;
        VisibleRuns* current2 = current;
        current2->mRuns = (H3dIndexRun*)indexRuns;
        s32 runNum = (u8)v9;
        field<s32>(current2, 0x4) = runNum;
        for (s32 j = 0; (u32)runNum > (u32)j; j++) {
        }
        current = (VisibleRuns*)((u8*)current2 + 0xC);
        mesh++;
    }
    out->mPosition = work.mPosition;
    out->mResult = 0;
}

f32 H3dCurve::wrapFrame(f32 frame)
{
    f32 wrapped;
    f32 mirrorSum;
    f32 startFrame = mStartFrame;
    if (!(startFrame > frame)) {
        f32 endFrame = mEndFrame;
        if (!(endFrame <= frame)) return frame;
        H3dCurveRepeat postRepeat = mPostRepeat;
        wrapped = frame;
        if (postRepeat == cH3dCurveRepeat_Clamp) {
            wrapped = endFrame;
            goto L27;
        }
        if (postRepeat == cH3dCurveRepeat_Loop) {
            wrapped = wrapped - (f32)toInt(floorF((wrapped - startFrame) / (endFrame - startFrame))) * (endFrame - startFrame);
            goto L27;
        }
        if (postRepeat != cH3dCurveRepeat_Mirror) goto L27;
        s32 loop = toInt(floorF((wrapped - startFrame) / (endFrame - startFrame)));
        wrapped = wrapped - (f32)loop * (endFrame - startFrame);
        if ((loop & 1) == 0) goto L27;
        mirrorSum = startFrame + endFrame;
    } else {
        H3dCurveRepeat preRepeat = mPreRepeat;
        wrapped = frame;
        if (preRepeat == cH3dCurveRepeat_Clamp) {
            wrapped = startFrame;
            goto L27;
        }
        if (preRepeat == cH3dCurveRepeat_Loop) {
            f32 length = mEndFrame - startFrame;
            wrapped = wrapped - (f32)toInt(floorF((wrapped - startFrame) / length)) * length;
            goto L27;
        }
        if (preRepeat != cH3dCurveRepeat_Mirror) goto L27;
        f32 endFrame2 = mEndFrame;
        s32 loop2 = toInt(floorF((wrapped - startFrame) / (endFrame2 - startFrame)));
        wrapped = wrapped - (f32)loop2 * (endFrame2 - startFrame);
        if ((loop2 & 1) == 0) goto L27;
        mirrorSum = startFrame + endFrame2;
    }
    wrapped = mirrorSum - wrapped;
L27:;
    frame = wrapped;
    return frame;
}

f32 H3dCurve::evaluate(f32 frame)
{
    typedef f32 (*Evaluator)(H3dCurve*, f32);
    Evaluator evaluator = (Evaluator)sH3dCurveEvaluators[mInterpolation * 8 + mFormat];
    return evaluator(this, wrapFrame(frame) - mStartFrame);
}

F2 H3dCurve::evaluateCached(AnimKeyCache* caches, f32 frame)
{
    AnimKeyCache* cache = &caches[mIndex];
    if ((cache->mEndFrame <= frame && (!cache->mKey || ((s32 (*)(s32, s32, f32))sH3dCurveCacheAdvancers[mFormat])((s32)this, (s32)cache, frame) == 0)) || cache->mStartFrame > frame) ((void (*)(s32, s32, f32))sH3dCurveCacheFillers[mFormat])((s32)this, (s32)cache, frame - mStartFrame);
    f32 time = frame - cache->mStartFrame;
    return pack(cache->mCoefficients[0] + cache->mCoefficients[1] * time + (cache->mCoefficients[2] + cache->mCoefficients[3] * time) * time * time, time);
}

bool H3dMeshCulling::findNext(CullingIterator* iterator, PartBounds* bounds, PartCuller* culler)
{
    H3dCullingNode* lastNode;
    s32 current;
    s32 result;
    s32 nodeNum = mNodeNum;
    s32 node = (u16)iterator->mNode;
    if (node < nodeNum) {
        s32 isFound = 0;
        iterator->mRunNum = 0;
        iterator->mRun = 0;
        H3dCullingNode* nodes = mNodes;
        sead::BoundBox3f* boxes = bounds->mBoxes;
        bool hasBox = culler->mFrustum.mHasBox;
        do {
            current = node;
            H3dCullingNode* cullingNode = &nodes[node];
            sead::BoundBox3f* box = &boxes[node];
            if (!hasBox || (!(culler->mFrustum.mMin.x > box->mMax.x) && !(box->mMin.x > culler->mFrustum.mMax.x) && !(culler->mFrustum.mMin.y > box->mMax.y) && !(box->mMin.y > culler->mFrustum.mMax.y) && !(culler->mFrustum.mMin.z > box->mMax.z) && !(box->mMin.z > culler->mFrustum.mMax.z))) {
                u8 planeNum = culler->mFrustum.mPlaneNum;
                s32 isInside = 1;
                s32 i = 0;
                if (planeNum > 0) {
                    f32 maxX = box->mMax.x;
                    f32 minX = box->mMin.x;
                    f32 maxY = box->mMax.y;
                    f32 minY = box->mMin.y;
                    f32 maxZ = box->mMax.z;
                    f32 minZ = box->mMin.z;
                    do {
                        Plane* plane = &culler->mFrustum.mPlanes[i];
                        f32 nearX = minX;
                        f32 normalX = plane->mNormal.x;
                        f32 normalY = plane->mNormal.y;
                        f32 farX = maxX;
                        if (!(normalX >= 0.0f)) {
                            nearX = maxX;
                            farX = minX;
                        }
                        f32 nearY = minY;
                        f32 normalZ = plane->mNormal.z;
                        f32 farY = maxY;
                        if (!(normalY >= 0.0f)) {
                            nearY = maxY;
                            farY = minY;
                        }
                        f32 nearZ = minZ;
                        f32 nearDotY = normalY * nearY;
                        f32 distance = plane->mDistance;
                        if (!(normalZ >= 0.0f)) nearZ = maxZ;
                        if (nearDotY + normalZ * nearZ + (distance + normalX * nearX) > 0.0f) goto L6E;
                        if (isInside != 0 && normalY * farY + normalZ * (!(normalZ >= 0.0f) ? minZ : maxZ) + (distance + normalX * farX) >= 0.0f) isInside = 0;
                        i++;
                    } while (i < planeNum);
                    s32 side = isInside;
                    if (side < 0) goto L6E;
                    if (side <= 0) {
                        u8 firstChild = cullingNode->mFirstChild;
                        if (firstChild != current) {
                            node = firstChild;
                            goto L6F;
                        }
                    }
                }
                node = cullingNode->mNext;
                isFound = 1;
                iterator->mRun = cullingNode->mRun;
                iterator->mRunNum = cullingNode->mRunNum;
                break;
            }
        L6E:;
            node = cullingNode->mNext;
        L6F:;
        } while (node != current);
        if (node != current) {
            for (;;) {
                s32 current2 = node;
                lastNode = &nodes[node];
                sead::BoundBox3f* box2 = &bounds->mBoxes[node];
                if (culler->mFrustum.mHasBox && (culler->mFrustum.mMin.x > box2->mMax.x || box2->mMin.x > culler->mFrustum.mMax.x || culler->mFrustum.mMin.y > box2->mMax.y || box2->mMin.y > culler->mFrustum.mMax.y || culler->mFrustum.mMin.z > box2->mMax.z || box2->mMin.z > culler->mFrustum.mMax.z)) break;
                s32 isInside2 = 1;
                s32 j = 0;
                if (culler->mFrustum.mPlaneNum > 0) {
                    f32 maxX2 = box2->mMax.x;
                    f32 minX2 = box2->mMin.x;
                    f32 maxY2 = box2->mMax.y;
                    f32 maxZ2 = box2->mMax.z;
                    f32 minY2 = box2->mMin.y;
                    f32 minZ2 = box2->mMin.z;
                    do {
                        Plane* plane2 = &culler->mFrustum.mPlanes[j];
                        f32 nearX2 = maxX2;
                        f32 normalX2 = plane2->mNormal.x;
                        f32 normalY2 = plane2->mNormal.y;
                        f32 farX2 = maxX2;
                        if (normalX2 >= 0.0f) {
                            nearX2 = minX2;
                        } else {
                            farX2 = minX2;
                        }
                        f32 nearY2 = minY2;
                        f32 normalZ2 = plane2->mNormal.z;
                        f32 farY2 = maxY2;
                        if (!(normalY2 >= 0.0f)) {
                            nearY2 = maxY2;
                            farY2 = minY2;
                        }
                        f32 nearZ2 = minZ2;
                        f32 nearDotY2 = normalY2 * nearY2;
                        f32 distance2 = plane2->mDistance;
                        if (!(normalZ2 >= 0.0f)) nearZ2 = maxZ2;
                        if (nearDotY2 + normalZ2 * nearZ2 + (distance2 + normalX2 * nearX2) > 0.0f) goto LD3;
                        if (isInside2 != 0 && normalY2 * farY2 + normalZ2 * (!(normalZ2 >= 0.0f) ? minZ2 : maxZ2) + (distance2 + normalX2 * farX2) >= 0.0f) isInside2 = 0;
                        j++;
                    } while (j < culler->mFrustum.mPlaneNum);
                    s32 side2 = isInside2;
                    if (side2 < 0) break;
                    if (side2 <= 0) {
                        u8 firstChild2 = lastNode->mFirstChild;
                        if (firstChild2 != current2) {
                            node = firstChild2;
                            goto LF5;
                        }
                    }
                }
                node = lastNode->mNext;
                iterator->mRunNum = lastNode->mRunNum + lastNode->mRun - iterator->mRun;
            LF5:;
                if (node == current2) goto LF7;
            }
        LD3:;
            iterator->mNode = lastNode->mNext;
            result = 1;
            return result;
        }
    LF7:;
        iterator->mNode = nodeNum;
        return isFound;
    }
    result = 0;
    return result;
}

void applyMaterialAnim(H3dAnimation* animation, H3dMaterialStates* materials, AnimBinding* binding, TextureBinding* textures, f32 frame, f32 defaultValue, AnimKeyCaches* caches)
{
    s32 context[5];
    field<f32>(context, 0xC) = frame;
    field<f32>(context, 0x10) = defaultValue;
    f32 caches2 = flt((s32)caches->mCaches);
    field<s32>(context, 0x0) = field<s32>(context, 0xC);
    field<f32>(context, 0x4) = caches2;
    applyMaterialAnimCached(animation, materials, binding, textures, caches2, defaultValue, (H3dAnimFrame*)context);
}

void markAnimatedMaterials(H3dAnimation* animation, H3dMaterialStates* materials, AnimBinding* binding)
{
    s32 assignment;
    s32 constantColor;
    s32 color;
    s32 stage;
    s32 flags;
    for (s32 index = 0; (u32)animation->mElementNum > (u32)index; index++) {
        u16 materialIndex = binding->mIndices[index];
        H3dAnimElement* element = animation->mElements[index];
        if (materialIndex != 0xFFFF) {
            s32 stateOffset = materialIndex * 0x11;
            s32 state = (s32)((u8*)materials->mStates + stateOffset * 20);
            switch (element->mTarget) {
            case cH3dAnimTarget_ConstantColor0: case cH3dAnimTarget_ConstantColor1: case cH3dAnimTarget_ConstantColor2: case cH3dAnimTarget_ConstantColor3: case cH3dAnimTarget_ConstantColor4: case cH3dAnimTarget_ConstantColor5:
                break;
            case cH3dAnimTarget_Emission: case cH3dAnimTarget_Ambient: case cH3dAnimTarget_Diffuse: case cH3dAnimTarget_Specular0: case cH3dAnimTarget_Specular1:
                field<u16>(state, 0x0) |= 0x200;
                break;
            case cH3dAnimTarget_BorderColor0: case cH3dAnimTarget_BorderColor1: case cH3dAnimTarget_BorderColor2:
                flags = field<u16>(state, 0x0) | 0x8000;
                goto L52;
            case cH3dAnimTarget_BlendColor:
                flags = field<u16>(state, 0x0) | 0x800;
                goto L52;
            case cH3dAnimTarget_TexCoordScale0: case cH3dAnimTarget_TexCoordRotation0: case cH3dAnimTarget_TexCoordTranslation0:
                flags = field<u16>(state, 0x0) | 0x1000;
                goto L52;
            case cH3dAnimTarget_TexCoordScale1: case cH3dAnimTarget_TexCoordRotation1: case cH3dAnimTarget_TexCoordTranslation1:
                flags = field<u16>(state, 0x0) | 0x2000;
                goto L52;
            case cH3dAnimTarget_TexCoordScale2: case cH3dAnimTarget_TexCoordRotation2: case cH3dAnimTarget_TexCoordTranslation2:
                field<u16>(state, 0x0) |= 0x4000;
                goto L57;
            case 0: case cH3dAnimTarget_Texture0: case cH3dAnimTarget_Texture1: case cH3dAnimTarget_Texture2: default:
                goto L57;
            }
            assignment = field<s32>(state, 0x8);
            constantColor = element->mTarget - 1;
            color = (u32)constantColor < 0xB ? (u16)constantColor : 0;
            stage = 0;
            for (;;) {
                if ((lsr(assignment, stage << 2) & 0xF) == color) field<u16>(state, 0x0) |= 0x400;
                stage++;
                if (stage >= 6) goto L57;
            }
        L52:;
            field<u16>(state, 0x0) = flags;
        }
    L57:;
    }
}
