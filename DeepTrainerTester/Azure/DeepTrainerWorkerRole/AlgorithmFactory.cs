//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Managed;
using DeepTrainerTesterService.Models;

namespace DeepTrainerTesterService
{
    public static class AlgorithmFactory
    {
        public static ITrainingAlgorithm Create(AlgorithmType algorithmType, NeuralNetwork network)
        {
            switch (algorithmType)
            {
                default:
                case AlgorithmType.Backpropagation: return new Backpropagation(network);
                case AlgorithmType.BatchBackpropagation: return new BatchBackpropagation(network);
                case AlgorithmType.DistributedBatchBackpropagation: return new DistributedBatchBackpropagation(network);
                case AlgorithmType.ResilientPropagation: return new ResilientPropagation(network);
                case AlgorithmType.DistributedResilientPropagation: return new DistributedResilientPropagation(network);
            }
        }
    }
}
