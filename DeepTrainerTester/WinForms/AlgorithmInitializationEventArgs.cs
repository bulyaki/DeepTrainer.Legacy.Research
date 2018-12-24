//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterWinForms
{
    public class AlgorithmInitializationEventArgs : EventArgs
    {
        private string _inputData;
        private uint _inputCount;
        private uint _outputCount;

        public AlgorithmInitializationEventArgs(string inputData, uint inputCount = 0, uint outputCount = 0)
        {
            _inputData = inputData;
            _inputCount = inputCount;
            _outputCount = outputCount;
        }

        public string InputData { get { return _inputData; } }
        public uint InputCount { get { return _inputCount; } }
        public uint OutputCount { get { return _outputCount; } }
    }
}
