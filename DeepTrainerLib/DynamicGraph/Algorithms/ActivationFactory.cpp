//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ActivationFactory.h"

namespace DeepTrainer::DynamicGraph::Algorithms
{
    std::shared_ptr<IActivation> ActivationFactory::CreateOrRetrieve(EActivationType activation)
    {
        // The steepness and normalization range belong to a single layer.
        switch (activation)
        {
        case Input:
        case Linear: return std::make_shared<LinearActivation>();
        case Sigmoid: return std::make_shared<SigmoidActivation>();
        case HyperbolicTangent: return std::make_shared<HyperbolicTangentActivation>();
        case ArcusTangent: return std::make_shared<ArcusTangentActivation>();
        case ReLU: return std::make_shared<ReLUActivation>();
        case PReLU: return std::make_shared<PReLUActivation>();
        case ELU: return std::make_shared<ELUActivation>();
        case SoftPlus: return std::make_shared<SoftPlusActivation>();
        default: throw std::invalid_argument("Unknown activation");
        }
    }
}
