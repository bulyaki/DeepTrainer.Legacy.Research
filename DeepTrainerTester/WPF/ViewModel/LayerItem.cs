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
        private Visibility visibility;
        private uint count;
        private ActivationEntry activation;

        public Visibility IsVisible
        {
            get { return visibility; }
            set { if (visibility != value) { visibility = value; OnPropertyChanged(); } }
        }

        public uint Value
        {
            get { return count; }
            set { if (count != value) { count = value; OnPropertyChanged(); } }
        }

        public ActivationEntry SelectedActivation
        {
            get { return activation; }
            set { if (value != null && activation != value) { activation = value; OnPropertyChanged(); } }
        }
    }
}
