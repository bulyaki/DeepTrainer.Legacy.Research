//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Common;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Imaging;
using System.Globalization;
using System.Linq;
using System.Text;
using System.Windows.Data;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace DeepTrainerTester.Converter
{
    public class ActivationToStringConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, CultureInfo culture)
        {
            var activationEntry = value as ActivationEntry;
            if (activationEntry == null)
                throw new ArgumentNullException("ActivationEntry");

            return activationEntry.Name;
       }

        public object ConvertBack(object value, Type targetType, object parameter, CultureInfo culture)
        {
            var strEntry = value as string;
            if (strEntry == null)
                throw new ArgumentNullException("string");
            return new ActivationEntry(strEntry);
        }
    }
}
