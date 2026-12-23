//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#ifndef DEEPTRAINER_API
#if defined(_WIN32) || defined(_MSC_VER)
#ifdef NNTRAINERLIB_EXPORTS
#define DEEPTRAINER_API __declspec(dllexport)
#else
#define DEEPTRAINER_API __declspec(dllimport)
#endif
#else
#define DEEPTRAINER_API __attribute__((visibility("default")))
#endif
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
	namespace StaticGraph
	{
		using namespace std;

		namespace Utils::Threading { class Locker; }

		//---------------------------------------------------------------------------

		class CMatrix : public IMatrix
		{
		public:
			static DEEPTRAINER_API CMatrix Create(uint size);
			static DEEPTRAINER_API CMatrix Create(uint rows, uint columns);

			DEEPTRAINER_API CMatrix(uint rows, uint columns);
			DEEPTRAINER_API CMatrix(uint size);
			DEEPTRAINER_API CMatrix(const IMatrix & other);
			DEEPTRAINER_API CMatrix(const CMatrix & other);
			DEEPTRAINER_API CMatrix(CMatrix && other);
			DEEPTRAINER_API CMatrix(IMatrix && other);
			DEEPTRAINER_API virtual ~CMatrix();

			virtual DEEPTRAINER_API IMatrix& operator=(const IMatrix &);
			virtual DEEPTRAINER_API IMatrix& operator=(const CMatrix &);
			virtual DEEPTRAINER_API IMatrix& operator=(IMatrix &&);
			virtual DEEPTRAINER_API IMatrix& operator=(CMatrix &&);
			virtual DEEPTRAINER_API IMatrix& operator=(MatrixType);

			virtual DEEPTRAINER_API IMatrix& operator+=(MatrixType);
			virtual DEEPTRAINER_API IMatrix& operator-=(MatrixType);
			virtual DEEPTRAINER_API IMatrix& operator*=(MatrixType);
			virtual DEEPTRAINER_API IMatrix& operator/=(MatrixType);

			virtual DEEPTRAINER_API IMatrix& operator+=(const IMatrix &);
			virtual DEEPTRAINER_API IMatrix& operator-=(const IMatrix &);
			virtual DEEPTRAINER_API IMatrix& operator*=(const IMatrix &);
			virtual DEEPTRAINER_API IMatrix& operator/=(const IMatrix &);

			virtual DEEPTRAINER_API CMatrix operator+(const IMatrix &);
			virtual DEEPTRAINER_API CMatrix operator-(const IMatrix &);
			virtual DEEPTRAINER_API CMatrix operator*(IMatrix &);
			virtual DEEPTRAINER_API CMatrix operator/(const IMatrix &);

			virtual DEEPTRAINER_API CMatrix operator+(MatrixType);
			virtual DEEPTRAINER_API CMatrix operator-(MatrixType);
			virtual DEEPTRAINER_API CMatrix operator*(MatrixType);
			virtual DEEPTRAINER_API CMatrix operator/(MatrixType);
			virtual DEEPTRAINER_API CMatrix Pow2();
			virtual DEEPTRAINER_API CMatrix Pow(MatrixType exponent);
			virtual DEEPTRAINER_API MatrixType Sum();
			virtual DEEPTRAINER_API CMatrix operator-();

			virtual DEEPTRAINER_API void Set(uint, uint, MatrixType);
			virtual DEEPTRAINER_API MatrixType const Get(uint, uint) const;
			virtual DEEPTRAINER_API uint const GetUInt(uint, uint) const;
			virtual DEEPTRAINER_API int const GetInt(uint, uint) const;
			virtual DEEPTRAINER_API CMatrix GetRow(uint) const;
			virtual DEEPTRAINER_API CMatrix GetColumn(uint) const;
			virtual DEEPTRAINER_API void SetRow(const IMatrix &, uint);
			virtual DEEPTRAINER_API void SetColumn(const IMatrix &, uint);
			virtual DEEPTRAINER_API CMatrix Minimum(const IMatrix &, const IMatrix &);
			virtual DEEPTRAINER_API CMatrix Maximum(const IMatrix &, const IMatrix &);
			virtual DEEPTRAINER_API CMatrix Minimum(const IMatrix &, MatrixType);
			virtual DEEPTRAINER_API CMatrix Maximum(const IMatrix &, MatrixType);
			virtual DEEPTRAINER_API CMatrix MinimumWhereNotZero(const IMatrix &, MatrixType);
			virtual DEEPTRAINER_API CMatrix MaximumWhereNotZero(const IMatrix &, MatrixType);
			virtual DEEPTRAINER_API void Mask(const IMatrix &);
			virtual DEEPTRAINER_API IMatrix &Transpose();
			virtual DEEPTRAINER_API bool IsTransposed() const;
			virtual DEEPTRAINER_API CMatrix Signum();
			virtual DEEPTRAINER_API void Zero();
			virtual DEEPTRAINER_API void Diag(const IMatrix &);
			virtual DEEPTRAINER_API void Diag(MatrixType);
			virtual DEEPTRAINER_API void ZeroDiag(const IMatrix &);
			virtual DEEPTRAINER_API void ZeroDiag(MatrixType);
			virtual DEEPTRAINER_API void SeparateBySign(IMatrix &, IMatrix &, IMatrix &);
			virtual DEEPTRAINER_API void ConjoinBySign(const IMatrix &, const IMatrix &, const IMatrix &);
			virtual DEEPTRAINER_API void Upper();
			virtual DEEPTRAINER_API MatrixType Det();
			virtual DEEPTRAINER_API MatrixType Average();
			virtual DEEPTRAINER_API void Rand(MatrixType, MatrixType);
			virtual DEEPTRAINER_API void Normalize(MatrixType, MatrixType, MatrixType &, MatrixType &);
			virtual DEEPTRAINER_API void NormalizeRows(MatrixType, MatrixType, IMatrix &);
			virtual DEEPTRAINER_API void DeNormalizeRows(IMatrix &);
			virtual DEEPTRAINER_API uint GetRows() const;
			virtual DEEPTRAINER_API void SetRows(uint rows);
			virtual DEEPTRAINER_API uint GetColumns() const;
			virtual DEEPTRAINER_API void SetColumns(uint columns);
			virtual DEEPTRAINER_API void Write(ofstream &outputStream) const;
			virtual DEEPTRAINER_API void Read(ifstream &inputStream);
			virtual DEEPTRAINER_API void Destroy();
			virtual DEEPTRAINER_API MatrixType &operator[](uint index);
			virtual DEEPTRAINER_API const MatrixType& operator[](uint index) const;

			virtual DEEPTRAINER_API Vector<MatrixType>::iterator Begin();
			virtual DEEPTRAINER_API Vector<MatrixType>::iterator End();
			virtual DEEPTRAINER_API Vector<MatrixType>::iterator OriginalBegin();
			virtual DEEPTRAINER_API Vector<MatrixType>::iterator OriginalEnd();
			virtual DEEPTRAINER_API const Vector<MatrixType>::const_iterator CBegin() const;
			virtual DEEPTRAINER_API const Vector<MatrixType>::const_iterator CEnd() const;
			virtual DEEPTRAINER_API const Vector<MatrixType>::const_iterator OriginalCBegin() const;
			virtual DEEPTRAINER_API const Vector<MatrixType>::const_iterator OriginalCEnd() const;

			virtual weak_ptr<MatrixPartitionContainer> GetPartitionContainer() { return PartitionContainer; }
#ifdef __DEEPTRAINERCUDA__
			Vector<MatrixType>* GetVector() { return &(*matrix); }
			int stride;
#endif

		private:
			mutable bool Transposed;
			uint Rows, Columns;
			shared_ptr<Vector<MatrixType>> matrix;
			unique_ptr<Threading::Locker> locker;
			void NonLockingSet(uint, uint, MatrixType);
			void NonLockingZero();
			void NonLockingUpper();
			function<MatrixType(uint, uint)> GetGetter() const;
			function<void(uint, uint, MatrixType)> GetSetter() const;
			shared_ptr<MatrixPartitionContainer> PartitionContainer;

		private:

			class transposed_iterator : public Vector<MatrixType>::iterator
			{
			public:
				typedef transposed_iterator self_type;
				typedef Vector<MatrixType> value_type;
				typedef Vector<MatrixType>& reference;
				typedef Vector<MatrixType>* pointer;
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

			class const_transposed_iterator : public Vector<MatrixType>::const_iterator
			{
			public:
				typedef const_transposed_iterator self_type;
				typedef Vector<MatrixType> value_type;
				typedef Vector<MatrixType>& reference;
				typedef Vector<MatrixType>* pointer;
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
}