#pragma once
#include "Matrix.h"
namespace NNTrainerLib
{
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

	Matrix::Matrix(const Matrix %other)
	{
		NativeMatrix = new CMatrix(*other.NativeMatrix);
	}

	void Matrix::Set(unsigned int row, unsigned int column, double value)
	{
		NativeMatrix->Set(row, column, value);
	}

	double Matrix::Get(unsigned int row, unsigned int column)
	{
		return NativeMatrix->Get(row, column);
	}

	double Matrix::Columns::get() { return NativeMatrix->GetColumns(); };
	double Matrix::Rows::get() { return NativeMatrix->GetRows(); };

	Matrix ^Matrix::GetRow(unsigned int row)
	{
		return gcnew Matrix(NativeMatrix->GetRow(row));
	}

	Matrix ^Matrix::GetColumn(unsigned int column)
	{
		return gcnew Matrix(NativeMatrix->GetColumn(column));
	}

	void Matrix::SetRow(Matrix ^matrix, unsigned int row)
	{
		NativeMatrix->SetRow(*matrix->GetNative(), row);
	}

	void Matrix::SetColumn(Matrix ^matrix, unsigned int column)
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

}
