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
        public static Task<DataTable> MatrixToDataTable(Matrix matrix)
        {
            var table = new DataTable();
            for (uint i = 0; i < matrix.Columns; ++i)
                table.Columns.Add();
            for (uint j = 0; j < matrix.Rows; ++j)
            {
                var row = table.Rows.Add();
                for (uint i = 0; i < matrix.Columns; ++i)
                    row[(int)i] = matrix[j, i];
            }
            return Task.FromResult(table);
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

        public static Task<byte[]> Decompress(byte[] fileToDecompress)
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

                        return Task.FromResult(decompressedFileStream.ToArray());
                    }
                }
            }
        }
    }
}
