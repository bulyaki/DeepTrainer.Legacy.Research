//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************
#pragma once

class ILayerParameter 
{
public:
	virtual IMatrix &operator()() = 0;

};