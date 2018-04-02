//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#ifdef NNTRAINERLIB_EXPORTS
#define NNTRAINERLIB_API __declspec(dllexport)
#else
#define NNTRAINERLIB_API __declspec(dllimport)
#endif

#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include <vector>
#include "mtype.h"
#define EXC_NOT_ENOUGH_MEMORY -1
#define EXC_DIMENSION_NOT_EQUAL -2
#define EXC_INNER_DIMENSION_NOT_EQUAL -3

using namespace std;

//---------------------------------------------------------------------------
class Matrix
{
public:
	shared_ptr<vector<MatrixType>> matrix;
	unsigned int Rows, Columns;
	NNTRAINERLIB_API Matrix(unsigned int, unsigned int);
	NNTRAINERLIB_API Matrix(unsigned int);
	NNTRAINERLIB_API Matrix(const Matrix &);
	NNTRAINERLIB_API ~Matrix();

	NNTRAINERLIB_API Matrix& operator=(const Matrix &);
	NNTRAINERLIB_API Matrix& operator=(MatrixType);

	NNTRAINERLIB_API Matrix& operator+=(MatrixType &);
	NNTRAINERLIB_API Matrix& operator-=(MatrixType &);
	NNTRAINERLIB_API Matrix& operator*=(MatrixType &);
	NNTRAINERLIB_API Matrix& operator/=(MatrixType &);

	NNTRAINERLIB_API Matrix& operator+=(const Matrix &);
	NNTRAINERLIB_API Matrix& operator-=(const Matrix &);
	NNTRAINERLIB_API Matrix& operator*=(const Matrix &);
	NNTRAINERLIB_API Matrix& operator/=(const Matrix &);

	NNTRAINERLIB_API Matrix operator+(const Matrix &);
	NNTRAINERLIB_API Matrix operator-(const Matrix &);
	NNTRAINERLIB_API Matrix operator*(const Matrix &);
	NNTRAINERLIB_API Matrix operator/(const Matrix &);

	NNTRAINERLIB_API Matrix operator+(MatrixType &);
	NNTRAINERLIB_API Matrix operator-(MatrixType &);
	NNTRAINERLIB_API Matrix operator*(MatrixType &);
	NNTRAINERLIB_API Matrix operator/(MatrixType &);

	NNTRAINERLIB_API friend Matrix operator+(MatrixType &, const Matrix &);
	NNTRAINERLIB_API friend Matrix operator-(MatrixType &, const Matrix &);
	NNTRAINERLIB_API friend Matrix operator*(MatrixType &, const Matrix &);
	NNTRAINERLIB_API friend Matrix operator/(MatrixType &, const Matrix &);

	NNTRAINERLIB_API friend Matrix operator-(const Matrix &);

	NNTRAINERLIB_API inline unsigned int Set(unsigned int, unsigned int, MatrixType) const;
	NNTRAINERLIB_API inline MatrixType const Get(unsigned int, unsigned int) const;
	NNTRAINERLIB_API Matrix GetRow(unsigned int) const;
	NNTRAINERLIB_API Matrix GetColumn(unsigned int) const;
	NNTRAINERLIB_API void SetRow(const Matrix &, unsigned int);
	NNTRAINERLIB_API void SetColumn(const Matrix &, unsigned int);
	NNTRAINERLIB_API Matrix Minimum(const Matrix &, const Matrix &);
	NNTRAINERLIB_API Matrix Maximum(const Matrix &, const Matrix &);
	NNTRAINERLIB_API Matrix Minimum(const Matrix &, MatrixType);
	NNTRAINERLIB_API Matrix Maximum(const Matrix &, MatrixType);
	NNTRAINERLIB_API Matrix MinimumWhereNotZero(const Matrix &, MatrixType);
	NNTRAINERLIB_API Matrix MaximumWhereNotZero(const Matrix &, MatrixType);
	NNTRAINERLIB_API void Mask(const Matrix &);
	NNTRAINERLIB_API Matrix &Transpose();
	NNTRAINERLIB_API Matrix &Signum();
	NNTRAINERLIB_API void Zero();
	NNTRAINERLIB_API void Diag(const Matrix &);
	NNTRAINERLIB_API void Diag(MatrixType);
	NNTRAINERLIB_API void ZeroDiag(const Matrix &);
	NNTRAINERLIB_API void ZeroDiag(MatrixType);
	NNTRAINERLIB_API void SeparateBySign(Matrix &, Matrix &, Matrix &);
	NNTRAINERLIB_API void ConjoinBySign(const Matrix &, const Matrix &, const Matrix &);
	NNTRAINERLIB_API void Upper();
	NNTRAINERLIB_API MatrixType Det();
	NNTRAINERLIB_API MatrixType Average();
	NNTRAINERLIB_API void Rand(MatrixType, MatrixType);
	NNTRAINERLIB_API void Normalize(MatrixType, MatrixType, MatrixType &, MatrixType &);
	NNTRAINERLIB_API void NormalizeRows(MatrixType, MatrixType, Matrix &);
	NNTRAINERLIB_API void DeNormalizeRows(Matrix &);

private:

};
