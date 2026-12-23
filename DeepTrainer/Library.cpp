#include "../DeepTrainerLib/StaticGraph/Globals.h"

extern "C" __declspec(dllexport) unsigned int DeepTrainerMatrixPartitionSize() noexcept
{
    return DeepTrainer::StaticGraph::Globals::MatrixPartitionSize;
}
