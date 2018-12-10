//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "ActivationFactory.h"

#pragma hdrstop
namespace DeepTrainer
{
	map<EActivation, shared_ptr<IActivation>> ActivationFactory::ActivationMap;
}
