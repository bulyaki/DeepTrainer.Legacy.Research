//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using DeepTrainerTester.Model;

namespace DeepTrainerTester.ViewModel
{
    public partial class Errors : NotifyPropertyChangedBase
    {
        public Errors(NeuralNetworkModel model) : base()
        {
            neuralNetworkModel = model;
        }

        private NeuralNetworkModel neuralNetworkModel;
        public NeuralNetworkModel NeuralNetworkModel { get { return neuralNetworkModel; } set { neuralNetworkModel = value; OnPropertyChanged(); } }
    }
}
