//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************
#pragma once
#include "../NNTrainerLib/CMatrix.h"

namespace NNTrainerLib
{
	using namespace System::Collections::Generic;

	public ref class Matrix
	{
	private:
		IMatrix *NativeMatrix;
		Matrix(const IMatrix &other);

	public:

		Matrix(unsigned int rows, unsigned int columns);
		Matrix(unsigned int size);
		Matrix(const Matrix %other);
		Matrix(const CMatrix &other);
		property double default[System::UInt32, System::UInt32]{ double get(System::UInt32 row, System::UInt32 column); void set(System::UInt32 row, System::UInt32 column, double value); };
		property double Columns{ double get(); };
		property double Rows { double get(); };
		property Matrix ^Row[unsigned int] { Matrix ^get(unsigned int row); void set(unsigned int row, Matrix ^value); };
		property Matrix ^Column[unsigned int]{ Matrix ^get(unsigned int column); void set(unsigned int column, Matrix ^value); };
		!Matrix();
		~Matrix();
		shared_ptr<IMatrix> GetNative();
	};
}