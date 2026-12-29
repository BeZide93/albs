#include "Sound/BankFileReader.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::BankFileReader::initialize(void* file)
{
    if (!file) return;
    if (field<s32>(file, 0x0) == 0x4B4E4243 && (u32)(field<s32>(file, 0x8) + (s32)(s32)0xFF000000) <= 0x100) {
        mFile = (nw::ut::BinaryFileHeader*)file;
        s32 infoBlock_ = (s32)((u8*)nw::snd::internal::BankFileReader::getInfoBlock((nw::ut::BinaryFileHeader*)file) + 0x8);
        mIsInitialized = true;
        mInfoBlock = (void*)infoBlock_;
    }
}

void nw::snd::internal::BankFileReader::finalize()
{
    if (mIsInitialized) {
        mFile = NULL;
        mInfoBlock = NULL;
        mIsInitialized = false;
    }
}

nw::snd::internal::BankFileReader::BankFileReader(void* file)
{
    mFile = NULL;
    mInfoBlock = NULL;
    mIsInitialized = false;
    if (file && field<s32>(file, 0x0) == 0x4B4E4243 && (u32)(field<s32>(file, 0x8) + (s32)(s32)0xFF000000) <= 0x100) {
        mFile = (nw::ut::BinaryFileHeader*)file;
        s32 infoBlock_ = (s32)((u8*)nw::snd::internal::BankFileReader::getInfoBlock((nw::ut::BinaryFileHeader*)file) + 0x8);
        mIsInitialized = true;
        mInfoBlock = (void*)infoBlock_;
    }
}

nw::snd::internal::BankFileReader::BankFileReader()
{
    mFile = NULL;
    mInfoBlock = NULL;
    mIsInitialized = false;
}
