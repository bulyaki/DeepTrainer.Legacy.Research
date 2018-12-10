//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <mutex>
#include "Locker.h"

namespace DeepTrainer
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