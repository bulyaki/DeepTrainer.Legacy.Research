//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "Matrix.h"
#include "NumericCsv.h"

namespace DeepTrainer::StaticGraph
{
    class FileUtility : public IO::NumericCsv<CMatrix> {};
}
