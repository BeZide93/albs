#include "Library/StringParse.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/StringIterator.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006F5978[];

// A base of 0 or less: as the number's prefix says.
bool parseS32(s32* out, const sead::SafeString& text, s32 base)
{
    return parseS32Impl(out, text, base);
}

bool parseS32Impl(s32* out, const sead::SafeString& text, s32 base)
{
    s32 sign;
    s32 magnitude[3];
    sead::StringIterator it;
    s32 usedBase;
    s32 isParsed;
    s32 digit;
    sead::SafeString* string;
    s32 index;
    const char* p;
    s32 i;
    s32 letter;
    it.unk18 = (S_006875B0*)out;
    it.unk1C = (sead::SafeString*)&text;
    usedBase = base;
    it.mIndex = 0;
    it.unk0 = (s32)data_006F5978;
    it.mString = (sead::SafeString*)&text;
    parseSign(&sign, &it);
    if (usedBase <= 0) {
        isParsed = parseBase(&usedBase, &it, text);
        if (isParsed == 0) return isParsed;
    }
    s32 radix = usedBase;
    s32 v5 = 0;
    if (radix == 0xA) {
        s32 decimal = 0;
        s32 signValue = sign;
        s32 hasDecimal = decimal;
    L39:;
        for (;;) {
            string = it.mString;
            index = it.mIndex;
            p = string->cstr();
            i = 0;
            while (p[i] != 0) {
                i++;
                if (i <= 0x40000) continue;
            L49:;
                i = v5;
            L4A:;
                letter = (s8)*(index >= 0 && i >= index ? &string->mStringTop[index] : (const char*)data_006C57E0);
                if (letter > 0x39 || letter - 0x30 < 0) goto L6C;
                if (decimal >= (0x7FFFFFFF >> 0x1F) + (s32)(s32)0xF3333334 && 0xCCCCCCC >= decimal) {
                    s32 tens = decimal * 0xA;
                    if (signValue >= 0) {
                        if (0x7FFFFFFF - (letter - 0x30) < tens) goto L71;
                    } else if (letter + 0x7FFFFFD0 > tens) {
                        goto L71;
                    }
                    hasDecimal = 1;
                    decimal = signValue * (letter - 0x30) + tens;
                    it.mIndex++;
                    goto L39;
                }
            L71:;
                isParsed = v5;
                return isParsed;
            }
            if (i <= 0x40000) goto L4A;
            goto L49;
        }
    L6C:;
        if (hasDecimal == 0) goto L71;
        v5 = 1;
        if (!out) goto L71;
        *out = decimal;
        goto L71;
    }
    s32 number = 0;
    s32 hasDigits = number;
    field<s32>(magnitude, 0x4) = (u32)-1 / (u32)radix;
L21:;
    for (;;) {
        sead::SafeString* string2 = it.mString;
        s32 index2 = it.mIndex;
        const char* p2 = string2->cstr();
        s32 j = 0;
        for (;;) {
            if (p2[j] != 0) {
                j++;
                if (j <= 0x40000) continue;
                break;
            }
            if (j > 0x40000) break;
        L77:;
            s32 lower = (s8)tolower((s8)*(index2 >= 0 && j >= index2 ? &string2->mStringTop[index2] : (const char*)data_006C57E0));
            if (lower <= 0x39) {
                digit = lower - 0x30;
            } else {
                if ((u32)(lower - 0x61) > 5) goto L97;
                digit = lower - 0x57;
            }
            if (digit < 0 || radix <= digit) goto L97;
            if ((u32)number <= (u32)field<s32>(magnitude, 0x4)) {
                s32 product = number * radix;
                if ((u32)product <= (u32)(-1 - digit)) {
                    number = product + digit;
                    hasDigits = 1;
                    it.mIndex++;
                    goto L21;
                }
            }
            return false;
        }
        j = v5;
        goto L77;
    }
L97:;
    if (hasDigits == 0) return false;
    if ((s32)magnitude != 0) field<s32>(magnitude, 0x0) = number;
    *out = field<s32>(magnitude, 0x0) * sign;
    return true;
}

bool parseU32(u32* out, const sead::SafeString& text, s32 base)
{
    return parseU32Impl(out, text, base);
}

bool parseU32Impl(u32* out, const sead::SafeString& text, s32 base)
{
    s32 sign;
    s32 magnitude[3];
    sead::StringIterator it;
    s32 usedBase;
    s32 isParsed;
    s32 digit;
    sead::SafeString* string;
    s32 index;
    const char* p;
    s32 i;
    s32 letter;
    it.unk18 = (S_006875B0*)out;
    it.unk1C = (sead::SafeString*)&text;
    usedBase = base;
    it.mIndex = 0;
    it.unk0 = (s32)data_006F5978;
    it.mString = (sead::SafeString*)&text;
    parseSign(&sign, &it);
    if (usedBase <= 0) {
        isParsed = parseBase(&usedBase, &it, text);
        if (isParsed == 0) return isParsed;
    }
    s32 radix = usedBase;
    s32 v5 = 0;
    if (radix == 0xA) {
        s32 decimal = 0;
        s32 signValue = sign;
        s32 hasDecimal = decimal;
        s32 v9 = decimal;
        s32 v10 = decimal;
    L38:;
        for (;;) {
            string = it.mString;
            index = it.mIndex;
            p = string->cstr();
            i = 0;
            while (p[i] != 0) {
                i++;
                if (i <= 0x40000) continue;
            L48:;
                i = v5;
            L49:;
                letter = (s8)*(index >= 0 && i >= index ? &string->mStringTop[index] : (const char*)data_006C57E0);
                if (letter > 0x39 || letter - 0x30 < 0) goto L6B;
                if ((u32)decimal >= (u32)v9 && 0x19999999 >= (u32)decimal) {
                    s32 tens = decimal * 0xA;
                    if (signValue >= 0) {
                        if ((u32)(-1 - (letter - 0x30)) < (u32)tens) goto L70;
                    } else if ((u32)(v10 + letter - 0x30) > (u32)tens) {
                        goto L70;
                    }
                    hasDecimal = 1;
                    decimal = signValue * (letter - 0x30) + tens;
                    it.mIndex++;
                    goto L38;
                }
            L70:;
                isParsed = v5;
                return isParsed;
            }
            if (i <= 0x40000) goto L49;
            goto L48;
        }
    L6B:;
        if (hasDecimal == 0) goto L70;
        v5 = 1;
        if (!out) goto L70;
        *out = decimal;
        goto L70;
    }
    s32 number = 0;
    s32 hasDigits = number;
    field<s32>(magnitude, 0x4) = (u32)-1 / (u32)radix;
L21:;
    for (;;) {
        sead::SafeString* string2 = it.mString;
        s32 index2 = it.mIndex;
        const char* p2 = string2->cstr();
        s32 j = 0;
        for (;;) {
            if (p2[j] != 0) {
                j++;
                if (j <= 0x40000) continue;
                break;
            }
            if (j > 0x40000) break;
        L76:;
            s32 lower = (s8)tolower((s8)*(index2 >= 0 && j >= index2 ? &string2->mStringTop[index2] : (const char*)data_006C57E0));
            if (lower <= 0x39) {
                digit = lower - 0x30;
            } else {
                if ((u32)(lower - 0x61) > 5) goto L96;
                digit = lower - 0x57;
            }
            if (digit < 0 || radix <= digit) goto L96;
            if ((u32)number <= (u32)field<s32>(magnitude, 0x4)) {
                s32 product = number * radix;
                if ((u32)product <= (u32)(-1 - digit)) {
                    number = product + digit;
                    hasDigits = 1;
                    it.mIndex++;
                    goto L21;
                }
            }
            return false;
        }
        j = v5;
        goto L76;
    }
L96:;
    if (hasDigits == 0) return false;
    if ((s32)magnitude != 0) field<s32>(magnitude, 0x0) = number;
    *out = field<s32>(magnitude, 0x0) * sign;
    return true;
}

bool parseF32(f32* out, const sead::SafeString& text)
{
    return parseF32Impl(out, text);
}

bool parseF32Impl(f32* out, const sead::SafeString& text)
{
    s32 it[3];
    s32 sign;
    field<s32>(it, 0x8) = 0;
    field<s32>(it, 0x4) = (s32)&text;
    field<s32>(it, 0x0) = (s32)data_006F5978;
    parseSign(&sign, (sead::StringIterator*)it);
    f32 fraction = 0.0f;
    s32 signValue = sign;
    s32 hasDigits = 0;
    f32 number = fraction;
    s32 v4 = hasDigits;
L16:;
    for (;;) {
        sead::SafeString* safeString = (sead::SafeString*)field<s32>(it, 0x4);
        s32 v5 = field<s32>(it, 0x8);
        const char* p = safeString->cstr();
        s32 i = 0;
        for (;;) {
            if (p[i] != 0) {
                i++;
                if (i <= 0x40000) continue;
                break;
            }
            if (i > 0x40000) break;
        L27:;
            s32 letter = (s8)*(v5 >= 0 && i >= v5 ? &safeString->mStringTop[v5] : (const char*)data_006C57E0);
            if (letter > 0x39 || letter - 0x30 < 0) goto L4D;
            if (!(number < -3.4028235e37f) && !(3.4028235e37f < number)) {
                f32 tens = number * 10.0f;
                f32 digit = (f32)(letter - 0x30);
                if (signValue >= 0) {
                    if (3.40282347e38f - digit < tens) return false;
                } else if (-3.40282347e38f + digit > tens) {
                    return false;
                }
                hasDigits = 1;
                field<s32>(it, 0x8)++;
                number = (f32)(signValue * (letter - 0x30)) + tens;
                goto L16;
            }
            return false;
        }
        i = v4;
        goto L27;
    }
L4D:;
    if (hasDigits == 0) return false;
    if (out) *out = number;
    sead::SafeString* safeString2 = (sead::SafeString*)field<s32>(it, 0x4);
    s32 v7 = field<s32>(it, 0x8);
    const char* p2 = safeString2->cstr();
    s32 j = 0;
    while (p2[j] != 0) {
        j++;
        if (j <= 0x40000) continue;
    L66:;
        j = v4;
    L67:;
        const char* p3 = v7 >= 0 && j >= v7 ? &safeString2->mStringTop[v7] : (const char*)data_006C57E0;
        if (*p3 == 0x2E) {
            f32 divisor = 1.0f;
            s32 fractionIndex = field<s32>(it, 0x8) + 1;
            s32 v9 = fractionIndex;
            f32 whole = *out;
            f32 signRate = (f32)sign;
        L76:;
            for (;;) {
                sead::SafeString* safeString3 = (sead::SafeString*)field<s32>(it, 0x4);
                s32 v10 = fractionIndex;
                const char* p4 = safeString3->cstr();
                s32 k = 0;
                while (p4[k] != 0) {
                    k++;
                    if (k <= 0x40000) continue;
                L87:;
                    k = v4;
                L88:;
                    s32 fractionLetter = (s8)*(v10 >= 0 && k >= v10 ? &safeString3->mStringTop[v10] : (const char*)data_006C57E0);
                    if (fractionLetter > 0x39 || fractionLetter - 0x30 < 0) goto L9B;
                    divisor *= 10.0f;
                    fractionIndex = v9 + 1;
                    v9 = fractionIndex;
                    fraction = fraction * 10.0f + signRate * (f32)(fractionLetter - 0x30);
                    goto L76;
                }
                if (k <= 0x40000) goto L88;
                goto L87;
            }
        L9B:;
            if (bits(divisor) != 0x3F800000) {
                f32 total = fraction / divisor + whole;
                if (out) *out = total;
            }
        }
        return true;
    }
    if (j <= 0x40000) goto L67;
    goto L66;
}

Actor* castToActor(ActorBase* actor)
{
    Actor* actor2 = sead::DynamicCast<Actor>(actor);
    return actor2 ? actor2 : actor2;
}
