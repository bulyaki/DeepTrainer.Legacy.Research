//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Common;

namespace DeepTrainerTester.Interfaces
{
    public interface IDataProvider
    {
        object SharedProviderMutex { get; set; }
        object GetData(EDataType dataType);
        void ResetData();
    }
}
