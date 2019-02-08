//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Threading.Tasks;
using DeepTrainer.StaticGraph.Managed;
using DeepTrainerTesterService.Model;
using DeepTrainerTesterService.Models;

namespace DeepTrainerTesterService
{
    public sealed class Singleton
    {
    }

    public class NeuralNetworkManager
    {
        public NeuralNetworkParameters Parameters { get; set; }
        public NeuralNetwork Network { get; set; }
        public ITrainingAlgorithm Algorithm { get; set; }
        public NeuralNetworkSetupModel CurrentModel { get; set; } 
        //    = new NeuralNetworkSetupModel()
        //{
        //    ActivationFunctions = new List<ActivationType>() { ActivationType.Linear, ActivationType.HyperbolicTangent, ActivationType.HyperbolicTangent, ActivationType.HyperbolicTangent },
        //    NeuronCounts = new List<uint>() { 1, 16, 16, 5 },
        //    AlgorithmType = AlgorithmType.DistributedResilientPropagation,
        //    csvData = "-50,2500,-125000,6250000,-312500000,7.071067812\r\n-49,2401,-117649,5764801,-282475249,7\r\n-48,2304,-110592,5308416,-254803968,6.92820323\r\n-47,2209,-103823,4879681,-229345007,6.8556546\r\n-46,2116,-97336,4477456,-205962976,6.782329983\r\n-45,2025,-91125,4100625,-184528125,6.708203932\r\n-44,1936,-85184,3748096,-164916224,6.633249581\r\n-43,1849,-79507,3418801,-147008443,6.557438524\r\n-42,1764,-74088,3111696,-130691232,6.480740698\r\n-41,1681,-68921,2825761,-115856201,6.403124237\r\n-40,1600,-64000,2560000,-102400000,6.32455532\r\n-39,1521,-59319,2313441,-90224199,6.244997998\r\n-38,1444,-54872,2085136,-79235168,6.164414003\r\n-37,1369,-50653,1874161,-69343957,6.08276253\r\n-36,1296,-46656,1679616,-60466176,6\r\n-35,1225,-42875,1500625,-52521875,5.916079783\r\n-34,1156,-39304,1336336,-45435424,5.830951895\r\n-33,1089,-35937,1185921,-39135393,5.744562647\r\n-32,1024,-32768,1048576,-33554432,5.656854249\r\n-31,961,-29791,923521,-28629151,5.567764363\r\n-30,900,-27000,810000,-24300000,5.477225575\r\n-29,841,-24389,707281,-20511149,5.385164807\r\n-28,784,-21952,614656,-17210368,5.291502622\r\n-27,729,-19683,531441,-14348907,5.196152423\r\n-26,676,-17576,456976,-11881376,5.099019514\r\n-25,625,-15625,390625,-9765625,5\r\n-24,576,-13824,331776,-7962624,4.898979486\r\n-23,529,-12167,279841,-6436343,4.795831523\r\n-22,484,-10648,234256,-5153632,4.69041576\r\n-21,441,-9261,194481,-4084101,4.582575695\r\n-20,400,-8000,160000,-3200000,4.472135955\r\n-19,361,-6859,130321,-2476099,4.358898944\r\n-18,324,-5832,104976,-1889568,4.242640687\r\n-17,289,-4913,83521,-1419857,4.123105626\r\n-16,256,-4096,65536,-1048576,4\r\n-15,225,-3375,50625,-759375,3.872983346\r\n-14,196,-2744,38416,-537824,3.741657387\r\n-13,169,-2197,28561,-371293,3.605551275\r\n-12,144,-1728,20736,-248832,3.464101615\r\n-11,121,-1331,14641,-161051,3.31662479\r\n-10,100,-1000,10000,-100000,3.16227766\r\n-9,81,-729,6561,-59049,3\r\n-8,64,-512,4096,-32768,2.828427125\r\n-7,49,-343,2401,-16807,2.645751311\r\n-6,36,-216,1296,-7776,2.449489743\r\n-5,25,-125,625,-3125,2.236067977\r\n-4,16,-64,256,-1024,2\r\n-3,9,-27,81,-243,1.732050808\r\n-2,4,-8,16,-32,1.414213562\r\n-1,1,-1,1,-1,1\r\n0,0,0,0,0,0\r\n1,1,1,1,1,1\r\n2,4,8,16,32,1.414213562\r\n3,9,27,81,243,1.732050808\r\n4,16,64,256,1024,2\r\n5,25,125,625,3125,2.236067977\r\n6,36,216,1296,7776,2.449489743\r\n7,49,343,2401,16807,2.645751311\r\n8,64,512,4096,32768,2.828427125\r\n9,81,729,6561,59049,3\r\n10,100,1000,10000,100000,3.16227766\r\n11,121,1331,14641,161051,3.31662479\r\n12,144,1728,20736,248832,3.464101615\r\n13,169,2197,28561,371293,3.605551275\r\n14,196,2744,38416,537824,3.741657387\r\n15,225,3375,50625,759375,3.872983346\r\n16,256,4096,65536,1048576,4\r\n17,289,4913,83521,1419857,4.123105626\r\n18,324,5832,104976,1889568,4.242640687\r\n19,361,6859,130321,2476099,4.358898944\r\n20,400,8000,160000,3200000,4.472135955\r\n21,441,9261,194481,4084101,4.582575695\r\n22,484,10648,234256,5153632,4.69041576\r\n23,529,12167,279841,6436343,4.795831523\r\n24,576,13824,331776,7962624,4.898979486\r\n25,625,15625,390625,9765625,5\r\n26,676,17576,456976,11881376,5.099019514\r\n27,729,19683,531441,14348907,5.196152423\r\n28,784,21952,614656,17210368,5.291502622\r\n29,841,24389,707281,20511149,5.385164807\r\n30,900,27000,810000,24300000,5.477225575\r\n31,961,29791,923521,28629151,5.567764363\r\n32,1024,32768,1048576,33554432,5.656854249\r\n33,1089,35937,1185921,39135393,5.744562647\r\n34,1156,39304,1336336,45435424,5.830951895\r\n35,1225,42875,1500625,52521875,5.916079783\r\n36,1296,46656,1679616,60466176,6\r\n37,1369,50653,1874161,69343957,6.08276253\r\n38,1444,54872,2085136,79235168,6.164414003\r\n39,1521,59319,2313441,90224199,6.244997998\r\n40,1600,64000,2560000,102400000,6.32455532\r\n41,1681,68921,2825761,115856201,6.403124237\r\n42,1764,74088,3111696,130691232,6.480740698\r\n43,1849,79507,3418801,147008443,6.557438524\r\n44,1936,85184,3748096,164916224,6.633249581\r\n45,2025,91125,4100625,184528125,6.708203932\r\n46,2116,97336,4477456,205962976,6.782329983\r\n47,2209,103823,4879681,229345007,6.8556546\r\n48,2304,110592,5308416,254803968,6.92820323\r\n49,2401,117649,5764801,282475249,7\r\n50,2500,125000,6250000,312500000,7.071067812\r\n",
        //};

        public async void Create(NeuralNetworkSetupModel model)
        {
            var data = await Utility.LoadCSVFromString(model.csvData);
            Parameters = new NeuralNetworkParameters(data, model.NeuronCounts, model.ActivationFunctions);

            Network = new NeuralNetwork(Parameters);
            Algorithm = AlgorithmFactory.Create(model.AlgorithmType, Network);
            CurrentModel = model;
        }

        public async Task<double> Learn()
        {
            return await Task.Run(() => { return Algorithm.Learn(); });
        }

        public async Task<NeuralNetworkStateModel> ExportState()
        {
            var serializableModel = new NeuralNetworkStateModel();
            int layerCount = CurrentModel.NeuronCounts.Count;
            serializableModel.InputCount = CurrentModel.NeuronCounts[0];
            serializableModel.OutputCount = CurrentModel.NeuronCounts[CurrentModel.NeuronCounts.Count - 1];
            serializableModel.AlgorithmType = CurrentModel.AlgorithmType;
            serializableModel.NormalizationLowerBound = Parameters.NormalizationLowerBound;
            serializableModel.NormalizationUpperBound = Parameters.NormalizationUpperBound;
            serializableModel.Layers = new List<LayerStateModel>();

            //serializableModel.CurrentIteration = Network.CurrentIteration;
            //serializableModel.LearnRate = Algorithm.LearnRate;
            //serializableModel.Momentum = Momentum;
            //serializableModel.L2Lambda = L2Lambda;
            //serializableModel.UpdateIncrement = UpdateIncrement;
            //serializableModel.UpdateDecrement = UpdateDecrement;
            //serializableModel.UpdateMinimum = UpdateMinimum;
            //serializableModel.UpdateMaximum = UpdateMaximum;
            //serializableModel.DataFilePath = SelectedFilename;

            for (int i = 1; i < layerCount; i++)
            {
                var serializableLayer = new LayerStateModel();
                serializableLayer.ActivationFunction = CurrentModel.ActivationFunctions[i];
                serializableLayer.NumberOfNeurons = CurrentModel.NeuronCounts[i];

                serializableLayer.WeightMatrix = new List<float>();
                var matrix = Network.GetWeight((uint)i);

                for (uint j = 0; j < matrix.Columns * matrix.Rows; j++)
                {
                    serializableLayer.WeightMatrix.Add((float)matrix[j]);
                }

                serializableLayer.BiasVector = new List<float>();
                var vector = Network.GetBias((uint)i);

                for (uint j = 0; j < vector.Columns * vector.Rows; j++)
                {
                    serializableLayer.BiasVector.Add((float)vector[j]);
                }

                serializableModel.Layers.Add(serializableLayer);
            }

            return serializableModel;
        }

        public void ImportState(NeuralNetworkStateModel serializableModel)
        {
            CurrentModel.AlgorithmType = serializableModel.AlgorithmType;
            Parameters.NormalizationLowerBound = serializableModel.NormalizationLowerBound;
            Parameters.NormalizationUpperBound = serializableModel.NormalizationUpperBound;
            //LearnRate = serializableModel.LearnRate;
            //Momentum = serializableModel.Momentum;
            //L2Lambda = serializableModel.L2Lambda;
            //UpdateIncrement = serializableModel.UpdateIncrement;
            //UpdateDecrement = serializableModel.UpdateDecrement;
            //UpdateMinimum = serializableModel.UpdateMinimum;
            //UpdateMaximum = serializableModel.UpdateMaximum;

            CurrentModel.NeuronCounts = new List<uint>();
            CurrentModel.NeuronCounts.Add(serializableModel.InputCount);
            
            CurrentModel.ActivationFunctions = new List<ActivationType>();
            CurrentModel.ActivationFunctions.Add(ActivationType.Linear);

            foreach(var layer in serializableModel.Layers)
            {
                CurrentModel.NeuronCounts.Add(layer.NumberOfNeurons);
                CurrentModel.ActivationFunctions.Add(layer.ActivationFunction);
            }

            Create(CurrentModel);

            for (int i = 0; i < serializableModel.Layers.Count; i++)
            {
                uint size = (uint)serializableModel.Layers[i].WeightMatrix.Count;
                Matrix matrix = new Matrix(CurrentModel.NeuronCounts[i], CurrentModel.NeuronCounts[i + 1]);
                for (int j = 0; j < size; j++)
                {
                    matrix[(uint)j] = serializableModel.Layers[i].WeightMatrix[j];
                }
                Network.SetWeight((uint)i + 1, matrix);

                size = (uint)serializableModel.Layers[i].BiasVector.Count;
                var vector = new Matrix(CurrentModel.NeuronCounts[i + 1], 1);
                for (int j = 0; j < size; j++)
                {
                    vector[(uint)j] = serializableModel.Layers[i].BiasVector[j];
                }
                Network.SetBias((uint)i + 1, vector);
            }
        }
        #region Singleton implementation
        public static NeuralNetworkManager Instance { get { return lazy.Value; } }
        private static readonly Lazy<NeuralNetworkManager> lazy = new Lazy<NeuralNetworkManager>(() => new NeuralNetworkManager());
        private NeuralNetworkManager() {}
        #endregion Singleton implementation
    }
}
