//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#include "ActivationFactory.h"

#pragma hdrstop

map<ActivationFactory::EActivation, IActivation *> ActivationFactory::ActivationMap;
