//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainer.StaticGraph.Disposable;
using System;
using System.Collections.Generic;
using System.Data;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace DeepTrainerTester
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

        public static async Task<Tuple<string, uint>> LoadCsvFileToString(string fileName)
        {
            using (var reader = new StreamReader(fileName))
            {
                string text = await reader.ReadToEndAsync().ConfigureAwait(false);
                using (var table = DeepTrainer.Data.NumericCsv.Parse(text))
                    return Tuple.Create(text, (uint)table.Columns.Count);
            }
        }

        public static bool IsCSV(string filename)
        {
            try
            {
                using (var table = DeepTrainer.Data.NumericCsv.Parse(File.ReadAllText(filename)))
                    return table.Columns.Count >= 2;
            }
            catch (Exception ex) when (ex is IOException || ex is UnauthorizedAccessException || ex is FormatException)
            {
                return false;
            }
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
