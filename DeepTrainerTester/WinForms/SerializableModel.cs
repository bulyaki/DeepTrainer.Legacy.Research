//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Disposable;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTester.Model
{
    public enum AlgorithmType : byte
    {
        Backpropagation,
        BatchBackpropagation,
        DistributedBatchBackpropagation,
        ResilientPropagation,
        DistributedResilientPropagation
    }

    public enum BlockMatrixSize : byte
    {
        block4x4 = 4,
        block8x8 = 8
    }

    public class SerializableLayer
    {
        public ActivationType ActivationFunction { get; set; }
        public uint NumberOfNeurons { get; set; }
        public List<float> WeightMatrix { get; set; }
        public List<float> BiasVector { get; set; }
    }

    public class SerializableModel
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

        public List<SerializableLayer> Layers { get; set; }
    }
}
