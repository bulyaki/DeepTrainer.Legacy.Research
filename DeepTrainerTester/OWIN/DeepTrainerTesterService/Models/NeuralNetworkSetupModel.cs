//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.Managed;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterService.Models
{
    public class NeuralNetworkSetupModel
    {
        public List<uint> NeuronCounts { get; set; }
        public List<ActivationType> ActivationFunctions { get; set; }
        public AlgorithmType AlgorithmType { get; set; }
        public string csvData { get; set; }
}
}
