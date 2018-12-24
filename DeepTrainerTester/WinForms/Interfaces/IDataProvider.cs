//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.Disposable;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterWinForms.Interfaces
{
    public interface IDataProvider
    {
        //Dictionary<int, EDataType> RegisteredConsumers { get; set; }
        //bool IsDataReady { get; set; }
        object SharedProviderMutex { get; set; }
        object GetData(EDataType dataType);
        void ResetData();
        //bool IsRegistered(int identifier);
        //void RegisterConsumer(int identifier, EDataType dataType);
        //void UnregisterConsumer(int identifier);
    }
}
