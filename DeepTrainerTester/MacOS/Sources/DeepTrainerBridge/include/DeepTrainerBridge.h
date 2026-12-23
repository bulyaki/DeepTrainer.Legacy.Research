//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki — macOS port
//
//  Pure-C public header for the DeepTrainer bridge.
//  Swift imports this directly; no C++ or Objective-C++ required.
//***************************************************************************

#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// ── Opaque handle representing one training session ────────────────────────
typedef void* DTHandle;

// ── Activation type constants (must match EActivation in IActivation.h) ───
#define DT_ACTIVATION_LINEAR    (-3)
#define DT_ACTIVATION_SIGMOID    (0)
#define DT_ACTIVATION_TANH       (1)
#define DT_ACTIVATION_ARCTAN     (2)
#define DT_ACTIVATION_RELU       (3)
#define DT_ACTIVATION_PRELU      (4)
#define DT_ACTIVATION_ELU        (5)
#define DT_ACTIVATION_SOFTPLUS   (6)

// ── Algorithm type constants ──────────────────────────────────────────────
#define DT_ALGO_BACKPROP              0
#define DT_ALGO_BATCH_BACKPROP        1
#define DT_ALGO_DIST_BATCH_BACKPROP   2
#define DT_ALGO_RPROP                 3
#define DT_ALGO_DIST_RPROP            4

// ── Block-matrix partition size (call before dt_create) ───────────────────
void dt_globals_set_matrix_partition_size(int size);

// ── Session lifecycle ─────────────────────────────────────────────────────
//
// csvData     : null-terminated CSV string (semicolon or comma separated)
// neuronCounts: array of neuron counts per layer [input, hidden..., output]
// layerCount  : length of the neuronCounts array
// activations : per-layer activation type constants (DT_ACTIVATION_*)
// normLow/High: normalisation bounds applied to training data
// algorithmType: DT_ALGO_* constant
//
// Returns NULL on failure.
DTHandle dt_create(
    const char*      csvData,
    const uint32_t*  neuronCounts,
    int              layerCount,
    const int*       activations,
    float            normLow,
    float            normHigh,
    int              algorithmType
);

void dt_destroy(DTHandle h);

// ── Training ──────────────────────────────────────────────────────────────
// Returns the mean squared prediction error, or NaN if the epoch failed.
double   dt_learn(DTHandle h);
uint64_t dt_get_connections(DTHandle h);
uint32_t dt_get_hardware_threads(DTHandle h);

// ── Network topology ──────────────────────────────────────────────────────
uint32_t dt_get_input_count(DTHandle h);
uint32_t dt_get_output_count(DTHandle h);
uint32_t dt_get_layer_count(DTHandle h);
uint32_t dt_get_sample_count(DTHandle h);

// ── Data access for visualisation ─────────────────────────────────────────
//
// Each function writes at most *outCount float values into outBuf, then
// updates *outCount with the actual number written.
// Caller is responsible for providing a large-enough buffer
// (use dt_get_sample_count() to size it).
//
void dt_get_inputs (DTHandle h, uint32_t inputIdx,  float* outBuf, uint32_t* outCount);
void dt_get_targets(DTHandle h, uint32_t outputIdx, float* outBuf, uint32_t* outCount);
void dt_get_outputs(DTHandle h, uint32_t outputIdx, float* outBuf, uint32_t* outCount);

// ── Layer weight / bias access ────────────────────────────────────────────
// layerIdx is 1-based (layer 1 = first hidden/output layer).
// Pass a null outBuf to query dimensions or bias count before allocating.
// *rows and *cols receive the matrix dimensions; outBuf must hold rows*cols floats.
void dt_get_weight_matrix(DTHandle h, uint32_t layerIdx,
                          float* outBuf, uint32_t* rows, uint32_t* cols);
void dt_get_bias_vector  (DTHandle h, uint32_t layerIdx,
                          float* outBuf, uint32_t* count);

// For XNNS import: write weights / biases back into the network.
void dt_set_weight_matrix(DTHandle h, uint32_t layerIdx,
                          const float* data, uint32_t rows, uint32_t cols);
void dt_set_bias_vector  (DTHandle h, uint32_t layerIdx,
                          const float* data, uint32_t count);

// ── Backpropagation hyperparameters ───────────────────────────────────────
void dt_set_learn_rate(DTHandle h, float v);
void dt_set_momentum  (DTHandle h, float v);
void dt_set_l2_lambda (DTHandle h, float v);

// ── Resilient-propagation hyperparameters ─────────────────────────────────
void dt_set_update_increment(DTHandle h, float v);
void dt_set_update_decrement(DTHandle h, float v);
void dt_set_update_min      (DTHandle h, float v);
void dt_set_update_max      (DTHandle h, float v);

#ifdef __cplusplus
}
#endif
