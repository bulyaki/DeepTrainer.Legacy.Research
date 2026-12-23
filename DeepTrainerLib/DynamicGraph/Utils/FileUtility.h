//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#include "../Matrix/Matrix.h"
#include "../../StaticGraph/NumericCsv.h"

namespace DeepTrainer::DynamicGraph::Utils
{
    class FileUtility : public IO::NumericCsv<DeepTrainer::DynamicGraph::Matrix::CMatrix> {};
}
