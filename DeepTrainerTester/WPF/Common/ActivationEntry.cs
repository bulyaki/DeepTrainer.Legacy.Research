//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTester.Common
{
    public class ActivationEntry
    {
        public string Name { get; set; }

        public ActivationEntry(string name)
        {
            Name = name;
        }

        public override string ToString()
        {
            return Name;
        }
    }
}
