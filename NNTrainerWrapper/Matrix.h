//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************
#pragma once

#include "../NNTrainerLib/CMatrix.h"

namespace NNTrainerLib
{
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
		void Set(unsigned int row, unsigned int column, double value);
		double Get(unsigned int row, unsigned int column);
		property double Columns{ double get(); };
		property double Rows { double get(); };
		Matrix ^GetRow(unsigned int row);
		Matrix ^GetColumn(unsigned int column);
		void SetRow(Matrix ^matrix, unsigned int row);
		void SetColumn(Matrix ^matrix, unsigned int column);
		!Matrix();
		~Matrix();
		shared_ptr<IMatrix> GetNative();
	};
}