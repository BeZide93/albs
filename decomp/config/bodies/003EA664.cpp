static u32 nextRandom(nw::eft::EmitterInstance* emitter)
{
    u32 random = emitter->mRandom;
    emitter->mRandom = random * 0x41C64E6D + 0x3039;
    return random;
}

// From -1 to 1.
static f32 nextRandomRatio(nw::eft::EmitterInstance* emitter)
{
    return (f32)nextRandom(emitter) * 2.3283064e-10f * 2.0f - 1.0f;
}

nw::eft::Particle* nw::eft::emitRectangle(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;

    f32 rate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    emitter->mEmissionRest += rate;
    if (emitter->mFrame == 0 && emitter->mEmissionRest < 1.0f && rate != 0.0f) emitter->mEmissionRest = 1.0f;
    s32 emissionNum = data->mEmitsByDistance ? 1 : toInt(emitter->mEmissionRest);
    emitter->mEmissionRest -= (f32)emissionNum;
    if (emissionNum == 0) return NULL;

    f32 sizeX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
    f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.y;
    f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
    nw::eft::Particle* firstParticle = NULL;
    f32 directionX = 0.0f;
    f32 directionZ = 0.0f;
    for (s32 i = 0; i < emissionNum; ++i) {
        nw::eft::Particle* particle = sEmitterCalcSystem->allocParticle(emitter->mCalc->getParticleType());
        if (particle == NULL) continue;
        if (firstParticle == NULL) firstParticle = particle;
        particle->mData = data;
        particle->mStripe = NULL;

        bool isOnSideX = nextRandom(emitter) >= 0x7FFFFFFF;
        bool isNegative = nextRandom(emitter) >= 0x7FFFFFFF;
        f32 x = sizeX * nextRandomRatio(emitter);
        f32 z = sizeZ * nextRandomRatio(emitter);
        if (isOnSideX) {
            x = isNegative ? -sizeX : sizeX;
        } else {
            z = isNegative ? -sizeZ : sizeZ;
        }
        particle->mPosition.x = x;
        particle->mPosition.y = 0.0f;
        particle->mPosition.z = z;

        // The game sets no direction for a particle in the center: what is left in the registers then.
        if (x != 0.0f || z != 0.0f) {
            f32 inverseLength = 1.0f / __builtin_sqrtf(x * x + z * z);
            directionX = x * inverseLength;
            directionZ = z * inverseLength;
        }
        particle->mVelocity.x = directionX * outwardSpeed;
        particle->mVelocity.y = 0.0f;
        particle->mVelocity.z = directionZ * outwardSpeed;

        if (data->mHorizontalSpeed != 0.0f) {
            f32 horizontalX = x;
            f32 horizontalZ = z;
            if (x * x + z * z <= 1.1754944e-38f) {
                horizontalX = nextRandomRatio(emitter);
                horizontalZ = nextRandomRatio(emitter);
            }
            f32 lengthSq = horizontalX * horizontalX + horizontalZ * horizontalZ;
            if (lengthSq != 0.0f) {
                f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
                particle->mVelocity.x += horizontalX * inverseLength * data->mHorizontalSpeed;
                particle->mVelocity.z += horizontalZ * inverseLength * data->mHorizontalSpeed;
            }
        }

        if ((emitter->mData->mFlags & 0x400000) != 0) {
            nw::eft::EmitterCalc::initializeCompactParticle(emitter, particle);
        } else {
            nw::eft::EmitterCalc::initializeParticle(emitter, particle);
        }
    }
    emitter->mAnimFlags |= 8;
    return firstParticle;
}
