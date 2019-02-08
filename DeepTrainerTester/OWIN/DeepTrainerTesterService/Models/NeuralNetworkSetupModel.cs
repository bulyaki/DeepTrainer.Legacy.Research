//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Managed;
using System.Collections.Generic;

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
