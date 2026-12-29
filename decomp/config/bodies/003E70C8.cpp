// From -1 to 1.
static f32 nextRatio(sead::Random& random)
{
    return random.getF32() * 2.0f - 1.0f;
}

void nw::eft::createRandomVectors(nw::eft::Heap* heap)
{
    const s32 cVectorNum = 512;

    sead::Random random;
    random.init(12345679);
    sRandomVectors = vcall<sead::Vector3f*>(heap, 0x8, cVectorNum * sizeof(sead::Vector3f), 0x80);
    sRandomNormals = vcall<sead::Vector3f*>(heap, 0x8, cVectorNum * sizeof(sead::Vector3f), 0x80);
    for (s32 i = 0; i < cVectorNum; ++i) {
        sead::Vector3f& vector = sRandomVectors[i];
        vector.x = nextRatio(random);
        vector.y = nextRatio(random);
        vector.z = nextRatio(random);

        sead::Vector3f& normal = sRandomNormals[i];
        normal.x = nextRatio(random);
        normal.y = nextRatio(random);
        normal.z = nextRatio(random);
        f32 inverseLength = 1.0f / __builtin_sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
        normal.x *= inverseLength;
        normal.y *= inverseLength;
        normal.z *= inverseLength;
    }
}
