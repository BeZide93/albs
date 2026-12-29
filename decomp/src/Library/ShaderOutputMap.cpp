#include "Library/ShaderOutputMap.hpp"

#include "Gfx/PrimitiveRenderer.hpp"
#include "Library/Gfx/Shader.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Tells the rasterizer which output registers hold the position, color, texture coordinates and so on, and connects the vertex and geometry programs.
u32* nn::gr::Shader::makeOutputMapCommand(u32* command, s32 vertexProgram, s32 geometryProgram)
{
    s32 b2b0[159];
    s32 v6;
    s32 v7;
    u32* p8;
    u32* p7;
    s32 lastProgram = vertexProgram;
    s32 v2 = mGeometryProgram;
    b2b0[149] = 0;
    if (v2 >= 0) {
        lastProgram = geometryProgram;
        b2b0[149] = 1;
    }
    b2b0[130] = 0;
    s32 clockMask = 0;
    b2b0[148] = 0;
    b2b0[150] = 0;
    s32 v4 = b2b0[149];
    b2b0[140] = 0;
    b2b0[151] = (s32)((u8*)this + vertexProgram * 4);
    s32 programs = mPrograms[lastProgram];
    b2b0[141] = programs;
    if (v4 != 0) {
        u8 v5 = field<u8>(programs, 0x7);
        programs = b2b0[141];
        if (v5 != 0) {
            s32 v10 = 0;
            s32 v11 = field<s32>(programs, 0x28);
            s32 v12 = v10;
            b2b0[146] = field<s32>(b2b0[151], 0xC);
            b2b0[143] = b2b0[141] + v11;
            s32 v13 = b2b0[146];
            b2b0[138] = v13 + field<s32>(v13, 0x28);
            s32 v14 = v10;
            if (field<s32>(b2b0[141], 0x2C) != 0) {
                do {
                    s32 v15 = b2b0[143] + (v14 << 3);
                    u16 v16 = field<u16>(v15, 0x0);
                    if (v16 < 9 && v16 != 7) {
                        s32 v17 = field<s32>(b2b0[146], 0x2C);
                        if (v17 != 0) {
                            s32 v18 = b2b0[138];
                            s32 i = 0;
                            s32 v19 = v18 + (v14 << 3);
                            b2b0[144] = lsl(1, v14);
                            do {
                                u16 v20 = field<u16>(v19, 0x0);
                                if (v20 < 9 && v20 != 7) {
                                    u16 v21 = field<u16>(v15, 0x0);
                                    if (v21 == field<u16>(v18, 0x0)) {
                                        s32 v22 = b2b0[140];
                                        v12 |= lsl(1, i);
                                        s32 v23 = (s32)&b2b0[v22 * 2 + 2];
                                        field<u16>(v23, 0x0) = v21;
                                        field<u16>(v23, 0x2) = v22;
                                        u16 v24 = field<u16>(v15, 0x4);
                                        v10 |= b2b0[144];
                                        b2b0[140]++;
                                        field<u16>(v23, 0x4) = v24;
                                    }
                                }
                                v17--;
                                v18 += 8;
                                i++;
                            } while (v17 != 0);
                        }
                    }
                    v14++;
                } while ((u32)field<s32>(b2b0[141], 0x2C) > (u32)v14);
            }
            s32 v25 = field<s32>(b2b0[141], 0x2C);
            if (v25 != 0) {
                s32 v26 = b2b0[143];
                s32 j = 0;
                s32 v27 = v26 + 4;
                do {
                    if ((v10 & lsl(1, j)) == 0) {
                        u16 v28 = field<u16>(v26, 0x0);
                        if (v28 < 9 && v28 != 7) {
                            s32 v29 = b2b0[140];
                            s32 v30 = (s32)&b2b0[v29 * 2 + 2];
                            b2b0[140] = v29 + 1;
                            field<u16>(v30, 0x0) = v28;
                            field<u16>(v30, 0x2) = v29;
                            field<u16>(v30, 0x4) = field<u16>(v27, 0x0);
                        }
                    }
                    v25--;
                    v26 += 8;
                    v27 += 8;
                    j++;
                } while (v25 != 0);
            }
            s32 v31 = field<s32>(b2b0[146], 0x2C);
            if (v31 == 0) goto LBC;
            s32 v32 = b2b0[138];
            s32 k = 0;
            s32 v33 = v32 + 4;
            for (;;) {
                if ((v12 & lsl(1, k)) == 0) {
                    u16 v34 = field<u16>(v32, 0x0);
                    if (v34 < 9 && v34 != 7) {
                        s32 v35 = b2b0[140];
                        s32 v36 = (s32)&b2b0[v35 * 2 + 2];
                        b2b0[140] = v35 + 1;
                        field<u16>(v36, 0x0) = v34;
                        field<u16>(v36, 0x2) = v35;
                        field<u16>(v36, 0x4) = field<u16>(v33, 0x0);
                    }
                }
                v31--;
                v32 += 8;
                v33 += 8;
                k++;
                if (v31 == 0) goto LBC;
            }
        }
    }
    v6 = field<s32>(programs, 0x28) + programs;
    v7 = field<s32>(programs, 0x2C);
    if (v7 != 0) {
        s32* p = (s32*)(v6 - 8);
        s32* p2 = (s32*)b2b0;
        if ((v7 & 1) != 0) {
            s32* p3 = &p2[2];
            s32* p4 = &p[2];
            p2 = p3;
            p = p4;
            copyTwoWords(p3, p4);
        }
        s32 v8 = field<s32>(b2b0[141], 0x2C);
        s32 v9 = (u32)v8 >> 1;
        if (v9 != 0) {
            do {
                copyTwoWords(&p2[2], &p[2]);
                s32* p5 = &p2[4];
                s32* p6 = &p[4];
                p2 = p5;
                p = p6;
                copyTwoWords(p5, p6);
                v9--;
            } while (v9 != 0);
        }
    }
    b2b0[140] = field<s32>(b2b0[141], 0x2C);
LBC:;
    for (s32 outputRegister = 0; outputRegister < 7; outputRegister++) {
        s32 n = 0;
        b2b0[outputRegister + 131] = 0x1F1F1F1F;
        if (b2b0[140] > 0) {
            do {
                s32 v37 = (s32)&b2b0[n * 2 + 2];
                s32 usedComponents = 0;
                u16 componentMask = field<u16>(v37, 0x4);
                u16 outputType = field<u16>(v37, 0x0);
                u16 entryRegister = field<u16>(v37, 0x2);
                s32 component = usedComponents;
                while (entryRegister == outputRegister && component < 4) {
                    if ((componentMask & lsl(1, component)) != 0) {
                        s32 semantic = 0x1F;
                        switch (outputType) {
                        case 0:
                            semantic = usedComponents;
                            usedComponents++;
                            if (usedComponents != 2) goto L105;
                            clockMask |= 1;
                            goto L105;
                        case 1:
                            clockMask |= 0x1000000;
                            semantic = usedComponents + 4;
                            break;
                        case 2:
                            clockMask |= 2;
                            semantic = usedComponents + 8;
                            break;
                        case 3:
                            if ((u32)usedComponents < 2) {
                                semantic = usedComponents + 0xC;
                                usedComponents++;
                            }
                            clockMask |= 0x100;
                            b2b0[148] = 1;
                            goto L105;
                        case 4:
                            semantic = 16;
                            clockMask |= 0x10000;
                            b2b0[148] = 1;
                            goto L105;
                        case 5:
                            if ((u32)usedComponents < 2) {
                                semantic = usedComponents + 0xE;
                                usedComponents++;
                            }
                            clockMask |= 0x200;
                            b2b0[148] = 1;
                            goto L105;
                        case 6:
                            if ((u32)usedComponents < 2) {
                                semantic = usedComponents + 0x16;
                                usedComponents++;
                            }
                            clockMask |= 0x400;
                            b2b0[148] = 1;
                            goto L105;
                        case 8:
                            if ((u32)usedComponents < 3) {
                                semantic = usedComponents + 0x12;
                                usedComponents++;
                            }
                            clockMask |= 0x1000000;
                            goto L105;
                        case 7: default:
                            goto L105;
                        }
                        usedComponents++;
                    L105:;
                        b2b0[outputRegister + 131] = lsl(semantic, component << 3) | b2b0[outputRegister + 131] & ~lsl(0xFF, component << 3);
                    }
                    component++;
                }
                n++;
            } while (b2b0[140] > n);
            if (b2b0[outputRegister + 131] != 0x1F1F1F1F) {
                b2b0[130]++;
                b2b0[150] |= lsl(1, outputRegister);
            }
        }
    }
    if (b2b0[149] == 0) {
        *command = 0;
        command[1] = 0x80229;
        command[2] = 0;
        s32 v44 = b2b0[130];
        command[3] = 0x10253;
        s32 v45 = 0xF02BA - ((s32)0xA0000000 >> 0x1D);
        command[4] = (s32)(s32)0xA0000000;
        command[5] = 0xB0289;
        s32 v46 = v45 - ((s32)0xA0000000 >> 0x1F) - 0x6C;
        command[6] = field<s32>(field<s32>(b2b0[151], 0xC), 0x8) | 0x7FFF0000;
        command[7] = 0xF02BA;
        command[8] = b2b0[150];
        command[9] = v45;
        command[10] = v44 - 1;
        command[11] = v45 - 0x6C;
        command[12] = 0;
        command[13] = v46;
        command[14] = v44 - 1;
        command[15] = v46 - 8;
        p7 = &command[15];
    } else {
        s32 v47 = 0;
        s32 v48 = field<s32>(b2b0[151], 0xC);
        b2b0[6] = 0;
        b2b0[27] = 0;
        s32 v49 = field<s32>(v48, 0x28) + v48;
        b2b0[7] = field<s32>(v48, 0x2C);
        do {
            s32 v50 = 0;
            b2b0[v47 + 8] = 0x1F1F1F1F;
            if (b2b0[7] != 0) {
                do {
                    s32 v51 = v49 + (v50 << 3);
                    s32 v52 = 0;
                    u16 v53 = field<u16>(v51, 0x2);
                    s32 v54 = v52;
                    while (v53 == v47 && v54 < 4) {
                        if ((field<u16>(v51, 0x4) & lsl(1, v54)) != 0) {
                            s32 v55 = 0x1F;
                            switch (field<u16>(v51, 0x0)) {
                            case 0:
                                v55 = v52;
                                v52++;
                                goto L168;
                            case 1:
                                v55 = v52 + 4;
                                break;
                            case 2:
                                v55 = v52 + 8;
                                break;
                            case 3:
                                if ((u32)v52 >= 2) goto L168;
                                v55 = v52 + 0xC;
                                break;
                            case 4:
                                v55 = 16;
                                goto L168;
                            case 5:
                                if ((u32)v52 >= 2) goto L168;
                                v55 = v52 + 0xE;
                                break;
                            case 6:
                                if ((u32)v52 >= 2) goto L168;
                                v55 = v52 + 0x16;
                                break;
                            case 8:
                                if ((u32)v52 >= 3) goto L168;
                                v55 = v52 + 0x12;
                                break;
                            case 9:
                                v55 = 0xFF;
                                goto L168;
                            case 7: default:
                                goto L168;
                            }
                            v52++;
                        L168:;
                            b2b0[v47 + 8] = lsl(v55, v54 << 3) | b2b0[v47 + 8] & ~lsl(0xFF, v54 << 3);
                        }
                        v54++;
                    }
                    v50++;
                } while ((u32)b2b0[7] > (u32)v50);
                if (b2b0[v47 + 8] != 0x1F1F1F1F) {
                    b2b0[6]++;
                    b2b0[27] |= lsl(1, v47);
                }
            }
            v47++;
        } while (v47 < 16);
        s32 v56 = (s32)((u8*)this + geometryProgram * 4);
        s32 v57 = field<u8>(field<s32>(v56, 0xC), 0x14);
        if (v57 == 1) {
            *command = (s32)(s32)0x80000000;
            p8 = &command[1];
        } else {
            *command = 0;
            p8 = &command[1];
        }
        *p8 = 0xA0229;
        p8[1] = 0;
        p8[2] = 0x30253;
        s32 v58 = b2b0[6] - 1;
        p8[3] = (v57 == 0 ? 0 : 0x100) | v58 | 0x8000000;
        p8[4] = 0xB0289;
        p8[5] = field<s32>(field<s32>(v56, 0xC), 0x8) | 0x7FFF0000;
        p8[6] = 0xF028A;
        p8[7] = b2b0[150];
        p8[8] = 0xF028D;
        p8[9] = field<s32>(field<s32>(b2b0[151], 0xC), 0x8) | 0x7FFF0000;
        p8[10] = 0xF02BA;
        p8[11] = b2b0[27];
        p8[12] = 0xF02BD;
        p8[13] = v58;
        p8[14] = 0xF0251;
        p8[15] = 0x76543210;
        p8[16] = 0xF028B;
        p8[17] = (s32)(s32)0xFEDCBA98;
        p8[18] = 0xF028C;
        u32* p9 = &p8[19];
        if (v57 == 1) {
            u8 v59 = field<u8>(field<s32>(v56, 0xC), 0x16);
            if (v59 != 0) {
                *p9 = v59 - 1;
                p9[1] = 0x10254;
                p9 = &p9[2];
            }
        } else if (v57 == 2) {
            s32 v60 = field<s32>(v56, 0xC);
            v57 = 0x1000002 | field<u8>(v60, 0x15) << 16 | (b2b0[6] << 0xC) - 0x1000 | (field<u8>(v60, 0x17) << 8) - 0x100;
        }
        *p9 = v57;
        p9[1] = 0xF0252;
        p9[2] = v58;
        p9[3] = 0xF024A;
        p7 = &p9[3];
    }
    p7[1] = b2b0[130] - 1;
    s32 v61 = 0;
    p7[2] = 0x1025E;
    s32 v62 = 3;
    p7[3] = b2b0[130];
    p7[4] = 0xF004F;
    u32* writer = &p7[5];
    s32 v63 = b2b0[131];
    s32 v64 = (s32)&b2b0[130];
    do {
        s32 v65 = field<s32>(v64, 0x8);
        v64 += 8;
        if (v63 != 0x1F1F1F1F) {
            *writer = v63;
            s32 v66 = v61 + 0x50 | 0xF0000;
            v61++;
            writer[1] = v66;
            writer = &writer[2];
        }
        v63 = field<s32>(v64, 0x4);
        if (v65 != 0x1F1F1F1F) {
            *writer = v65;
            s32 v67 = v61 + 0x50 | 0xF0000;
            v61++;
            writer[1] = v67;
            writer = &writer[2];
        }
        v62--;
    } while (v62 != 0);
    s32 v68 = b2b0[137];
    if (v68 != 0x1F1F1F1F) {
        *writer = v68;
        s32 v69 = v61 + 0x50 | 0xF0000;
        v61++;
        writer[1] = v69;
        writer = &writer[2];
    }
    s32 v70 = 7 - v61;
    if (v70 > 0) {
        s32 v71 = 0;
        s32 v72 = (s32)&b2b0[v61 + 130];
        u32* p11 = &writer[-2];
        if ((v70 & 1) != 0) {
            s32 v73 = field<s32>(v72, 0x4);
            v72 += 4;
            p11[2] = v73;
            p11[3] = v61 + 0x50 | 0xF0000;
            v71 = 1;
            p11 = &p11[2];
        }
        s32 v74 = v70 >> 1;
        if (v74 != 0) {
            do {
                p11[2] = field<s32>(v72, 0x4);
                p11[3] = v61 + v71 + 0x50 | 0xF0000;
                s32 v75 = field<s32>(v72, 0x8);
                v72 += 8;
                v74--;
                p11[4] = v75;
                p11[5] = v61 + v71 + 0x51 | 0xF0000;
                v71 += 2;
                p11 = &p11[4];
            } while (v74 != 0);
        }
        writer = &writer[-v61 * 2 + 14];
    }
    *writer = b2b0[148];
    writer[1] = 0xF0064;
    s32 v76 = b2b0[149];
    writer[2] = clockMask;
    writer[3] = 0xF0064 | 0xF0064 >> 16;
    u32* end = &writer[4];
    if (v76 != 0) {
        *end = 0;
        end[1] = 0x8025E;
        end = &end[2];
    }
    return end;
}

u32* nn::gr::makeDefaultShaderPrologueCommand(u32* command)
{
    return nn::gr::makeShaderPrologueCommand(command, false, 3);
}
