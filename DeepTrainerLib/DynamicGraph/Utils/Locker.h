//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <mutex>
#include "../mtype.h"

namespace DeepTrainer::DynamicGraph::Utils
{
	using namespace std;

	namespace Threading
	{
		class Locker
		{
		public:
			Locker() = default;
			Locker(const Locker&) = delete;
			mutex m;
		};

		class Lock
		{
			Locker &lock;

		public:
			Lock(Locker &l);
				Lock(const Lock&) = delete;
				Lock& operator=(const Lock&) = delete;
			~Lock();
		};
	}
}