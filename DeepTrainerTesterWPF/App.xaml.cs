using DeepTrainerTesterWPF.ViewModel;
using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

namespace DeepTrainerTesterWPF
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        public MainViewModel ViewModel;
        private void Application_Startup(object sender, StartupEventArgs e)
        {
            /* create the window */
            var mainWindow = new MainWindow();
            this.MainWindow = mainWindow;
            mainWindow.Show();

            /* attach the mainViewModel */
            ViewModel = new MainViewModel();
            mainWindow.DataContext = ViewModel;
        }
    }
}
