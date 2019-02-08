//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Locker.h"

namespace DeepTrainer
{
	namespace DynamicGraph
	{
		namespace Utils
		{
			namespace Threading
			{
				Lock::Lock(Locker &l) : lock(l)
				{
					l.m.lock();
				}
				Lock::~Lock()
				{
					lock.m.unlock();
				}
			}
		}
	}
}