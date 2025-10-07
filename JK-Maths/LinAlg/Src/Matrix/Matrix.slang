// Copyright (c) JK Workshop - All rights reserved

namespace JK {

    uint3 GlobalThreadID;
    uint3 GroupID;
    uint3 LocalThreadID;
    uint LocalThreadIndex;
    
    struct Matrix<T> {
        Array<Array<T>> data;
    };
    
    [[vk::binding(0, 0)]] StructuredBuffer<float>   b_MatrixIn;
    [[vk::binding(1, 0)]] RWStructuredBuffer<float> b_MatrixOut;

    [pushconstant] struct Constants {
        uint ROW_S;
        uint COLUMN_S;
    };
    
    [forceinline]
    void Add() {
        groupshared float result[1024][1024];
        b_MatrixIn.data[][]
    }
    
    [shader("compute")] [numthreads(32, 32, 32)]
    void main(
        uint3 p_globalThreadID  : SV_DispatchThreadID,
        uint3 p_groupID         : SV_GroupID,
        uint3 p_localThreadID   : SV_GroupThreadID,
        uint p_localThreadIndex : SV_GroupID
    ) {
        GlobalThreadID   = p_globalThreadID;
        GroupID          = p_groupID;
        LocalThreadID    = p_localThreadID;
        LocalThreadIndex = p_localThreadIndex;
    }

}
