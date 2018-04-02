//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma hdrstop

#include <exception>
#include <stdexcept>
#include <time.h>
#include <memory>
#include "Matrix.h"


using namespace std;

//---------------------------------------------------------------------------
Matrix::Matrix(unsigned int rows, unsigned int columns)
{
	try
	{
		Rows = rows;
		Columns = columns;
		matrix = make_shared<vector<MatrixType>>(vector<MatrixType>((size_t)rows*columns));
		if (matrix == nullptr) throw EXC_NOT_ENOUGH_MEMORY;
	}
	catch (std::bad_alloc)
	{
		exit(EXC_NOT_ENOUGH_MEMORY);
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
Matrix::Matrix(unsigned int size)
{
	try
	{
		Rows = size;
		Columns = size;
		matrix = make_shared<vector<MatrixType>>(vector<MatrixType>((size_t)size*size));
		if (matrix == nullptr) throw EXC_NOT_ENOUGH_MEMORY;
	}
	catch (std::bad_alloc)
	{
		exit(EXC_NOT_ENOUGH_MEMORY);
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
Matrix::Matrix(const Matrix &RMatrix)
{
	try
	{
		Rows = RMatrix.Rows;
		Columns = RMatrix.Columns;
		unsigned long MatrixSize = Rows*Columns;
		matrix = make_shared<vector<MatrixType>>(vector<MatrixType>((size_t)MatrixSize));
		if (matrix == nullptr) throw EXC_NOT_ENOUGH_MEMORY;
		for (unsigned int index = 0; index < MatrixSize; index++)
		{
			(*matrix)[index] = (*RMatrix.matrix)[index];
		}
	}
	catch (std::bad_alloc)
	{
		exit(EXC_NOT_ENOUGH_MEMORY);
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
Matrix::~Matrix()
{
	try
	{
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator=(const Matrix &RMatrix)
{
	try
	{
		if ((Rows != RMatrix.Rows) || (Columns != RMatrix.Columns)) throw EXC_DIMENSION_NOT_EQUAL;
		Rows = RMatrix.Rows;
		Columns = RMatrix.Columns;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] = (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}

//---------------------------------------------------------------------------
Matrix& Matrix::operator=(MatrixType scalar)
{
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] = scalar;
	}
	return *this;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
Matrix operator-(const Matrix &RMatrix)
{
	Matrix ret(RMatrix.Rows, RMatrix.Columns);
	try
	{
		for (unsigned int index = 0; index < (RMatrix.Rows*RMatrix.Columns); index++)
		{
			(*ret.matrix)[index] = -1.0 * (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix operator-(MatrixType &scalar, const Matrix &RMatrix)
{
	Matrix ret(RMatrix.Rows, RMatrix.Columns);
	try
	{
		for (unsigned int index = 0; index < (RMatrix.Rows*RMatrix.Columns); index++)
			(*ret.matrix)[index] = scalar - (*RMatrix.matrix)[index];
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix operator+(MatrixType &scalar, const Matrix &RMatrix)
{
	Matrix ret(RMatrix.Rows, RMatrix.Columns);
	try
	{
		for (unsigned int index = 0; index < (RMatrix.Rows*RMatrix.Columns); index++)
		{
			(*ret.matrix)[index] = scalar + (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix operator/(MatrixType &scalar, const Matrix &RMatrix)
{
	Matrix ret(RMatrix.Rows, RMatrix.Columns);
	try
	{
		for (unsigned int index = 0; index < (RMatrix.Rows*RMatrix.Columns); index++)
		{
			(*ret.matrix)[index] = scalar / (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix operator*(MatrixType &scalar, const Matrix &RMatrix)
{
	Matrix ret(RMatrix.Rows, RMatrix.Columns);
	try
	{
		for (unsigned int index = 0; index < (RMatrix.Rows*RMatrix.Columns); index++)
		{
			(*ret.matrix)[index] = scalar * (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::operator*(const Matrix &RMatrix)
{
	Matrix ret(Rows, RMatrix.Columns);
	try
	{
		if (Columns != RMatrix.Rows) throw EXC_INNER_DIMENSION_NOT_EQUAL;
		for (unsigned int j = 1; j <= RMatrix.Columns; j++)
		{
			for (unsigned int i = 1; i <= Rows; i++)
			{
				MatrixType sum = 0;
				for (unsigned int t = 1; t <= Columns; t++)
				{
					sum += (Get(i, t) * RMatrix.Get(t, j));
				}
				ret.Set(i, j, sum);
			}
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::operator*(MatrixType &scalar)
{
	Matrix ret(Rows, Columns);
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
			(*ret.matrix)[index] = scalar * (*matrix)[index];
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::operator/(MatrixType &scalar)
{
	Matrix ret(Rows, Columns);
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*ret.matrix)[index] = (*matrix)[index] / scalar;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::operator/(const Matrix &RMatrix)
{
	Matrix ret(Rows, Columns);
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*ret.matrix)[index] = (*matrix)[index] / (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::operator+(const Matrix &RMatrix)
{
	Matrix ret(RMatrix.Rows, RMatrix.Columns);
	try
	{
		if ((RMatrix.Columns != Columns) && (RMatrix.Rows != Rows)) throw EXC_DIMENSION_NOT_EQUAL;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*ret.matrix)[index] = (*matrix)[index] + (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::operator+(MatrixType &scalar)
{
	Matrix ret(Rows, Columns);
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*ret.matrix)[index] = (*matrix)[index] + scalar;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::operator-(const Matrix &RMatrix)
{
	Matrix ret(RMatrix.Rows, RMatrix.Columns);
	try
	{
		if ((RMatrix.Columns != Columns) && (RMatrix.Rows != Rows)) throw EXC_DIMENSION_NOT_EQUAL;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*ret.matrix)[index] = (*matrix)[index] - (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::operator-(MatrixType &scalar)
{
	Matrix ret(Rows, Columns);
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*ret.matrix)[index] = (*matrix)[index] - scalar;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator+=(const Matrix &RMatrix)
{
	try
	{
		if ((Rows != RMatrix.Rows) || (Columns != RMatrix.Columns)) throw EXC_DIMENSION_NOT_EQUAL;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] += (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator-=(const Matrix &RMatrix)
{
	try
	{
		if ((Rows != RMatrix.Rows) || (Columns != RMatrix.Columns)) throw EXC_DIMENSION_NOT_EQUAL;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] -= (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator*=(const Matrix &RMatrix)
{
	try
	{
		if ((Rows != RMatrix.Rows) || (Columns != RMatrix.Columns)) throw EXC_DIMENSION_NOT_EQUAL;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] *= (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator/=(const Matrix &RMatrix)
{
	try
	{
		if ((Rows != RMatrix.Rows) || (Columns != RMatrix.Columns)) throw EXC_DIMENSION_NOT_EQUAL;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] /= (*RMatrix.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator*=(MatrixType& scalar)
{
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] *= scalar;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator+=(MatrixType& scalar)
{
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] += scalar;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator-=(MatrixType &scalar)
{
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] -= scalar;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
Matrix& Matrix::operator/=(MatrixType &scalar)
{
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] /= scalar;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
unsigned int Matrix::Set(unsigned int row, unsigned int column, MatrixType value) const
{
	if ((row > Rows) || (column > Columns))
	{
		return 0;
	}
	else
	{
		(*matrix)[(row - 1)*Columns + (column - 1)] = value;
		return 1;
	}
	return -1;
}
//---------------------------------------------------------------------------
MatrixType const Matrix::Get(unsigned int row, unsigned int column) const
{
	if ((row > Rows) || (column > Columns))
	{
		return 0;
	}
	else
	{
		return (*matrix)[(row - 1)*Columns + (column - 1)];
	}
	return 0;
}
//---------------------------------------------------------------------------
void Matrix::Zero()
{
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] = 0;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::ZeroDiag(const Matrix &vector)
{
	try
	{
		if (vector.Rows == 1)
		{
			Zero();
			for (unsigned int index = 1; index <= Columns; index++)
			{
				Set(index, index, vector.Get(1, index));
			}
		}
		else
			if (vector.Columns == 1)
			{
				Zero();
				for (unsigned int index = 1; index <= Rows; index++)
				{
					Set(index, index, vector.Get(index, 1));
				}
			}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::ZeroDiag(MatrixType scalar)
{
	try
	{
		Zero();
		for (unsigned int index = 1; index <= Columns; index++)
		{
			Set(index, index, scalar);
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::Diag(const Matrix &vector)
{
	try
	{
		if (vector.Rows == 1)
		{
			for (unsigned int index = 1; index <= Columns; index++)
			{
				Set(index, index, vector.Get(1, index));
			}
		}
		else
			if (vector.Columns == 1)
			{
				for (unsigned int index = 1; index <= Rows; index++)
				{
					Set(index, index, vector.Get(index, 1));
				}
			};
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::Diag(MatrixType scalar)
{
	try
	{
		for (unsigned int index = 1; index <= Rows; index++)
			Set(index, index, scalar);
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
Matrix &Matrix::Transpose()
{
	try
	{
		for (unsigned int row = 1; row <= Rows; row++)
			for (unsigned int column = 1; column <= Columns; column++)
			{
				Set(column, row, Get(row, column));
			}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
Matrix Matrix::GetRow(unsigned int r) const
{
	Matrix ret(1, Columns);
	try
	{
		for (unsigned int column = 1; column <= Columns; column++)
			ret.Set(1, column, Get(r, column));
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::GetColumn(unsigned int c) const
{
	Matrix ret(Rows, 1);
	try
	{
		for (unsigned int row = 1; row <= Rows; row++)
			ret.Set(row, 1, Get(row, c));
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
void Matrix::SetRow(const Matrix &RowVector, unsigned int RowIndex)
{
	try
	{
		for (unsigned int column = 1; column <= RowVector.Columns; column++)
			Set(RowIndex, column, RowVector.Get(1, column));
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::SetColumn(const Matrix &ColumnVector, unsigned int ColumnIndex)
{
	try
	{
		for (unsigned int row = 1; row <= ColumnVector.Rows; row++)
			Set(row, ColumnIndex, ColumnVector.Get(row, 1));
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::Mask(const Matrix &Matrix2)
{
	try
	{
		if ((Rows != Matrix2.Rows) || (Columns != Matrix2.Columns)) throw EXC_DIMENSION_NOT_EQUAL;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			if ((*Matrix2.matrix)[index] < 0) (*matrix)[index] = 0;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
Matrix Matrix::Minimum(const Matrix &Matrix1, const Matrix &Matrix2)
{
	Matrix ret(Matrix1.Rows, Matrix1.Columns);
	try
	{
		if ((Matrix1.Rows != Matrix2.Rows) || (Matrix1.Columns != Matrix2.Columns)) throw EXC_DIMENSION_NOT_EQUAL;
		MatrixType Value1, Value2;
		for (unsigned int index = 0; index < (Matrix1.Rows * Matrix1.Columns); index++)
		{
			Value1 = (*Matrix1.matrix)[index];
			Value2 = (*Matrix2.matrix)[index];
			if (Value1 <= Value2) { (*ret.matrix)[index] = Value1; }
			else { (*ret.matrix)[index] = Value2; }
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::Maximum(const Matrix &Matrix1, const Matrix &Matrix2)
{
	Matrix ret(Matrix1.Rows, Matrix1.Columns);
	try
	{
		if ((Matrix1.Rows != Matrix2.Rows) || (Matrix1.Columns != Matrix2.Columns)) throw EXC_DIMENSION_NOT_EQUAL;
		MatrixType Value1, Value2;
		for (unsigned int index = 0; index < (Matrix1.Rows * Matrix1.Columns); index++)
		{
			Value1 = (*Matrix1.matrix)[index];
			Value2 = (*Matrix2.matrix)[index];
			if (Value1 >= Value2) { (*ret.matrix)[index] = Value1; }
			else { (*ret.matrix)[index] = Value2; }
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::Minimum(const Matrix &Matrix1, MatrixType Value2)
{
	Matrix ret(Matrix1.Rows, Matrix1.Columns);
	try
	{
		MatrixType Value1;
		for (unsigned int index = 0; index < (Matrix1.Rows * Matrix1.Columns); index++)
		{
			Value1 = (*Matrix1.matrix)[index];
			if (Value1 <= Value2) { (*ret.matrix)[index] = Value1; }
			else { (*ret.matrix)[index] = Value2; }
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::Maximum(const Matrix &Matrix1, MatrixType Value2)
{
	Matrix ret(Matrix1.Rows, Matrix1.Columns);
	try
	{
		MatrixType Value1;
		for (unsigned int index = 0; index < (Matrix1.Rows * Matrix1.Columns); index++)
		{
			Value1 = (*Matrix1.matrix)[index];
			if (Value1 >= Value2) { (*ret.matrix)[index] = Value1; }
			else { (*ret.matrix)[index] = Value2; }
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::MinimumWhereNotZero(const Matrix &Matrix1, MatrixType Value2)
{
	Matrix ret(Matrix1);
	try
	{
		for (unsigned int index = 0; index < (Matrix1.Rows * Matrix1.Columns); index++)
		{
			if ((*Matrix1.matrix)[index] != 0)
			{
				if (Value2 <= (*Matrix1.matrix)[index]) { (*ret.matrix)[index] = Value2; }
			}
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix Matrix::MaximumWhereNotZero(const Matrix &Matrix1, MatrixType Value2)
{
	Matrix ret(Matrix1);
	try
	{
		for (unsigned int index = 0; index < (Matrix1.Rows * Matrix1.Columns); index++)
		{
			if ((*Matrix1.matrix)[index] != 0)
			{
				if (Value2 >= (*Matrix1.matrix)[index]) { (*ret.matrix)[index] = Value2; }
			}
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return ret;
}
//---------------------------------------------------------------------------
Matrix &Matrix::Signum()
{
	try
	{
		MatrixType Value;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			Value = (*matrix)[index];
			if (Value > 0) (*matrix)[index] = 1;
			if (Value == 0) (*matrix)[index] = 0;
			if (Value < 0) (*matrix)[index] = -1;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return *this;
}
//---------------------------------------------------------------------------
void Matrix::SeparateBySign(Matrix &MNegative, Matrix &MZero, Matrix &MPositive)
{
	try
	{
		MatrixType Value;
		MNegative.Zero();
		MZero.Zero();
		MPositive.Zero();
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			Value = (*matrix)[index];
			if (Value > 0) (*MPositive.matrix)[index] = 1;
			if (Value == 0) (*MZero.matrix)[index] = 1;
			if (Value < 0) (*MNegative.matrix)[index] = 1;
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::ConjoinBySign(const Matrix &MNegative, const Matrix &MZero, const Matrix &MPositive)
{
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			if ((*MPositive.matrix)[index] != 0) (*matrix)[index] = (*MPositive.matrix)[index];
			if ((*MZero.matrix)[index] != 0) (*matrix)[index] = (*MZero.matrix)[index];
			if ((*MNegative.matrix)[index] != 0) (*matrix)[index] = (*MNegative.matrix)[index];
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::Upper()
{
	try
	{
		if (Rows != Columns) throw EXC_DIMENSION_NOT_EQUAL;
		Matrix A(Rows, Rows);
		A = *this;
		for (unsigned int k = 1;k < Rows;k++)
		{
			for (unsigned int i = k + 1;i <= Rows;i++)
			{
				MatrixType g = Get(i, k) / Get(k, k);
				for (unsigned int j = k + 1;j <= Rows;j++)
					Set(i, j, (Get(i, j) - g * Get(k, j)));
			}
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
MatrixType Matrix::Det()
{
	MatrixType det = 0;
	try
	{
		if (Rows != Columns) throw EXC_DIMENSION_NOT_EQUAL;
		Matrix A = *this;
		A.Upper();
		det = A.Get(1, 1);
		for (unsigned int i = 2; i <= Rows; i++)
		{
			det *= A.Get(i, i);
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return det;
}
//---------------------------------------------------------------------------
MatrixType Matrix::Average()
{
	MatrixType sum = 0;
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			sum += fabsl((*matrix)[index]);
		}
	}
	catch (const int e)
	{
		exit(e);
	}
	return sum / (Rows*Columns);
}
//---------------------------------------------------------------------------
void Matrix::Rand(MatrixType min, MatrixType max)
{
	srand(time(nullptr));
	try
	{
		for (unsigned int index = 0; index < (Rows*Columns); index++)
			(*matrix)[index] = (((double)rand() / ((double)RAND_MAX / (max - min)))) + min;
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::Normalize(MatrixType min, MatrixType max, MatrixType &MMin, MatrixType &MMax)
{
	MatrixType Multiplier;
	try
	{
		MMin = (*matrix)[0];
		MMax = (*matrix)[0];
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			if ((*matrix)[index] <= MMin) MMin = (*matrix)[index];
			if ((*matrix)[index] >= MMax) MMax = (*matrix)[index];
		}
		Multiplier = (MMax - MMin) / (max - min);
		if ((Multiplier) == 0) Multiplier = 0.000000000001;
		for (unsigned int index = 0; index < (Rows*Columns); index++)
			(*matrix)[index] = (((*matrix)[index] - MMin) / Multiplier) + min;
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::NormalizeRows(MatrixType min, MatrixType max, Matrix &Bounds)
{
	Matrix MMin(Rows, 1);
	Matrix MMax(Rows, 1);
	Matrix Multiplier(Rows, 1);
	MatrixType Temp;
	try
	{
		MMin = GetColumn(1);
		MMax = GetColumn(1);
		for (unsigned int column = 1; column <= Columns; column++)
		{
			for (unsigned int row = 1; row <= Rows; row++)
			{
				if (Get(row, column) <= MMin.Get(row, 1)) MMin.Set(row, 1, Get(row, column));
				if (Get(row, column) >= MMax.Get(row, 1)) MMax.Set(row, 1, Get(row, column));
			}
		}
		for (unsigned int row = 1; row <= Rows; row++)
			Multiplier.Set(row, 1, ((MMax.Get(row, 1) - MMin.Get(row, 1)) / (max - min)));

		for (unsigned int column = 1; column <= Columns; column++)
		{
			for (unsigned int row = 1; row <= Rows; row++)
			{
				Temp = ((Get(row, column) - MMin.Get(row, 1)) / Multiplier.Get(row, 1)) + min;
				Set(row, column, Temp);
			}
		}
		Bounds.SetColumn(MMin.GetColumn(1), 1);
		Bounds.SetColumn(MMax.GetColumn(1), 2);
	}
	catch (const int e)
	{
		exit(e);
	}
}
//---------------------------------------------------------------------------
void Matrix::DeNormalizeRows(Matrix &Bounds)
{
	Matrix MMin(Rows, 1);
	Matrix MMax(Rows, 1);
	Matrix Multiplier(Rows, 1);
	Matrix Result(Rows, 2);
	MatrixType Temp;
	MatrixType max, min;
	try
	{
		MMin = Bounds.GetColumn(1);
		MMax = Bounds.GetColumn(2);
		min = Get(1, 1);
		max = Get(1, 1);
		for (unsigned int column = 1; column <= Columns; column++)
		{
			if (Get(1, column) <= min) min = Get(1, column);
			if (Get(1, column) >= max) max = Get(1, column);
		}
		for (unsigned int row = 1; row <= Rows; row++)
		{
			Multiplier.Set(row, 1, ((MMax.Get(row, 1) - MMin.Get(row, 1)) / (max - min)));
		}
		for (unsigned int column = 1; column <= Columns; column++)
		{
			for (unsigned int row = 1; row <= Rows; row++)
			{
				Temp = ((Get(row, column) - min)*Multiplier.Get(row, 1)) + MMin.Get(row, 1);
				Set(row, column, Temp);
			}
		}
	}
	catch (const int e)
	{
		exit(e);
	}
}

