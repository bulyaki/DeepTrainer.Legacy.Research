//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <memory>
#include <vector>
#include <fstream>
#include <functional>
#include "mtype.h"
#include "MatrixAllocator.h"

namespace DeepTrainer
{

	using namespace std;

	namespace Threading { class Locker; }

	class CMatrix;
	class MatrixPartitionContainer;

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
		virtual CMatrix operator*(IMatrix &) = 0;
		virtual CMatrix operator/(const IMatrix &) = 0;

		virtual CMatrix operator+(MatrixType) = 0;
		virtual CMatrix operator-(MatrixType) = 0;
		virtual CMatrix operator*(MatrixType) = 0;
		virtual CMatrix operator/(MatrixType) = 0;

		virtual CMatrix Pow2() = 0;
		virtual CMatrix Pow(MatrixType exponent) = 0;
		virtual MatrixType Sum() = 0;
		virtual CMatrix operator-() = 0;

		virtual void Set(uint, uint, MatrixType) = 0;
		virtual MatrixType const Get(uint, uint) const = 0;
		virtual uint const GetUInt(uint, uint) const = 0;
		virtual int const GetInt(uint, uint) const = 0;
		virtual CMatrix GetRow(uint) const = 0;
		virtual CMatrix GetColumn(uint) const = 0;
		virtual void SetRow(const IMatrix &, uint) = 0;
		virtual void SetColumn(const IMatrix &, uint) = 0;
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
		virtual uint GetRows() const = 0;
		virtual void SetRows(uint rows) = 0;
		virtual uint GetColumns() const = 0;
		virtual void SetColumns(uint columns) = 0;
		virtual void Write(ofstream &outputStream) const = 0;
		virtual void Read(ifstream &inputStream) = 0;
		virtual void Destroy() = 0;
		virtual MatrixType &operator[](uint index) = 0;
		virtual const MatrixType &operator[](uint index) const = 0;

		virtual std::vector<MatrixType, MatrixAllocator<MatrixType>>::iterator Begin() = 0;
		virtual std::vector<MatrixType, MatrixAllocator<MatrixType>>::iterator End() = 0;
		virtual std::vector<MatrixType, MatrixAllocator<MatrixType>>::iterator OriginalBegin() = 0;
		virtual std::vector<MatrixType, MatrixAllocator<MatrixType>>::iterator OriginalEnd() = 0;
		virtual const std::vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator CBegin() const = 0;
		virtual const std::vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator CEnd() const = 0;
		virtual const std::vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator OriginalCBegin() const = 0;
		virtual const std::vector<MatrixType, MatrixAllocator<MatrixType>>::const_iterator OriginalCEnd() const = 0;

		virtual weak_ptr<MatrixPartitionContainer> GetPartitionContainer() = 0;
	};
}