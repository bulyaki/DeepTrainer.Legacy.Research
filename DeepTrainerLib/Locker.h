//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <mutex>

namespace DeepTrainer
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