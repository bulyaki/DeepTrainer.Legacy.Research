//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <time.h>
#include <memory>
#include <iterator>
#include <exception>
#include <stdexcept>
#include <iostream>
#include "CMatrix.h"
#include "Locker.h"

using namespace std;
using namespace Threading;

CMatrix CMatrix::Create(unsigned int rows, unsigned int columns)
{
	return CMatrix(rows, columns);
}

CMatrix CMatrix::Create(unsigned int size)
{
	return CMatrix(size);
}

CMatrix::CMatrix(unsigned int rows, unsigned int columns) :
	Rows(rows),
	Columns(columns),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>(Rows*Columns))),
	locker(make_unique<Threading::Locker>())
{
	matrix->reserve(Rows*Columns);
}

CMatrix::CMatrix(unsigned int size) :
	Rows(size),
	Columns(size),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>(Rows*Columns))),
	locker(make_unique<Threading::Locker>())
{
	matrix->reserve(Rows*Columns);
}

CMatrix::CMatrix(const IMatrix &other) :
	Rows(other.GetRows()),
	Columns(other.GetColumns()),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>(Rows*Columns))),
	locker(make_unique<Threading::Locker>())
{
	matrix->reserve(Rows*Columns);
	auto MatrixSize = Rows*Columns;
	for (unsigned int index = 0; index < MatrixSize; index++)
	{
		(*matrix)[index] = other[index];
	}
}

CMatrix::CMatrix(const CMatrix &other) :
	Rows(other.GetRows()),
	Columns(other.GetColumns()),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>(Rows*Columns))),
	locker(make_unique<Threading::Locker>())
{
	matrix->reserve(Rows*Columns);
	auto MatrixSize = Rows*Columns;
	for (unsigned int index = 0; index < MatrixSize; index++)
	{
		(*matrix)[index] = other[index];
	}
}

CMatrix::CMatrix(CMatrix &&other) :
	Rows(other.GetRows()),
	Columns(other.GetColumns()),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>(Rows*Columns))),
	locker(make_unique<Threading::Locker>())
{
	matrix->reserve(Rows*Columns);
	auto MatrixSize = Rows*Columns;
	for (auto index = 0; index < MatrixSize; index++)
	{
		(*matrix)[index] = other[index];
	}

	other.Destroy();
}

CMatrix::CMatrix(IMatrix &&other) :
	Rows(other.GetRows()),
	Columns(other.GetColumns()),
	matrix(make_shared<vector<MatrixType>>(vector<MatrixType>(Rows*Columns))),
	locker(make_unique<Threading::Locker>())
{
	matrix->reserve(Rows*Columns);
	auto MatrixSize = Rows*Columns;
	for (auto index = 0; index < MatrixSize; index++)
	{
		(*matrix)[index] = other[index];
	}
	other.Destroy();
}

CMatrix::~CMatrix()
{
	Destroy();
}

void CMatrix::Destroy()
{
	Rows = 0;
	Columns = 0;
	matrix = nullptr;
}

IMatrix& CMatrix::operator=(const IMatrix &other)
{
	if (this != &other)
	{
		if ((Rows != other.GetRows()) || (Columns != other.GetColumns()))
		{
			throw invalid_argument("dimensions not equal");
		}

		Rows = other.GetRows();
		Columns = other.GetColumns();
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] = other[index];
		}
	}
	return *this;
}

IMatrix& CMatrix::operator=(const CMatrix &other)
{
	if (this != &other)
	{
		if ((Rows != other.GetRows()) || (Columns != other.GetColumns()))
		{
			throw invalid_argument("dimensions not equal");
		}

		Rows = other.GetRows();
		Columns = other.GetColumns();
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] = other[index];
		}
	}
	return *this;
}

IMatrix& CMatrix::operator=(IMatrix &&other)
{
	if (this != &other)
	{
		if ((Rows != other.GetRows()) || (Columns != other.GetColumns()))
		{
			throw invalid_argument("dimensions not equal");
		}
		Rows = other.GetRows();
		Columns = other.GetColumns();
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] = other[index];
		}

		other.Destroy();
	}
	return *this;
}

IMatrix& CMatrix::operator=(CMatrix &&other)
{
	if (this != &other)
	{
		if ((Rows != other.GetRows()) || (Columns != other.GetColumns()))
		{
			throw invalid_argument("dimensions not equal");
		}
		Rows = other.GetRows();
		Columns = other.GetColumns();
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] = other[index];
		}

		other.Destroy();
	}
	return *this;
}

IMatrix& CMatrix::operator=(MatrixType scalar)
{
	Lock lock(*locker);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] = scalar;
	}
	return *this;
}

CMatrix CMatrix::operator-()
{
	CMatrix ret(Rows, Columns);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*ret.matrix)[index] = -(*matrix)[index];
	}
	return ret;
}

CMatrix CMatrix::operator-(MatrixType scalar)
{
	CMatrix ret(Rows, Columns);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*ret.matrix)[index] = (*matrix)[index] - scalar;
	}
	return ret;
}

CMatrix CMatrix::operator*(const IMatrix &RMatrix)
{
	CMatrix ret(Rows, RMatrix.GetColumns());
	if (Columns != RMatrix.GetRows())
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	for (unsigned int j = 0; j < RMatrix.GetColumns(); j++)
	{
		for (unsigned int i = 0; i < Rows; i++)
		{
			MatrixType sum = 0;
			for (unsigned int t = 0; t < Columns; t++)
			{
				sum += (Get(i, t) * RMatrix.Get(t, j));
			}
			ret.NonLockingSet(i, j, sum);
		}
	}
	return ret;
}

CMatrix CMatrix::operator*(MatrixType scalar)
{
	CMatrix ret(Rows, Columns);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
		ret[index] = scalar * (*matrix)[index];
	return ret;
}

CMatrix CMatrix::operator/(MatrixType scalar)
{
	CMatrix ret(Rows, Columns);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*ret.matrix)[index] = (*matrix)[index] / scalar;
	}
	return ret;
}

CMatrix CMatrix::operator/(const IMatrix &RMatrix)
{
	CMatrix ret(Rows, Columns);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*ret.matrix)[index] = (*matrix)[index] / RMatrix[index];
	}
	return ret;
}

CMatrix CMatrix::operator+(const IMatrix &RMatrix)
{
	CMatrix ret(RMatrix.GetRows(), RMatrix.GetColumns());
	if ((RMatrix.GetColumns() != Columns) && (RMatrix.GetRows() != Rows))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*ret.matrix)[index] = (*matrix)[index] + RMatrix[index];
	}
	return ret;
}

CMatrix CMatrix::operator+(MatrixType scalar)
{
	CMatrix ret(Rows, Columns);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		ret[index] = (*matrix)[index] + scalar;
	}
	return ret;
}

CMatrix CMatrix::operator-(const IMatrix &RMatrix)
{
	CMatrix ret(RMatrix.GetRows(), RMatrix.GetColumns());
	if ((RMatrix.GetColumns() != Columns) && (RMatrix.GetRows() != Rows))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		ret[index] = (*matrix)[index] - RMatrix[index];
	}
	return ret;
}

IMatrix& CMatrix::operator+=(const IMatrix &RMatrix)
{
	Lock lock(*locker);
	if ((Rows != RMatrix.GetRows()) || (Columns != RMatrix.GetColumns()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] += RMatrix[index];
	}
	return *this;
}

IMatrix& CMatrix::operator-=(const IMatrix &RMatrix)
{
	Lock lock(*locker);
	if ((Rows != RMatrix.GetRows()) || (Columns != RMatrix.GetColumns()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] -= RMatrix[index];
	}
	return *this;
}

IMatrix& CMatrix::operator*=(const IMatrix &RMatrix)
{
	Lock lock(*locker);
	if ((Rows != RMatrix.GetRows()) || (Columns != RMatrix.GetColumns()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] *= RMatrix[index];
	}
	return *this;
}

IMatrix& CMatrix::operator/=(const IMatrix &RMatrix)
{
	Lock lock(*locker);
	if ((Rows != RMatrix.GetRows()) || (Columns != RMatrix.GetColumns()))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] /= RMatrix[index];
	}
	return *this;
}

IMatrix& CMatrix::operator*=(MatrixType scalar)
{
	Lock lock(*locker);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] *= scalar;
	}
	return *this;
}

IMatrix& CMatrix::operator+=(MatrixType scalar)
{
	try
	{
		Lock lock(*locker);
		for (unsigned int index = 0; index < (Rows*Columns); index++)
		{
			(*matrix)[index] += scalar;
		}
		return *this;
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

IMatrix& CMatrix::operator-=(MatrixType scalar)
{
	Lock lock(*locker);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] -= scalar;
	}
	return *this;
}

IMatrix& CMatrix::operator/=(MatrixType scalar)
{
	Lock lock(*locker);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] /= scalar;
	}
	return *this;
}

void CMatrix::Set(unsigned int row, unsigned int column, MatrixType value)
{
	Lock lock(*locker);
	if ((row >= Rows) || (column >= Columns))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}
	(*matrix)[row * Columns + column] = value;
}

void CMatrix::NonLockingSet(unsigned int row, unsigned int column, MatrixType value)
{
	if ((row >= Rows) || (column >= Columns))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}
	(*matrix)[row * Columns + column] = value;
}

MatrixType const CMatrix::Get(unsigned int row, unsigned int column) const
{
	if ((row >= Rows) || (column >= Columns))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	return (*matrix)[row * Columns + column];
}

unsigned int const CMatrix::GetUInt(unsigned int row, unsigned int column) const
{
	if ((row >= Rows) || (column >= Columns))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	return (unsigned int)Get(row, column);
}

int const CMatrix::GetInt(unsigned int row, unsigned int column) const
{
	if ((row >= Rows) || (column >= Columns))
	{
		throw invalid_argument("matrix dimensions mismatch");
	}

	return (int)Get(row, column);
}

void CMatrix::NonLockingZero()
{
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] = 0;
	}
}

void CMatrix::Zero()
{
	Lock lock(*locker);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] = 0;
	}
}

void CMatrix::ZeroDiag(const IMatrix &vector)
{
	Lock lock(*locker);
	if (vector.GetRows() == 1)
	{
		NonLockingZero();
		for (unsigned int index = 0; index < Columns; index++)
		{
			NonLockingSet(index, index, vector.Get(0, index));
		}
	}
	else if (vector.GetColumns() == 1)
	{
		NonLockingZero();
		for (unsigned int index = 0; index < Rows; index++)
		{
			NonLockingSet(index, index, vector.Get(index, 0));
		}
	}
}

void CMatrix::ZeroDiag(MatrixType scalar)
{
	Lock lock(*locker);
	NonLockingZero();
	for (unsigned int index = 0; index < Columns; index++)
	{
		NonLockingSet(index, index, scalar);
	}
}

void CMatrix::Diag(const IMatrix &vector)
{
	Lock lock(*locker);
	if (vector.GetRows() == 1)
	{
		for (unsigned int index = 0; index < Columns; index++)
		{
			NonLockingSet(index, index, vector.Get(0, index));
		}
	}
	else if (vector.GetColumns() == 1)
	{
		for (unsigned int index = 0; index < Rows; index++)
		{
			NonLockingSet(index, index, vector.Get(index, 0));
		}
	};
}

void CMatrix::Diag(MatrixType scalar)
{
	Lock lock(*locker);
	for (unsigned int index = 0; index < Rows; index++)
	{
		NonLockingSet(index, index, scalar);
	}
}

CMatrix CMatrix::GetRow(unsigned int r) const
{
	CMatrix ret(1, Columns);
	for (unsigned int column = 0; column < Columns; column++)
		ret.NonLockingSet(0, column, Get(r, column));
	return ret;
}

CMatrix CMatrix::GetColumn(unsigned int c) const
{
	CMatrix ret(Rows, 1);
	for (unsigned int row = 0; row < Rows; row++)
		ret.NonLockingSet(row, 0, Get(row, c));
	return ret;
}

void CMatrix::SetRow(const IMatrix &RowVector, unsigned int RowIndex)
{
	Lock lock(*locker);
	for (unsigned int column = 0; column < RowVector.GetColumns(); column++)
	{
		NonLockingSet(RowIndex, column, RowVector.Get(0, column));
	}
}

void CMatrix::SetColumn(const IMatrix &ColumnVector, unsigned int ColumnIndex)
{
	Lock lock(*locker);
	for (unsigned int row = 0; row < ColumnVector.GetRows(); row++)
	{
		NonLockingSet(row, ColumnIndex, ColumnVector.Get(row, 0));
	}
}

void CMatrix::Mask(const IMatrix &Matrix2)
{
	Lock lock(*locker);
	if ((Rows != Matrix2.GetRows()) || (Columns != Matrix2.GetColumns()))
	{
		throw invalid_argument("dimensions not equal");
	}

	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		if (Matrix2[index] < 0) (*matrix)[index] = 0;
	}
}

CMatrix CMatrix::Minimum(const IMatrix &Matrix1, const IMatrix &Matrix2)
{
	CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
	if ((Matrix1.GetRows() != Matrix2.GetRows()) || (Matrix1.GetColumns() != Matrix2.GetColumns()))
	{
		throw invalid_argument("dimensions not equal");
	}

	MatrixType Value1, Value2;
	for (unsigned int index = 0; index < (Matrix1.GetRows() * Matrix1.GetColumns()); index++)
	{
		Value1 = Matrix1[index];
		Value2 = Matrix2[index];
		if (Value1 <= Value2) { (*ret.matrix)[index] = Value1; }
		else { (*ret.matrix)[index] = Value2; }
	}
	return ret;
}

CMatrix CMatrix::Maximum(const IMatrix &Matrix1, const IMatrix &Matrix2)
{
	CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
	if ((Matrix1.GetRows() != Matrix2.GetRows()) || (Matrix1.GetColumns() != Matrix2.GetColumns()))
	{
		throw invalid_argument("dimensions not equal");
	}

	MatrixType Value1, Value2;

	for (unsigned int index = 0; index < (Matrix1.GetRows() * Matrix1.GetColumns()); index++)
	{
		Value1 = Matrix1[index];
		Value2 = Matrix2[index];
		if (Value1 >= Value2) { ret[index] = Value1; }
		else { ret[index] = Value2; }
	}
	return ret;
}

CMatrix CMatrix::Minimum(const IMatrix &Matrix1, MatrixType Value2)
{
	CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
	MatrixType Value1;
	for (unsigned int index = 0; index < (Matrix1.GetRows() * Matrix1.GetColumns()); index++)
	{
		Value1 = Matrix1[index];
		if (Value1 <= Value2) { ret[index] = Value1; }
		else { ret[index] = Value2; }
	}
	return ret;
}

CMatrix CMatrix::Maximum(const IMatrix &Matrix1, MatrixType Value2)
{
	CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
	MatrixType Value1;
	for (unsigned int index = 0; index < (Matrix1.GetRows() * Matrix1.GetColumns()); index++)
	{
		Value1 = Matrix1[index];
		if (Value1 >= Value2) { ret[index] = Value1; }
		else { ret[index] = Value2; }
	}
	return ret;
}

CMatrix CMatrix::MinimumWhereNotZero(const IMatrix &Matrix1, MatrixType Value2)
{
	CMatrix ret(Matrix1);
	for (unsigned int index = 0; index < (Matrix1.GetRows() * Matrix1.GetColumns()); index++)
	{
		if (Matrix1[index] != 0)
		{
			if (Value2 <= Matrix1[index]) { ret[index] = Value2; }
		}
	}
	return ret;
}

CMatrix CMatrix::MaximumWhereNotZero(const IMatrix &Matrix1, MatrixType Value2)
{
	CMatrix ret(Matrix1);
	for (unsigned int index = 0; index < (Matrix1.GetRows() * Matrix1.GetColumns()); index++)
	{
		if (Matrix1[index] != 0)
		{
			if (Value2 >= Matrix1[index]) { ret[index] = Value2; }
		}
	}
	return ret;
}

CMatrix CMatrix::Transpose()
{
	CMatrix ret(Columns, Rows);
	auto tempColumns = Columns;
	for (unsigned int row = 0; row < Rows; row++)
	{
		for (unsigned int column = 0; column < Columns; column++)
		{
			ret.NonLockingSet(column, row, Get(row, column));
		}
	}
	return ret;
}

CMatrix CMatrix::Signum()
{
	CMatrix ret(Rows, Columns);
	MatrixType Value;
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		Value = (*matrix)[index];
		if (Value > 0) (*ret.matrix)[index] = 1;
		if (Value == 0) (*ret.matrix)[index] = 0;
		if (Value < 0) (*ret.matrix)[index] = -1;
	}
	return ret;
}

void CMatrix::SeparateBySign(IMatrix &MNegative, IMatrix &MZero, IMatrix &MPositive)
{
	MatrixType Value;
	MNegative.Zero();
	MZero.Zero();
	MPositive.Zero();
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		Value = (*matrix)[index];
		if (Value > 0) MPositive[index] = 1;
		if (Value == 0) MZero[index] = 1;
		if (Value < 0) MNegative[index] = 1;
	}
}

void CMatrix::ConjoinBySign(const IMatrix &MNegative, const IMatrix &MZero, const IMatrix &MPositive)
{
	Lock lock(*locker);
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		if (MPositive[index] != 0) (*matrix)[index] = MPositive[index];
		if (MZero[index] != 0) (*matrix)[index] = MZero[index];
		if (MNegative[index] != 0) (*matrix)[index] = MNegative[index];
	}
}

void CMatrix::NonLockingUpper()
{
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}

	for (unsigned int k = 0; k < (Rows - 1); k++)
	{
		for (unsigned int i = k + 1; i < Rows; i++)
		{
			MatrixType g = Get(i, k) / Get(k, k);
			for (unsigned int j = k + 1;j < Rows;j++)
				NonLockingSet(i, j, (Get(i, j) - g * Get(k, j)));
		}
	}
}

void CMatrix::Upper()
{
	Lock lock(*locker);
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}

	for (unsigned int k = 0; k < (Rows - 1); k++)
	{
		for (unsigned int i = k + 1; i < Rows; i++)
		{
			MatrixType g = Get(i, k) / Get(k, k);
			for (unsigned int j = k + 1;j < Rows;j++)
				NonLockingSet(i, j, (Get(i, j) - g * Get(k, j)));
		}
	}
}

MatrixType CMatrix::Det()
{
	Lock lock(*locker);
	MatrixType det = 0;
	if (Rows != Columns)
	{
		throw invalid_argument("dimensions not equal");
	}

	CMatrix &upper = *this;
	upper.NonLockingUpper();

	det = upper.Get(0, 0);
	for (unsigned int i = 1; i < Rows; i++)
	{
		det *= upper.Get(i, i);
	}
	return det;
}

MatrixType CMatrix::Average()
{
	Lock lock(*locker);
	MatrixType sum = 0;
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		sum += fabsl((*matrix)[index]);
	}
	return sum / (Rows*Columns);
}

void CMatrix::Rand(MatrixType min, MatrixType max)
{
	Lock lock(*locker);
	srand(time(nullptr));
	for (unsigned int index = 0; index < (Rows*Columns); index++)
	{
		(*matrix)[index] = (((double)rand() / ((double)RAND_MAX / (max - min)))) + min;
	}
}

void CMatrix::Normalize(MatrixType min, MatrixType max, MatrixType &MMin, MatrixType &MMax)
{
	Lock lock(*locker);
	MatrixType Multiplier;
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
	{
		(*matrix)[index] = (((*matrix)[index] - MMin) / Multiplier) + min;
	}
}

void CMatrix::NormalizeRows(MatrixType min, MatrixType max, IMatrix &Bounds)
{
	Lock lock(*locker);
	CMatrix Multiplier(Rows, 1);
	MatrixType Temp;
	CMatrix MMin(GetColumn(0));
	CMatrix MMax(GetColumn(0));
	for (unsigned int column = 0; column < Columns; column++)
	{
		for (unsigned int row = 0; row < Rows; row++)
		{
			if (Get(row, column) <= MMin.Get(row, 0)) MMin.NonLockingSet(row, 0, Get(row, column));
			if (Get(row, column) >= MMax.Get(row, 0)) MMax.NonLockingSet(row, 0, Get(row, column));
		}
	}
	for (unsigned int row = 0; row < Rows; row++)
		Multiplier.NonLockingSet(row, 0, ((MMax.Get(row, 0) - MMin.Get(row, 0)) / (max - min)));

	for (unsigned int column = 0; column < Columns; column++)
	{
		for (unsigned int row = 0; row < Rows; row++)
		{
			Temp = ((Get(row, column) - MMin.Get(row, 0)) / Multiplier.Get(row, 0)) + min;
			NonLockingSet(row, column, Temp);
		}
	}
	Bounds.SetColumn(MMin.GetColumn(0), 0);
	Bounds.SetColumn(MMax.GetColumn(0), 1);
}

void CMatrix::DeNormalizeRows(IMatrix &Bounds)
{
	Lock lock(*locker);
	CMatrix Multiplier(Rows, 1);
	CMatrix Result(Rows, 2);
	MatrixType Temp;
	MatrixType max, min;
	IMatrix& MMin = Bounds.GetColumn(0);
	IMatrix& MMax = Bounds.GetColumn(1);
	min = Get(0, 0);
	max = Get(0, 0);
	for (unsigned int column = 0; column < Columns; column++)
	{
		if (Get(0, column) <= min) min = Get(0, column);
		if (Get(0, column) >= max) max = Get(0, column);
	}
	for (unsigned int row = 0; row < Rows; row++)
	{
		Multiplier.NonLockingSet(row, 0, ((MMax.Get(row, 0) - MMin.Get(row, 0)) / (max - min)));
	}
	for (unsigned int column = 0; column < Columns; column++)
	{
		for (unsigned int row = 0; row < Rows; row++)
		{
			Temp = ((Get(row, column) - min)*Multiplier.Get(row, 0)) + MMin.Get(row, 0);
			NonLockingSet(row, column, Temp);
		}
	}
}

unsigned int CMatrix::GetRows() const
{
	return Rows;
}

void CMatrix::SetRows(unsigned int rows)
{
	Rows = rows;
}
unsigned int CMatrix::GetColumns() const
{
	return Columns;
}

void CMatrix::SetColumns(unsigned int columns)
{
	Columns = columns;
}

MatrixType& CMatrix::operator[](unsigned int index)
{
	return (*matrix)[index];
}

const MatrixType& CMatrix::operator[](unsigned int index) const
{
	return (*matrix)[index];
}

void CMatrix::Write(ofstream &outputStream) const
{
	try
	{
		outputStream.write((const char *)&Rows, sizeof(unsigned int));
		outputStream.write((const char *)&Columns, sizeof(unsigned int));
		copy(matrix->cbegin(), matrix->cend(), ostream_iterator<MatrixType>(outputStream));
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

void CMatrix::Read(ifstream &inputStream)
{
	try
	{
		inputStream.read((char *)&Rows, sizeof(unsigned int));
		inputStream.read((char *)&Columns, sizeof(unsigned int));
		matrix = make_shared<vector<MatrixType>>(vector<MatrixType>((size_t)Rows*Columns));
		copy(istream_iterator<MatrixType>(inputStream), istream_iterator<MatrixType>(), back_inserter((*matrix)));
	}
	catch (const exception &e)
	{
		cout << e.what() << endl;
		exit(-1);
	}
}

vector<MatrixType>::iterator& CMatrix::Begin() 
{
	return matrix->begin();
}

vector<MatrixType>::iterator& CMatrix::End()
{
	return matrix->end();
}

const vector<MatrixType>::const_iterator& CMatrix::CBegin() const
{
	return matrix->cbegin();
}

const vector<MatrixType>::const_iterator& CMatrix::CEnd() const
{
	return matrix->cend();
}
