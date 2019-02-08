//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTester.Common
{
    public class AlgorithmEntry
    {
        public string Name { get; set; }

        public AlgorithmEntry(string name)
        {
            Name = name;
        }

        public override string ToString()
        {
            return Name;
        }
    }
}
