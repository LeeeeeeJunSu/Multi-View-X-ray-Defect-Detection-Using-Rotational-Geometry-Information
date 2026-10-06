#pragma once
#include "RigelCore/RgPointSet.h"


namespace rg
{
	template <typename DataType, uint Dim, typename Pred>
	class RIGELIMAGEPROCESSING_API PointSetSortByData
	{
	public:
		static void execute(rg::PointSet<float, Dim>* ps, DataType* data, Pred pred);
		static void execute(rg::PointSet<RgHalf, Dim>* ps, DataType* data, Pred pred);
	};
}


template <typename PixelValueType, typename DataType, uint Dim, typename Pred>
void rgPointSetSortByData(rg::PointSet<PixelValueType, Dim>* ps, DataType* data, Pred pred)
{
	rg::PointSetSortByData<DataType, Dim, Pred>::execute(ps, data, pred);
}


//
//template <typename PixelValueType, typename DataType, uint Dim, typename Pred>
//void rgPointSetSortByData(rg::PointDataSet<DataType, Dim>* pds, Pred pred)
//{
//	rg::PointSetSortByData<DataType, Dim, Pred>::execute(pds, pds->getDataPtr(), pred);
//}