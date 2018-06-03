using NNTrainerTesterWPF.ViewModel;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace NNTrainerTesterWPF.ViewModel
{
    public class ErrorsViewModel : DockWindowViewModel
    {
        public ErrorsViewModel(NeuralNetworkModel model) : base()
        {
            NNModel = model;
        }

        private NeuralNetworkModel nnModel;
        public NeuralNetworkModel NNModel { get { return nnModel; } set { nnModel = value; OnPropertyChanged(); } }
    }
}
