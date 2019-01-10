//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;

namespace DeepTrainerTester.Commands
{
    public static class DeepTrainerCommands
    {
        private static RoutedCommand loadCSV;
        public static RoutedCommand LoadCSV
        {
            get
            {
                if (loadCSV == null)
                    loadCSV = new RoutedCommand("LoadCSV", typeof(DeepTrainerCommands));
                return loadCSV;
            }
        }

        private static RoutedCommand startLearning;
        public static RoutedCommand StartLearning
        {
            get
            {
                if (startLearning == null)
                    startLearning = new RoutedCommand("StartLearning", typeof(DeepTrainerCommands));
                return startLearning;
            }
        }

        private static RoutedCommand stopLearning;
        public static RoutedCommand StopLearning
        {
            get
            {
                if (stopLearning == null)
                    stopLearning = new RoutedCommand("StopLearning", typeof(DeepTrainerCommands));
                return stopLearning;
            }
        }

        private static RoutedCommand pauseLearning;
        public static RoutedCommand PauseLearning
        {
            get
            {
                if (pauseLearning == null)
                    pauseLearning = new RoutedCommand("PausetLearning", typeof(DeepTrainerCommands));
                return pauseLearning;
            }
        }

        private static RoutedCommand showRegression;
        public static RoutedCommand ShowRegression
        {
            get
            {
                if (showRegression == null)
                    showRegression = new RoutedCommand("ShowRegression", typeof(DeepTrainerCommands));
                return showRegression;
            }
        }

        private static RoutedCommand showErrors;
        public static RoutedCommand ShowErrors
        {
            get
            {
                if (showErrors == null)
                    showErrors = new RoutedCommand("ShowErrors", typeof(DeepTrainerCommands));
                return showErrors;
            }
        }

        private static RoutedCommand showComparison;
        public static RoutedCommand ShowComparison
        {
            get
            {
                if (showComparison == null)
                    showComparison = new RoutedCommand("ShowComparison", typeof(DeepTrainerCommands));
                return showComparison;
            }
        }

        private static RoutedCommand showNetworkView;
        public static RoutedCommand ShowNetworkView
        {
            get
            {
                if (showNetworkView == null)
                    showNetworkView = new RoutedCommand("ShowNetworkView", typeof(DeepTrainerCommands));
                return showNetworkView;
            }
        }

        private static RoutedCommand showParameterMatrix;
        public static RoutedCommand ShowParameterMatrix
        {
            get
            {
                if (showParameterMatrix == null)
                    showParameterMatrix = new RoutedCommand("ShowParameterMatrix", typeof(DeepTrainerCommands));
                return showParameterMatrix;
            }
        }

        private static RoutedCommand startPoly1500;
        public static RoutedCommand StartPoly1500
        {
            get
            {
                if (startPoly1500 == null)
                    startPoly1500 = new RoutedCommand("StartPoly1500", typeof(DeepTrainerCommands));
                return startPoly1500;
            }
        }

        private static RoutedCommand startPoly15000;
        public static RoutedCommand StartPoly15000
        {
            get
            {
                if (startPoly15000 == null)
                    startPoly15000 = new RoutedCommand("StartPoly15000", typeof(DeepTrainerCommands));
                return startPoly15000;
            }
        }

        private static RoutedCommand startSin3600;
        public static RoutedCommand StartSin3600
        {
            get
            {
                if (startSin3600 == null)
                    startSin3600 = new RoutedCommand("StartSin3600", typeof(DeepTrainerCommands));
                return startSin3600;
            }
        }

        private static RoutedCommand startSinx_per_x3600;
        public static RoutedCommand StartSinx_per_x3600
        {
            get
            {
                if (startSinx_per_x3600 == null)
                    startSinx_per_x3600 = new RoutedCommand("StartSinx_per_x3600", typeof(DeepTrainerCommands));
                return startSinx_per_x3600;
            }
        }

        private static RoutedCommand startSpiral2200;
        public static RoutedCommand StartSpiral2200
        {
            get
            {
                if (startSpiral2200 == null)
                    startSpiral2200 = new RoutedCommand("StartSpiral2200", typeof(DeepTrainerCommands));
                return startSpiral2200;
            }
        }

        private static RoutedCommand startHotRolling7;
        public static RoutedCommand StartHotRolling7
        {
            get
            {
                if (startHotRolling7 == null)
                    startHotRolling7 = new RoutedCommand("StartHotRolling7", typeof(DeepTrainerCommands));
                return startHotRolling7;
            }
        }

        private static RoutedCommand startHotRolling21;
        public static RoutedCommand StartHotRolling21
        {
            get
            {
                if (startHotRolling21 == null)
                    startHotRolling21 = new RoutedCommand("StartHotRolling21", typeof(DeepTrainerCommands));
                return startHotRolling21;
            }
        }
    }
}
