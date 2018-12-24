//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

namespace DeepTrainer
{
	namespace Managed
	{
		using namespace System;

		template<class T>
		public ref class ManagedWrapper
		{
		protected:
			T* m_Instance;
		public:
			ManagedWrapper(T* instance) : m_Instance(instance)
			{
			}

			!ManagedWrapper()
			{
				if (m_Instance != nullptr)
				{
					delete m_Instance;
				}
			}
			T* GetInstance()
			{
				return m_Instance;
			}
		};
	}
}