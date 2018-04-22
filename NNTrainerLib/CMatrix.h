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
#include "IMatrix.h"
#include "mtype.h"

using namespace std;

namespace Threading { class Locker; }

//---------------------------------------------------------------------------
class CMatrix : public IMatrix
{
public:
	static NNTRAINERLIB_API CMatrix Create(unsigned int size);
	static NNTRAINERLIB_API CMatrix Create(unsigned int rows, unsigned int columns);

	NNTRAINERLIB_API CMatrix(unsigned int rows, unsigned int columns);
	NNTRAINERLIB_API CMatrix(unsigned int size);
	NNTRAINERLIB_API CMatrix(const IMatrix & other);
	NNTRAINERLIB_API CMatrix(const CMatrix & other);
	NNTRAINERLIB_API CMatrix(CMatrix && other);
	NNTRAINERLIB_API CMatrix(IMatrix && other);
	NNTRAINERLIB_API ~CMatrix();

	virtual NNTRAINERLIB_API IMatrix& operator=(const IMatrix &);
	virtual NNTRAINERLIB_API IMatrix& operator=(const CMatrix &);
	virtual NNTRAINERLIB_API IMatrix& operator=(IMatrix &&);
	virtual NNTRAINERLIB_API IMatrix& operator=(CMatrix &&);
	virtual NNTRAINERLIB_API IMatrix& operator=(MatrixType);

	virtual NNTRAINERLIB_API IMatrix& operator+=(MatrixType);
	virtual NNTRAINERLIB_API IMatrix& operator-=(MatrixType);
	virtual NNTRAINERLIB_API IMatrix& operator*=(MatrixType);
	virtual NNTRAINERLIB_API IMatrix& operator/=(MatrixType);

	virtual NNTRAINERLIB_API IMatrix& operator+=(const IMatrix &);
	virtual NNTRAINERLIB_API IMatrix& operator-=(const IMatrix &);
	virtual NNTRAINERLIB_API IMatrix& operator*=(const IMatrix &);
	virtual NNTRAINERLIB_API IMatrix& operator/=(const IMatrix &);

	virtual NNTRAINERLIB_API CMatrix operator+(const IMatrix &);
	virtual NNTRAINERLIB_API CMatrix operator-(const IMatrix &);
	virtual NNTRAINERLIB_API CMatrix operator*(const IMatrix &);
	virtual NNTRAINERLIB_API CMatrix operator/(const IMatrix &);

	virtual NNTRAINERLIB_API CMatrix operator+(MatrixType);
	virtual NNTRAINERLIB_API CMatrix operator-(MatrixType);
	virtual NNTRAINERLIB_API CMatrix operator*(MatrixType);
	virtual NNTRAINERLIB_API CMatrix operator/(MatrixType);

	virtual NNTRAINERLIB_API CMatrix operator-();

	virtual NNTRAINERLIB_API void Set(unsigned int, unsigned int, MatrixType);
	virtual NNTRAINERLIB_API MatrixType const Get(unsigned int, unsigned int) const;
	virtual NNTRAINERLIB_API unsigned int const GetUInt(unsigned int, unsigned int) const;
	virtual NNTRAINERLIB_API int const GetInt(unsigned int, unsigned int) const;
	virtual NNTRAINERLIB_API CMatrix GetRow(unsigned int) const;
	virtual NNTRAINERLIB_API CMatrix GetColumn(unsigned int) const;
	virtual NNTRAINERLIB_API void SetRow(const IMatrix &, unsigned int);
	virtual NNTRAINERLIB_API void SetColumn(const IMatrix &, unsigned int);
	virtual NNTRAINERLIB_API CMatrix Minimum(const IMatrix &, const IMatrix &);
	virtual NNTRAINERLIB_API CMatrix Maximum(const IMatrix &, const IMatrix &);
	virtual NNTRAINERLIB_API CMatrix Minimum(const IMatrix &, MatrixType);
	virtual NNTRAINERLIB_API CMatrix Maximum(const IMatrix &, MatrixType);
	virtual NNTRAINERLIB_API CMatrix MinimumWhereNotZero(const IMatrix &, MatrixType);
	virtual NNTRAINERLIB_API CMatrix MaximumWhereNotZero(const IMatrix &, MatrixType);
	virtual NNTRAINERLIB_API void Mask(const IMatrix &);
	virtual NNTRAINERLIB_API IMatrix &Transpose();
	virtual NNTRAINERLIB_API bool IsTransposed() const;
	virtual NNTRAINERLIB_API CMatrix Signum();
	virtual NNTRAINERLIB_API void Zero();
	virtual NNTRAINERLIB_API void Diag(const IMatrix &);
	virtual NNTRAINERLIB_API void Diag(MatrixType);
	virtual NNTRAINERLIB_API void ZeroDiag(const IMatrix &);
	virtual NNTRAINERLIB_API void ZeroDiag(MatrixType);
	virtual NNTRAINERLIB_API void SeparateBySign(IMatrix &, IMatrix &, IMatrix &);
	virtual NNTRAINERLIB_API void ConjoinBySign(const IMatrix &, const IMatrix &, const IMatrix &);
	virtual NNTRAINERLIB_API void Upper();
	virtual NNTRAINERLIB_API MatrixType Det();
	virtual NNTRAINERLIB_API MatrixType Average();
	virtual NNTRAINERLIB_API void Rand(MatrixType, MatrixType);
	virtual NNTRAINERLIB_API void Normalize(MatrixType, MatrixType, MatrixType &, MatrixType &);
	virtual NNTRAINERLIB_API void NormalizeRows(MatrixType, MatrixType, IMatrix &);
	virtual NNTRAINERLIB_API void DeNormalizeRows(IMatrix &);
	virtual NNTRAINERLIB_API unsigned int GetRows() const;
	virtual NNTRAINERLIB_API void SetRows(unsigned int rows);
	virtual NNTRAINERLIB_API unsigned int GetColumns() const;
	virtual NNTRAINERLIB_API void SetColumns(unsigned int columns);
	virtual NNTRAINERLIB_API void Write(ofstream &outputStream) const;
	virtual NNTRAINERLIB_API void Read(ifstream &inputStream);
	virtual NNTRAINERLIB_API void Destroy();
	virtual NNTRAINERLIB_API MatrixType &operator[](unsigned int index);
	virtual NNTRAINERLIB_API const MatrixType& CMatrix::operator[](unsigned int index) const;

	virtual NNTRAINERLIB_API vector<MatrixType>::iterator Begin();
	virtual NNTRAINERLIB_API vector<MatrixType>::iterator End();
	virtual NNTRAINERLIB_API vector<MatrixType>::iterator CMatrix::OriginalBegin();
	virtual NNTRAINERLIB_API vector<MatrixType>::iterator CMatrix::OriginalEnd();
	virtual NNTRAINERLIB_API const vector<MatrixType>::const_iterator CBegin() const;
	virtual NNTRAINERLIB_API const vector<MatrixType>::const_iterator CEnd() const;
	virtual NNTRAINERLIB_API const vector<MatrixType>::const_iterator CMatrix::OriginalCBegin() const;
	virtual NNTRAINERLIB_API const vector<MatrixType>::const_iterator CMatrix::OriginalCEnd() const;

	typedef MatrixType (CMatrix::* getter_func) (unsigned int, unsigned int) const;
	typedef void(CMatrix::* setter_func) (unsigned int, unsigned int, MatrixType);
	virtual NNTRAINERLIB_API getter_func GetGetter() const;
	virtual NNTRAINERLIB_API setter_func GetSetter() const;

private:
	bool Transposed;
	unsigned int Rows, Columns;
	shared_ptr<vector<MatrixType>> matrix;
	unique_ptr<Threading::Locker> locker;
	void NonLockingSet(unsigned int, unsigned int, MatrixType);
	void NonLockingZero();
	void NonLockingUpper();
	MatrixType transposed_get(unsigned int row, unsigned int column) const;
	MatrixType normal_get(unsigned int row, unsigned int column) const;
	void transposed_set(unsigned int row, unsigned int column, MatrixType value);
	void normal_set(unsigned int row, unsigned int column, MatrixType value);

private:
	class transpose_iterator : public vector<MatrixType>::iterator
	{
	public:
		typedef transpose_iterator self_type;
		typedef vector<MatrixType> value_type;
		typedef vector<MatrixType>& reference;
		typedef vector<MatrixType>* pointer;
		typedef forward_iterator_tag iterator_category;
		typedef int difference_type;
		transpose_iterator(CMatrix *outer, pointer ptr) : outer_(outer), ptr_(ptr) {}
		bool transposeSwitch = true;
		self_type operator++()
		{
			self_type i = *this;
			ptr_ += (transposeSwitch ? outer_->Columns : -(int)outer_->Rows);
			transposeSwitch = !transposeSwitch;
			return i;
		}
		self_type operator++(int junk)
		{
			ptr_ += (transposeSwitch ? outer_->Columns : -(int)outer_->Rows);
			transposeSwitch = !transposeSwitch;
			return *this;
		}
		reference operator*() { return *ptr_; }
		pointer operator->() { return ptr_; }
		bool operator==(const self_type& rhs) { return ptr_ == rhs.ptr_; }
		bool operator!=(const self_type& rhs) { return ptr_ != rhs.ptr_; }
	private:
		CMatrix *outer_;
		pointer ptr_;
	};

	class const_transpose_iterator : public vector<MatrixType>::const_iterator
	{
	public:
		typedef const_transpose_iterator self_type;
		typedef vector<MatrixType> value_type;
		typedef vector<MatrixType>& reference;
		typedef vector<MatrixType>* pointer;
		typedef int difference_type;
		typedef forward_iterator_tag iterator_category;
		const_transpose_iterator(const CMatrix *outer, pointer ptr) : outer_(outer), ptr_(ptr) {}
		bool transposeSwitch = true;
		self_type operator++()
		{
			self_type i = *this;
			ptr_ += (transposeSwitch ? outer_->Columns : -(int)outer_->Rows);
			transposeSwitch = !transposeSwitch;
			return i;
		}
		self_type operator++(int junk)
		{
			ptr_ += (transposeSwitch ? outer_->Columns : -(int)outer_->Rows);
			transposeSwitch = !transposeSwitch;
			return *this;
		}
		const reference operator*() { return *ptr_; }
		const pointer operator->() { return ptr_; }
		bool operator==(const self_type& rhs) { return ptr_ == rhs.ptr_; }
		bool operator!=(const self_type& rhs) { return ptr_ != rhs.ptr_; }
	private:
		const CMatrix *outer_;
		pointer ptr_;
	};
};
