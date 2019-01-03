//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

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
