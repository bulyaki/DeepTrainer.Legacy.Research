//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <mutex>
#include "mtype.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		using namespace std;

		namespace Threading
		{
			class Locker
			{
			public:
				DEEPTRAINER_API Locker() = default;
				DEEPTRAINER_API Locker(const Locker&) = delete;
				mutex m;
			};

			class Lock
			{
				Locker &lock;

			public:
				DEEPTRAINER_API Lock(Locker &l);
				Lock(const Lock&) = delete;
				Lock& operator=(const Lock&) = delete;
				DEEPTRAINER_API ~Lock();
			};
		}
	}
}
