#pragma once
#include "RgLearningDef.h"
#include "RgDataAugmentationSpec.h"
#include "RgLossWeightMapSource.h"
#include "RigelCore/RgCollection.hpp"

namespace rg
{
	rgPointerDeclaration(TrainingItem);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup	LearningClass
	/// @class      TrainingItem
	///
	/// @brief      Represents a single training data item.
	///
	/// @details    This class encapsulates information about an individual training item, 
	///             including its input image path. It provides functionality to manage 
	///             and retrieve this data for training purposes.

	class RIGELLEARNINGCOMMON_API TrainingItem : public rg::Object
	{
	public:
		using Self = TrainingItem;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using Collection = rg::Collection<Pointer>;
		rgClassNameMacro(TrainingItem);

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief      Destructor for the TrainingItem class.
		virtual ~TrainingItem() {}

	public:
		__declspec(property(get = getItemIndex, put = setItemIndex)) uint ItemIndex;
		__declspec(property(get = getSourceItemIndex, put = setSourceItemIndex)) uint SourceItemIndex;
		__declspec(property(get = getInputImagePath, put = setInputImagePath)) const String& InputImagePath;
		__declspec(property(get = getDataAugmentationSpec, put = setDataAugmentationSpec)) const DataAugmentationSpec& AugmentationSpec;

		// 학습 샘플 자체의 고유 index이다.
		// 같은 원본 이미지에서 생성된 augmentation item도 서로 다른 ItemIndex를 가져야 한다.
		uint getItemIndex() const { return static_cast<uint>(m_item_index); }
		void setItemIndex(uint idx)
		{
			m_item_index = static_cast<size_t>(idx);
			if (!m_source_item_index_assigned)
				m_source_item_index = idx;
		}

		// 원본 데이터 index이다.
		// registration transform, 원본 object region 등 원본 데이터 기준 lookup에 사용한다.
		uint getSourceItemIndex() const { return m_source_item_index; }
		void setSourceItemIndex(uint idx)
		{
			m_source_item_index = idx;
			m_source_item_index_assigned = true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the input image file path. 
		/// @return     The current input image file path.
		const rg::String& getInputImagePath() const { return m_input_img_path; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the input image file path.
		/// @param      val   The input image file path to set.
		void setInputImagePath(const rg::String& val) { m_input_img_path = val; }

		// TrainingCore가 이미 샘플링한 augmentation 값이다.
		// RigelLearning은 range/개수/random 정책을 결정하지 않고 전달된 값을 실행만 한다.
		const DataAugmentationSpec& getDataAugmentationSpec() const { return m_augmentation_spec; }
		void setDataAugmentationSpec(const DataAugmentationSpec& val) { m_augmentation_spec = val; }

	protected:
		TrainingItem() {}
		TrainingItem(uint index, const rg::String& img_path)
			: m_item_index(index), m_source_item_index(index), m_input_img_path(img_path) { }

	private:
		uint m_item_index = 0;
		uint m_source_item_index = 0;
		bool m_source_item_index_assigned = false;
		rg::String m_input_img_path;
		DataAugmentationSpec m_augmentation_spec;
	};



	rgPointerDeclaration(ImageLabelTrainingItem);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup	LearningClass
	/// @class      ImageLabelTrainingItem
	///
	/// @brief      Represents a training data item with an input image and a corresponding label image.
	///
	/// @details    This class extends the TrainingItem class by adding a label image path, allowing
	///             for paired training data where both an input and its associated label image are required.

	class RIGELLEARNINGCOMMON_API ImageLabelTrainingItem : public TrainingItem
	{
	public:
		using Self = ImageLabelTrainingItem;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = TrainingItem;
		rgClassNameMacro(ImageLabelTrainingItem);
		rgNewVariadicMacro(Self);

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief      Default constructor for the ImageLabelTrainingItem class
		ImageLabelTrainingItem() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Constructor that initializes the ImageLabelTrainingItem with an input image path 
		///             and a label image path.
		/// @param      index           The index of the training item.
		/// @param      input_img_path  The file path to the input image.
		/// @param      label_img_path  The file path to the label image.
		ImageLabelTrainingItem(uint index, const rg::String& input_img_path, const rg::String& label_img_path)
			: TrainingItem(index, input_img_path), m_label_img_path(label_img_path) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Destructor for the ImageLabelTrainingItem class.
		virtual ~ImageLabelTrainingItem() {}

	public:
		__declspec(property(get = getLabelImagePath, put = setLabelImagePath)) const String& LabelImagePath;
		__declspec(property(get = hasLossWeightMapSource)) bool HasLossWeightMapSource;
		__declspec(property(get = getLossWeightMapSource, put = setLossWeightMapSource)) LossWeightMapSourcePtr LossWeightMapSource;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the label image file path.
		/// @return     The current label image file path.
		const rg::String& getLabelImagePath() const { return m_label_img_path; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the label image file path.
		/// @param      val   The label image file path to set.
		void setLabelImagePath(const rg::String& val) { m_label_img_path = val; }

		bool hasLossWeightMapSource() const { return m_loss_weight_map_source != nullptr; }
		LossWeightMapSourcePtr getLossWeightMapSource() const { return m_loss_weight_map_source; }
		void setLossWeightMapSource(LossWeightMapSourcePtr source) { m_loss_weight_map_source = source; }

	private:
		rg::String m_label_img_path;
		LossWeightMapSourcePtr m_loss_weight_map_source;
	};



	rgPointerDeclaration(IndexLabelTrainingItem);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup	LearningClass
	/// @class      IndexLabelTrainingItem
	///
	/// @brief      Represents a training data item with an input image and a corresponding label index.
	///
	/// @details    This class extends the TrainingItem class by adding a label index, which is 
	///             useful for scenarios where labels are represented as integer indices rather 
	///             than images, such as classification tasks.

	class RIGELLEARNINGCOMMON_API IndexLabelTrainingItem : public TrainingItem
	{
	public:
		using Self = IndexLabelTrainingItem;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = TrainingItem;
		rgClassNameMacro(IndexLabelTrainingItem);
		rgNewVariadicMacro(Self);

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief      Default constructor for the IndexLabelTrainingItem class.
		IndexLabelTrainingItem() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Constructor that initializes the IndexLabelTrainingItem with an input image path and label index.
		/// @param      index           The index of the training item.
		/// @param      input_img_path  The file path to the input image.
		/// @param      label_index     The index value for the label.
		IndexLabelTrainingItem(uint index, const rg::String& input_img_path, int label_index)
			: TrainingItem(index, input_img_path), m_label_index(label_index) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Destructor for the IndexLabelTrainingItem class.
		virtual ~IndexLabelTrainingItem() {}

	public:
		__declspec(property(get = getLabelIndex, put = setLabelIndex)) int LabelIndex;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the label index.
		/// @return     The current label index.
		int getLabelIndex() const { return m_label_index; }

		///-------------------------------------------------------------------------------------------------
		/// @brief      Sets the label index.
		/// @param      val   The label index value to set.
		void setLabelIndex(int val) { m_label_index = val; }

	private:
		int m_label_index = 0;
	};



	rgPointerDeclaration(RegionLabelTrainingItem);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup	LearningClass
	/// @class      RegionLabelTrainingItem
	///
	/// @brief      Represents a training data item with an input image and corresponding region-based labels.
	///
	/// @details    This class extends the TrainingItem class by associating each input image with 
	///             multiple regions, each defined by a bounding box and a label index. It is useful 
	///             for tasks where localization and classification are required, such as object detection.

	class RIGELLEARNINGCOMMON_API RegionLabelTrainingItem : public TrainingItem
	{
	public:
		using Self = RegionLabelTrainingItem;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = TrainingItem;
		rgClassNameMacro(RegionLabelTrainingItem);
		rgNewVariadicMacro(Self);

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief      Default constructor for the RegionLabelTrainingItem class.
		RegionLabelTrainingItem() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Constructor for the RegionLabelTrainingItem.
		/// @param      index            The index of the training item.
		/// @param      input_img_path   The path to the input image.
		RegionLabelTrainingItem(uint index, const rg::String& input_img_path)
			: TrainingItem(index, input_img_path) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief      Destructor for the RegionLabelTrainingItem.
		virtual ~RegionLabelTrainingItem() {}

	public:
		struct RegionLabel
		{
			RgBox2f Box;
			int Index = 0;
			bool operator==(const RegionLabel& other) const { return Box == other.Box && Index == other.Index; }
			bool operator!=(const RegionLabel& other) const { return !(this == &other); }
		};
		using RegionLabelColl = rg::Collection<RegionLabel>;

	public:
		__declspec(property(get = getRegionLabels)) RegionLabelColl& RegionLabels;

		///-------------------------------------------------------------------------------------------------
		/// @brief      Gets the collection of region labels associated with the input image.
		/// @return     A collection of region labels.
		const RegionLabelColl& getRegionLabels() const { return m_region_labels; }
		RegionLabelColl& getRegionLabels() { return m_region_labels; }

	private:
		RegionLabelColl m_region_labels;
	};
}
