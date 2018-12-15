using System;
using System.ComponentModel;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Collections.Specialized;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterWPF
{
    public class ScatterPlotCollection : ObservableCollectionEx<KeyValuePair<double, double>>
    {
        public ScatterPlotCollection() : base() { }
    }

    public class ObservableCollectionEx<T> : ObservableCollection<T>
    {
        public void ReplaceAt(T newElement, int index)
        {
            CheckReentrancy();
            if (index < 0 || index >= Items.Count())
                return;
            T oldElement = Items[index];
            Items[index] = newElement;
            this.OnPropertyChanged(new PropertyChangedEventArgs("Item[]"));
            OnCollectionChanged(new NotifyCollectionChangedEventArgs(NotifyCollectionChangedAction.Replace, newElement, oldElement, index));
        }

        public void ReplaceAll(IEnumerable<T> dataToAdd)
        {
            CheckReentrancy();
            int startingIndex = 0;

            List<T> oldItems = Items.ToList();
            Items.Clear();
            OnCollectionChanged(new NotifyCollectionChangedEventArgs(NotifyCollectionChangedAction.Remove, oldItems, startingIndex));
            ((List<T>)Items).AddRange(dataToAdd);

            OnCollectionChanged(new NotifyCollectionChangedEventArgs(NotifyCollectionChangedAction.Add, dataToAdd, startingIndex));
        }

        public void AddRange(IEnumerable<T> dataToAdd)
        {
            CheckReentrancy();
            int startingIndex = this.Count;
            foreach (var data in dataToAdd)
            {
                this.Items.Add(data);
            }

            this.OnPropertyChanged(new PropertyChangedEventArgs("Count"));
            this.OnPropertyChanged(new PropertyChangedEventArgs("Item[]"));

            var changedItems = new List<T>(dataToAdd);
            OnCollectionChanged(new NotifyCollectionChangedEventArgs(NotifyCollectionChangedAction.Add, changedItems, startingIndex));
        }
    }
}
