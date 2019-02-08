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
			Locker(const Locker&) = default;
			mutex m;
		};

		class Lock
		{
			Locker &lock;

		public:
			Lock(Locker &l);
			~Lock();
		};
	}
}