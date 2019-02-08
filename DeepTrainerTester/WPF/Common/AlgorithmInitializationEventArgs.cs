//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;

namespace DeepTrainerTester.Common
{
    public class AlgorithmInitializationEventArgs : EventArgs
    {
        private uint _outputCount;

        public AlgorithmInitializationEventArgs(string inputData, uint inputCount = 0, uint outputCount = 0)
        {
            InputData = inputData;
            InputCount = inputCount;
            _outputCount = outputCount;
        }

        public string InputData { get; }
        public uint InputCount { get; }
        public uint OutputCount { get { return _outputCount; } }
    }
}
