//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Data;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTesterService
{
    public class Utility
    {
        public static Stream StreamFromString(string s)
        {
            var stream = new MemoryStream();
            var writer = new StreamWriter(stream);
            writer.Write(s);
            writer.Flush();
            stream.Position = 0;
            return stream;
        }

        public static async Task<DataTable> LoadCSVFromString(String input)
        {
            DataTable dataTable = new DataTable();
            char separator = ';';
            using (Stream stream = StreamFromString(input))
            {
                using (StreamReader sr = new StreamReader(stream))
                {
                    string firstLine = sr.ReadLine();
                    int semiColonPos = firstLine.IndexOf(';');
                    if (semiColonPos < 0)
                    {
                        separator = ',';
                    }
                }
            }

            string[] rows = input.Split('\n');
            for (int i = 0; i < rows.Count() - 1; i++)
            {
                string[] rowValues = rows[i].Split(separator);
                {
                    if (i == 0)
                    {
                        for (int j = 0; j < rowValues.Count(); j++)
                        {
                            if (string.IsNullOrEmpty(rowValues[j].ToString())) break;
                            dataTable.Columns.Add(j.ToString());
                        }
                    }
                    DataRow dr = dataTable.NewRow();
                    for (int k = 0; k < rowValues.Count(); k++)
                    {
                        string tempStr = rowValues[k].ToString();
                        if (string.IsNullOrEmpty(tempStr)) break;
                        dr[k] = tempStr.Replace(',', '.');
                    }
                    dataTable.Rows.Add(dr);
                }
            }
            return dataTable;
        }
    }
}
