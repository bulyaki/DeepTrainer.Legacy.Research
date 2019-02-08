//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Managed;
using System.Collections.Generic;

namespace DeepTrainerTesterService.Models
{
    public class LayerStateModel
    {
        public ActivationType ActivationFunction { get; set; }
        public uint NumberOfNeurons { get; set; }
        public List<float> WeightMatrix { get; set; }
        public List<float> BiasVector { get; set; }
    }
}
