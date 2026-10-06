#pragma once
#include "RigelLearningCommon/RgTensor.h"

namespace rg
{
	class RIGELLEARNINGCOMMON_API TensorUtil
	{
	public:
		static uint getTensorDataElementSize(rg::TensorDataType type);
		
		static rg::TensorDataType getTensorDataType(rg::ImageFormat fmt);
		
		static rg::TensorDataType getTensorArrayDataType(const rg::Tensor::Collection& tensors);
		
		static rg::TensorShapeType getTensorArraySahpe(const rg::Tensor::Collection& tensors);
		
		static RgMemType getTensorArrayMemType(const rg::Tensor::Collection& tensors);
		
		static uint getTensorArrayDeviceID(const rg::Tensor::Collection& tensors);
		
		static rg::String getShapeString(const rg::TensorShapeType& shape);
	};
}
