//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../Interfaces/IMatrix.h"
#include "MatrixPartitionContainer.h"
#include "../mtype.h"
#include <exception>
#include <stdexcept>
#include <stdlib.h>
#include <math.h>
#include <memory>
#include <vector>
#include <functional>

namespace DeepTrainer::DynamicGraph
{
	namespace Utils::Threading { class Locker; }

	using namespace Interfaces;
	using namespace Matrix;
	using namespace Utils::Threading;

	namespace Matrix
	{
		using namespace std;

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

			DEEPTRAINER_API virtual IMatrix& operator=(const IMatrix &);
			DEEPTRAINER_API virtual IMatrix& operator=(const CMatrix &);
			DEEPTRAINER_API virtual IMatrix& operator=(IMatrix &&);
			DEEPTRAINER_API virtual IMatrix& operator=(CMatrix &&);
			DEEPTRAINER_API virtual IMatrix& operator=(MatrixType);

			DEEPTRAINER_API virtual IMatrix& operator+=(MatrixType);
			DEEPTRAINER_API virtual IMatrix& operator-=(MatrixType);
			DEEPTRAINER_API virtual IMatrix& operator*=(MatrixType);
			DEEPTRAINER_API virtual IMatrix& operator/=(MatrixType);

			DEEPTRAINER_API virtual IMatrix& operator+=(const IMatrix &);
			DEEPTRAINER_API virtual IMatrix& operator-=(const IMatrix &);
			DEEPTRAINER_API virtual IMatrix& operator*=(const IMatrix &);
			DEEPTRAINER_API virtual IMatrix& operator/=(const IMatrix &);

			DEEPTRAINER_API virtual CMatrix operator+(const IMatrix &);
			DEEPTRAINER_API virtual CMatrix operator-(const IMatrix &);
			DEEPTRAINER_API virtual CMatrix operator*(IMatrix &);
			DEEPTRAINER_API virtual CMatrix operator/(const IMatrix &);

			DEEPTRAINER_API virtual CMatrix operator+(MatrixType);
			DEEPTRAINER_API virtual CMatrix operator-(MatrixType);
			DEEPTRAINER_API virtual CMatrix operator*(MatrixType);
			DEEPTRAINER_API virtual CMatrix operator/(MatrixType);
			DEEPTRAINER_API virtual CMatrix Pow2();
			DEEPTRAINER_API virtual CMatrix Pow(MatrixType exponent);
			DEEPTRAINER_API virtual MatrixType Sum();
			DEEPTRAINER_API virtual CMatrix operator-();

			DEEPTRAINER_API virtual void Set(uint, uint, MatrixType);
			DEEPTRAINER_API virtual MatrixType const Get(uint, uint) const;
			DEEPTRAINER_API virtual uint const GetUInt(uint, uint) const;
			DEEPTRAINER_API virtual int const GetInt(uint, uint) const;
			DEEPTRAINER_API virtual CMatrix GetRow(uint) const;
			DEEPTRAINER_API virtual CMatrix GetColumn(uint) const;
			DEEPTRAINER_API virtual void SetRow(const IMatrix &, uint);
			DEEPTRAINER_API virtual void SetColumn(const IMatrix &, uint);
			DEEPTRAINER_API virtual CMatrix Minimum(const IMatrix &, const IMatrix &);
			DEEPTRAINER_API virtual CMatrix Maximum(const IMatrix &, const IMatrix &);
			DEEPTRAINER_API virtual CMatrix Minimum(const IMatrix &, MatrixType);
			DEEPTRAINER_API virtual CMatrix Maximum(const IMatrix &, MatrixType);
			DEEPTRAINER_API virtual CMatrix MinimumWhereNotZero(const IMatrix &, MatrixType);
			DEEPTRAINER_API virtual CMatrix MaximumWhereNotZero(const IMatrix &, MatrixType);
			DEEPTRAINER_API virtual void Mask(const IMatrix &);
			DEEPTRAINER_API virtual IMatrix &Transpose();
			DEEPTRAINER_API virtual bool IsTransposed() const;
			DEEPTRAINER_API virtual CMatrix Signum();
			DEEPTRAINER_API virtual void Zero();
			DEEPTRAINER_API virtual void Diag(const IMatrix &);
			DEEPTRAINER_API virtual void Diag(MatrixType);
			DEEPTRAINER_API virtual void ZeroDiag(const IMatrix &);
			DEEPTRAINER_API virtual void ZeroDiag(MatrixType);
			DEEPTRAINER_API virtual void SeparateBySign(IMatrix &, IMatrix &, IMatrix &);
			DEEPTRAINER_API virtual void ConjoinBySign(const IMatrix &, const IMatrix &, const IMatrix &);
			DEEPTRAINER_API virtual void Upper();
			DEEPTRAINER_API virtual MatrixType Det();
			DEEPTRAINER_API virtual MatrixType Average();
			DEEPTRAINER_API virtual void Rand(MatrixType, MatrixType);
			DEEPTRAINER_API virtual void Normalize(MatrixType, MatrixType, MatrixType &, MatrixType &);
			DEEPTRAINER_API virtual void NormalizeRows(MatrixType, MatrixType, IMatrix &);
			DEEPTRAINER_API virtual void DeNormalizeRows(IMatrix &);
			DEEPTRAINER_API virtual uint GetRows() const;
			DEEPTRAINER_API virtual void SetRows(uint rows);
			DEEPTRAINER_API virtual uint GetColumns() const;
			DEEPTRAINER_API virtual void SetColumns(uint columns);
			DEEPTRAINER_API virtual void Write(ofstream &outputStream) const;
			DEEPTRAINER_API virtual void Read(ifstream &inputStream);
			DEEPTRAINER_API virtual void Destroy();
			DEEPTRAINER_API virtual MatrixType &operator[](uint index);
			DEEPTRAINER_API virtual const MatrixType& operator[](uint index) const;

			DEEPTRAINER_API virtual Vector<MatrixType>::iterator Begin();
			DEEPTRAINER_API virtual Vector<MatrixType>::iterator End();
			DEEPTRAINER_API virtual Vector<MatrixType>::iterator OriginalBegin();
			DEEPTRAINER_API virtual Vector<MatrixType>::iterator OriginalEnd();
			DEEPTRAINER_API virtual const Vector<MatrixType>::const_iterator CBegin() const;
			DEEPTRAINER_API virtual const Vector<MatrixType>::const_iterator CEnd() const;
			DEEPTRAINER_API virtual const Vector<MatrixType>::const_iterator OriginalCBegin() const;
			DEEPTRAINER_API virtual const Vector<MatrixType>::const_iterator OriginalCEnd() const;

			virtual weak_ptr<MatrixPartitionContainer> GetPartitionContainer() { return PartitionContainer; }
#ifdef __DEEPTRAINERCUDA__
			Vector<MatrixType>* GetVector() { return &(*matrix); }
			int stride;
#endif

		private:
			mutable bool Transposed = false;
			uint Rows = 0, Columns = 0;
			shared_ptr<Vector<MatrixType>> matrix;
			unique_ptr<Locker> locker;
			void NonLockingSet(uint, uint, MatrixType);
			void NonLockingZero();
			void NonLockingUpper();
			function<MatrixType(uint, uint)> GetGetter() const;
			function<void(uint, uint, MatrixType)> GetSetter() const;
			shared_ptr<MatrixPartitionContainer> PartitionContainer;
		};
	}
}
