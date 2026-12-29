bool nw::eft::ParticleBuffers::initialize(nw::eft::Heap* heap, nngx::Cmdlist* cmdlist, s32 place)
{
    s32 commandBuffer[2];
    s32 bf8[49];
    s32 remaining;
    bool v;
    u32* p5;
    u32* p8;
    f32 x;
    if (mIsInitialized) {
        v = true;
    } else {
        mHeap = heap;
        v = (s32)heap->alloc(0x2B0, 128);
        mQuads = (nw::eft::ParticleQuads*)v;
        if (v) {
            s32 i = 0;
            do {
                s32 v3 = i * 3;
                s32 cornerZ = i * 0xA;
                s32 quad = i;
                s32 v6 = i << 2;
                i++;
                s32 topLeft = (s32)((u8*)mQuads + v3 * 16);
                field<f32>(topLeft, 0x0) = -0.5f;
                field<f32>(topLeft, 0x4) = 0.5f;
                field<f32>(topLeft, 0x8) = (f32)cornerZ;
                s32 topRight = (s32)((u8*)mQuads + v3 * 16 + 0xC);
                field<f32>(topRight, 0x0) = 0.5f;
                field<f32>(topRight, 0x4) = 0.5f;
                field<f32>(topRight, 0x8) = (f32)cornerZ;
                s32 bottomLeft = (s32)((u8*)mQuads + v3 * 16 + 0x18);
                field<f32>(bottomLeft, 0x0) = -0.5f;
                field<f32>(bottomLeft, 0x4) = -0.5f;
                field<f32>(bottomLeft, 0x8) = (f32)cornerZ;
                s32 bottomRight = (s32)((u8*)mQuads + v3 * 16 + 0x24);
                field<f32>(bottomRight, 0x8) = (f32)cornerZ;
                field<f32>(bottomRight, 0x0) = 0.5f;
                field<f32>(bottomRight, 0x4) = -0.5f;
                sead::Vector2f* vector2f = &mQuads->mTexCoords[quad * 4];
                vector2f->x = 0.0f;
                vector2f->y = 0.0f;
                sead::Vector2f* vector2f2 = &mQuads->mTexCoords[quad * 4 + 1];
                vector2f2->x = 1.0f;
                vector2f2->y = 0.0f;
                sead::Vector2f* vector2f3 = &mQuads->mTexCoords[quad * 4 + 2];
                vector2f3->x = 0.0f;
                vector2f3->y = 1.0f;
                sead::Vector2f* vector2f4 = &mQuads->mTexCoords[quad * 4 + 3];
                vector2f4->x = 1.0f;
                vector2f4->y = 1.0f;
                mQuads->mIndices[v3 * 2] = v6;
                s32 v11 = (quad << 2) + 2;
                field<u8>(mQuads, (0x280 | 0x280 >> 9) + v3 * 2) = v11;
                s32 v12 = (quad << 2) + 1;
                mQuads->mIndices[v3 * 2 + 2] = v12;
                mQuads->mIndices[v3 * 2 + 3] = v12;
                mQuads->mIndices[v3 * 2 + 4] = v11;
                field<u8>(mQuads, (0x284 | 3 >> 1) + v3 * 2) = (quad << 2) + 3;
            } while (i < 8);
            nw::eft::Heap* heap2 = mHeap;
            void* p = heap2->alloc(0x24, 128);
            void* p2 = p;
            mStripeIndices = (u8*)p;
            if (!p2) {
                nw::eft::ParticleQuads* quads = mQuads;
                if (quads) {
                    nw::eft::Heap* heap3 = mHeap;
                    heap3->free(quads);
                    mQuads = NULL;
                }
                v = false;
            } else {
                s32 j = 0;
                s32 v16 = (s32)((u8*)p2 + 0x1);
                s32 v17 = (s32)((u8*)p2 + 0x2);
                s32 v18 = (s32)((u8*)p2 + 0x12);
                s32 v19 = (s32)((u8*)p2 + 0x13);
                s32 v20 = (s32)((u8*)p2 + 0x14);
                field<s32>(commandBuffer, 0x0) = 6;
                do {
                    s32 v21 = j * 3;
                    remaining = field<s32>(commandBuffer, 0x0) - 1;
                    field<s32>(commandBuffer, 0x0) = remaining;
                    field<u8>(p, 0x0) = j * 0xC;
                    p = (u8*)p + 0x3;
                    field<u8>(v16, 0x0) = (v21 << 2) + 4;
                    v16 += 3;
                    field<u8>(v17, 0x0) = (v21 << 2) + 8;
                    v17 += 3;
                    field<u8>(v18, 0x0) = v21;
                    v18 += 3;
                    field<u8>(v19, 0x0) = v21 + 1;
                    v19 += 3;
                    j++;
                    field<u8>(v20, 0x0) = v21 + 2;
                    v20 += 3;
                } while (remaining != 0);
                v = transferToVram(cmdlist, place);
                if (v) {
                    field<u8>(bf8, 0xB8) = 0;
                    field<u8>(bf8, 0xB9) = 1;
                    field<u8>(bf8, 0xBB) = 0xFF;
                    field<s32>(bf8, 0xBC) = 0;
                    field<u8>(bf8, 0xBA) = 0;
                    mQuadVertex.enableAttribute(*(nn::gr::BindSymbol*)((s32)bf8 + 0xB8), 0x100, 0xB);
                    field<u8>(bf8, 0xBA) = 1;
                    mQuadVertex.enableAttribute(*(nn::gr::BindSymbol*)((s32)bf8 + 0xB8), 0x100, 7);
                    field<u8>(bf8, 0xBA) = 0;
                    field<s32>(bf8, 0x34) = (s32)&mStripeVertex;
                    mStripeVertex.enableAttribute(*(nn::gr::BindSymbol*)((s32)bf8 + 0xB8), 0x100, 1);
                    nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
                    mQuadIndexStream.mAddress = nngxGetPhysicalAddr((u8*)mVramQuads + 0x280);
                    mQuadIndexStream.mIsByte = 1;
                    mQuadIndexStream.mCount = 0x30;
                    field<s32>(commandBuffer, 0x4) = 0xF0245 | 0xF0245 >> 0xF;
                    field<s32>(commandBuffer, 0x0) = 1;
                    nw::eft::Heap* heap4 = mHeap;
                    if (mBatchCommands.mHeap != heap4) mBatchCommands.mHeap = heap4;
                    if (mBatchCommands.mCommandNum != 0x12) {
                        nw::eft::Heap* heap5 = mBatchCommands.mHeap;
                        if (heap5) {
                            u32* commands = mBatchCommands.mCommands;
                            if (commands) {
                                heap5->free(commands);
                                mBatchCommands.mCommands = NULL;
                            }
                            nw::eft::Heap* heap6 = mBatchCommands.mHeap;
                            mBatchCommands.mCommands = (u32*)heap6->alloc(0x48, 128);
                            mBatchCommands.mCommandNum = 0x12;
                        }
                    }
                    s32 commandNum = mBatchCommands.mCommandNum;
                    if (commandNum != 0) {
                        u32* commands2 = mBatchCommands.mCommands;
                        if (commands2) memcpy(commands2, commandBuffer, commandNum << 2);
                    }
                    nw::eft::Heap* heap7 = mHeap;
                    if (mPartialBatchCommands.mHeap != heap7) mPartialBatchCommands.mHeap = heap7;
                    if (mPartialBatchCommands.mCommandNum != 0x12) {
                        nw::eft::Heap* heap8 = mPartialBatchCommands.mHeap;
                        if (heap8) {
                            u32* commands3 = mPartialBatchCommands.mCommands;
                            if (commands3) {
                                heap8->free(commands3);
                                mPartialBatchCommands.mCommands = NULL;
                            }
                            nw::eft::Heap* heap9 = mPartialBatchCommands.mHeap;
                            mPartialBatchCommands.mCommands = (u32*)heap9->alloc(0x48, 128);
                            mPartialBatchCommands.mCommandNum = 0x12;
                        }
                    }
                    s32 commandNum2 = mPartialBatchCommands.mCommandNum;
                    if (commandNum2 != 0) {
                        u32* commands4 = mPartialBatchCommands.mCommands;
                        if (commands4) memcpy(commands4, commandBuffer, commandNum2 << 2);
                    }
                    nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
                    s32 stripeIndexAddress = nngxGetPhysicalAddr(&mVramStripeIndices[18]);
                    mStripeIndexStream.mCount = 0x12;
                    mStripeIndexStream.mAddress = stripeIndexAddress;
                    mStripeIndexStream.mIsByte = 1;
                    field<s32>(commandBuffer, 0x4) = 0xF025F;
                    field<s32>(commandBuffer, 0x0) = 1;
                    nw::eft::Heap* heap10 = mHeap;
                    if (mStripeCommands.mHeap != heap10) mStripeCommands.mHeap = heap10;
                    if (mStripeCommands.mCommandNum != 0x12) {
                        nw::eft::Heap* heap11 = mStripeCommands.mHeap;
                        if (heap11) {
                            u32* commands5 = mStripeCommands.mCommands;
                            if (commands5) {
                                heap11->free(commands5);
                                mStripeCommands.mCommands = NULL;
                            }
                            nw::eft::Heap* heap12 = mStripeCommands.mHeap;
                            mStripeCommands.mCommands = (u32*)heap12->alloc(0x48, 128);
                            mStripeCommands.mCommandNum = 0x12;
                        }
                    }
                    s32 commandNum3 = mStripeCommands.mCommandNum;
                    if (commandNum3 != 0) {
                        u32* commands6 = mStripeCommands.mCommands;
                        if (commands6) memcpy(commands6, commandBuffer, commandNum3 << 2);
                    }
                    nw::eft::Heap* heap13 = mHeap;
                    if (mPartialStripeCommands.mHeap != heap13) mPartialStripeCommands.mHeap = heap13;
                    if (mPartialStripeCommands.mCommandNum != 0x12) {
                        nw::eft::Heap* heap14 = mPartialStripeCommands.mHeap;
                        if (heap14) {
                            u32* commands7 = mPartialStripeCommands.mCommands;
                            if (commands7) {
                                heap14->free(commands7);
                                mPartialStripeCommands.mCommands = NULL;
                            }
                            nw::eft::Heap* heap15 = mPartialStripeCommands.mHeap;
                            mPartialStripeCommands.mCommands = (u32*)heap15->alloc(0x48, 128);
                            mPartialStripeCommands.mCommandNum = 0x12;
                        }
                    }
                    s32 commandNum4 = mPartialStripeCommands.mCommandNum;
                    if (commandNum4 != 0) {
                        u32* commands8 = mPartialStripeCommands.mCommands;
                        if (commands8) memcpy(commands8, commandBuffer, commandNum4 << 2);
                    }
                    new ((void*)((s32)bf8 + 0x38)) nn::gr::RenderState();
                    field<u8>(bf8, 0x38) = 0;
                    u32* command = writeBufferAccess((nn::gr::FrameBufferAccess*)((s32)bf8 + 0xB4), writeBlend((nn::gr::RenderState*)((s32)bf8 + 0x38), (u32*)commandBuffer, true), true);
                    for (s32 k = 0; k < 0xC; k++) {
                        s32 v60 = k * 3;
                        if (mQuadVertex.mInterleaveInfos[k].mAddress == 0) {
                            *command = 0;
                            p5 = &command[1];
                            *p5 = v60 + 0x205 | 0xF0000;
                        } else {
                            *command = 0;
                            command[1] = v60 + 0x203 | (s32)0x802F0000;
                            command[2] = 0;
                            p5 = &command[3];
                            *p5 = 0;
                        }
                        command = &p5[1];
                        if (mQuadVertex.mConstAttributes[k].mDimension != 0) {
                            *command = k;
                            command[1] = (s32)(s32)0x803F0232;
                            command[2] = 0;
                            command[3] = 0;
                            command[4] = 0;
                            command[5] = 0;
                            command = &command[6];
                        }
                    }
                    s32 endCommandNum = (s32)((u8*)command + -(s32)commandBuffer) >> 2;
                    nw::eft::Heap* heap16 = mHeap;
                    if (mEndCommands.mHeap != heap16) mEndCommands.mHeap = heap16;
                    if (mEndCommands.mCommandNum != endCommandNum) {
                        nw::eft::Heap* heap17 = mEndCommands.mHeap;
                        if (heap17) {
                            u32* commands9 = mEndCommands.mCommands;
                            if (commands9) {
                                heap17->free(commands9);
                                mEndCommands.mCommands = NULL;
                            }
                            if (endCommandNum != 0) {
                                nw::eft::Heap* heap18 = mEndCommands.mHeap;
                                mEndCommands.mCommands = (u32*)heap18->alloc(endCommandNum << 2, 128);
                            }
                            mEndCommands.mCommandNum = endCommandNum;
                        }
                    }
                    s32 commandNum5 = mEndCommands.mCommandNum;
                    if (commandNum5 != 0) {
                        u32* commands10 = mEndCommands.mCommands;
                        if (commands10) memcpy(commands10, commandBuffer, commandNum5 << 2);
                    }
                    new ((void*)((s32)bf8 + 0x38)) nn::gr::RenderState();
                    field<u8>(bf8, 0x38) = 0;
                    u32* stripeCommand = writeBufferAccess((nn::gr::FrameBufferAccess*)((s32)bf8 + 0xB4), writeBlend((nn::gr::RenderState*)((s32)bf8 + 0x38), (u32*)commandBuffer, true), true);
                    s32 v70 = field<s32>(bf8, 0x34);
                    for (s32 m = 0; m < 0xC; m++) {
                        s32 v71 = m * 3;
                        if (field<s32>(v70, m * 112 + 0x160) == 0) {
                            *stripeCommand = 0;
                            p8 = &stripeCommand[1];
                            *p8 = v71 + 0x205 | 0xF0000;
                        } else {
                            *stripeCommand = 0;
                            stripeCommand[1] = v71 + 0x203 | (s32)0x802F0000;
                            stripeCommand[2] = 0;
                            p8 = &stripeCommand[3];
                            *p8 = 0;
                        }
                        stripeCommand = &p8[1];
                        if (field<u8>(v70, m * 20 + 0x6A0) != 0) {
                            *stripeCommand = m;
                            stripeCommand[1] = (s32)(s32)0x803F0232;
                            stripeCommand[2] = 0;
                            stripeCommand[3] = 0;
                            stripeCommand[4] = 0;
                            stripeCommand[5] = 0;
                            stripeCommand = &stripeCommand[6];
                        }
                    }
                    s32 stripeEndCommandNum = (s32)((u8*)stripeCommand + -(s32)commandBuffer) >> 2;
                    nw::eft::Heap* heap19 = mHeap;
                    if (mStripeEndCommands.mHeap != heap19) mStripeEndCommands.mHeap = heap19;
                    if (mStripeEndCommands.mCommandNum != stripeEndCommandNum) {
                        nw::eft::Heap* heap20 = mStripeEndCommands.mHeap;
                        if (heap20) {
                            u32* commands11 = mStripeEndCommands.mCommands;
                            if (commands11) {
                                heap20->free(commands11);
                                mStripeEndCommands.mCommands = NULL;
                            }
                            if (stripeEndCommandNum != 0) {
                                nw::eft::Heap* heap21 = mStripeEndCommands.mHeap;
                                mStripeEndCommands.mCommands = (u32*)heap21->alloc(stripeEndCommandNum << 2, 128);
                            }
                            mStripeEndCommands.mCommandNum = stripeEndCommandNum;
                        }
                    }
                    s32 commandNum6 = mStripeEndCommands.mCommandNum;
                    if (commandNum6 != 0) {
                        u32* commands12 = mStripeEndCommands.mCommands;
                        if (commands12) memcpy(commands12, commandBuffer, commandNum6 << 2);
                    }
                    mIsInitialized = true;
                    return true;
                }
            }
        }
    }
    return v;
}
