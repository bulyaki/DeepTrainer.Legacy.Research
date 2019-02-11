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
				DEEPTRAINER_API Locker(const Locker&) = default;
				mutex m;
			};

			class Lock
			{
				Locker &lock;

			public:
				DEEPTRAINER_API Lock(Locker &l);
				DEEPTRAINER_API ~Lock();
			};
		}
	}
}
