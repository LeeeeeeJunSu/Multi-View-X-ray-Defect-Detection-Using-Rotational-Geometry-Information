#pragma once
#include "RigelCore/RgCollection.hpp"

namespace rg
{
	rgPointerDeclaration(LearningDataAdjustment);
	class RIGELLEARNINGCOMMON_API LearningDataAdjustment
	{
	public:
		using DataType = rg::Object;
		using DataTypePtr = std::shared_ptr<DataType>;

	public:
		virtual DataTypePtr transform(DataType* input) const = 0;
		virtual DataTypePtr transform_inverse(DataType* input) const = 0;
	};



	class RIGELLEARNINGCOMMON_API LearningDataAdjustPipeline : public rg::Collection<LearningDataAdjustmentPtr>
	{
	public:
		using DataType = rg::LearningDataAdjustment::DataType;
		using DataTypePtr = rg::LearningDataAdjustment::DataTypePtr;

	public:
		DataTypePtr transform(DataType* input) const;
		DataTypePtr transform_inverse(DataType* input) const;
	};
}
