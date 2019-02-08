//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include "ActivationFactory.h"

#pragma hdrstop
namespace DeepTrainer::StaticGraph
{
	map<EActivation, shared_ptr<IActivation>> ActivationFactory::ActivationMap;
}
