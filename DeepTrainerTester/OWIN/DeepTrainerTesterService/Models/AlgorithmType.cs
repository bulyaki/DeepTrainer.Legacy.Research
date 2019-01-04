//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

namespace DeepTrainerTesterService.Models
{
    public enum AlgorithmType : byte
    {
        Backpropagation = 0,
        BatchBackpropagation = 1,
        DistributedBatchBackpropagation = 2,
        ResilientPropagation = 3,
        DistributedResilientPropagation = 4
    }
}
