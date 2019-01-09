//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Common;
using System.Windows;

namespace DeepTrainerTester.ViewModel
{
    public class LayerItem : NotifyPropertyChangedBase
    {
        private Visibility _isVisible;
        public Visibility IsVisible { get { return _isVisible; } set { _isVisible = value; OnPropertyChanged(); } }
        private uint _value;
        public uint Value { get { return _value; } set { _value = value; OnPropertyChanged(); } }
        private ActivationEntry _selectedActivation;
        public ActivationEntry SelectedActivation { get { return _selectedActivation; } set { _selectedActivation = value; OnPropertyChanged(); } }
    };
}
