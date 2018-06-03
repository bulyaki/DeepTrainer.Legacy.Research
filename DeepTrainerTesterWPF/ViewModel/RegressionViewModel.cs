using DeepTrainerTesterWPF.ViewModel;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterWPF.ViewModel
{
    public class RegressionViewModel : DockWindowViewModel
    {
        public RegressionViewModel(NeuralNetworkModel model) : base()
        {
            NNModel = model;
        }

        private NeuralNetworkModel nnModel;
        public NeuralNetworkModel NNModel { get { return nnModel; } set { nnModel = value; OnPropertyChanged(); } }
    }
}
