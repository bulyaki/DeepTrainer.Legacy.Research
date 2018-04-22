//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************
#pragma once
#include <memory>
#include <vector>
#include <fstream>
#include "mtype.h"

using namespace std;

namespace Threading { class Locker; }

class CMatrix;

class IMatrix
{
public:
	virtual IMatrix& operator=(const IMatrix &) = 0;
	virtual IMatrix& operator=(IMatrix &&) = 0;
	virtual IMatrix& operator=(MatrixType) = 0;

	virtual IMatrix& operator+=(MatrixType) = 0;
	virtual IMatrix& operator-=(MatrixType) = 0;
	virtual IMatrix& operator*=(MatrixType) = 0;
	virtual IMatrix& operator/=(MatrixType) = 0;

	virtual IMatrix& operator+=(const IMatrix &) = 0;
	virtual IMatrix& operator-=(const IMatrix &) = 0;
	virtual IMatrix& operator*=(const IMatrix &) = 0;
	virtual IMatrix& operator/=(const IMatrix &) = 0;

	virtual CMatrix operator+(const IMatrix &) = 0;
	virtual CMatrix operator-(const IMatrix &) = 0;
	virtual CMatrix operator*(const IMatrix &) = 0;
	virtual CMatrix operator/(const IMatrix &) = 0;

	virtual CMatrix operator+(MatrixType) = 0;
	virtual CMatrix operator-(MatrixType) = 0;
	virtual CMatrix operator*(MatrixType) = 0;
	virtual CMatrix operator/(MatrixType) = 0;

	virtual CMatrix operator-() = 0;

	virtual void Set(unsigned int, unsigned int, MatrixType) = 0;
	virtual MatrixType const Get(unsigned int, unsigned int) const = 0;
	virtual unsigned int const GetUInt(unsigned int, unsigned int) const = 0;
	virtual int const GetInt(unsigned int, unsigned int) const = 0;
	virtual CMatrix GetRow(unsigned int) const = 0;
	virtual CMatrix GetColumn(unsigned int) const = 0;
	virtual void SetRow(const IMatrix &, unsigned int) = 0;
	virtual void SetColumn(const IMatrix &, unsigned int) = 0;
	virtual CMatrix Minimum(const IMatrix &, const IMatrix &) = 0;
	virtual CMatrix Maximum(const IMatrix &, const IMatrix &) = 0;
	virtual CMatrix Minimum(const IMatrix &, MatrixType) = 0;
	virtual CMatrix Maximum(const IMatrix &, MatrixType) = 0;
	virtual CMatrix MinimumWhereNotZero(const IMatrix &, MatrixType) = 0;
	virtual CMatrix MaximumWhereNotZero(const IMatrix &, MatrixType) = 0;
	virtual void Mask(const IMatrix &) = 0;
	virtual IMatrix &Transpose() = 0;
	virtual bool IsTransposed() const = 0;
	virtual CMatrix Signum() = 0;
	virtual void Zero() = 0;
	virtual void Diag(const IMatrix &) = 0;
	virtual void Diag(MatrixType) = 0;
	virtual void ZeroDiag(const IMatrix &) = 0;
	virtual void ZeroDiag(MatrixType) = 0;
	virtual void SeparateBySign(IMatrix &, IMatrix &, IMatrix &) = 0;
	virtual void ConjoinBySign(const IMatrix &, const IMatrix &, const IMatrix &) = 0;
	virtual void Upper() = 0;
	virtual MatrixType Det() = 0;
	virtual MatrixType Average() = 0;
	virtual void Rand(MatrixType, MatrixType) = 0;
	virtual void Normalize(MatrixType, MatrixType, MatrixType &, MatrixType &) = 0;
	virtual void NormalizeRows(MatrixType, MatrixType, IMatrix &) = 0;
	virtual void DeNormalizeRows(IMatrix &) = 0;
	virtual unsigned int GetRows() const = 0;
	virtual void SetRows(unsigned int rows) = 0;
	virtual unsigned int GetColumns() const = 0;
	virtual void SetColumns(unsigned int columns) = 0;
	virtual void Write(ofstream &outputStream) const = 0;
	virtual void Read(ifstream &inputStream) = 0;
	virtual void Destroy() = 0;
	virtual MatrixType &operator[](unsigned int index) = 0;
	virtual const MatrixType &operator[](unsigned int index) const = 0;

	virtual vector<MatrixType>::iterator Begin() = 0;
	virtual vector<MatrixType>::iterator End() = 0;
	virtual vector<MatrixType>::iterator OriginalBegin() = 0;
	virtual vector<MatrixType>::iterator OriginalEnd() = 0;
	virtual const vector<MatrixType>::const_iterator CBegin() const = 0;
	virtual const vector<MatrixType>::const_iterator CEnd() const = 0;
	virtual const vector<MatrixType>::const_iterator OriginalCBegin() const = 0;
	virtual const vector<MatrixType>::const_iterator OriginalCEnd() const = 0;

	typedef MatrixType (CMatrix::* getter_func) (unsigned int, unsigned int) const;
	virtual getter_func GetGetter() const = 0;
	typedef void(CMatrix::* setter_func) (unsigned int, unsigned int, MatrixType);
	virtual setter_func GetSetter() const = 0;

};
