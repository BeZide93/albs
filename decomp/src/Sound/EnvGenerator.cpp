#include "Sound/EnvGenerator.hpp"

#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "Sound/EnvStatus.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s16 sSustainDecibels[128];
extern f32 sAttackFactors[128];

void nw::snd::internal::EnvGenerator::initialize(f32 decibels)
{
    mAttack = sAttackFactors[127];
    mHold = 0;
    mDecay = 65535.0f;
    mSustain = 0x7F;
    mRelease = 65535.0f;
    mStatus = cEnvStatus_Attack;
    mValue = decibels * 10.0f;
}

void nw::snd::internal::EnvGenerator::setRelease(s32 release)
{
    f32 rate;
    if (release == 0x7F) {
        rate = 65535.0f;
    } else if (release == 0x7E) {
        rate = 24.0f;
    } else {
        rate = release >= 0x32 ? 60.0f / (f32)(0x7E - release) * 0.2f : (f32)((release << 1) + 1) * 0.0078125f * 0.2f;
    }
    mRelease = rate;
}

void nw::snd::internal::EnvGenerator::reset(f32 decibels)
{
    mStatus = cEnvStatus_Attack;
    mValue = decibels * 10.0f;
}

void nw::snd::internal::EnvGenerator::update(s32 msec)
{
    f32 attack;
    s32 hold;
    s32 i;
    u16 holdCounter;
    s32 v;
    switch (mStatus) {
    case cEnvStatus_Attack:
        v = msec + 1;
        i = 1;
        if (v <= 1) return;
        attack = mAttack;
        do {
            f32 x = mValue * attack;
            mValue = x;
            if (x > -0.03125f) {
                hold = mHold;
                mValue = 0.0f;
                mStatus = cEnvStatus_Hold;
                goto L19;
            }
            i++;
        } while (i < v);
        return;
    case cEnvStatus_Hold:
        holdCounter = mHoldCounter;
        if (holdCounter <= msec) {
            mHoldCounter = 0;
            msec -= holdCounter;
            mStatus = cEnvStatus_Decay;
            goto L28;
        }
        hold = holdCounter - msec;
        break;
    case cEnvStatus_Decay:
        goto L28;
    case cEnvStatus_Release:
        mValue = mValue - mRelease * (f32)msec;
        return;
    case cEnvStatus_Sustain: default:
        return;
    }
L19:;
    mHoldCounter = hold;
    return;
L28:;
    f32 x2 = mValue - mDecay * (f32)msec;
    f32 x3 = (f32)sSustainDecibels[mSustain];
    mValue = x2;
    if (x2 < x3) {
        mValue = x3;
        mStatus = cEnvStatus_Sustain;
    }
}

void nw::snd::internal::EnvGenerator::setHold(s32 hold)
{
    s32 squared = (hold + 1) * (hold + 1);
    mHold = (squared + ((u32)(squared >> 0x1F) >> 0x1E)) * 0x4000 >> 16;
}

void nw::snd::internal::EnvGenerator::setDecay(s32 decay)
{
    f32 rate;
    if (decay == 0x7F) {
        rate = 65535.0f;
    } else if (decay == 0x7E) {
        rate = 24.0f;
    } else {
        rate = decay >= 0x32 ? 60.0f / (f32)(0x7E - decay) * 0.2f : (f32)((decay << 1) + 1) * 0.0078125f * 0.2f;
    }
    mDecay = rate;
}

void nw::snd::internal::EnvGenerator::setAttack(s32 attack)
{
    mAttack = sAttackFactors[attack];
}

nw::snd::internal::EnvGenerator* nw::snd::internal::EnvGenerator::construct()
{
    initialize(cSilenceDecibels);
    return this;
}

bool nw::snd::internal::FileInputStream::open(const char* path, bool isErrorAllowed)
{
    s32 widePath[132];
    s32 convertState[3];
    const char* source = path;
    mIsErrorAllowed = isErrorAllowed;
    if (isErrorAllowed) {
        s32 allowedDest = (s32)widePath;
        convertState[0] = 0;
        convertState[1] = 0;
        mbsinit((s32*)convertState);
        for (;;) {
            u32 allowedCharBytes = mbrlen(source, 0x105, (s32*)convertState);
            if ((s32)allowedCharBytes == 0 || (s32)mbrtowc((char16*)allowedDest, source, allowedCharBytes, (s32*)convertState) == 0) break;
            allowedDest += 2;
            source = &source[allowedCharBytes];
        }
        field<u16>(allowedDest, 0x0) = 0;
        mStream.mFileBase.mSize[0] = 0;
        mStream.mFileBase.mSize[1] = 0;
        mStream.mFileBase.mPosition[0] = 0;
        mStream.mFileBase.mPosition[1] = 0;
        s32 allowedResult = mStream.mFileBase.tryOpen((const char16*)widePath, 1);
        mResult = allowedResult;
        return (allowedResult >> 0x1F) + 1;
    }
    s32 dest = (s32)widePath;
    convertState[0] = 0;
    convertState[1] = 0;
    mbsinit((s32*)convertState);
    for (;;) {
        u32 charBytes = mbrlen(source, 0x105, (s32*)convertState);
        if ((s32)charBytes == 0 || (s32)mbrtowc((char16*)dest, source, charBytes, (s32*)convertState) == 0) break;
        dest += 2;
        source = &source[charBytes];
    }
    field<u16>(dest, 0x0) = 0;
    mStream.mFileBase.mSize[0] = 0;
    mStream.mFileBase.mSize[1] = 0;
    mStream.mFileBase.mPosition[0] = 0;
    mStream.mFileBase.mPosition[1] = 0;
    s32 openResult = mStream.mFileBase.tryOpen((const char16*)widePath, 1);
    if ((openResult & (s32)0x80000000) < 0 && (s32)((u32)openResult >> 0x1F) != 0) nn::err::throwFatalErr(openResult, 0x40E6D4);
    return true;
}

bool nw::snd::internal::FileInputStream::read(void* buffer, s32 size, s32* outReadSize)
{
    s32 readSize;
    readSize = (s32)outReadSize;
    if (mIsErrorAllowed) {
        s32 allowedResult = mStream.mFileBase.tryRead(outReadSize, buffer, size);
        mResult = allowedResult;
        return (allowedResult >> 0x1F) + 1;
    }
    s32 result = mStream.mFileBase.tryRead(&readSize, buffer, size);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x40E738);
    *outReadSize = readSize;
    return true;
}

bool nw::snd::internal::FileInputStream::seek(s32 offset, s32 origin)
{
    nw::snd::internal::FileInputStream* self = this;
    nw::snd::internal::FileInputStream* fileInputStream = self;
    if (origin == 0) {
        self = NULL;
    } else if (origin == 1) {
        self = (nw::snd::internal::FileInputStream*)1;
    } else if (origin == 2) {
        self = (nw::snd::internal::FileInputStream*)2;
    }
    if (fileInputStream->mIsErrorAllowed) {
        s32 allowedResult = fileInputStream->mStream.mFileBase.trySetPosition(offset, offset, offset >> 0x1F, (s32)self);
        fileInputStream->mResult = allowedResult;
        return (allowedResult >> 0x1F) + 1;
    }
    s32 result = fileInputStream->mStream.mFileBase.trySetPosition(offset, offset, offset >> 0x1F, (s32)self);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x40E7BC);
    return true;
}
