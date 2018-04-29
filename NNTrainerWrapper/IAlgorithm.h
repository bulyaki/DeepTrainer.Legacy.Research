//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

using namespace System;

namespace NNTrainerLib
{
	public interface class IAlgorithm
	{
		virtual double Learn();
		virtual unsigned long long GetConnections();
	};
}