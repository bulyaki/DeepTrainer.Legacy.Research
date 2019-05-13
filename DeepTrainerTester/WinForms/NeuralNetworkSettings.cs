//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Disposable;
using DeepTrainerTester;
using DeepTrainerTester.Model;
using System;
using System.Collections.Generic;
using System.Data;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Xml;
using System.Xml.Serialization;

namespace DeepTrainerTester
{
    public enum BlockMatrixSize : byte
    {
        block4x4 = 4,
        block8x8 = 8
    }

    public class NeuralNetworkSettings
    {
        public NeuralNetworkSettings()
        {
            SelectedFilename = string.Empty;
            Data = string.Empty;
            SelectedAlgorithm = 4;
            DataInputs = 1;
            DataOutputs = 1;
            DataColumns = 2;
            NeuronCounts = new List<uint>() { 1, 16, 16, 16, 1 };
            ActivationFunctions = new List<ActivationType>() { ActivationType.Linear, ActivationType.HyperbolicTangent, ActivationType.HyperbolicTangent, ActivationType.HyperbolicTangent, ActivationType.HyperbolicTangent };
            NumberOfIterations = 100000;
            CurrentIteration = 0;
            AlgorithmType = AlgorithmType.DistributedResilientPropagation;
            HardwareThreadCount = 1;
            NormalizationLowerBound = -0.9f;
            NormalizationUpperBound = 0.9f;
            LearnRate = 0.003f;
            Momentum = 0.6f;
            L2Lambda = 0.0f;
            UpdateIncrement = 1.2f;
            UpdateDecrement = 0.5f;
            UpdateMinimum = 0.000001f;
            UpdateMaximum = 50.0f;
            AutoGenerateViews = true;
            AutoGenerate3DParameterViews = true;
            SynchronizeViewsWithIteration = false;
            MatrixPartitionBlockSize = BlockMatrixSize.block8x8;
        }

        public NeuralNetworkSettings(NeuralNetworkSettings other)
        {
            SelectedFilename = other.SelectedFilename;
            Data = other.Data;
            SelectedAlgorithm = other.SelectedAlgorithm;
            DataInputs = other.DataInputs;
            DataOutputs = other.DataOutputs;
            DataColumns = other.DataColumns;
            NeuronCounts = new List<uint>();
            other.NeuronCounts.ForEach(s => NeuronCounts.Add(s));
            ActivationFunctions = new List<ActivationType>();
            other.ActivationFunctions.ForEach(s => ActivationFunctions.Add(s));
            NumberOfIterations = other.NumberOfIterations;
            CurrentIteration = other.CurrentIteration;
            AlgorithmType = other.AlgorithmType;
            HardwareThreadCount = other.HardwareThreadCount;
            NormalizationLowerBound = other.NormalizationLowerBound;
            NormalizationUpperBound = other.NormalizationUpperBound;
            LearnRate = other.LearnRate;
            Momentum = other.Momentum;
            L2Lambda = other.L2Lambda;
            UpdateIncrement = other.UpdateIncrement;
            UpdateDecrement = other.UpdateDecrement;
            UpdateMinimum = other.UpdateMinimum;
            UpdateMaximum = other.UpdateMaximum;
            AutoGenerateViews = other.AutoGenerateViews;
            AutoGenerate3DParameterViews = other.AutoGenerate3DParameterViews;
            SynchronizeViewsWithIteration = other.SynchronizeViewsWithIteration;
            MatrixPartitionBlockSize = other.MatrixPartitionBlockSize;
        }

        public string SelectedFilename { get; set; }
        public string Data { get; set; }
        public uint SelectedAlgorithm { get; set; }
        public uint DataInputs { get; set; }
        public uint DataOutputs { get; set; }
        public uint DataColumns { get; set; }
        public List<uint> NeuronCounts { get; set; }
        public List<ActivationType> ActivationFunctions { get; set; }
        public uint NumberOfIterations { get; set; }
        public uint CurrentIteration { get; set; }
        public AlgorithmType AlgorithmType { get; set; }
        public uint HardwareThreadCount { get; set; }
        public float NormalizationLowerBound { get; set; }
        public float NormalizationUpperBound { get; set; }
        public float LearnRate { get; set; }
        public float Momentum { get; set; }
        public float L2Lambda { get; set; }
        public float UpdateIncrement { get; set; }
        public float UpdateDecrement { get; set; }
        public float UpdateMinimum { get; set; }
        public float UpdateMaximum { get; set; }

        public bool AutoGenerateViews { get; set; }
        public bool AutoGenerate3DParameterViews { get; set; }
        public bool SynchronizeViewsWithIteration { get; set; }
        public BlockMatrixSize MatrixPartitionBlockSize { get; set; }
    }
}