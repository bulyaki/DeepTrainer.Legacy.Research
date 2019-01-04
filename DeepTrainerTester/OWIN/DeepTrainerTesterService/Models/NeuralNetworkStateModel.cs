//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTesterService.Models;
using System.Collections.Generic;

namespace DeepTrainerTesterService.Model
{
    public class NeuralNetworkStateModel
    {
        public uint InputCount { get; set; }
        public uint OutputCount { get; set; }
        public uint CurrentIteration { get; set; }
        public AlgorithmType AlgorithmType { get; set; }
        public float NormalizationLowerBound { get; set; }
        public float NormalizationUpperBound { get; set; }
        public float LearnRate { get; set; }
        public float Momentum { get; set; }
        public float L2Lambda { get; set; }
        public float UpdateIncrement { get; set; }
        public float UpdateDecrement { get; set; }
        public float UpdateMinimum { get; set; }
        public float UpdateMaximum { get; set; }
        public string DataFilePath { get; set; }

        public List<LayerStateModel> Layers { get; set; }
    }
}
