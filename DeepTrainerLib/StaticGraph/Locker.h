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
				NNTRAINERLIB_API Locker() = default;
				NNTRAINERLIB_API Locker(const Locker&) = default;
				mutex m;
			};

			class Lock
			{
				Locker &lock;

			public:
				NNTRAINERLIB_API Lock(Locker &l);
				NNTRAINERLIB_API ~Lock();
			};
		}
	}
}
