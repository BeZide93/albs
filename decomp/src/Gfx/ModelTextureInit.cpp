#include "Gfx/ModelTextureInit.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Object/MassYukaByun.hpp"
#include "Actor/PrintfState.hpp"
#include "Actor/S_007A912C.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/FpDigits.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/OffscreenMgrSetDepthBuffer.hpp"
#include "Gfx/UraTexture.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/ExpHeapAllocator.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/PrintfFlag.hpp"
#include "Library/ThreadSync.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/AreaSceneEnv.hpp"
#include "Scene/SceneEnv.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Byaml.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeFloat.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"
#include <stdarg.h>

// Stops the program with a message when a thread can't be started.
void func_002FFFC0(const char* a0, s32 a1, s32 a2)
{
    nndbgPanic();
}

void* allocateFromInitHeap(s32 size)
{
    nn::fnd::ExpHeap* expHeap = data_007149E8;
    expHeap->mLock.enter();
    void* p = expHeap->allocate(size, 4, 0, 0, false);
    expHeap->mLock.leave();
    return p;
}

u32 divideBy10(u32 value)
{
    s32 v = value - (value >> 2);
    s32 v2 = v + ((u32)v >> 4);
    s32 v3 = v2 + ((u32)v2 >> 8);
    s32 quotient = v3 + ((u32)v3 >> 16) >> 3;
    if ((s32)((s32)(value - quotient * 0xA) - 0xA) >= 0) quotient++;
    return quotient;
}

// Divides a number of 64 bits by 10, for printing. Returns the quotient and the remainder, which its type doesn't show.
void func_00300180(s32 a0, s32 a1)
{
    s32 v = a1 - (((u32)a0 >= 0xA) ^ 1);
    s32 v2 = (u32)a0 >> 2 | a1 << 0x1E;
    s32 v3 = a1 - ((u32)a1 >> 2) - (((u32)a0 >= (u32)v2) ^ 1);
    s32 v4 = (u32)(a0 - v2) >> 4 | v3 << 0x1C;
    s32 v5 = a0 - v2 + v4;
    s32 v6 = v3 + ((u32)v3 >> 4) + ((u32)(a0 - v2 + v4) < (u32)v4);
    s32 v7 = (u32)v5 >> 8 | v6 << 0x18;
    s32 v8 = v6 + ((u32)v6 >> 8) + ((u32)(v5 + v7) < (u32)v7);
    s32 v9 = (u32)(v5 + v7) >> 16 | v8 << 16;
    s32 v10 = v5 + v7 + v9;
    s32 v11 = v8 + ((u32)v8 >> 16) + ((u32)(v5 + v7 + v9) < (u32)v9);
    s32 v12 = v11 + ((u32)(v10 + v11) < (u32)v11);
    s32 v13 = (u32)(v10 + v11) >> 3 | v12 << 0x1D;
    s32 v14 = v13 * 5;
    s32 v15 = ((u32)v12 >> 3 << 2 | (u32)v13 >> 0x1E) + ((u32)v12 >> 3) + ((u32)(v13 * 5) < (u32)(v13 << 2));
    s32 v16 = v15 * 2 + ((u32)(v14 * 2) < (u32)v14);
    if (v - v16 - (((u32)(a0 - 0xA) >= (u32)(v14 * 2)) ^ 1) < 0) return;
}

void ModelTexture::cancelDraw()
{
    sOffscreenMgr->remove((UraTexture*)this);
}

ModelTexture::ModelTexture()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    f32 x;
    mNode.mPrev = NULL;
    mNode.mNext = NULL;
    mNodeOwner = this;
    mList = NULL;
    mTextureCommands.mNum = 0;
    mTextureCommands.mMax = 0;
    mTextureCommands.mCommands = NULL;
    mBindCommands.mNum = 0;
    mBindCommands.mMax = 0;
    mBindCommands.mCommands = NULL;
    mFrameBuffer = NULL;
    mRenderBuffer.construct();
    mClearColor[0] = 0.0f;
    mClearColor[1] = 0.0f;
    mClearColor[2] = 0.0f;
    mClearColor[3] = 0.0f;
    mViewport = NULL;
    nn::math::MTX34Copy((sead::Matrix34f*)((u8*)this + 0x9C), &sIdentityMatrix);
    nn::math::MTX34Copy(&mCamera.mMatrix, &sIdentityMatrix);
    mCamera.mPosition.x = 0.0f;
    mCamera.mPosition.y = 0.0f;
    mCamera.mPosition.z = 10.0f;
    mCamera.mAt.x = 0.0f;
    mCamera.mAt.y = 0.0f;
    mCamera.mAt.z = 0.0f;
    mCamera.mUp.x = 0.0f;
    mCamera.mUp.y = 1.0f;
    mCamera.mUp.z = 0.0f;
    mScale = 1.1f;
    unk168 = data_0070BBF8;
    mCenter = *&sModelTextureCenter;
    mModels.mPtrNum = 0;
    mModels.mPtrNumMax = 0;
    mModels.mPtrs = NULL;
    mMainModel = NULL;
    mFlags = 0;
}

// The C library's own errors come here. The game does nothing about them.
void __rt_raise(s32 signal, s32 kind)
{
    func_00591B08();
}

void AreaSceneEnv::load(ByamlIter* iter)
{
    ByamlIter areaIds;
    if (iter->tryGetIterByKey(&areaIds, "areaId")) {
        s32 areaId;
        for (s32 i = 0; areaIds.tryGetIntByIndex(&areaId, i); ++i) {
            if (mAreaIdNum < mAreaIdNumMax) mAreaIds[mAreaIdNum++] = areaId;
        }
    }
    mDarkBackgroundKind = 0;
    mIsDark = false;
    iter->tryGetBoolByKey(&mIsDark, sSceneEnvDarkKey.cstr());
    if (mIsDark) {
        mIsUsed = true;
        iter->tryGetBoolByKey((bool*)&mDarkBackgroundKind, sSceneEnvDarkBackgroundKey.cstr());
        const char* lights = NULL;
        if (iter->tryGetStringByKey(&lights, sSceneEnvDarkLightKey.cstr())) copyText_00689894(&mDarkLight, lights, -1);
    }
    SceneEnv::load(iter);
}

// Divides two numbers of the C library's own format for printing floats.
// A number of the C library's own format for the conversion between floats and decimals: 64 binary digits, of which the
// highest is always set.
struct BtodNumber {
    u32 mExponent; // 0  with the sign on top, and below it a bit for zero, infinity and what is no number
    u32 mHigh;     // 4
    u32 mLow;      // 8
};

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _btod_ediv(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300720");

// Brings a result to 64 digits. Of the digits behind them, lost holds the first 32 (the lowest is also set if any digit
// after those is). rounding: 0 to the nearest, -1 down, all others up.
static BtodNumber round(u32 sign, s32 exponent, u64 mantissa, u32 lost, s32 rounding)
{
    if (exponent < 0) {                                                     // too small: the digits move down until the exponent is 0
        s32 shift = -exponent;
        bool isInexact = lost != 0;
        if (shift > 64) {
            isInexact = isInexact || mantissa != 0;
            lost = 0;
        } else if (shift == 64) {
            isInexact = isInexact || (u32)mantissa != 0;
            lost = mantissa >> 32;
        } else {
            isInexact = isInexact || (shift > 32 && (u32)mantissa << (64 - shift) != 0);
            lost = shift > 32 ? mantissa >> (shift - 32) : (u32)mantissa << (32 - shift);
        }
        mantissa = shift < 64 ? mantissa >> shift : 0;
        lost |= isInexact;
        exponent = 0;
    }

    bool isRoundedUp = rounding != -1;
    if (rounding == 0) isRoundedUp = lost > 0x80000000 || (lost == 0x80000000 && (mantissa & 1) != 0);
    if (lost != 0 && isRoundedUp) {
        ++mantissa;
        if (mantissa == 0) {
            mantissa = 0x8000000000000000;
            ++exponent;
        }
    }
    BtodNumber result = { exponent | sign, (u32)(mantissa >> 32), (u32)mantissa };
    return result;
}

static bool isNormal(const BtodNumber* number)
{
    return (number->mHigh & 0x80000000) != 0 && (number->mExponent & 0x40000000) == 0;
}

VALUE_IN_REGS BtodNumber _btod_ediv(const BtodNumber* a, const BtodNumber* b, s32 rounding)
{
    if (!isNormal(a) || !isNormal(b)) return *a;

    u64 divisor = (u64)b->mHigh << 32 | b->mLow;
    u64 rest = (u64)a->mHigh << 32 | a->mLow;
    s32 exponent = (a->mExponent & 0xFFFFFF) - (b->mExponent & 0xFFFFFF) + 0x3FFE;
    bool isDigit = rest >= divisor;                                         // the digit in front of the others
    if (isDigit) {
        rest -= divisor;
        ++exponent;
    }

    // Digit by digit: the 64 of the result and one more, which decides about the rounding.
    u64 mantissa = isDigit;
    for (s32 i = isDigit ? 1 : 0; i < 64; ++i) {
        bool carry = (rest >> 63) != 0;
        rest <<= 1;
        isDigit = carry || rest >= divisor;
        if (isDigit) rest -= divisor;
        mantissa = mantissa << 1 | isDigit;
    }
    bool isHalf = (rest >> 63) != 0 || rest << 1 >= divisor;
    bool isExact = rest == 0 || (isHalf && rest << 1 == divisor);
    u32 lost = (isHalf ? 0x80000000 : 0) | !isExact;
    return round((a->mExponent ^ b->mExponent) & 0x80000000, exponent, mantissa, lost, rounding);
}

// Multiplies two numbers of the C library's own format for printing floats.
// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _btod_emul(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300750");

VALUE_IN_REGS BtodNumber _btod_emul(const BtodNumber* a, const BtodNumber* b, s32 rounding)
{
    if (((a->mExponent | b->mExponent) & 0x40000000) != 0) return *a;

    // The product has 128 digits.
    u64 lowLow = (u64)a->mLow * b->mLow;
    u64 lowHigh = (u64)a->mLow * b->mHigh;
    u64 highLow = (u64)a->mHigh * b->mLow;
    u64 highHigh = (u64)a->mHigh * b->mHigh;
    u64 middle = (lowLow >> 32) + (u32)lowHigh + (u32)highLow;
    u64 mantissa = highHigh + (lowHigh >> 32) + (highLow >> 32) + (middle >> 32);
    u32 lost = (u32)middle | ((u32)lowLow != 0);

    s32 exponent = (a->mExponent & 0xFFFFFF) + (b->mExponent & 0xFFFFFF) - 0x3FFE;
    if ((mantissa >> 63) == 0) {
        mantissa = mantissa << 1 | lost >> 31;
        lost <<= 1;
        --exponent;
    }
    return round((a->mExponent ^ b->mExponent) & 0x80000000, exponent, mantissa, lost, rounding);
}

void AreaSceneEnv::reset()
{
    SceneEnv::reset();
    mDarkBackgroundKind = 0;
    copyText_00689894(&mDarkLight, "cmn_darkness.bch", -1);
    mAreaIdNum = 0;
}

void _printf_pre_padding(PrintfState* state)
{
    char padding = state->mFlags & cPrintfFlag_Zero ? '0' : ' ';
    if (state->mFlags & cPrintfFlag_Left) return;
    for (s32 left = state->mWidth; left > 0; --left) {
        state->put(padding);
        ++state->mCount;
    }
}

void _printf_post_padding(PrintfState* state)
{
    if ((state->mFlags & cPrintfFlag_Left) == 0) return;
    for (s32 left = state->mWidth; left > 0; --left) {
        state->put(' ');
        ++state->mCount;
    }
}

s32 _printf_truncate_signed(s32 value, PrintfState* state)
{
    if (state->mFlags & cPrintfFlag_Char) return (s8)value;
    if (state->mFlags & cPrintfFlag_Short) return (s16)value;
    return value;
}

u32 _printf_truncate_unsigned(u32 value, PrintfState* state)
{
    if (state->mFlags & cPrintfFlag_Char) return (u8)value;
    if (state->mFlags & cPrintfFlag_Short) return (u16)value;
    return value;
}

// The buffer holds the digits from the last to the first.
s32 _printf_int_common(PrintfState* state, s32 count, const char* prefix, s32 prefixLength)
{
    s32 minimum = 1;
    if (state->mFlags & cPrintfFlag_Precision) {
        minimum = state->mPrecision;
        state->mFlags &= ~cPrintfFlag_Zero;
    }
    s32 zeros = minimum > count ? minimum - count : 0;
    state->mWidth -= zeros + count + prefixLength;

    if ((state->mFlags & cPrintfFlag_Zero) == 0) _printf_pre_padding(state);
    for (s32 i = 0; i < prefixLength; ++i) {
        state->put(prefix[i]);
        ++state->mCount;
    }
    if (state->mFlags & cPrintfFlag_Zero) _printf_pre_padding(state);        // zeros go between the sign and the number
    while (zeros-- > 0) {
        state->put('0');
        ++state->mCount;
    }
    while (count-- > 0) {
        state->put(state->mBuffer[count]);
        ++state->mCount;
    }
    _printf_post_padding(state);
    return state->mFlags & cPrintfFlag_LongLong ? 2 : 1;                     // how many words of the arguments are used up
}

static const u8 cPrintfFlags[] = {                                           // from ' ' to '0'
    cPrintfFlag_Space, 0, 0, cPrintfFlag_Alternate, 0, 0, 0, 0, 0, 0, 0, cPrintfFlag_Plus, 0, cPrintfFlag_Left, 0, 0, cPrintfFlag_Zero
};

s32 __printf(PrintfState* state, va_list args)
{
    state->mCount = 0;
    for (;;) {
        s32 character = state->get();
        if (character == '\0') return state->mCount;
        if (character != '%') {
            state->put(character);
            ++state->mCount;
            continue;
        }

        u32 flags = 0;
        for (character = state->get(); character >= ' ' && character <= '0' && cPrintfFlags[character - ' '] != 0; character = state->get()) {
            flags |= cPrintfFlags[character - ' '];
        }
        if (flags & cPrintfFlag_Plus) flags &= ~cPrintfFlag_Space;

        state->mPrecision = 0;
        state->mWidth = 0;
        for (s32 i = 0; i < 2; ++i) {                                        // the width, and behind a point the precision
            s32& number = i == 0 ? state->mWidth : state->mPrecision;
            if (character == '*') {
                number = va_arg(args, s32);
                character = state->get();
                if (i == 1 && number < 0) flags &= ~cPrintfFlag_Precision;
            } else {
                for (; _is_digit(character); character = state->get()) number = number * 10 + character - '0';
            }
            if (i == 1 || character != '.') break;
            character = state->get();
            flags |= cPrintfFlag_Precision;
        }
        if (state->mWidth < 0) {
            state->mWidth = -state->mWidth;
            flags |= cPrintfFlag_Left;
        }
        if (flags & cPrintfFlag_Left) flags &= ~cPrintfFlag_Zero;

        switch (character) {
        case 'l':
            character = state->get();
            if (character == 'l') {
                flags |= cPrintfFlag_LongLong;
                character = state->get();
            } else {
                flags |= cPrintfFlag_Long;
            }
            break;
        case 'h':
            character = state->get();
            if (character == 'h') {
                flags |= cPrintfFlag_Char;
                character = state->get();
            } else {
                flags |= cPrintfFlag_Short;
            }
            break;
        case 'j':
            flags |= cPrintfFlag_LongLong;
            character = state->get();
            break;
        case 'L':
        case 't':
        case 'z':
            character = state->get();
            break;
        }
        if (character == '\0') return state->mCount;
        if (character >= 'A' && character <= 'Z') {
            flags |= cPrintfFlag_UpperCase;
            character += 'a' - 'A';
        }
        state->mFlags = flags;

        switch (_printf_percent(state, character, args)) {                   // how many words of the arguments it has used
        case 0:
            state->put(character);
            ++state->mCount;
            break;
        case 1:
            va_arg(args, s32);
            break;
        default:
            va_arg(args, s64);
            break;
        }
    }
}

s32 _wcrtomb(char* to, char16 character, s32* state)
{
    const u8* table = *__rt_ctype_table();
    if (table[0x101] == 1) {                                                 // a character set with more than one byte for some
        const s32* entry = (const s32*)(table + 0x107);                      // how far its function is from the entry itself
        return ((s32 (*)(char*, char16, s32*))((s32)entry + *entry))(to, character, state);
    }
    if (character > 0xFF || table[character] == 0) return -1;
    *to = character;
    return 1;
}

s32 _is_digit(s32 character)
{
    return character >= '0' && character <= '9';
}

ModelTexture::~ModelTexture()
{
    sead::ListImpl* list = mList;
    if (list) {
        mList = NULL;
        mNode.erase();
        list->mCount--;
    }
}

// The library's compiler has a keyword for functions that hand back a small structure in registers.
#define VALUE_IN_REGS __attribute__((swiftcall))

VALUE_IN_REGS extern BtodNumber _btod_d2e(u32 high, u32 low) __asm__("func_001138B4");
VALUE_IN_REGS extern BtodNumber _btod_ediv(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300720");
VALUE_IN_REGS extern BtodNumber _btod_emul(const BtodNumber* a, const BtodNumber* b, s32 rounding) __asm__("func_00300750");
extern BtodNumber _btod_etento(s32 exponent, s32 rounding) __asm__("func_00100584");
extern FpDigits _fp_digits(u8* digits, f64* value, s32 wanted, s32 isFixed) __asm__("func_003007D2");

// The decimal digits of a number, without its sign. wanted says how many, or with isFixed how many behind the point.
FpDigits _fp_digits(u8* digits, f64* value, s32 wanted, s32 isFixed)
{
    const s32 mostDigits = 17;
    // The same in two halves makes 1 of the lowest digit in a number of 64 bits: emul and ediv round it to an integer then.
    const s32 halfOfInteger = (0x3FFF + 63) / 2;

    u32 low = ((const u32*)value)[0];
    u32 high = ((const u32*)value)[1];
    s32 binaryExponent = high << 1 >> 21;
    if (binaryExponent == 0) binaryExponent = -1;

    s32 rounding = __ieee_status(0, 0) >> 22 & 3;                            // 0 to the nearest, 1 up, 2 down, 3 towards 0
    if ((s32)high < 0 && (rounding == 1 || rounding == 2)) rounding = 3 - rounding;
    if (rounding > 1) rounding = -1;

    FpDigits result;
    if ((high << 1 | low) == 0) {
        s32 count = 0;
        s32 exponent = -wanted - 1;
        if (isFixed != 1) {
            for (; count < wanted; ++count) digits[count] = '0';
            count = wanted;
            exponent = 0;
        }
        digits[count] = '\0';
        result.mIsFixed = isFixed;
        result.mExponent = exponent;
        result.mCount = count;
        return result;
    }

    s32 exponent = (binaryExponent - 1023) * 0x4D10 >> 16;                   // times log10(2), which may be one too few
    for (;;) {
        s32 shift = isFixed ? -wanted : exponent - wanted + 1;               // the power of 10 of the last digit
        BtodNumber power = _btod_etento(shift > 0 ? shift : -shift, shift > 0 ? -rounding : rounding);
        BtodNumber number = _btod_d2e(high, low);
        number.mExponent -= halfOfInteger;
        if (shift > 0) {
            power.mExponent += halfOfInteger;
            number = _btod_ediv(&number, &power, rounding);
        } else {
            power.mExponent -= halfOfInteger;
            number = _btod_emul(&number, &power, rounding);
        }
        u64 rest = (u64)number.mHigh << 32 | number.mLow;
        if ((number.mExponent & 0xFFFF) != 0) rest = 0x7FFFFFFFFFFFFFFF;     // too large for 64 bits

        if (!isFixed) {
            for (s32 i = wanted - 1; i >= 0; --i, rest /= 10) digits[i] = '0' + rest % 10;
            if (rest != 0) {
                ++exponent;
            } else if (digits[0] == '0') {
                --exponent;
            } else {
                result.mCount = wanted;
                result.mExponent = exponent;
                break;
            }
        } else {
            s32 count = 0;
            for (; rest != 0 && count < mostDigits; rest /= 10) digits[count++] = '0' + rest % 10;
            if (rest == 0) {
                for (s32 i = 0, j = count - 1; i < j; ++i, --j) {
                    u8 digit = digits[j];
                    digits[j] = digits[i];
                    digits[i] = digit;
                }
                result.mCount = count;
                result.mExponent = count - wanted - 1;
                break;
            }
            wanted = mostDigits;                                             // more than there can be: only the first ones
            isFixed = false;
        }
    }
    digits[result.mCount] = '\0';
    result.mIsFixed = isFixed;
    return result;
}

s32 _printf_fp_dec_real(PrintfState* state, s32 conversion, va_list args)
{
    const s32 infinite = 3;
    const s32 notANumber = 7;
    const s32 mostDigits = 17;
    const s32 noExponent = 0x80000000;

    f64 value = va_arg(args, f64);
    s32 kind = __ARM_fpclassify(((const s32*)&value)[0], ((const s32*)&value)[1]);
    s32 sign = '\0';
    if (((const s32*)&value)[1] < 0) {
        sign = '-';
    } else if (state->mFlags & cPrintfFlag_Plus) {
        sign = '+';
    } else if (state->mFlags & cPrintfFlag_Space) {
        sign = ' ';
    }
    if (kind == infinite || kind >= notANumber) {
        _printf_fp_infnan(state, conversion, kind, sign);
        return 2;
    }

    s32 precision = state->mFlags & cPrintfFlag_Precision ? state->mPrecision : 6;
    char digits[32];
    FpDigits found;
    s32 length = 0;                                                          // how many digits are printed
    s32 point = 0;                                                           // how many of them are in front of the point
    s32 first = 0;                                                           // where they start: zeros where digits has none
    s32 exponent = noExponent;
    switch (conversion) {
    case 'e':
        found = _fp_digits((u8*)digits, &value, precision < mostDigits ? precision + 1 : mostDigits, false);
        length = precision + 1;
        point = 1;
        exponent = found.mExponent;
        break;
    case 'f':
        found = _fp_digits((u8*)digits, &value, precision, true);
        length = found.mIsFixed ? found.mCount : found.mExponent + precision + 1;
        if (length <= precision) {
            first = length - precision - 1;
            length = precision + 1;
        }
        point = length - precision;
        break;
    case 'g':
        if (precision < 1) precision = 1;
        found = _fp_digits((u8*)digits, &value, precision > mostDigits ? mostDigits : precision, false);
        length = precision;
        if ((state->mFlags & cPrintfFlag_Alternate) == 0) {
            if (found.mCount < length) length = found.mCount;
            while (length > 1 && digits[length - 1] == '0') --length;
        }
        if (found.mExponent >= precision || found.mExponent < -4) {
            point = 1;
            exponent = found.mExponent;
        } else {
            if (found.mExponent <= 0) {
                first = found.mExponent;
                length -= found.mExponent;
            } else if (length < found.mExponent + 1) {
                length = found.mExponent + 1;
            }
            point = found.mExponent - first + 1;
        }
        break;
    }
    if ((state->mFlags & cPrintfFlag_Alternate) == 0 && point >= length) point = -1;      // nothing behind it

    char buffer[8];
    char* const end = buffer + sizeof(buffer) - 1;
    char* text = end;
    *text = '\0';
    if (exponent != noExponent) {
        char exponentSign = '+';
        if (exponent < 0) {
            exponent = -exponent;
            exponentSign = '-';
        }
        for (s32 least = 2; least > 0 || exponent != 0; --least, exponent /= 10) *--text = '0' + exponent % 10;
        *--text = exponentSign;
        *--text = state->mFlags & cPrintfFlag_UpperCase ? 'E' : 'e';
    }

    state->mWidth -= (sign != '\0') + length + (point >= 0) + (end - text);
    if ((state->mFlags & cPrintfFlag_Zero) == 0) _printf_pre_padding(state);
    if (sign != '\0') {
        state->put(sign);
        ++state->mCount;
    }
    if (state->mFlags & cPrintfFlag_Zero) _printf_pre_padding(state);
    for (; length > 0; --length, ++first) {
        state->put(first >= 0 && first < found.mCount ? digits[first] : '0');
        ++state->mCount;
        if (--point == 0) {
            const s32* numeric = __rt_locale()->mNumeric;                    // starts with where the text of the point is
            state->put(((const char*)numeric)[*numeric]);
            ++state->mCount;
        }
    }
    while (text < end) {
        state->put(*text++);
        ++state->mCount;
    }
    _printf_post_padding(state);
    return 2;
}

AreaSceneEnv::AreaSceneEnv()
{
    field<s32>(this, 0x588) = (s32)data_006F5C98;
    mAreaIdNum = 0;
    mAreaIdNumMax = 32;
    mAreaIds = NULL;
    if (mAreaIdBuffer) mAreaIds = &mAreaIdBuffer[0];
}
