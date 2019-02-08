//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Windows;
using System.Windows.Controls;
using DeepTrainerTester.Interfaces;
using DeepTrainerTester.Model;
using DeepTrainerTester.ViewModel;
using DevZest.Windows.Docking;

namespace DeepTrainerTester.View
{
    /// <summary>
    /// Interaction logic for ErrorsView.xaml
    /// </summary>
    partial class ParameterGLView : DockItem
    {
        public ParameterGLView(NeuralNetworkModel model)
        {
            InitializeComponent();
            DataContext = new ParameterGL(App.Current.MainWindow.DataContext as IDataProvider, this.openGLControl, model);
        }

        private void OpenGLControl_OpenGLDraw(object sender, SharpGL.SceneGraph.OpenGLEventArgs args)
        {
            (DataContext as ParameterGL).UpdateWindow();
        }

        private void OpenGLControl_OpenGLInitialized(object sender, SharpGL.SceneGraph.OpenGLEventArgs args)
        {
            (DataContext as ParameterGL).InitializeGL();
        }

        private void OpenGLControl_Resized(object sender, SharpGL.SceneGraph.OpenGLEventArgs args)
        {
            (DataContext as ParameterGL).ResizeGL();
        }
    }
}
