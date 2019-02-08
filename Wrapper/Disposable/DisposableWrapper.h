//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			template<class T>
			public ref class DisposableWrapper
			{
			protected:
				T* m_Instance;
			public:
				DisposableWrapper(T* instance) : m_Instance(instance)
				{
				}

				virtual ~DisposableWrapper()
				{
					if (m_Instance != nullptr)
					{
						delete m_Instance;
					}
				}

				!DisposableWrapper()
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
}