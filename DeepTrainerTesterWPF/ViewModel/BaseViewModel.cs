using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterWPF.ViewModel
{
    public abstract class BaseViewModel : INotifyPropertyChanged
    {
#if DEBUG
        private static int nextObjectId = 0;
        private int objectDebugId = nextObjectId++;

        public int ObjectDebugId
        {
            get
            {
                return objectDebugId;
            }
        }
#endif //  DEBUG

        public event PropertyChangedEventHandler PropertyChanged;

        protected virtual void OnPropertyChanged([CallerMemberName] string propertyName = "")
        {
            this.PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(propertyName));
        }
    }
}
