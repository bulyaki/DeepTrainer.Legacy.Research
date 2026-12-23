#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <vector>

namespace DeepTrainer::StaticGraph::Checkpoint
{
    // DTP version 1 stores unsigned dimensions and IEEE single-precision
    // parameters in big-endian order. The dataset is kept separately.
    constexpr std::uint32_t signature = 0x44545001;
    static_assert(sizeof(float) == sizeof(std::uint32_t));

    template<class Network>
    inline void write(std::ostream& stream, const Network& network)
    {
        auto word = [&](std::uint32_t value) {
            for (int shift = 24; shift >= 0; shift -= 8)
                stream.put(static_cast<char>((value >> shift) & 0xff));
        };
        auto matrix = [&](const auto& data) {
            word(data.GetRows());
            word(data.GetColumns());
            for (unsigned int i = 0; i < data.GetRows() * data.GetColumns(); ++i) {
                const float value = data[i];
                if (!std::isfinite(value)) throw std::runtime_error("Invalid checkpoint value");
                std::uint32_t bits;
                std::memcpy(&bits, &value, sizeof(bits));
                word(bits);
            }
        };
        word(signature);
        word(network.LayerCount);
        for (unsigned int layer = 1; layer < network.LayerCount; ++layer) {
            matrix(network.Weight[layer]);
            matrix(network.Bias[layer]);
        }
        if (!stream) throw std::runtime_error("Could not write checkpoint");
    }

    template<class Network>
    inline void read(std::istream& stream, Network& network)
    {
        auto word = [&]() {
            std::uint32_t value = 0;
            for (int i = 0; i < 4; ++i) {
                int byte = stream.get();
                if (byte == std::char_traits<char>::eof()) throw std::runtime_error("Incomplete checkpoint");
                value = (value << 8) | static_cast<std::uint32_t>(byte);
            }
            return value;
        };
        if (word() != signature || word() != network.LayerCount)
            throw std::runtime_error("Incompatible checkpoint or layer count");

        // Validate every field before modifying the live network.
        std::vector<float> values;
        auto matrix = [&](const auto& data) {
            if (word() != data.GetRows() || word() != data.GetColumns())
                throw std::runtime_error("Checkpoint dimensions do not match the network");
            for (unsigned int i = 0; i < data.GetRows() * data.GetColumns(); ++i) {
                const auto bits = word();
                float value;
                std::memcpy(&value, &bits, sizeof(value));
                if (!std::isfinite(value)) throw std::runtime_error("Invalid checkpoint value");
                values.push_back(value);
            }
        };
        for (unsigned int layer = 1; layer < network.LayerCount; ++layer) {
            matrix(network.Weight[layer]);
            matrix(network.Bias[layer]);
        }
        if (stream.peek() != std::char_traits<char>::eof() || stream.bad())
            throw std::runtime_error("Invalid checkpoint length");

        auto next = values.begin();
        auto restore = [&](auto& data) {
            for (unsigned int i = 0; i < data.GetRows() * data.GetColumns(); ++i) data[i] = *next++;
        };
        for (unsigned int layer = 1; layer < network.LayerCount; ++layer) {
            restore(network.Weight[layer]);
            restore(network.Bias[layer]);
        }
    }
}
