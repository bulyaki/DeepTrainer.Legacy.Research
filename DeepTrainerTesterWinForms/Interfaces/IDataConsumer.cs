//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterWinForms.Interfaces
{
    public interface IDataConsumer
    {
        EDataType DataType { get; }
        IDataProvider DataProvider { get; set; }
        object SharedConsumerMutex { get; set; }
    }
}
