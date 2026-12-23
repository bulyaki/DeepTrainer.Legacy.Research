//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#include <time.h>
#include <math.h>
#include <vector>
#include <memory>
#include <iterator>
#include <exception>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <numeric>
#include <functional>
#include <random>
#include <future>
// x86 SIMD only on x86
#if defined(_MSC_VER) || defined(__i386__) || defined(__x86_64__)
#include <immintrin.h>
#include <ppl.h>
#endif
#include "Matrix.h"
#include <limits>
#include <cmath>
#include "BlockMatrix.h"
#include "../Utils/Locker.h"

namespace DeepTrainer::DynamicGraph::Matrix
{
	using namespace std;
	using namespace Utils::Threading;

	CMatrix CMatrix::Create(uint rows, uint columns)
	{
		return CMatrix(rows, columns);
	}

	CMatrix CMatrix::Create(uint size)
	{
		return CMatrix(size);
	}

	CMatrix::CMatrix(uint rows, uint columns)
		: Transposed(false)
		, Rows(rows)
		, Columns(columns)
		, matrix(make_shared<Vector<MatrixType>>(Vector<MatrixType>()))
		, locker(make_unique<Locker>())
		, PartitionContainer(make_unique<MatrixPartitionContainer>(
			[this] { return matrix; },
			[this] { return GetColumns(); },
			[this] { return GetRows(); },
			[this] { return Columns; },
			[this] { return Transposed; }))
	{
        if (Columns && Rows > (std::numeric_limits<uint>::max)() / Columns)
            throw length_error("Matrix exceeds the supported index range");
        matrix->resize(static_cast<size_t>(Rows) * Columns);
    }

    CMatrix::CMatrix(uint size) : CMatrix(size, size) {}

    CMatrix::CMatrix(const IMatrix& other) : CMatrix(other.GetRows(), other.GetColumns())
    {
        *this = other;
    }

    CMatrix::CMatrix(const CMatrix& other) : CMatrix(static_cast<const IMatrix&>(other)) {}

    CMatrix::CMatrix(CMatrix&& other) : CMatrix(0, 0)
    {
        Rows = other.Rows;
        Columns = other.Columns;
        Transposed = other.Transposed;
        matrix.swap(other.matrix);
        other.Rows = other.Columns = 0;
        other.Transposed = false;
    }

    CMatrix::CMatrix(IMatrix&& other) : CMatrix(static_cast<const IMatrix&>(other)) {}

	CMatrix::~CMatrix()
	{
		Destroy();
	}

	void CMatrix::Destroy()
	{
		Rows = 0;
		Columns = 0;
		matrix.reset();
	}

    IMatrix& CMatrix::operator=(const IMatrix& other)
    {
        if (this == &other) return *this;
        if (GetRows() != other.GetRows() || GetColumns() != other.GetColumns())
            throw invalid_argument("matrix dimensions mismatch");
        if (IsTransposed() == other.IsTransposed() || Rows == 1 || Columns == 1)
            copy(other.OriginalCBegin(), other.OriginalCEnd(), matrix->begin());
        else
            for (uint row = 0; row < GetRows(); ++row)
                for (uint col = 0; col < GetColumns(); ++col)
                    NonLockingSet(row, col, other.Get(row, col));
        return *this;
    }

    IMatrix& CMatrix::operator=(const CMatrix& other)
    {
        return operator=(static_cast<const IMatrix&>(other));
    }

    IMatrix& CMatrix::operator=(IMatrix&& other)
    {
        return operator=(static_cast<const IMatrix&>(other));
    }

    IMatrix& CMatrix::operator=(CMatrix&& other)
    {
        if (this == &other) return *this;
        if (GetRows() != other.GetRows() || GetColumns() != other.GetColumns())
            throw invalid_argument("matrix dimensions mismatch");
        if (Transposed != other.Transposed) return operator=(static_cast<const IMatrix&>(other));
        matrix.swap(other.matrix);
        return *this;
    }

	IMatrix& CMatrix::operator=(MatrixType scalar)
	{
		Lock lock(*locker);
		fill(Begin(), End(), scalar);
		return *this;
	}

	CMatrix CMatrix::operator-()
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), ret.Begin(), [](MatrixType i) { return -i; });
		return ret;
	}

	CMatrix CMatrix::operator-(MatrixType scalar)
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), ret.Begin(), [scalar](MatrixType i) { return i - scalar; });
		return ret;
	}

	CMatrix CMatrix::Pow2()
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), ret.Begin(), [](MatrixType i) { return i * i; });
		return ret;
	}

	CMatrix CMatrix::Pow(MatrixType exponent)
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), ret.Begin(), [exponent](MatrixType i) { return pow(i, exponent); });
		return ret;
	}

	MatrixType CMatrix::Sum()
	{
		return accumulate(CBegin(), CEnd(), 0.0f);
	}

	CMatrix CMatrix::operator*(IMatrix &RMatrix)
	{
		if (GetColumns() != RMatrix.GetRows())
		{
			throw invalid_argument("matrix dimensions mismatch");
		}

		Lock lock(*locker);

        CMatrix ret(GetRows(), RMatrix.GetColumns());
#ifdef __DEEPTRAINERCUDA__
        PartitionContainer->CUDAMultiply(*this, RMatrix, ret);
#else
		PartitionContainer->MultiplyAndAdd(ret, RMatrix);
#endif
		return ret;
	}

	function<MatrixType(uint, uint)> CMatrix::GetGetter() const
	{
		if (Transposed)
		{
			return [this](uint row, uint column) { return (*matrix)[column * Columns + row]; };
		}
		else
		{
			return [this](uint row, uint column) { return (*matrix)[row * Columns + column]; };
		}
	}

	function<void(uint, uint, MatrixType)> CMatrix::GetSetter() const
	{
		if (Transposed)
		{
			return [this](uint row, uint column, MatrixType value) { (*matrix)[column * Columns + row] = value; };
		}
		else
		{
			return [this](uint row, uint column, MatrixType value) { (*matrix)[row * Columns + column] = value; };
		}
	}

	CMatrix CMatrix::operator*(MatrixType scalar)
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), ret.Begin(), [scalar](MatrixType i) {
			return i * scalar;
		});
		return ret;
	}

	CMatrix CMatrix::operator/(MatrixType scalar)
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), ret.Begin(), [scalar](MatrixType i) { return i / scalar; });
		return ret;
	}

	CMatrix CMatrix::operator/(const IMatrix &RMatrix)
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), RMatrix.CBegin(), ret.Begin(), [](MatrixType i, MatrixType j) { return j / i; });
		return ret;
	}

	CMatrix CMatrix::operator+(const IMatrix &RMatrix)
	{
		if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}

		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), RMatrix.CBegin(), ret.Begin(), [](MatrixType i, MatrixType j) { return i + j; });
		return ret;
	}

	CMatrix CMatrix::operator+(MatrixType scalar)
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), ret.Begin(), [scalar](MatrixType i) { return i + scalar; });
		return ret;
	}

	CMatrix CMatrix::operator-(const IMatrix &RMatrix)
	{
		if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}

		CMatrix ret(GetRows(), GetColumns());
		transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), ret.Begin(), [&](MatrixType i, MatrixType j)
		{
			return j - i;
		});
		return ret;
	}

	IMatrix& CMatrix::operator+=(const IMatrix &RMatrix)
	{
		Lock lock(*locker);
		if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}

		transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), Begin(), [&](MatrixType i, MatrixType j)
		{
			return i + j;
		});
		return *this;
	}

	IMatrix& CMatrix::operator-=(const IMatrix &RMatrix)
	{
		Lock lock(*locker);
		if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}

		transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), Begin(), [&](MatrixType i, MatrixType j) { return j - i; });
		return *this;
	}

	IMatrix& CMatrix::operator*=(const IMatrix &RMatrix)
	{
		Lock lock(*locker);
		if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}

		transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), Begin(), [&](MatrixType i, MatrixType j) { return i * j; });
		return *this;
	}

	IMatrix& CMatrix::operator/=(const IMatrix &RMatrix)
	{
		Lock lock(*locker);
		if ((RMatrix.GetColumns() != GetColumns()) || (RMatrix.GetRows() != GetRows()))
		{
			throw invalid_argument("matrix dimensions mismatch");
		}

		transform(RMatrix.CBegin(), RMatrix.CEnd(), CBegin(), Begin(), [&](MatrixType i, MatrixType j) { return j / i; });
		return *this;
	}

	IMatrix& CMatrix::operator*=(MatrixType scalar)
	{
		Lock lock(*locker);
		transform(CBegin(), CEnd(), Begin(), [scalar](MatrixType i) { return i * scalar; });
		return *this;
	}

	IMatrix& CMatrix::operator+=(MatrixType scalar)
	{
		Lock lock(*locker);
		transform(CBegin(), CEnd(), Begin(), [scalar](MatrixType i) { return i + scalar; });
		return *this;
	}

	IMatrix& CMatrix::operator-=(MatrixType scalar)
	{
		Lock lock(*locker);
		transform(CBegin(), CEnd(), Begin(), [scalar](MatrixType i) { return i - scalar; });
		return *this;
	}

	IMatrix& CMatrix::operator/=(MatrixType scalar)
	{
		Lock lock(*locker);
		transform(CBegin(), CEnd(), Begin(), [scalar](MatrixType i) { return i / scalar; });
		return *this;
	}

	void CMatrix::Set(uint row, uint column, MatrixType value)
	{
		Lock lock(*locker);
		if ((row >= GetRows()) || (column >= GetColumns()))
		{
			throw invalid_argument("index out of range");
		}

		GetSetter()(row, column, value);
	}

	void CMatrix::NonLockingSet(uint row, uint column, MatrixType value)
	{
		if ((row >= GetRows()) || (column >= GetColumns()))
		{
			throw invalid_argument("index out of range");
		}

		if (Transposed)
			(*matrix)[column * Columns + row] = value;
		else
			(*matrix)[row * Columns + column] = value;
	}

	MatrixType const CMatrix::Get(uint row, uint column) const
	{
		if ((row >= GetRows()) || (column >= GetColumns()))
		{
			throw invalid_argument("index out of range");
		}

		return GetGetter()(row, column);
	}

	uint const CMatrix::GetUInt(uint row, uint column) const
	{
		if ((row >= GetRows()) || (column >= GetColumns()))
		{
			throw invalid_argument("index out of range");
		}

		return (uint)Get(row, column);
	}

	int const CMatrix::GetInt(uint row, uint column) const
	{
		if ((row >= GetRows()) || (column >= GetColumns()))
		{
			throw invalid_argument("index out of range");
		}

		return (int)Get(row, column);
	}

	void CMatrix::NonLockingZero()
	{
		fill(Begin(), End(), 0.0f);
	}

	void CMatrix::Zero()
	{
		Lock lock(*locker);
		fill(Begin(), End(), 0.0f);
	}

	void CMatrix::ZeroDiag(const IMatrix &vector)
	{
		Lock lock(*locker);
		if (Rows != Columns)
		{
			throw invalid_argument("dimensions not equal");
		}
		if (vector.GetRows() == 1)
		{
			NonLockingZero();
			for (uint index = 0; index < Columns; index++)
			{
				NonLockingSet(index, index, vector.Get(0, index));
			}
		}
		else if (vector.GetColumns() == 1)
		{
			NonLockingZero();
			for (uint index = 0; index < Rows; index++)
			{
				NonLockingSet(index, index, vector.Get(index, 0));
			}
		}
	}

	void CMatrix::ZeroDiag(MatrixType scalar)
	{
		Lock lock(*locker);
		if (Rows != Columns)
		{
			throw invalid_argument("dimensions not equal");
		}
		NonLockingZero();
		for (uint index = 0; index < GetColumns(); index++)
		{
			NonLockingSet(index, index, scalar);
		}
	}

	void CMatrix::Diag(const IMatrix &vector)
	{
		Lock lock(*locker);
		if (Rows != Columns)
		{
			throw invalid_argument("dimensions not equal");
		}
		if (vector.GetRows() == 1)
		{
			for (uint index = 0; index < Columns; index++)
			{
				NonLockingSet(index, index, vector.Get(0, index));
			}
		}
		else if (vector.GetColumns() == 1)
		{
			for (uint index = 0; index < Rows; index++)
			{
				NonLockingSet(index, index, vector.Get(index, 0));
			}
		};
	}

	void CMatrix::Diag(MatrixType scalar)
	{
		Lock lock(*locker);
		if (Rows != Columns)
		{
			throw invalid_argument("dimensions not equal");
		}
		for (uint index = 0; index < Rows; index++)
		{
			NonLockingSet(index, index, scalar);
		}
	}

	CMatrix CMatrix::GetRow(uint r) const
	{
		CMatrix ret(1, GetColumns());
		for (uint column = 0; column < GetColumns(); column++)
			ret.NonLockingSet(0, column, Get(r, column));
		return ret;
	}

	CMatrix CMatrix::GetColumn(uint c) const
	{
		CMatrix ret(GetRows(), 1);
		for (uint row = 0; row < GetRows(); row++)
			ret.NonLockingSet(row, 0, Get(row, c));
		return ret;
	}

	void CMatrix::SetRow(const IMatrix &RowVector, uint RowIndex)
	{
		Lock lock(*locker);
		for (uint column = 0; column < RowVector.GetColumns(); column++)
		{
			NonLockingSet(RowIndex, column, RowVector.Get(0, column));
		}
	}

	void CMatrix::SetColumn(const IMatrix &ColumnVector, uint ColumnIndex)
	{
		Lock lock(*locker);
		for (uint row = 0; row < ColumnVector.GetRows(); row++)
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

		transform(Matrix2.CBegin(), Matrix2.CEnd(), CBegin(), Begin(), [](MatrixType i, MatrixType j) { return (i < 0.0f) ? 0.0f : j; });
	}

	CMatrix CMatrix::Minimum(const IMatrix &Matrix1, const IMatrix &Matrix2)
	{
		if ((Matrix1.GetRows() != Matrix2.GetRows()) || (Matrix1.GetColumns() != Matrix2.GetColumns()))
		{
			throw invalid_argument("dimensions not equal");
		}

		CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
		transform(Matrix1.CBegin(), Matrix1.CEnd(), Matrix2.CBegin(), ret.Begin(), [&](MatrixType i, MatrixType j) { return (i < j) ? i : j; });
		return ret;
	}

	CMatrix CMatrix::Maximum(const IMatrix &Matrix1, const IMatrix &Matrix2)
	{
		if ((Matrix1.GetRows() != Matrix2.GetRows()) || (Matrix1.GetColumns() != Matrix2.GetColumns()))
		{
			throw invalid_argument("dimensions not equal");
		}

		CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
		transform(Matrix1.CBegin(), Matrix1.CEnd(), Matrix2.CBegin(), ret.Begin(), [&](MatrixType i, MatrixType j) { return (i > j) ? i : j; });
		return ret;
	}

	CMatrix CMatrix::Minimum(const IMatrix &Matrix1, MatrixType Value2)
	{
		CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
		transform(Matrix1.CBegin(), Matrix1.CEnd(), ret.Begin(), [Value2](MatrixType i) { return (i < Value2) ? i : Value2; });
		return ret;
	}

	CMatrix CMatrix::Maximum(const IMatrix &Matrix1, MatrixType Value2)
	{
		CMatrix ret(Matrix1.GetRows(), Matrix1.GetColumns());
		transform(Matrix1.CBegin(), Matrix1.CEnd(), ret.Begin(), [Value2](MatrixType i) { return (i > Value2) ? i : Value2; });
		return ret;
	}

	CMatrix CMatrix::MinimumWhereNotZero(const IMatrix &Matrix1, MatrixType Value2)
	{
		CMatrix ret(Matrix1);
		transform(Matrix1.CBegin(), Matrix1.CEnd(), ret.Begin(), [Value2](MatrixType i) { return (i != 0.0) ? ((Value2 < i) ? Value2 : i) : i; });
		return ret;
	}

	CMatrix CMatrix::MaximumWhereNotZero(const IMatrix &Matrix1, MatrixType Value2)
	{
		CMatrix ret(Matrix1);
		transform(Matrix1.CBegin(), Matrix1.CEnd(), ret.Begin(), [Value2](MatrixType i) { return (i != 0.0) ? ((Value2 > i) ? Value2 : i) : i; });
		return ret;
	}

	IMatrix& CMatrix::Transpose()
	{
		Transposed = !Transposed;
		PartitionContainer->Invalidate();
		return *this;
	}

	bool CMatrix::IsTransposed() const
	{
		return Transposed;
	}

	CMatrix CMatrix::Signum()
	{
		CMatrix ret(GetRows(), GetColumns());
		transform(CBegin(), CEnd(), ret.Begin(), [](MatrixType i)
		{
			return ((i > 0.0f) ? 1.0f : ((i < 0.0f) ? -1.0f : 0.0f)); }
		);
		return ret;
	}

	void CMatrix::SeparateBySign(IMatrix &MNegative, IMatrix &MZero, IMatrix &MPositive)
	{
		MatrixType Value;
		MNegative.Zero();
		MZero.Zero();
		MPositive.Zero();

		for (uint index = 0; index < (Rows*Columns); index++)
		{
			Value = (*matrix)[index];
			if (Value == 0.0) MZero[index] = 1.0;
			else
			{
				if (signbit(Value))
					MNegative[index] = 1.0;
				else
					MPositive[index] = 1.0;
			}
		}
	}

	void CMatrix::ConjoinBySign(const IMatrix &MNegative, const IMatrix &MZero, const IMatrix &MPositive)
	{
		Lock lock(*locker);
		for (uint index = 0; index < (Rows*Columns); index++)
		{
			if (MPositive[index] != 0.0) (*matrix)[index] = MPositive[index];
			if (MZero[index] != 0.0) (*matrix)[index] = MZero[index];
			if (MNegative[index] != 0.0) (*matrix)[index] = MNegative[index];
		}
	}

	void CMatrix::NonLockingUpper()
	{
		if (Rows != Columns)
		{
			throw invalid_argument("dimensions not equal");
		}

		for (uint k = 0; k < (GetRows() - 1); k++)
		{
			for (uint i = k + 1; i < GetRows(); i++)
			{
				MatrixType g = Get(i, k) / Get(k, k);
				for (uint j = k + 1; j < GetRows(); j++)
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

		for (uint k = 0; k < (GetRows() - 1); k++)
		{
			for (uint i = k + 1; i < GetRows(); i++)
			{
				MatrixType g = Get(i, k) / Get(k, k);
				for (uint j = k + 1; j < GetRows(); j++)
					NonLockingSet(i, j, (Get(i, j) - g * Get(k, j)));
			}
		}
	}

	MatrixType CMatrix::Det()
	{
		Lock lock(*locker);
		MatrixType det = 0.0;
		if (Rows != Columns)
		{
			throw invalid_argument("dimensions not equal");
		}

		CMatrix &upper = *this;
		upper.NonLockingUpper();

		det = upper.Get(0, 0);
		for (uint i = 1; i < GetRows(); i++)
		{
			det *= upper.Get(i, i);
		}
		return det;
	}

	MatrixType CMatrix::Average()
	{
		Lock lock(*locker);
		MatrixType sum = accumulate(CBegin(), CEnd(), 0.0f, [&](MatrixType i, MatrixType j) {
			return i + (MatrixType)fabsl(j);
		});
		return sum / (MatrixType)(Rows*Columns);
	}

	void CMatrix::Rand(MatrixType min, MatrixType max)
	{
		Lock lock(*locker);
		random_device rnd_device;
		mt19937_64 mersenne_engine(rnd_device());
		uniform_real_distribution<MatrixType> dist(min, max);
		auto rand = std::bind(dist, mersenne_engine);

		generate(Begin(), End(), rand);
	}

	void CMatrix::Normalize(MatrixType min, MatrixType max, MatrixType &MMin, MatrixType &MMax)
	{
		Lock lock(*locker);
		MatrixType Multiplier;
		MMin = (*matrix)[0];
		MMax = (*matrix)[0];
		for (auto i : (*matrix))
		{
			if (i <= MMin) MMin = i;
			if (i >= MMax) MMax = i;
		}
		Multiplier = (MMax - MMin) / (max - min);
		if ((Multiplier) == 0) Multiplier = 0.000000000001f;
		transform(CBegin(), CEnd(), Begin(), [MMin, min, Multiplier](MatrixType i) { return ((i - MMin) / Multiplier) + min; });
	}

	void CMatrix::NormalizeRows(MatrixType min, MatrixType max, IMatrix& bounds)
	{
		Lock guard(*locker);
		if (GetColumns() == 0 || bounds.GetRows() != GetRows() || bounds.GetColumns() != 2 ||
			&bounds == this || !std::isfinite(min) || !std::isfinite(max) || min >= max)
			throw invalid_argument("Invalid row normalization range or bounds");

		for (uint row = 0; row < GetRows(); ++row)
		{
			MatrixType low = Get(row, 0), high = low;
			for (uint column = 0; column < GetColumns(); ++column)
			{
				const auto value = Get(row, column);
				if (!std::isfinite(value)) throw invalid_argument("Input must be finite");
				low = (std::min)(low, value);
				high = (std::max)(high, value);
			}
			bounds.Set(row, 0, low);
			bounds.Set(row, 1, high);
			const double range = static_cast<double>(high) - low;
			for (uint column = 0; column < GetColumns(); ++column)
			{
				const double fraction = range == 0 ? 0 : (static_cast<double>(Get(row, column)) - low) / range;
				NonLockingSet(row, column, static_cast<MatrixType>(min + fraction * (static_cast<double>(max) - min)));
			}
		}
	}

	void CMatrix::DeNormalizeRows(IMatrix& bounds)
	{
		Lock guard(*locker);
		if (GetColumns() == 0 || bounds.GetRows() != GetRows() || bounds.GetColumns() != 2 || &bounds == this)
			throw invalid_argument("Invalid row normalization bounds");
		for (uint row = 0; row < GetRows(); ++row)
		{
			double low = Get(row, 0), high = low;
			for (uint column = 1; column < GetColumns(); ++column)
			{
				const double value = Get(row, column);
				low = (std::min)(low, value);
				high = (std::max)(high, value);
			}
			const double original = bounds.Get(row, 0);
			const double scale = low == high ? 0 : (bounds.Get(row, 1) - original) / (high - low);
			for (uint column = 0; column < GetColumns(); ++column)
				NonLockingSet(row, column, static_cast<MatrixType>(original + (Get(row, column) - low) * scale));
		}
	}

	uint CMatrix::GetRows() const
	{
		return Transposed ? Columns : Rows;
	}

	void CMatrix::SetRows(uint rows)
	{
		Rows = rows;
	}

	uint CMatrix::GetColumns() const
	{
		return Transposed ? Rows : Columns;
	}

	void CMatrix::SetColumns(uint columns)
	{
		Columns = columns;
	}

	MatrixType& CMatrix::operator[](uint index)
	{
		return (*matrix)[index];
	}

	const MatrixType& CMatrix::operator[](uint index) const
	{
		return (*matrix)[index];
	}

    void CMatrix::Write(ofstream& outputStream) const
    {
        const uint dimensions[] = {GetRows(), GetColumns()};
        outputStream.write(reinterpret_cast<const char*>(dimensions), sizeof(dimensions));
        if (Transposed) {
            CMatrix logical(*this);
            outputStream.write(reinterpret_cast<const char*>(logical.matrix->data()), matrix->size() * sizeof(MatrixType));
        } else {
            outputStream.write(reinterpret_cast<const char*>(matrix->data()), matrix->size() * sizeof(MatrixType));
        }
        if (!outputStream) throw runtime_error("Cannot write matrix");
    }

    void CMatrix::Read(ifstream& inputStream)
    {
        uint dimensions[2] = {};
        if (!inputStream.read(reinterpret_cast<char*>(dimensions), sizeof(dimensions)))
            throw runtime_error("Missing matrix dimensions");
        const auto count = static_cast<unsigned long long>(dimensions[0]) * dimensions[1];
        if (count > (std::numeric_limits<uint>::max)())
            throw length_error("Invalid matrix size");
        const auto position = inputStream.tellg();
        inputStream.seekg(0, ios::end);
        const auto remaining = inputStream.tellg() - position;
        inputStream.seekg(position);
        if (remaining < 0 || count > static_cast<unsigned long long>(remaining) / sizeof(MatrixType))
            throw runtime_error("Incomplete matrix data");
        auto values = make_shared<Vector<MatrixType>>(static_cast<size_t>(count));
        if (!inputStream.read(reinterpret_cast<char*>(values->data()), count * sizeof(MatrixType)))
            throw runtime_error("Cannot read matrix");
        Rows = dimensions[0];
        Columns = dimensions[1];
        Transposed = false;
        matrix.swap(values);
    }

    // Contiguous iterators visit storage order. Get(row, column) honors the transpose view.
    Vector<MatrixType>::iterator CMatrix::Begin()
    {
        return matrix->begin();
    }

	Vector<MatrixType>::iterator CMatrix::End()
	{
		return end(*matrix);
	}

	Vector<MatrixType>::iterator CMatrix::OriginalBegin()
	{
		return begin(*matrix);
	}

	Vector<MatrixType>::iterator CMatrix::OriginalEnd()
	{
		return end(*matrix);
	}

	const Vector<MatrixType>::const_iterator CMatrix::CBegin() const
	{
		return matrix->cbegin();
	}

	const Vector<MatrixType>::const_iterator CMatrix::CEnd() const
	{
		return cend(*matrix);
	}

	const Vector<MatrixType>::const_iterator CMatrix::OriginalCBegin() const
	{
		return cbegin(*matrix);
	}

	const Vector<MatrixType>::const_iterator CMatrix::OriginalCEnd() const
	{
		return cend(*matrix);
	}
}