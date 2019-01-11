//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Common;
using DeepTrainerTester.Model;
using System;
using System.Runtime.CompilerServices;
using System.Windows;

namespace DeepTrainerTester.ViewModel
{
    public class LayerItem : NotifyPropertyChangedBase
    {
        public int Index { get; set; } = 0;
        private Visibility _isVisible;
        public Visibility IsVisible {
            get { return _isVisible; }
            set
            {
                _isVisible = value;
                if (_isVisible == Visibility.Visible)
                {
                    if (GetModel?.Invoke()?.NeuronCounts?.Count > Index)
                    {
                        GetModel().NeuronCounts[Index] = Value;
                    }
                    else
                    {
                        GetModel?.Invoke()?.NeuronCounts?.Insert(Index, Value);
                    }
                    if (GetModel?.Invoke()?.ActivationFunctions?.Count > Index)
                    {
                        GetModel().ActivationFunctions[Index] = SelectedActivation.Type;
                    }
                    else
                    {
                        GetModel?.Invoke()?.ActivationFunctions?.Insert(Index, SelectedActivation.Type);
                    }
                }
                else
                {
                    if (GetModel?.Invoke()?.NeuronCounts?.Count > Index)
                    {
                        GetModel?.Invoke()?.NeuronCounts?.RemoveAt(Index);
                    }
                    if (GetModel?.Invoke()?.ActivationFunctions?.Count > Index)
                    {
                        GetModel?.Invoke()?.ActivationFunctions?.RemoveAt(Index);
                    }
                }
                OnPropertyChanged();
            }
        }
        private uint _value;
        public uint Value {
            get { return _value; }
            set
            {
                _value = value;
                if (GetModel != null && GetModel?.Invoke().NeuronCounts.Count > Index)
                {
                    GetModel().NeuronCounts[Index] = value;
                    OnPropertyChanged("Value");
                }
                OnPropertyChanged();
            }
        }
        private ActivationEntry _selectedActivation;
        public ActivationEntry SelectedActivation
        {
            get { return _selectedActivation; }
            set
            {
                _selectedActivation = value;
                if (GetModel != null && GetModel?.Invoke().ActivationFunctions.Count > Index)
                {
                    GetModel().ActivationFunctions[Index] = value.Type;
                }
                OnPropertyChanged();
            }
        }
        public Func<NeuralNetworkModel> GetModel { get; set; }
    };
}
