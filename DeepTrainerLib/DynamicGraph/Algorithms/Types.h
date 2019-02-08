//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

namespace DeepTrainer::DynamicGraph
{
	namespace Algorithms
	{
		enum EAlgorithmType
		{
			Backpropagation = 0,
			BatchBackpropagation = 1,
			DistributedBatchBackpropagation = 2,
			ResilientPropagation = 3,
			DistributedResilientPropagation = 4
		};

		enum EActivationType {
			Linear = -3,
			Input = -2,
			Sigmoid = 0,
			HyperbolicTangent = 1,
			ArcusTangent = 2,
			ReLU = 3,
			PReLU = 4,
			ELU = 5,
			SoftPlus = 6
		};
	}
}
