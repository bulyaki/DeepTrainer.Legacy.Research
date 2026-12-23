//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Activation.h"
#include <memory>
#include <stdexcept>

namespace DeepTrainer::DynamicGraph::Algorithms
{
    class ActivationFactory
    {
    public:
        static std::shared_ptr<IActivation> CreateOrRetrieve(EActivationType activation);
    };
}
