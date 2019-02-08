//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;

namespace DeepTrainerTester.Common
{
    public class DelegateCommand<T> : System.Windows.Input.ICommand 
    {
        private readonly Predicate<T> _canExecute;
        private readonly Action<T> _execute;

        public DelegateCommand(Action<T> execute)
            : this(execute, null)
        {
        }

        public DelegateCommand(Action<T> execute, Predicate<T> canExecute)
        {
            _execute = execute;
            _canExecute = canExecute;
        }

        public bool CanExecute(object parameter)
        {
            if (_canExecute == null)
                return true;

            return _canExecute((T)parameter);
        }

        public void Execute(object parameter)
        {
            _execute((T)parameter);
        }
        private EventHandler _canExecuteChanged;
        public event EventHandler CanExecuteChanged
        {
            add { _canExecuteChanged += value; CommandManager.RequerySuggested += value; }
            remove { _canExecuteChanged -= value; CommandManager.RequerySuggested -= value; }
        }

        public void RaiseCanExecuteChanged()
        {
            var handler = _canExecuteChanged;
            if (handler != null)
                handler(this, EventArgs.Empty);
        }
    }
}
