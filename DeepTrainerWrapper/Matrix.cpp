//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Matrix.h"

namespace DeepTrainer
{
	using namespace System::Collections::Generic;

	Matrix::Matrix(unsigned int rows, unsigned int columns)
	{
		NativeMatrix = new CMatrix(rows, columns);
	}

	Matrix::Matrix(unsigned int size)
	{
		NativeMatrix = new CMatrix(size);
	}

	Matrix::Matrix(const CMatrix &other)
	{
		NativeMatrix = new CMatrix(other);
	}

	Matrix::Matrix(Matrix^ other)
	{
		NativeMatrix = new CMatrix(*other->NativeMatrix);
	}

	Matrix::Matrix(const Matrix %other)
	{
		NativeMatrix = new CMatrix(*other.NativeMatrix);
	}

	void Matrix::default::set(System::UInt64 row, System::UInt64 column, double value)
	{
		NativeMatrix->Set(row, column, value);
	}

	double Matrix::default::get(System::UInt64 row, System::UInt64 column)
	{
		return NativeMatrix->Get(row, column);
	}

	double Matrix::Columns::get() 
	{ 
		return NativeMatrix->GetColumns(); 
	};

	double Matrix::Rows::get() 
	{ 
		return NativeMatrix->GetRows(); 
	};

	Matrix ^Matrix::Row::get(unsigned int row)
	{
		return gcnew Matrix(NativeMatrix->GetRow(row));
	}

	Matrix ^Matrix::Column::get(unsigned int column)
	{
		return gcnew Matrix(NativeMatrix->GetColumn(column));
	}

	void Matrix::Row::set(unsigned int row, Matrix ^matrix)
	{
		NativeMatrix->SetRow(*matrix->GetNative(), row);
	}

	void Matrix::Column::set(unsigned int column, Matrix ^matrix)
	{
		NativeMatrix->SetColumn(*matrix->GetNative(), column);
	}

	Matrix::!Matrix()
	{
		delete NativeMatrix;
	}

	Matrix::~Matrix()
	{
		this->!Matrix();
	}

	shared_ptr<IMatrix> Matrix::GetNative()
	{
		return make_shared<CMatrix>(*NativeMatrix);
	}

	Matrix::Matrix(const IMatrix &other)
	{
		NativeMatrix = new CMatrix(other);
	}

	void Matrix::Normalize(MatrixType min, MatrixType max, [Out] MatrixType% MMin, [Out] MatrixType% MMax)
	{
		MatrixType mMin = 0.0;
		MatrixType mMax = 0.0;
		NativeMatrix->Normalize(min, max, mMin, mMax);
		MMin = mMin;
		MMax = mMax;
	}
}
