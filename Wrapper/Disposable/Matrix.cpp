//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Matrix.h"

namespace DeepTrainer
{
	namespace StaticGraph
	{
		namespace Disposable
		{
			Matrix::Matrix(unsigned int rows, unsigned int columns)
				: DisposableWrapper(new CMatrix(rows, columns))
			{
			}

			Matrix::Matrix(unsigned int size)
				: DisposableWrapper(new CMatrix(size))
			{
			}

			Matrix::Matrix(const CMatrix &other)
				: DisposableWrapper(new CMatrix(other))
			{
			}

			Matrix::Matrix(Matrix^ other)
				: DisposableWrapper(new CMatrix(*(*other).GetInstance()))
			{
			}

			Matrix::Matrix(const IMatrix &other)
				: DisposableWrapper(new CMatrix(other))
			{
			}

			void Matrix::default::set(System::UInt64 index, double value)
			{
				(*GetInstance())[System::Convert::ToUInt32(index)] = static_cast<float>(value);
			}

			double Matrix::default::get(System::UInt64 index)
			{
				return (*GetInstance())[System::Convert::ToUInt32(index)];
			}

			void Matrix::default::set(System::UInt64 row, System::UInt64 column, double value)
			{
				GetInstance()->Set(System::Convert::ToUInt32(row), System::Convert::ToUInt32(column), static_cast<float>(value));
			}

			double Matrix::default::get(System::UInt64 row, System::UInt64 column)
			{
				return GetInstance()->Get(System::Convert::ToUInt32(row), System::Convert::ToUInt32(column));
			}

			double Matrix::Columns::get()
			{
				return GetInstance()->GetColumns();
			};

			double Matrix::Rows::get()
			{
				return GetInstance()->GetRows();
			};

			Matrix ^Matrix::Row::get(unsigned int row)
			{
				return gcnew Matrix(GetInstance()->GetRow(row));
			}

			Matrix ^Matrix::Column::get(unsigned int column)
			{
				return gcnew Matrix(GetInstance()->GetColumn(column));
			}

			void Matrix::Row::set(unsigned int row, Matrix ^matrix)
			{
				GetInstance()->SetRow(*matrix->GetNative(), row);
			}

			void Matrix::Column::set(unsigned int column, Matrix ^matrix)
			{
				GetInstance()->SetColumn(*matrix->GetNative(), column);
			}

			shared_ptr<IMatrix> Matrix::GetNative()
			{
				return make_shared<CMatrix>(*GetInstance());
			}

			void Matrix::Normalize(MatrixType min, MatrixType max, [System::Runtime::InteropServices::Out] MatrixType% MMin, [System::Runtime::InteropServices::Out] MatrixType% MMax)
			{
				MatrixType mMin = 0.0;
				MatrixType mMax = 0.0;
				GetInstance()->Normalize(min, max, mMin, mMax);
				MMin = mMin;
				MMax = mMax;
			}
		}
	}
}
