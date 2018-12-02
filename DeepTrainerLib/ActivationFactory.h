//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Activation.h"
#include <map>

using namespace std;

class ActivationFactory
{
public:
	enum EActivation { Sigmoid, HyperbolicTangent, ArcusTangent, ReLU, PReLU, ELU, SoftPlus };

	static IActivation * CreateOrRetrieve(EActivation activation)
	{
		static ActivationFactory instance;
		return instance.ActivationMap[activation];
	}

private:
	ActivationFactory()
	{
		ActivationMap[Sigmoid] = new SigmoidActivation();
		ActivationMap[HyperbolicTangent] = new HyperbolicTangentActivation();
		ActivationMap[ArcusTangent] = new ArcusTangentActivation();
		ActivationMap[ReLU] = new ReLUActivation();
		ActivationMap[PReLU] = new PReLUActivation();
		ActivationMap[ELU] = new ELUActivation();
		ActivationMap[SoftPlus] = new SoftPlusActivation();
	}
	ActivationFactory(ActivationFactory const&);
	void operator=(ActivationFactory const&);
	static map<EActivation, IActivation *> ActivationMap;
};
