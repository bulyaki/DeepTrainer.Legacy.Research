using System;
using System.Data;
using System.Globalization;
using System.IO;

namespace DeepTrainer.Data
{
    internal static class NumericCsv
    {
        internal static DataTable Parse(string input)
        {
            if (string.IsNullOrWhiteSpace(input))
                throw new FormatException("Select a non-empty numeric dataset.");

            var table = new DataTable { Locale = CultureInfo.InvariantCulture };
            using (var reader = new StringReader(input.TrimStart('\uFEFF')))
            {
                char separator = ',';
                int row = 0;
                string line;
                while ((line = reader.ReadLine()) != null)
                {
                    ++row;
                    if (string.IsNullOrWhiteSpace(line)) continue;
                    if (table.Columns.Count == 0 && line.Contains(";")) separator = ';';
                    var fields = line.Split(separator);
                    if (table.Columns.Count == 0)
                        for (int i = 0; i < fields.Length; ++i)
                            table.Columns.Add(i.ToString(CultureInfo.InvariantCulture), typeof(float));

                    if (fields.Length != table.Columns.Count)
                        throw new FormatException($"Unexpected column count on row {row}.");

                    var data = table.NewRow();
                    for (int i = 0; i < fields.Length; ++i)
                    {
                        string field = separator == ';' ? fields[i].Replace(',', '.') : fields[i];
                        float value;
                        if (!float.TryParse(field, NumberStyles.Float, CultureInfo.InvariantCulture, out value)
                            || float.IsNaN(value) || float.IsInfinity(value))
                            throw new FormatException($"Invalid number on row {row}, column {i + 1}.");
                        data[i] = value;
                    }
                    table.Rows.Add(data);
                }
            }
            if (table.Rows.Count == 0) throw new FormatException("Dataset is empty.");
            return table;
        }
    }
}
