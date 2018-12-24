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
#include "MatrixPartitionContainer.h"
#include "mtype.h"

namespace DeepTrainer
{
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
		NNTRAINERLIB_API virtual ~CMatrix();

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
		virtual NNTRAINERLIB_API CMatrix Pow2();
		virtual NNTRAINERLIB_API CMatrix Pow(MatrixType exponent);
		virtual NNTRAINERLIB_API MatrixType Sum();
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

		virtual NNTRAINERLIB_API vector<MatrixType, MatrixAllocator<MatrixType>>::iterator Begin();
		virtual NNTRAINERLIB_API vector<MatrixType, MatrixAllocator<MatrixType>>::iterator End();
		virtual NNTRAINERLIB_API vector<MatrixType, MatrixAllocator<MatrixType>>::iterator CMatrix::OriginalBegin();
		virtual NNTRAINERLIB_API vector<MatrixType, MatrixAllocator<MatrixType>>::iterator CMatrix::OriginalEnd();
		virtual NNTRAINERLIB_API const vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator CBegin() const;
		virtual NNTRAINERLIB_API const vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator CEnd() const;
		virtual NNTRAINERLIB_API const vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator CMatrix::OriginalCBegin() const;
		virtual NNTRAINERLIB_API const vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator CMatrix::OriginalCEnd() const;

		virtual weak_ptr<MatrixPartitionContainer> GetPartitionContainer() { return PartitionContainer; }
#ifdef __DEEPTRAINERCUDA__
		vector<MatrixType, MatrixAllocator<MatrixType>>* GetVector() { return &(*matrix); }
		int stride;
#endif

	private:
		mutable bool Transposed;
		uint Rows, Columns;
		shared_ptr<vector<MatrixType, MatrixAllocator<MatrixType>>> matrix;
		unique_ptr<Threading::Locker> locker;
		void NonLockingSet(uint, uint, MatrixType);
		void NonLockingZero();
		void NonLockingUpper();
		function<MatrixType(uint, uint)> GetGetter() const;
		function<void(uint, uint, MatrixType)> GetSetter() const;
		shared_ptr<MatrixPartitionContainer> PartitionContainer;

	private:

		class transposed_iterator : public vector<MatrixType, MatrixAllocator<MatrixType>>::iterator
		{
		public:
			typedef transposed_iterator self_type;
			typedef vector<MatrixType, MatrixAllocator<MatrixType>> value_type;
			typedef vector<MatrixType, MatrixAllocator<MatrixType>>& reference;
			typedef vector<MatrixType, MatrixAllocator<MatrixType>>* pointer;
			typedef forward_iterator_tag iterator_category;
			typedef int difference_type;
			transposed_iterator(CMatrix *outer, pointer ptr) : outer_(outer), ptr_(ptr) {}
			bool transposeSwitch = true;
			unsigned int transposeCount = 0;
			void incrementPointer()
			{
				ptr_ += (transposeSwitch ? outer_->Columns : -(signed)((outer_->Rows - 1)*outer_->Columns - 1));
				transposeCount++;
				if (transposeCount == outer_->Columns)
				{
					transposeSwitch = !transposeSwitch;
					transposeCount = 0;
				}
			}
			self_type operator++()
			{
				incrementPointer();
				return *this;
			}
			self_type operator++(int junk)
			{
				incrementPointer();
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

		class const_transposed_iterator : public vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator
		{
		public:
			typedef const_transposed_iterator self_type;
			typedef vector<MatrixType, MatrixAllocator<MatrixType>> value_type;
			typedef vector<MatrixType, MatrixAllocator<MatrixType>>& reference;
			typedef vector<MatrixType, MatrixAllocator<MatrixType>>* pointer;
			typedef int difference_type;
			typedef forward_iterator_tag iterator_category;
			const_transposed_iterator(const CMatrix *outer, pointer ptr) : outer_(outer), ptr_(ptr) {}
			bool transposeSwitch = true;
			unsigned int transposeCount = 0;
			void incrementPointer()
			{
				ptr_ += (transposeSwitch ? outer_->Columns : -(signed)((outer_->Rows - 1)*outer_->Columns - 1));
				transposeCount++;
				if (transposeCount == outer_->Columns)
				{
					transposeSwitch = !transposeSwitch;
					transposeCount = 0;
				}
			}
			self_type operator++()
			{
				incrementPointer();
				return *this;
			}
			self_type operator++(int junk)
			{
				incrementPointer();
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
}
