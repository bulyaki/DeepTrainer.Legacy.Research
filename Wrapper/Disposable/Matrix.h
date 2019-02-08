//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "DisposableWrapper.h"
#include "../../DeepTrainerLib/StaticGraph/Matrix.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			public ref class Matrix : DisposableWrapper<CMatrix>
			{
			private:
				Matrix(const IMatrix &other);

			public:
				Matrix(unsigned int rows, unsigned int columns);
				Matrix(unsigned int size);
				Matrix(const CMatrix &other);
				Matrix(Matrix^ other);
				property double default[System::UInt64, System::UInt64]{ double get(System::UInt64 row, System::UInt64 column); void set(System::UInt64 row, System::UInt64 column, double value); };
				property double default[System::UInt64]{ double get(System::UInt64  index); void set(System::UInt64 index, double value); };
				property double Columns { double get(); };
				property double Rows { double get(); };
				property Matrix ^Row[unsigned int]{ Matrix ^get(unsigned int row); void set(unsigned int row, Matrix ^value); };
				property Matrix ^Column[unsigned int]{ Matrix ^get(unsigned int column); void set(unsigned int column, Matrix ^value); };
				void Normalize(MatrixType min, MatrixType max, [System::Runtime::InteropServices::Out] MatrixType% MMin, [System::Runtime::InteropServices::Out] MatrixType% MMax);
				shared_ptr<IMatrix> GetNative();
			};
		}
	}
}
