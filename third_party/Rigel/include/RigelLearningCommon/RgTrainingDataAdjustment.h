#pragma once
#include "RgLearningDataAdjustment.h"

namespace rg
{
	rgPointerDeclaration(TrainingDataAdjustment);
	class RIGELLEARNINGCOMMON_API TrainingDataAdjustment
	{
	public:
		using Self = TrainingDataAdjustment;
		using Pointer = std::shared_ptr<Self>;
		using DataType = rg::Object;
		using DataTypePtr = std::shared_ptr<DataType>;

	public:
		explicit TrainingDataAdjustment(rg::LearningDataAdjustmentPtr input_data_adj, rg::LearningDataAdjustmentPtr label_data_adj);

		__declspec(property(get = getInputDataAdjustment)) rg::LearningDataAdjustmentConstPtr InputDataAdjustment;
		rg::LearningDataAdjustmentConstPtr getInputDataAdjustment() const;

		__declspec(property(get = getLabelDataAdjustment)) rg::LearningDataAdjustmentConstPtr LabelDataAdjustment;
		rg::LearningDataAdjustmentConstPtr getLabelDataAdjustment() const;

		std::tuple<DataTypePtr, DataTypePtr> transform(DataType* input_in, DataType* label_in) const;
		std::tuple<DataTypePtr, DataTypePtr> transform_inverse(DataType* input_in, DataType* label_in) const;

	protected:
		rg::LearningDataAdjustmentPtr m_input_data_adjust = nullptr;
		rg::LearningDataAdjustmentPtr m_label_data_adjust = nullptr;
	};



	class RIGELLEARNINGCOMMON_API TrainingDataAdjustPipeline : public rg::Collection<rg::TrainingDataAdjustmentPtr>
	{
	public:
		using DataType = rg::TrainingDataAdjustment::DataType;
		using DataTypePtr = rg::TrainingDataAdjustment::DataTypePtr;

	public:
		std::tuple<DataTypePtr, DataTypePtr> transform(DataType* input_in, DataType* label_in) const;
		std::tuple<DataTypePtr, DataTypePtr> transform_inverse(DataType* input_in, DataType* label_in) const;
	};
}
