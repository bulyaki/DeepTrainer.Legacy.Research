//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

using namespace System;

namespace DeepTrainer
{
	public interface class IAlgorithm
	{
		virtual double Learn();
		virtual unsigned long long GetConnections();
	};
}