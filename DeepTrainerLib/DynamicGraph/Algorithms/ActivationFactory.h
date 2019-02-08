//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Activation.h"
#include <map>

namespace DeepTrainer::DynamicGraph
{
	namespace Algorithms
	{
		using namespace std;

		class ActivationFactory
		{
		public:
			static shared_ptr<IActivation> CreateOrRetrieve(EActivationType activation)
			{
				static ActivationFactory instance;
				return instance.ActivationMap[activation];
			}

		private:
			ActivationFactory()
			{
				ActivationMap[Input] = make_shared<LinearActivation>(LinearActivation());
				ActivationMap[Linear] = make_shared<LinearActivation>(LinearActivation());
				ActivationMap[Sigmoid] = make_shared<SigmoidActivation>(SigmoidActivation());
				ActivationMap[HyperbolicTangent] = make_shared<HyperbolicTangentActivation>(HyperbolicTangentActivation());
				ActivationMap[ArcusTangent] = make_shared<ArcusTangentActivation>(ArcusTangentActivation());
				ActivationMap[ReLU] = make_shared<ReLUActivation>(ReLUActivation());
				ActivationMap[PReLU] = make_shared<PReLUActivation>(PReLUActivation());
				ActivationMap[ELU] = make_shared<ELUActivation>(ELUActivation());
				ActivationMap[SoftPlus] = make_shared<SoftPlusActivation>(SoftPlusActivation());
			}
			ActivationFactory(ActivationFactory const&);
			void operator=(ActivationFactory const&);
			static map<EActivationType, shared_ptr<IActivation>> ActivationMap;
		};
	}
}
