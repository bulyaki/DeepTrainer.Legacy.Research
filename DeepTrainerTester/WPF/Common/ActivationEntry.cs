//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Managed;
using DeepTrainerTester.Utils;

namespace DeepTrainerTester.Common
{
    public class ActivationEntry : NotifyPropertyChangedBase
    {
        private string _name;
        public string Name { get { return _name; } set { _name = value; _type = Utility.ToActivationType(_name); OnPropertyChanged(); } }
        private ActivationType _type;
        public ActivationType Type { get { return _type; } set { _type = value; _name = Utility.ActivationTypeToString(_type); OnPropertyChanged(); } }

        public ActivationEntry(ActivationType type)
        {
            Type = type;
        }

        public ActivationEntry(string name)
        {
            Name = name;
        }

        public override string ToString()
        {
            return _name;
        }
    }
}
