void* allocateForFlowchart(s32 size)
{
    return operator new[](size, sFlowchartHeap, 4);
}
