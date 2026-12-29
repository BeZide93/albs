static void addTo(sead::Vector2f& vector, const sead::Vector2f& other)
{
    vector.x += other.x;
    vector.y += other.y;
}

static sead::Vector3f transform(const sead::Matrix34f& matrix, const sead::Vector3f& v)
{
    sead::Vector3f result = {
        matrix.m[0][0] * v.x + matrix.m[0][3] + (matrix.m[0][1] * v.y + matrix.m[0][2] * v.z),
        matrix.m[1][0] * v.x + matrix.m[1][3] + (matrix.m[1][1] * v.y + matrix.m[1][2] * v.z),
        matrix.m[2][0] * v.x + matrix.m[2][3] + (matrix.m[2][1] * v.y + matrix.m[2][2] * v.z),
    };
    return result;
}

static sead::Vector3f rotate(const sead::Matrix34f& matrix, const sead::Vector3f& v)
{
    sead::Vector3f result = {
        matrix.m[0][0] * v.x + matrix.m[0][1] * v.y + matrix.m[0][2] * v.z,
        matrix.m[1][0] * v.x + matrix.m[1][1] * v.y + matrix.m[1][2] * v.z,
        matrix.m[2][0] * v.x + matrix.m[2][1] * v.y + matrix.m[2][2] * v.z,
    };
    return result;
}

void nw::eft::calcParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    nw::eft::EmitterData* data = emitter->mData;
    const sead::Matrix34f& matrix = *particle->mMatrixSRT;
    const sead::Vector3f oldPosition = particle->mPosition;
    particle->mPosition.x += particle->mVelocity.x;
    particle->mPosition.y += particle->mVelocity.y;
    particle->mPosition.z += particle->mVelocity.z;

    if (emitter->mHasAlphaAnim) {
        nw::eft::AlphaAnim* anim = particle->mAlphaAnim;
        if (particle->mAge <= anim->mStartFrame) {
            particle->mAlpha += anim->mStartVelocity;
        } else if (particle->mAge > anim->mEndFrame) {
            particle->mAlpha += anim->mEndVelocity;
        }
    }
    if (emitter->mHasScaleAnim) {
        nw::eft::ScaleAnim* anim = particle->mScaleAnim;
        if (particle->mAge <= anim->mStartFrame) {
            addTo(particle->mScale, anim->mStartVelocity);
        } else if (particle->mAge > anim->mEndFrame) {
            addTo(particle->mScale, anim->mEndVelocity);
        }
    }
    ((void (*)(nw::eft::Particle*))sVelocityUpdateFunctions[emitter->mVelocityUpdate])(particle);
    ((void (*)(nw::eft::Particle*))sRotationColorUpdateFunctions[emitter->mRotationColorUpdate])(particle);
    f32 rotationResistance = particle->mData->mRotationResistance;
    particle->mAngularVelocity.x *= rotationResistance;
    particle->mAngularVelocity.y *= rotationResistance;
    particle->mAngularVelocity.z *= rotationResistance;
    ((void (*)(nw::eft::Particle*))sTextureUpdateFunctions[emitter->mTextureUpdate])(particle);

    s32 updateFlags = emitter->mUpdateFlags;
    if ((updateFlags & 0x400) != 0) {
        const nw::eft::TextureAnim& anim = data->mTextureAnims[0];
        addTo(particle->mTextureScroll, anim.mScrollVelocity);
        addTo(particle->mTextureScale, anim.mScaleVelocity);
        particle->mTextureRotation += anim.mRotationVelocity;
    }
    if ((updateFlags & 0x10000) != 0) {
        const nw::eft::TextureAnim& anim = data->mTextureAnims[1];
        if ((updateFlags & 0x4000) != 0) {
            // Without an interval of its own, the pattern runs once in the particle's life.
            u32 frame = anim.mFrameInterval == 0 ? (u32)(particle->mAge * anim.mPatternNum) / (u32)particle->mLife
                                                 : (u32)particle->mAge / (u32)(s32)anim.mFrameInterval;
            if (!anim.mStopsAtEnd || frame < (u32)(s32)anim.mPatternNum) {
                if (anim.mFrameInterval != 0 && !anim.mStopsAtEnd && anim.mStartsRandomly) frame += particle->mRandom;
                s32 pattern = anim.mPatterns[frame % (u32)(s32)anim.mPatternNum];
                particle->mSubTextureOffset.x = anim.mPatternSize.x * (f32)(pattern % anim.mColumnNum);
                particle->mSubTextureOffset.y = anim.mPatternSize.y * (f32)(pattern / anim.mColumnNum);
            }
        }
        if ((updateFlags & 0x800) != 0) {
            addTo(particle->mSubTextureScale, anim.mScaleVelocity);
            particle->mSubTextureRotation += anim.mRotationVelocity;
            addTo(particle->mSubTextureScroll, anim.mScrollVelocity);
        }
    }

    if ((data->mFluctuationFlags & 1) != 0) nw::eft::applyFluctuation(emitter, particle);
    if (data->mFieldFlags != 0) {
        // The data of the fields that are on, one after the other.
        void* field = (u8*)data + data->mFieldOffset;
        if ((data->mFieldFlags & 0x1) != 0) field = nw::eft::applyFieldRandom(emitter, particle, (nw::eft::FieldRandomData*)field);
        if ((data->mFieldFlags & 0x2) != 0) field = nw::eft::applyFieldMagnet(emitter, particle, (nw::eft::FieldMagnetData*)field);
        if ((data->mFieldFlags & 0x4) != 0) field = nw::eft::applyFieldSpin(emitter, particle, (nw::eft::FieldSpinData*)field);
        if ((data->mFieldFlags & 0x8) != 0) field = nw::eft::applyFieldCollision(emitter, particle, (nw::eft::FieldCollisionData*)field);
        if ((data->mFieldFlags & 0x10) != 0) field = nw::eft::applyFieldConvergence(emitter, particle, (nw::eft::FieldConvergenceData*)field);
        if ((data->mFieldFlags & 0x20) != 0) nw::eft::applyFieldPosAdd(emitter, particle, (nw::eft::FieldPosAddData*)field);
    }

    const sead::Vector3f& position = particle->mPosition;
    sead::Vector3f& direction = particle->mDirection;
    f32 moveX = position.x - oldPosition.x;
    f32 moveY = position.y - oldPosition.y;
    f32 moveZ = position.z - oldPosition.z;
    if (__builtin_fabsf(moveX) > 0.0001f || __builtin_fabsf(moveY) > 0.0001f || __builtin_fabsf(moveZ) > 0.0001f) {
        direction.x += moveX - direction.x;
        direction.y += moveY - direction.y;
        direction.z += moveZ - direction.z;
    }

    particle->mWorldPosition = transform(matrix, position);
    if ((emitter->mUpdateFlags & 0x10) != 0) particle->mWorldDirection = rotate(matrix, direction);
    ++particle->mAge;
}
