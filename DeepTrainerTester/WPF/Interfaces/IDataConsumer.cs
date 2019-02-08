//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Common;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTester.Interfaces
{
    public interface IDataConsumer
    {
        EDataType DataType { get; }
        IDataProvider DataProvider { get; set; }
        object SharedConsumerMutex { get; set; }
    }
}
