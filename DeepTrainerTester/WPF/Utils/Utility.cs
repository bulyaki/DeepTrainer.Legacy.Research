//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Managed;
using System;
using System.Data;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Threading.Tasks;
using System.Management;

namespace DeepTrainerTester.Utils
{
    public class Utility
    {
        public static async Task<DataTable> MatrixToDataTable(Matrix matrix)
        {
            DataTable ret = new DataTable();
            for (uint i = 0; i < matrix.Columns; ++i)
            {
                DataColumn column = ret.Columns.Add();

                for (uint j = 0; j < matrix.Rows; ++j)
                {
                    DataRow row = ret.Rows.Add();
                    ret.Rows[(int)j][(int)i] = matrix[j, i];
                }
            }
            return ret;
        }

        public static string ActivationTypeToString(ActivationType value)
        {
            switch (value)
            {
                default:
                case ActivationType.Linear: return "Linear";
                case ActivationType.Sigmoid: return "Sigmoid";
                case ActivationType.HyperbolicTangent: return "TanH";
                case ActivationType.ArcusTangent: return "ArcTan";
                case ActivationType.ReLU: return "ReLU";
                case ActivationType.PReLU: return "PReLU";
                case ActivationType.ELU: return "ELU";
                case ActivationType.SoftPlus: return "SoftPlus";
            }
        }

        public static ActivationType ToActivationType(String value)
        {
            switch (value)
            {
                default:
                case "Linear": return ActivationType.Linear;
                case "Sigmoid": return ActivationType.Sigmoid;
                case "TanH": return ActivationType.HyperbolicTangent;
                case "ArcTan": return ActivationType.ArcusTangent;
                case "ReLU": return ActivationType.ReLU;
                case "PReLU": return ActivationType.PReLU;
                case "ELU": return ActivationType.ELU;
                case "SoftPlus": return ActivationType.SoftPlus;
            }
        }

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

        public static async Task<Tuple<string, uint>> LoadCsvFileToString(String fileName)
        {
            uint dataColumns = 2;
            string fulltext = "";
            char separator = ';';
            if (File.Exists(fileName))
            {
                using (StreamReader sr = new StreamReader(fileName))
                {
                    string firstLine = sr.ReadLine();
                    int semiColonPos = firstLine.IndexOf(';');
                    if (semiColonPos < 0)
                    {
                        separator = ',';
                    }
                }
                using (StreamReader sr = new StreamReader(fileName))
                {
                    string firstLine = sr.ReadLine();
                    string[] columns = firstLine.Split(separator);
                    dataColumns = (uint)(int)columns.Count();
                }
                using (StreamReader sr = new StreamReader(fileName))
                {
                    fulltext = sr.ReadToEnd().ToString();
                }
            }
            return Tuple.Create<string, uint>(fulltext, dataColumns);
        }

        public static bool IsCSV(string filename)
        {
            bool ret = true;
            try
            {
                var table = LoadCsvFile(filename).Result;
                if (table.Columns.Count < 2 || table.Rows.Count < 1)
                {
                    ret = false;
                }
            }
            catch(Exception)
            {
                ret = false;
            }
            return ret;
        }

        public static async Task<DataTable> LoadCsvFile(String fileName)
        {
            DataTable dataTable = new DataTable();
            string Fulltext;
            char separator = ';';
            if (File.Exists(fileName))
            {
                using (StreamReader sr = new StreamReader(fileName))
                {
                    string firstLine = sr.ReadLine();
                    int semiColonPos = firstLine.IndexOf(';');
                    if (semiColonPos < 0)
                    {
                        separator = ',';
                    }
                }
                using (StreamReader sr = new StreamReader(fileName))
                {
                    while (!sr.EndOfStream)
                    {
                        Fulltext = sr.ReadToEnd().ToString();
                        string[] rows = Fulltext.Split('\n');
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
                    }
                }
            }
            return dataTable;
        }

        public static async Task<byte[]> Decompress(byte[] fileToDecompress)
        {
            using (MemoryStream originalFileStream = new MemoryStream(fileToDecompress))
            {
                using (MemoryStream decompressedFileStream = new MemoryStream())
                {
                    using (GZipStream decompressionStream = new GZipStream(originalFileStream, CompressionMode.Decompress))
                    {
                        //Copy the decompression stream into the output file.
                        byte[] buffer = new byte[4096];
                        int numRead;
                        while ((numRead = decompressionStream.Read(buffer, 0, buffer.Length)) != 0)
                        {
                            decompressedFileStream.Write(buffer, 0, numRead);
                        }

                        return decompressedFileStream.ToArray();
                    }
                }
            }
        }
    }
}
