//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ActivationFactory.h"

#pragma hdrstop

namespace DeepTrainer::DynamicGraph::Algorithms
{
	map<EActivationType, shared_ptr<IActivation>> ActivationFactory::ActivationMap;
}
