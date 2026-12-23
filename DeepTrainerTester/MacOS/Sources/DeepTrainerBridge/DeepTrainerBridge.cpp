//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//
//  C++ implementation of the C bridge declared in DeepTrainerBridge.h.
//  This file is compiled as C++17; it #includes the native C++ library
//  headers which SPM makes available because DeepTrainerBridge depends on
//  the DeepTrainerStaticGraph target.
//***************************************************************************

#include "DeepTrainerBridge.h"

// ── DeepTrainerLib C++ headers ────────────────────────────────────────────
#include "Globals.h"
#include "NeuralNetworkParameters.h"
#include "NeuralNetwork.h"
#include "IAlgorithm.h"
#include "IBackpropagation.h"
#include "IResilientPropagation.h"
#include "Backpropagation.h"
#include "BatchBackpropagation.h"
#include "DistributedBatchBackpropagation.h"
#include "ResilientPropagation.h"
#include "DistributedResilientPropagation.h"
#include "DeepTrainerAlgorithmBase.h"
#include "Matrix.h"

#include <memory>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cstring>
#include <algorithm>
#include <thread>

using namespace DeepTrainer::StaticGraph;

// ── Internal context ──────────────────────────────────────────────────────

struct DTContext {
    std::shared_ptr<CNeuralNetworkParameters>  params;
    std::shared_ptr<CNeuralNetwork>            neuralNetwork;
    std::shared_ptr<CDeepTrainerAlgorithmBase> algorithm;  // concrete type stored here
    int  algorithmType;
    // Cached pointers cast to the appropriate interface (may be null)
    IBackpropagation*       bp  = nullptr;
    IResilientPropagation*  rp  = nullptr;
};

// ── CSV parsing ───────────────────────────────────────────────────────────
// Returns a CMatrix where each row is one sample and each column is one
// feature (matching the CNeuralNetworkParameters(const CMatrix&, ...) ctor).

static CMatrix ParseCSV(const std::string& csv)
{
    // Split into lines
    std::vector<std::string> lines;
    {
        std::istringstream ss(csv);
        std::string line;
        while (std::getline(ss, line)) {
            // Trim CR/LF
            while (!line.empty() && (line.back() == '\r' || line.back() == '\n'))
                line.pop_back();
            if (!line.empty())
                lines.push_back(line);
        }
    }
    if (lines.empty()) throw std::runtime_error("CSV is empty");

    // Detect delimiter (try ';' first, then ',')
    char delim = ';';
    if (lines[0].find(';') == std::string::npos)
        delim = ',';

    // Count columns from first line
    uint32_t colCount = 0;
    {
        std::istringstream ls(lines[0]);
        std::string tok;
        while (std::getline(ls, tok, delim)) colCount++;
    }
    if (colCount == 0) throw std::runtime_error("CSV has no columns");

    uint32_t rowCount = static_cast<uint32_t>(lines.size());
    CMatrix data(rowCount, colCount);

    for (uint32_t r = 0; r < rowCount; r++) {
        std::istringstream ls(lines[r]);
        std::string tok;
        uint32_t c = 0;
        while (std::getline(ls, tok, delim) && c < colCount) {
            // Replace ',' with '.' for locales that use comma as decimal
            std::replace(tok.begin(), tok.end(), ',', '.');
            double val = 0.0;
            try { val = std::stod(tok); } catch (...) {}
            data.Set(r, c, static_cast<MatrixType>(val));
            c++;
        }
    }
    return data;
}

// ── Helper: cast algorithm to base ────────────────────────────────────────
static CDeepTrainerAlgorithmBase* BaseAlgo(DTHandle h) {
    return static_cast<DTContext*>(h)->algorithm.get();
}

// ═════════════════════════════════════════════════════════════════════════════
// C API implementation
// ═════════════════════════════════════════════════════════════════════════════

void dt_globals_set_matrix_partition_size(int size) {
    // SetMatrixPartitionSize() is declared but not implemented in Globals.cpp;
    // set the public static member directly.
    Globals::MatrixPartitionSize = static_cast<unsigned int>(size);
}

// ── dt_create ─────────────────────────────────────────────────────────────
DTHandle dt_create(
    const char*     csvData,
    const uint32_t* neuronCounts,
    int             layerCount,
    const int*      activations,
    float           normLow,
    float           normHigh,
    int             algorithmType)
{
    try {
        auto ctx = std::make_unique<DTContext>();
        ctx->algorithmType = algorithmType;

        // Build neuron-count and activation vectors
        std::vector<uint32_t> neurons(neuronCounts, neuronCounts + layerCount);
        std::vector<EActivation> acts;
        for (int i = 0; i < layerCount; i++)
            acts.push_back(static_cast<EActivation>(activations[i]));

        // Parse CSV into a CMatrix
        CMatrix inputData = ParseCSV(std::string(csvData));

        // Build parameters
        ctx->params = std::make_shared<CNeuralNetworkParameters>(
            inputData, neurons, acts);
        ctx->params->SetNormalizationLowerBound(normLow);
        ctx->params->SetNormalizationUpperBound(normHigh);

        // Build and initialise neural network
        ctx->neuralNetwork = std::make_shared<CNeuralNetwork>(*ctx->params);
        ctx->neuralNetwork->Initialize();

        // Build algorithm
        CNeuralNetwork& nn = *ctx->neuralNetwork;
        switch (algorithmType) {
            case DT_ALGO_BACKPROP: {
                auto a = std::make_shared<CBackpropagation>(nn);
                ctx->bp = a.get();
                ctx->algorithm = a;
                break;
            }
            case DT_ALGO_BATCH_BACKPROP: {
                auto a = std::make_shared<CBatchBackpropagation>(nn);
                ctx->bp = a.get();
                ctx->algorithm = a;
                break;
            }
            case DT_ALGO_DIST_BATCH_BACKPROP: {
                auto a = std::make_shared<CDistributedBatchBackpropagation>(nn);
                ctx->bp = a.get();
                ctx->algorithm = a;
                break;
            }
            case DT_ALGO_RPROP: {
                auto a = std::make_shared<CResilientPropagation>(nn);
                ctx->rp = a.get();
                ctx->algorithm = a;
                break;
            }
            case DT_ALGO_DIST_RPROP:
            default: {
                auto a = std::make_shared<CDistributedResilientPropagation>(nn);
                ctx->rp = a.get();
                ctx->algorithm = a;
                break;
            }
        }

        return static_cast<DTHandle>(ctx.release());
    }
    catch (...) {
        return nullptr;
    }
}

void dt_destroy(DTHandle h) {
    delete static_cast<DTContext*>(h);
}

// ── Training ──────────────────────────────────────────────────────────────
double dt_learn(DTHandle h) {
    if (!h) return 0.0;
    return BaseAlgo(h)->Learn();
}

uint64_t dt_get_connections(DTHandle h) {
    if (!h) return 0;
    return BaseAlgo(h)->GetConnections();
}

uint32_t dt_get_hardware_threads(DTHandle h) {
    if (!h) return 1;
    return BaseAlgo(h)->GetHardwareThreadCount();
}

// ── Topology ──────────────────────────────────────────────────────────────
uint32_t dt_get_input_count(DTHandle h) {
    if (!h) return 0;
    return static_cast<DTContext*>(h)->neuralNetwork->InputCount;
}

uint32_t dt_get_output_count(DTHandle h) {
    if (!h) return 0;
    return static_cast<DTContext*>(h)->neuralNetwork->OutputCount;
}

uint32_t dt_get_layer_count(DTHandle h) {
    if (!h) return 0;
    return static_cast<DTContext*>(h)->neuralNetwork->LayerCount;
}

uint32_t dt_get_sample_count(DTHandle h) {
    if (!h) return 0;
    auto& nn = *static_cast<DTContext*>(h)->neuralNetwork;
    return nn.TrainingDataRowCount;
}

// ── Data access helpers ───────────────────────────────────────────────────
// CNeuralNetwork stores:
//   InputData  [numSamples × inputCount]
//   TargetData [numSamples × outputCount]
//   Output     [numSamples × outputCount]  (updated after each Learn())
// (column index = feature/output index, row index = sample index)

void dt_get_inputs(DTHandle h, uint32_t inputIdx, float* outBuf, uint32_t* outCount) {
    if (!h || !outBuf || !outCount) return;
    auto& nn = *static_cast<DTContext*>(h)->neuralNetwork;
    auto data = nn.InputData;
    if (!data) { *outCount = 0; return; }
    uint32_t n = data->GetRows();
    *outCount = n;
    for (uint32_t k = 0; k < n; k++)
        outBuf[k] = static_cast<float>(data->Get(k, inputIdx));
}

void dt_get_targets(DTHandle h, uint32_t outputIdx, float* outBuf, uint32_t* outCount) {
    if (!h || !outBuf || !outCount) return;
    auto& nn = *static_cast<DTContext*>(h)->neuralNetwork;
    auto data = nn.TargetData;
    if (!data) { *outCount = 0; return; }
    uint32_t n = data->GetRows();
    *outCount = n;
    for (uint32_t k = 0; k < n; k++)
        outBuf[k] = static_cast<float>(data->Get(k, outputIdx));
}

void dt_get_outputs(DTHandle h, uint32_t outputIdx, float* outBuf, uint32_t* outCount) {
    if (!h || !outBuf || !outCount) return;
    auto& nn = *static_cast<DTContext*>(h)->neuralNetwork;
    auto data = nn.Output;
    if (!data) { *outCount = 0; return; }
    uint32_t n = data->GetRows();
    *outCount = n;
    for (uint32_t k = 0; k < n; k++)
        outBuf[k] = static_cast<float>(data->Get(k, outputIdx));
}

// ── Layer weights / biases ─────────────────────────────────────────────────
// layerIdx is 1-based (layer 1 = first hidden/output layer).
// *rows and *cols receive the matrix dimensions; outBuf must hold rows*cols floats.
void dt_get_weight_matrix(DTHandle h, uint32_t layerIdx,
                          float* outBuf, uint32_t* rows, uint32_t* cols) {
    if (!h || !outBuf || !rows || !cols) return;
    auto& nn = *static_cast<DTContext*>(h)->neuralNetwork;
    if (layerIdx == 0 || layerIdx >= nn.LayerCount) { *rows = 0; *cols = 0; return; }
    // Share() returns shared_ptr<IMatrix>; the underlying matrix may be null
    // between initialisation steps, so guard.
    auto wm = nn.Weight.Share(layerIdx);
    if (!wm) { *rows = 0; *cols = 0; return; }
    *rows = wm->GetRows();
    *cols = wm->GetColumns();
    uint32_t total = (*rows) * (*cols);
    for (uint32_t i = 0; i < total; i++)
        outBuf[i] = static_cast<float>((*wm)[i]);
}

void dt_get_bias_vector(DTHandle h, uint32_t layerIdx,
                        float* outBuf, uint32_t* count) {
    if (!h || !outBuf || !count) return;
    auto& nn = *static_cast<DTContext*>(h)->neuralNetwork;
    if (layerIdx == 0 || layerIdx >= nn.LayerCount) { *count = 0; return; }
    auto bv = nn.Bias.Share(layerIdx);
    if (!bv) { *count = 0; return; }
    *count = bv->GetRows() * bv->GetColumns();
    for (uint32_t i = 0; i < *count; i++)
        outBuf[i] = static_cast<float>((*bv)[i]);
}

void dt_set_weight_matrix(DTHandle h, uint32_t layerIdx,
                          const float* data, uint32_t rows, uint32_t cols) {
    if (!h || !data) return;
    auto& nn = *static_cast<DTContext*>(h)->neuralNetwork;
    if (layerIdx == 0 || layerIdx >= nn.LayerCount) return;
    auto wm = nn.Weight.Share(layerIdx);
    if (!wm) return;
    for (uint32_t r = 0; r < rows; r++)
        for (uint32_t c = 0; c < cols; c++)
            wm->Set(r, c, static_cast<MatrixType>(data[r * cols + c]));
}

void dt_set_bias_vector(DTHandle h, uint32_t layerIdx,
                        const float* data, uint32_t count) {
    if (!h || !data) return;
    auto& nn = *static_cast<DTContext*>(h)->neuralNetwork;
    if (layerIdx == 0 || layerIdx >= nn.LayerCount) return;
    auto bv = nn.Bias.Share(layerIdx);
    if (!bv) return;
    for (uint32_t i = 0; i < count; i++)
        (*bv)[i] = static_cast<MatrixType>(data[i]);
}

// ── Backprop hyperparameters ──────────────────────────────────────────────
void dt_set_learn_rate(DTHandle h, float v) {
    auto* ctx = static_cast<DTContext*>(h);
    if (ctx && ctx->bp) ctx->bp->SetLearnRate(v);
}
void dt_set_momentum(DTHandle h, float v) {
    auto* ctx = static_cast<DTContext*>(h);
    if (ctx && ctx->bp) ctx->bp->SetMomentum(v);
}
void dt_set_l2_lambda(DTHandle h, float v) {
    auto* ctx = static_cast<DTContext*>(h);
    if (ctx && ctx->bp) ctx->bp->SetL2Lambda(v);
}

// ── RProp hyperparameters ─────────────────────────────────────────────────
void dt_set_update_increment(DTHandle h, float v) {
    auto* ctx = static_cast<DTContext*>(h);
    if (ctx && ctx->rp) ctx->rp->SetUpdateIncrement(v);
}
void dt_set_update_decrement(DTHandle h, float v) {
    auto* ctx = static_cast<DTContext*>(h);
    if (ctx && ctx->rp) ctx->rp->SetUpdateDecrement(v);
}
void dt_set_update_min(DTHandle h, float v) {
    auto* ctx = static_cast<DTContext*>(h);
    if (ctx && ctx->rp) ctx->rp->SetUpdateMinimum(v);
}
void dt_set_update_max(DTHandle h, float v) {
    auto* ctx = static_cast<DTContext*>(h);
    if (ctx && ctx->rp) ctx->rp->SetUpdateMaximum(v);
}
