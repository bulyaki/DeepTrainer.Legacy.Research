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
#include <functional>
#include "IMatrix.h"
#include "mtype.h"

using namespace std;

namespace Threading { class Locker; }

//---------------------------------------------------------------------------
class CMatrix : public IMatrix
{
public:
	static NNTRAINERLIB_API CMatrix Create(uint size);
	static NNTRAINERLIB_API CMatrix Create(uint rows, uint columns);

	NNTRAINERLIB_API CMatrix(uint rows, uint columns);
	NNTRAINERLIB_API CMatrix(uint size);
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
	virtual NNTRAINERLIB_API CMatrix operator*(IMatrix &);
	virtual NNTRAINERLIB_API CMatrix operator/(const IMatrix &);

	virtual NNTRAINERLIB_API CMatrix operator+(MatrixType);
	virtual NNTRAINERLIB_API CMatrix operator-(MatrixType);
	virtual NNTRAINERLIB_API CMatrix operator*(MatrixType);
	virtual NNTRAINERLIB_API CMatrix operator/(MatrixType);

	virtual NNTRAINERLIB_API CMatrix operator-();

	virtual NNTRAINERLIB_API void Set(uint, uint, MatrixType);
	virtual NNTRAINERLIB_API MatrixType const Get(uint, uint) const;
	virtual NNTRAINERLIB_API uint const GetUInt(uint, uint) const;
	virtual NNTRAINERLIB_API int const GetInt(uint, uint) const;
	virtual NNTRAINERLIB_API CMatrix GetRow(uint) const;
	virtual NNTRAINERLIB_API CMatrix GetColumn(uint) const;
	virtual NNTRAINERLIB_API void SetRow(const IMatrix &, uint);
	virtual NNTRAINERLIB_API void SetColumn(const IMatrix &, uint);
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
	virtual NNTRAINERLIB_API uint GetRows() const;
	virtual NNTRAINERLIB_API void SetRows(uint rows);
	virtual NNTRAINERLIB_API uint GetColumns() const;
	virtual NNTRAINERLIB_API void SetColumns(uint columns);
	virtual NNTRAINERLIB_API void Write(ofstream &outputStream) const;
	virtual NNTRAINERLIB_API void Read(ifstream &inputStream);
	virtual NNTRAINERLIB_API void Destroy();
	virtual NNTRAINERLIB_API MatrixType &operator[](uint index);
	virtual NNTRAINERLIB_API const MatrixType& CMatrix::operator[](uint index) const;

	virtual NNTRAINERLIB_API vector<MatrixType>::iterator Begin();
	virtual NNTRAINERLIB_API vector<MatrixType>::iterator End();
	virtual NNTRAINERLIB_API vector<MatrixType>::iterator CMatrix::OriginalBegin();
	virtual NNTRAINERLIB_API vector<MatrixType>::iterator CMatrix::OriginalEnd();
	virtual NNTRAINERLIB_API const vector<MatrixType>::const_iterator CBegin() const;
	virtual NNTRAINERLIB_API const vector<MatrixType>::const_iterator CEnd() const;
	virtual NNTRAINERLIB_API const vector<MatrixType>::const_iterator CMatrix::OriginalCBegin() const;
	virtual NNTRAINERLIB_API const vector<MatrixType>::const_iterator CMatrix::OriginalCEnd() const;

public:
	struct Mat44
	{
		//Mat44() { memset(all, 0, 16); }
		union
		{
			MatrixType value[4][4] = {
				{ 0.0, 0.0, 0.0, 0.0 },
				{ 0.0, 0.0, 0.0, 0.0 },
				{ 0.0, 0.0, 0.0, 0.0 },
				{ 0.0, 0.0, 0.0, 0.0 } };
			MatrixType all[16];
		};

		MatrixType *ptrValue[4][4] = {
			{ &value[0][0], &value[0][1], &value[0][2], &value[0][3] },
			{ &value[1][0], &value[1][1], &value[1][2], &value[1][3] },
			{ &value[2][0], &value[2][1], &value[2][2], &value[2][3] },
			{ &value[3][0], &value[3][1], &value[3][2], &value[3][3] } };

	};

	struct Mat88
	{
		//Mat88() { memset(all, 0, 64); }
		union
		{
			MatrixType value[8][8] = {
				{ 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, },
				{ 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, },
				{ 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, },
				{ 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, },
				{ 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, },
				{ 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, },
				{ 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, },
				{ 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, } };
			MatrixType all[64];
		};

		MatrixType *ptrValue[8][8] = {
			{ &value[0][0], &value[0][1], &value[0][2], &value[0][3], &value[0][4], &value[0][5], &value[0][6], &value[0][7] },
			{ &value[1][0], &value[1][1], &value[1][2], &value[1][3], &value[1][4], &value[1][5], &value[1][6], &value[1][7] },
			{ &value[2][0], &value[2][1], &value[2][2], &value[2][3], &value[2][4], &value[2][5], &value[2][6], &value[2][7] },
			{ &value[3][0], &value[3][1], &value[3][2], &value[3][3], &value[3][4], &value[3][5], &value[3][6], &value[3][7] },
			{ &value[4][0], &value[4][1], &value[4][2], &value[4][3], &value[4][4], &value[4][5], &value[4][6], &value[4][7] },
			{ &value[5][0], &value[5][1], &value[5][2], &value[5][3], &value[5][4], &value[5][5], &value[5][6], &value[5][7] },
			{ &value[6][0], &value[6][1], &value[6][2], &value[6][3], &value[6][4], &value[6][5], &value[6][6], &value[6][7] },
			{ &value[7][0], &value[7][1], &value[7][2], &value[7][3], &value[7][4], &value[7][5], &value[7][6], &value[7][7] } };

	};
private:
	const int PartitionBlockSize = 8;
	bool doPartitionsExist = false;
	vector<vector<Mat88>> Partitions;
	uint PartitionedRows = 0;
	uint PartitionedColumns = 0;
	void UpdatePartitions();
	mutable bool Transposed;
	uint Rows, Columns;
	shared_ptr<vector<MatrixType>> matrix;
	unique_ptr<Threading::Locker> locker;
	void NonLockingSet(uint, uint, MatrixType);
	void NonLockingZero();
	void NonLockingUpper();
	function<MatrixType(uint, uint)> GetGetter() const;
	function<void(uint, uint, MatrixType)> GetSetter() const;

	void inline SSEMultiplyAndAddMM(Mat44 &out, const Mat44 &A, const Mat44 &B);
	void inline AVXMultiplyAndAddMM(Mat88 &result, const Mat88 &MatrixA, const Mat88 &MatrixB);
	void inline SSEMultiplyMV(vector<double> &result, const Mat44 &MatrixA, const vector<double> &VectorX);

private:
	class transposed_iterator : public vector<MatrixType>::iterator
	{
	public:
		typedef transposed_iterator self_type;
		typedef vector<MatrixType> value_type;
		typedef vector<MatrixType>& reference;
		typedef vector<MatrixType>* pointer;
		typedef forward_iterator_tag iterator_category;
		typedef int difference_type;
		transposed_iterator(CMatrix *outer, pointer ptr) : outer_(outer), ptr_(ptr) {}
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

	class const_transposed_iterator : public vector<MatrixType>::const_iterator
	{
	public:
		typedef const_transposed_iterator self_type;
		typedef vector<MatrixType> value_type;
		typedef vector<MatrixType>& reference;
		typedef vector<MatrixType>* pointer;
		typedef int difference_type;
		typedef forward_iterator_tag iterator_category;
		const_transposed_iterator(const CMatrix *outer, pointer ptr) : outer_(outer), ptr_(ptr) {}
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
