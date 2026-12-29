#include "Sound/MmlParserParse.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Raw.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/MmlArgType.hpp"
#include "Sound/MmlParser.hpp"
#include "Sound/MmlSequenceTrack.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SoundUtil.hpp"
#include "Types.hpp"

// Executes one command of the sequence; 1 at the track's end. The bytes 0xA0 to 0xA5 before a command change where its arguments come from (random, variable) or make it conditional (0xA2).
s32 nw::snd::internal::driver::MmlParser::parse(nw::snd::internal::driver::MmlSequenceTrack* track, bool playsNotes)
{
    s32 commandByte;
    s32 arg8;
    s32 result;
    s32 exValue;
    s32 argType = 0;
    s32 secondArgType = argType;
    nw::snd::internal::driver::SequenceSoundPlayer* player = track->mPlayer;
    u8* currentAddress = track->mCurrentAddress;
    s32 hasArgType = argType;
    s32 isExecuted = 1;
    track->mCurrentAddress = &currentAddress[1];
    u8 command = *currentAddress;
    if (command == 0xA2) {
        track->mCurrentAddress = &currentAddress[2];
        command = currentAddress[1];
        isExecuted = track->mCompareFlag ? 1 : 0;
    }
    if (command == 0xA3) {
        u8* currentAddress3 = track->mCurrentAddress;
        secondArgType = 2;
        track->mCurrentAddress = &currentAddress3[1];
        command = *currentAddress3;
    } else if (command == 0xA4) {
        u8* currentAddress4 = track->mCurrentAddress;
        secondArgType = 4;
        track->mCurrentAddress = &currentAddress4[1];
        command = *currentAddress4;
    } else if (command == 0xA5) {
        u8* currentAddress5 = track->mCurrentAddress;
        secondArgType = 5;
        track->mCurrentAddress = &currentAddress5[1];
        command = *currentAddress5;
    }
    if (command == 0xA0) {
        u8* currentAddress6 = track->mCurrentAddress;
        track->mCurrentAddress = &currentAddress6[1];
        command = *currentAddress6;
        argType = 4;
    } else {
        if (command != 0xA1) goto L43;
        u8* currentAddress7 = track->mCurrentAddress;
        track->mCurrentAddress = &currentAddress7[1];
        command = *currentAddress7;
        argType = 5;
    }
    hasArgType = 1;
L43:;
    if ((command & 128) == 0) {
        u8* currentAddress8 = track->mCurrentAddress;
        if (hasArgType == 0) argType = 3;
        track->mCurrentAddress = &currentAddress8[1];
        u8 velocity = *currentAddress8;
        s32 length = readArg(&track->mCurrentAddress, player, track, (MmlArgType)argType);
        s32 key = track->mTranspose + command;
        if (isExecuted != 0) {
            if (!track->mIsMuted && playsNotes) noteOnCommandProc(track, usat<7>(key), velocity, length <= 0 ? -1 : length, track->mIsTie);
            if (track->mIsNoteWait) {
                track->mWait = length;
                if (length == 0) track->mIsNoteFinishWait = true;
            }
        }
    } else {
        s32 arg = 0;
        s32 secondArg = arg;
        switch (((command & 0xF0) >> 4) - 8) {
        case 0:
            commandByte = command;
            if (commandByte == 0x88) {
                u8* currentAddress9 = track->mCurrentAddress;
                track->mCurrentAddress = &currentAddress9[1];
                u8 trackNo = *currentAddress9;
                track->mCurrentAddress = &currentAddress9[2];
                s32 v13 = currentAddress9[1] << 8;
                track->mCurrentAddress = &currentAddress9[3];
                s32 v14 = currentAddress9[2] | v13;
                track->mCurrentAddress = &currentAddress9[4];
                s32 trackOffset = currentAddress9[3] | v14 << 8;
                if (isExecuted == 0) goto L114;
                commandProc(track, command, trackNo, trackOffset);
                goto L114;
            }
            if (commandByte >= 0x88) {
                if (command == 0x89) {
                    u8* currentAddress10 = track->mCurrentAddress;
                    track->mCurrentAddress = &currentAddress10[1];
                    s32 v18 = *currentAddress10 << 8;
                    track->mCurrentAddress = &currentAddress10[2];
                    s32 v19 = currentAddress10[1] | v18;
                    track->mCurrentAddress = &currentAddress10[3];
                    arg = currentAddress10[2] | v19 << 8;
                    if (isExecuted == 0) goto L114;
                } else {
                    if (command != 0x8A) goto L114;
                    u8* currentAddress11 = track->mCurrentAddress;
                    track->mCurrentAddress = &currentAddress11[1];
                    s32 v20 = *currentAddress11 << 8;
                    track->mCurrentAddress = &currentAddress11[2];
                    s32 v21 = currentAddress11[1] | v20;
                    track->mCurrentAddress = &currentAddress11[3];
                    arg = currentAddress11[2] | v21 << 8;
                    if (isExecuted == 0) goto L114;
                }
            } else {
                if (command == 128) {
                    if (hasArgType == 0) argType = 3;
                    s32 wait = readArg(&track->mCurrentAddress, player, track, (MmlArgType)argType);
                    if (isExecuted == 0) goto L114;
                    track->mWait = wait;
                    goto L114;
                }
                if (command != 0x81) goto L114;
                if (hasArgType == 0) argType = 3;
                arg = readArg(&track->mCurrentAddress, player, track, (MmlArgType)argType);
                if (isExecuted == 0) goto L114;
            }
            break;
        case 1:
            if (isExecuted == 0) goto L114;
            break;
        case 3: case 4: case 5:
            if (hasArgType == 0) argType = 1;
            arg8 = (u8)readArg(&track->mCurrentAddress, player, track, (MmlArgType)argType);
            if (secondArgType != 0) secondArg = readArg(&track->mCurrentAddress, player, track, (MmlArgType)secondArgType);
            if (isExecuted == 0) goto L114;
            arg = command != 0xC3 && command != 0xC4 ? arg8 : (s8)arg8;
            break;
        case 6:
            if (hasArgType == 0) argType = 2;
            arg = (s16)readArg(&track->mCurrentAddress, player, track, (MmlArgType)argType);
            if (isExecuted == 0) goto L114;
            break;
        case 7:
            if (command == 0xF0) {
                u8* currentAddress12 = track->mCurrentAddress;
                track->mCurrentAddress = &currentAddress12[1];
                u8 exCommand = *currentAddress12;
                if ((exCommand & 0xF0) != 0xA0) {
                    if ((exCommand & 0xF0) < 0xA0) {
                        if ((exCommand & 0xF0) != 128 && (exCommand & 0xF0) != 0x90) goto L114;
                        track->mCurrentAddress = &currentAddress12[2];
                        u8 variableNo = currentAddress12[1];
                        if (hasArgType == 0) argType = 2;
                        s32 exArg = (s16)readArg(&track->mCurrentAddress, player, track, (MmlArgType)argType);
                        if (isExecuted == 0) goto L114;
                        commandProc(track, exCommand + 0xF000, variableNo, exArg);
                        goto L114;
                    }
                    if ((exCommand & 0xF0) != 0xB0) {
                        if ((exCommand & 0xF0) != 0xE0) goto L114;
                        if (hasArgType == 0) argType = 2;
                        exValue = (u16)readArg(&track->mCurrentAddress, player, track, (MmlArgType)argType);
                        if (isExecuted == 0) goto L114;
                        goto L157;
                    }
                }
                track->mCurrentAddress = &currentAddress12[2];
                exValue = currentAddress12[1];
                if (isExecuted == 0) goto L114;
            L157:;
                commandProc(track, exCommand + 0xF000, exValue, secondArg);
                goto L114;
            }
            if (command == 0xFE) {
                track->mCurrentAddress = &track->mCurrentAddress[2];
                goto L114;
            }
            if (command == 0xFF) {
                if (isExecuted == 0) goto L114;
                result = 1;
                return result;
            }
            if (isExecuted == 0) goto L114;
            break;
        case 2: default:
            goto L114;
        }
        commandProc(track, command, arg, secondArg);
    }
L114:;
    result = 0;
    return result;
}

// Reads an argument the way its type says: from the sequence itself, as a random number between two limits, or from a variable.
s32 nw::snd::internal::driver::MmlParser::readArg(u8** address, nw::snd::internal::driver::SequenceSoundPlayer* player, nw::snd::internal::driver::MmlSequenceTrack* track, MmlArgType type)
{
    u8* address2;
    u8* address3;
    s32 v;
    u8* address4;
    u8 byte3;
    u8* address8;
    u8 variableNo;
    s16* variable;
    u8* address7;
    s32 v4;
    s32 max;
    s32 v2;
    s32 min;
    s32 value = 0;
    switch (type) {
    case cMmlArgType_U8:
        address2 = *address;
        *address = &address2[1];
        value = *address2;
        break;
    case cMmlArgType_S16:
        address3 = *address;
        *address = &address3[1];
        v = 0xFFFF & *address3 << 8;
        *address = &address3[2];
        value = address3[1] | v;
        break;
    case cMmlArgType_VariableLength:
        address4 = *address;
        *address = &address4[1];
        byte3 = *address4;
        value = byte3 & 0x7F | 0;
        if ((byte3 & 128) != 0) {
            do {
                u8* address5 = *address;
                *address = &address5[1];
                byte3 = *address5;
                value = byte3 & 0x7F | value << 7;
                if ((byte3 & 128) == 0) break;
                u8* address6 = *address;
                *address = &address6[1];
                byte3 = *address6;
                value = byte3 & 0x7F | value << 7;
            } while ((byte3 & 128) != 0);
        }
        break;
    case cMmlArgType_Random:
        address7 = *address;
        *address = &address7[1];
        v2 = 0xFFFF & *address7 << 8;
        *address = &address7[2];
        min = (s16)(address7[1] | v2);
        *address = &address7[3];
        v4 = 0xFFFF & address7[2] << 8;
        *address = &address7[4];
        max = (s16)(v4 | address7[3]);
        value = min + ((max - min + 1) * nw::snd::internal::Util::calcRandom() >> 16);
        break;
    case cMmlArgType_Variable:
        address8 = *address;
        *address = &address8[1];
        variableNo = *address8;
        if (variableNo >= 32) {
            if (variableNo >= 0x30) break;
            variable = track->getVariable(variableNo - 32);
        } else {
            variable = player->getVariable(variableNo);
        }
        if (variable) value = *variable;
        break;
    case cMmlArgType_None: default:
        break;
    }
    return value;
}

void* nw::snd::internal::BankFileReader::getInfoBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 index = block;
    if (blockCount > 0) {
        while (field<u16>(file, index * 12 + 0x14) != 0x5800) {
            index++;
            if (blockCount <= index) return (void*)block;
        }
        s32 v3 = index * 3;
        if ((s32)((u8*)file + v3 * 4 + 0x14) != 0) {
            s32 offset = field<s32>(file, v3 * 4 + 0x18);
            if (offset != 0) block = (s32)((u8*)file + offset);
        }
    }
    return (void*)block;
}
