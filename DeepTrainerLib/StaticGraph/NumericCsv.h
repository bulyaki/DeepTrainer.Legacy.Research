#pragma once

#include <algorithm>
#include <cmath>
#include <fstream>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace DeepTrainer::IO
{
    template<class Matrix>
    class NumericCsv
    {
        static std::ifstream open(const std::string& path)
        {
            std::ifstream file(path, std::ios::binary);
            if (!file) throw std::runtime_error("Could not open dataset");
            return file;
        }

        static std::string firstRow(std::istream& source)
        {
            std::string line;
            while (std::getline(source, line)) {
                if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
                if (line.find_first_not_of(" \r\t") != std::string::npos) return line;
            }
            throw std::invalid_argument("Dataset is empty");
        }

        static char separator(const std::string& line)
        {
            return line.find(';') == std::string::npos ? ',' : ';';
        }

    public:
        static Matrix Read(std::istream& source)
        {
            std::string line = firstRow(source);
            const char delimiter = separator(line);
            const auto width = 1 + std::count(line.begin(), line.end(), delimiter);
            std::vector<float> values;
            unsigned rows = 0;
            do {
                if (line.find_first_not_of(" \r\t") == std::string::npos) continue;
                if (line.back() == delimiter || 1 + std::count(line.begin(), line.end(), delimiter) != width)
                    throw std::invalid_argument("Inconsistent column count on data row " + std::to_string(rows + 1));
                if (delimiter == ';') std::replace(line.begin(), line.end(), ',', '.');
                std::istringstream tokens(line);
                std::string field;
                while (std::getline(tokens, field, delimiter)) {
                    std::istringstream token(field);
                    token.imbue(std::locale::classic());
                    float value;
                    if (!(token >> value) || !std::isfinite(value) || !(token >> std::ws).eof())
                        throw std::invalid_argument("Invalid number on data row " + std::to_string(rows + 1));
                    values.push_back(value);
                }
                if (values.size() > (std::numeric_limits<unsigned>::max)())
                    throw std::length_error("Dataset exceeds matrix capacity");
                ++rows;
            } while (std::getline(source, line));
            if (source.bad()) throw std::runtime_error("Dataset read failed");

            Matrix matrix(rows, static_cast<unsigned>(width));
            for (unsigned i = 0; i < values.size(); ++i) matrix[i] = values[i];
            return matrix;
        }

        static Matrix LoadDatafile(const std::string& path)
        {
            auto file = open(path);
            return Read(file);
        }

        static unsigned GetCSVRows(const std::string& path)
        {
            auto file = open(path);
            unsigned count = 0;
            std::string line;
            while (std::getline(file, line))
                if (line.find_first_not_of(" \r\t") != std::string::npos) ++count;
            if (file.bad()) throw std::runtime_error("Dataset read failed");
            return count;
        }

        static unsigned GetCSVColumns(const std::string& path)
        {
            auto file = open(path);
            const auto line = firstRow(file);
            return static_cast<unsigned>(1 + std::count(line.begin(), line.end(), separator(line)));
        }

        static void GetCSVSeparator(const std::string& path, char& delimiter, char& decimal)
        {
            auto file = open(path);
            delimiter = separator(firstRow(file));
            decimal = delimiter == ';' ? ',' : '.';
        }

        static long GetFileSize(const std::string& path)
        {
            auto file = open(path);
            file.seekg(0, std::ios::end);
            const std::streamoff bytes = file.tellg();
            if (bytes < 0 || bytes > (std::numeric_limits<long>::max)())
                throw std::length_error("Invalid dataset size");
            return static_cast<long>(bytes);
        }
    };
}
