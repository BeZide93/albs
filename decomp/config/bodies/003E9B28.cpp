static u32 nextRandom(nw::eft::EmitterInstance* emitter)
{
    u32 random = emitter->mRandom;
    emitter->mRandom = random * 0x41C64E6D + 0x3039;
    return random;
}

// From 0 to 1.
static f32 nextRandomF32(nw::eft::EmitterInstance* emitter)
{
    return (f32)nextRandom(emitter) * 2.3283064e-10f;
}

// From -1 to 1.
static f32 nextRandomRatio(nw::eft::EmitterInstance* emitter)
{
    return (f32)nextRandom(emitter) * 2.3283064e-10f * 2.0f - 1.0f;
}

nw::eft::Particle* nw::eft::EmitterCalc::emitFillBox(nw::eft::EmitterInstance* emitter)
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
    f32 sizeY = data->mVolumeSize.y * emitterSet->mVolumeScale.y * emitter->mVolumeScale.y;
    f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.z;
    f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
    nw::eft::Particle* firstParticle = NULL;
    f32 directionX = 0.0f;
    f32 directionY = 0.0f;
    f32 directionZ = 0.0f;
    for (s32 i = 0; i < emissionNum; ++i) {
        nw::eft::Particle* particle = sEmitterCalcSystem->allocParticle(emitter->mCalc->getParticleType());
        if (particle == NULL) continue;
        if (firstParticle == NULL) firstParticle = particle;
        particle->mData = data;
        particle->mStripe = NULL;

        // How much of each half is left out in the middle.
        f32 hollow = 1.0f - data->mCaliber;
        if (hollow == 1.0f) hollow = 0.999f;
        f32 x;
        f32 y;
        f32 z;
        if (hollow == 0.0f) {
            x = nextRandomRatio(emitter) * sizeX;
            y = nextRandomRatio(emitter) * sizeY;
            z = nextRandomRatio(emitter) * sizeZ;
        } else {
            // A corner of the box around the hollow consists of three slabs, taken as often as they are big.
            const f32 thickness = 1.0f - hollow;
            const f32 slab = (1.0f - hollow * hollow * hollow) * nextRandomF32(emitter);
            if (slab < thickness) {
                x = nextRandomF32(emitter);
                y = hollow + nextRandomF32(emitter) * thickness;
                z = nextRandomF32(emitter);
            } else if (slab < thickness + thickness * hollow) {
                x = hollow + nextRandomF32(emitter) * thickness;
                y = nextRandomF32(emitter) * hollow;
                z = nextRandomF32(emitter);
            } else {
                x = nextRandomF32(emitter) * hollow;
                y = nextRandomF32(emitter) * hollow;
                z = hollow + nextRandomF32(emitter) * thickness;
            }
            if (nextRandomF32(emitter) < 0.5f) x = -x;
            if (nextRandomF32(emitter) < 0.5f) y = -y;
            if (nextRandomF32(emitter) < 0.5f) z = -z;
            x *= sizeX;
            y *= sizeY;
            z *= sizeZ;
        }
        particle->mPosition.x = x;
        particle->mPosition.y = y;
        particle->mPosition.z = z;

        // The game sets no direction for a particle in the center: what is left in the registers then.
        if (x != 0.0f || y != 0.0f || z != 0.0f) {
            f32 inverseLength = 1.0f / __builtin_sqrtf(x * x + y * y + z * z);
            directionX = x * inverseLength;
            directionY = y * inverseLength;
            directionZ = z * inverseLength;
        }
        particle->mVelocity.x = directionX * outwardSpeed;
        particle->mVelocity.y = directionY * outwardSpeed;
        particle->mVelocity.z = directionZ * outwardSpeed;

        if (data->mHorizontalSpeed != 0.0f) {
            sead::Vector3f horizontal;
            horizontal.x = x;
            horizontal.y = 0.0f;
            horizontal.z = z;
            if (x * x + z * z <= 1.1754944e-38f) {
                horizontal.x = nextRandomRatio(emitter);
                horizontal.z = nextRandomRatio(emitter);
            }
            f32 lengthSq = horizontal.x * horizontal.x + horizontal.z * horizontal.z;
            if (lengthSq != 0.0f) {
                f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
                particle->mVelocity.x += horizontal.x * inverseLength * data->mHorizontalSpeed;
                particle->mVelocity.y += horizontal.y * inverseLength * data->mHorizontalSpeed;
                particle->mVelocity.z += horizontal.z * inverseLength * data->mHorizontalSpeed;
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
