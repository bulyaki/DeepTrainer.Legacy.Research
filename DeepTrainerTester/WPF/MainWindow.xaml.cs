//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DevZest.Windows.Docking;
using System;
using System.Windows;

namespace DeepTrainerTester
{           
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        public MainWindow()
        {
            var viewModel = new ViewModel.Main();
            DataContext = viewModel;
            InitializeComponent();
            viewModel.mainDockControl = dockControl;
        }

        private void SaveLayout_Click(object sender, RoutedEventArgs e)
        {

        }

        private void LoadLayout_Click(object sender, RoutedEventArgs e)
        {

        }

        private void Theme_Click(object sender, RoutedEventArgs e)
        {

        }

        private void OnActiveItemChanged(object sender, EventArgs e)
        {

        }

        private void OnDockItemStateChanged(object sender, DevZest.Windows.Docking.DockItemStateEventArgs e)
        {

        }

        private void OnDockItemStateChanging(object sender, DevZest.Windows.Docking.DockItemStateEventArgs e)
        {

        }

        private void OnFocusedItemChanged(object sender, EventArgs e)
        {

        }

        private void MenuItem_Click(object sender, RoutedEventArgs e)
        {

        }

        private void OnActiveDocumentChanged(object sender, EventArgs e)
        {

        }
    }
}
