//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Managed
		{
			template<class T>
			public ref class ManagedWrapper
			{
			protected:
				T* m_Instance;
			public:
				ManagedWrapper(T* instance) : m_Instance(instance)
				{
				}

				~ManagedWrapper()
				{
					this->!ManagedWrapper();
				}

			protected:
				!ManagedWrapper()
				{
					if (m_Instance != nullptr)
					{
						delete m_Instance;
						m_Instance = nullptr;
					}
				}

			public:
				T* GetInstance()
				{
					if (!m_Instance) throw gcnew System::ObjectDisposedException(GetType()->Name);
					return m_Instance;
				}
			};
		}
	}
}
