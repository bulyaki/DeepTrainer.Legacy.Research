//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Activation.h"
#include <memory>
#include <stdexcept>

namespace DeepTrainer::StaticGraph
{
    class ActivationFactory
    {
    public:
        static std::shared_ptr<IActivation> CreateOrRetrieve(EActivation activation);
    };
}
