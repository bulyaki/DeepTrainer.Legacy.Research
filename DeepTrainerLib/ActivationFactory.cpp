//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "ActivationFactory.h"

#pragma hdrstop

map<EActivation, shared_ptr<IActivation>> ActivationFactory::ActivationMap;
