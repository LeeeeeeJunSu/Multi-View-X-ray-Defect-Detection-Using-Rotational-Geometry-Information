#pragma once
#include "RgLearningDef.h"
#include "RgTrainingItem.h"
#include "RgLearningImageAdjustParam.h"

namespace rg
{
	rgPointerDeclaration(LearningParam);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup	LearningClass
	/// @class      LearningParam
	///
	/// @brief      Represents the parameters used for configuring the learning process in a training engine.
	///
	/// @details    This class stores essential parameters for training, such as batch size, image size, 
	///             image format, checkpoint save directory, GPU memory fraction settings, and collections 
	///             of training and validation items. These parameters can be adjusted to control the 
	///             training process, allowing for flexibility in how the model learns from the data.

	class RIGELLEARNINGCOMMON_API LearningParam : public rg::Object
	{
	public:
		using Self = LearningParam;
		using ImageSizeType = rg::Size<uint, 2>;
		using TransformList = std::vector<rg::TransformBasePtr<2, 2>>;
		rgNewMacro(Self);
		rgClassNameMacro(LearningParam);

	public:
		LearningParam();
		virtual ~LearningParam();

	public:
		void prepare();
		bool prepared() const;
		rg::TransformBasePtr<2, 2> getTransform(rg::TrainingMode mode, uint index) const;
		void setTrainingTransforms(const TransformList& transforms);
		void setValidationTransforms(const TransformList& transforms);
		const TransformList& getTrainingTransforms() const;
		const TransformList& getValidationTransforms() const;

	public:
		// Device Params
		__declspec(property(put = setLearningDevice, get = getLearningDevice)) rg::LearningDevice Device;
		void setLearningDevice(rg::LearningDevice dev) { m_device = dev; }
		rg::LearningDevice getLearningDevice() const { return m_device; }

		__declspec(property(put = setLearningDeviceIds, get = getLearningDeviceIds)) const std::vector<int>& DeviceIds;
		void setLearningDeviceIds(const std::vector<int>& ids) { m_device_ids = ids; }
		const std::vector<int>& getLearningDeviceIds() const { return m_device_ids; }
		void getLearningDeviceIds(std::vector<int>& ids) { ids = m_device_ids; }

		__declspec(property(put = setGpuMemoryFractionRation, get = getGpuMemoryFractionRation)) float GpuMemFractionRatio;
		void setGpuMemoryFractionRation(float val) { m_gpu_mem_fraction_ratio = val; }
		float getGpuMemoryFractionRation() const { return m_gpu_mem_fraction_ratio; }




		// Basic Params
		__declspec(property(put = setLearningType, get = getLearningType)) rg::LearningType LearningType;
		void setLearningType(rg::LearningType val) { m_learning_type = val; }
		rg::LearningType getLearningType() const { return m_learning_type; }

		__declspec(property(put = setLearningNetworkType, get = getLearningNetworkType)) rg::LearningNetworkType NetworkType;
		void setLearningNetworkType(rg::LearningNetworkType val) { m_network_type = val; }
		rg::LearningNetworkType getLearningNetworkType() const { return m_network_type; }

		__declspec(property(put = setModelName, get = getModelName)) const rg::String& ModelName;
		void setModelName(const rg::String& val) { m_model_name = val; }
		const rg::String& getModelName() const { return m_model_name; }

		__declspec(property(put = setTrainingEpoch, get = getTrainingEpoch)) uint TrainingEpoch;
		void setTrainingEpoch(uint epoch) { m_training_epoch = epoch; }
		uint getTrainingEpoch() const { return m_training_epoch; }

		__declspec(property(put = setTrainingBatchSize, get = getTrainingBatchSize)) uint TrainingBatchSize;
		void setTrainingBatchSize(uint size) { m_train_batch_size = size; }
		uint getTrainingBatchSize() const { return m_train_batch_size; }

		__declspec(property(put = setValidationCycle, get = getValidationCycle)) uint ValidationCycle;
		void setValidationCycle(uint cycle) { m_validation_cycle = cycle; }
		uint getValidationCycle() const { return m_validation_cycle; }




		// Model Params
		__declspec(property(put = setLoadCheckpointPath, get = getLoadCheckpointPath)) rg::String CkptLoadPath;
		void setLoadCheckpointPath(const rg::String& path) { m_ckpt_load_path = path; }
		rg::String getLoadCheckpointPath() const { return m_ckpt_load_path; }

		__declspec(property(put = setCheckpointSaveDirectory, get = getCheckpointSaveDirectory)) rg::String CkptSaveDir;
		void setCheckpointSaveDirectory(const rg::String& path) { m_ckpt_save_dir = path; }
		rg::String getCheckpointSaveDirectory() const { return m_ckpt_save_dir; }

		__declspec(property(put = setModelSaveDirectory, get = getModelSaveDirectory)) rg::String ModelSaveDir;
		void setModelSaveDirectory(const rg::String& path) { m_model_save_dir = path; }
		rg::String getModelSaveDirectory() const { return m_model_save_dir; }

		__declspec(property(put = setCheckpointSaveCycle, get = getCheckpointSaveCycle)) uint CkptSaveCycle;
		void setCheckpointSaveCycle(uint cycle) { m_ckpt_save_cycle = cycle; }
		uint getCheckpointSaveCycle() const { return m_ckpt_save_cycle; }

		__declspec(property(put = setModelSaveCycle, get = getModelSaveCycle)) uint ModelSaveCycle;
		void setModelSaveCycle(uint cycle) { m_model_save_cycle = cycle; }
		uint getModelSaveCycle() const { return m_model_save_cycle; }

		__declspec(property(put = setSaveModelAsFp16, get = getSaveModelAsFp16)) bool SaveModelAsFp16;
		void setSaveModelAsFp16(bool val) { m_save_model_as_fp16 = val; }
		bool getSaveModelAsFp16() const { return m_save_model_as_fp16; }



		
		// Training Params
		__declspec(property(put = setLearningRate, get = getLearningRate)) double LearningRate;
		void setLearningRate(double val) { m_learning_rate = val; }
		double getLearningRate() const { return m_learning_rate; }

		__declspec(property(put = setUseOptimizerScheduler, get = getUseOptimizerScheduler)) bool UseOptimizerScheduler;
		void setUseOptimizerScheduler(bool val) { m_use_opt_scheduler = val; }
		bool getUseOptimizerScheduler() const { return m_use_opt_scheduler; }

		__declspec(property(put = setOptimizerScheduleStep, get = getOptimizerScheduleStep)) uint OptimizerScheduleStep;
		void setOptimizerScheduleStep(uint val) { m_opt_schedule_step = val; }
		uint getOptimizerScheduleStep() const { return m_opt_schedule_step; }

		__declspec(property(put = setOptimizerScheduleGamma, get = getOptimizerScheduleGamma)) float OptimizerScheduleGamma;
		void setOptimizerScheduleGamma(float val) { m_opt_schedule_gamma = val; }
		float getOptimizerScheduleGamma() const { return m_opt_schedule_gamma; }

		__declspec(property(put = setOptimizerWeightDecay, get = getOptimizerWeightDecay)) double OptimizerWeightDecay;
		void setOptimizerWeightDecay(double val) { m_opt_weight_decay = val; }
		double getOptimizerWeightDecay() const { return m_opt_weight_decay; }

		__declspec(property(put = setUseWarmingUp, get = getUseWarmingUp)) bool UseWarmup;
		void setUseWarmingUp(bool val) { m_use_warmup = val; }
		bool getUseWarmingUp() const { return m_use_warmup; }

		__declspec(property(put = setWarmupEpochs, get = getWarmupEpochs)) uint WarmupEpochs;
		void setWarmupEpochs(uint val) { m_warmup_epochs = val; }
		uint getWarmupEpochs() const { return m_warmup_epochs; }

		__declspec(property(put = setAutoCastHalfPrecision, get = getAutoCastHalfPrecision)) bool AutoCastHalfPrecision;
		void setAutoCastHalfPrecision(bool val) { m_auto_cast_half_precision = val; }
		bool getAutoCastHalfPrecision() const { return m_auto_cast_half_precision; }

		__declspec(property(put = setUseSplitIntoPatches, get = getUseSplitIntoPatches)) bool UseSplitIntoPatches;
		void setUseSplitIntoPatches(bool val) { m_use_split_patches = val; }
		bool getUseSplitIntoPatches() const { return m_use_split_patches; }

		__declspec(property(put = setImagePatchSize, get = getImagePatchSize)) ImageSizeType ImagePatchSize;
		void setImagePatchSize(const ImageSizeType& size) { m_image_patch_size = size; }
		ImageSizeType getImagePatchSize() const { return m_image_patch_size; }

		__declspec(property(put = setBackgroundLossWeight, get = getBackgroundLossWeight)) float BackgroundLossWeight;
		void setBackgroundLossWeight(float val) { m_background_loss_weight = val; }
		float getBackgroundLossWeight() const { return m_background_loss_weight; }



		// Training Input Params
		__declspec(property(put = setTrainingItems, get = getTrainingItems)) rg::TrainingItem::Collection& TrainingItems;
		void setTrainingItems(const rg::TrainingItem::Collection& items) { m_training_items = items; }
		const rg::TrainingItem::Collection& getTrainingItems() const { return m_training_items; }
		rg::TrainingItem::Collection& getTrainingItems() { return m_training_items; }

		__declspec(property(put = setValidationItems, get = getValidationItems)) rg::TrainingItem::Collection& ValidationItems;
		void setValidationItems(const rg::TrainingItem::Collection& items) { m_validation_items = items; }
		const rg::TrainingItem::Collection& getValidationItems() const { return m_validation_items; }
		rg::TrainingItem::Collection& getValidationItems() { return m_validation_items; }

		__declspec(property(put = setImageSize, get = getImageSize)) ImageSizeType ImgSize;
		void setImageSize(const ImageSizeType& size) { m_raw_img_size = size; }
		ImageSizeType getImageSize() const { return m_raw_img_size; }

		__declspec(property(put = setImageFormat, get = getImageFormat)) ImageFormat ImgFormat;
		void setImageFormat(rg::ImageFormat format) { m_raw_img_format = format; }
		rg::ImageFormat getImageFormat() const { return m_raw_img_format; }

		__declspec(property(put = setTrainingTransformPath, get = getTrainingTransformPath)) rg::String TrainingTransformPath;
		void setTrainingTransformPath(const rg::String& path) { m_training_transform_path = path; }
		rg::String getTrainingTransformPath() const { return m_training_transform_path; }

		__declspec(property(put = setValidationTransformPath, get = getValidationTransformPath)) rg::String ValidationTransformPath;
		void setValidationTransformPath(const rg::String& path) { m_validation_transform_path = path; }
		rg::String getValidationTransformPath() const { return m_validation_transform_path; }

		__declspec(property(put = setTransformTarget, get = getTransformTarget)) rg::TransformTargetType TransformTarget;
		void setTransformTarget(rg::TransformTargetType target) { m_transform_target = target; }
		rg::TransformTargetType getTransformTarget() const { return m_transform_target; }

		__declspec(property(put = setInputImageAdjustParam, get = getInputImageAdjustParam)) rg::LearningImageAdjustParamPtr InputImageAdjustParam;
		void setInputImageAdjustParam(rg::LearningImageAdjustParamPtr val) { m_input_adjust_param = val; }
		rg::LearningImageAdjustParamPtr getInputImageAdjustParam() const { return m_input_adjust_param; }

		__declspec(property(put = setLabelImageAdjustParam, get = getLabelImageAdjustParam)) rg::LearningImageAdjustParamPtr LabelImageAdjustParam;
		void setLabelImageAdjustParam(rg::LearningImageAdjustParamPtr val) { m_label_adjust_param = val; }
		rg::LearningImageAdjustParamPtr getLabelImageAdjustParam() const { return m_label_adjust_param; }

	private:
		// device params
		rg::LearningDevice m_device = rg::LearningDevice::GPU;
		std::vector<int> m_device_ids = { 0 };
		float m_gpu_mem_fraction_ratio = 1.f;

		// basic params
		rg::LearningType m_learning_type = rg::LearningType::ImageEnhancement;
		rg::LearningNetworkType m_network_type = rg::LearningNetworkType::Default;
		rg::String m_model_name;
		uint m_training_epoch = 0;
		uint m_train_batch_size = 1;
		uint m_validation_cycle = 1;
		
		// model params
		rg::String m_ckpt_load_path;
		rg::String m_ckpt_save_dir;
		rg::String m_model_save_dir;
		uint m_ckpt_save_cycle = 1;
		uint m_model_save_cycle = 0;
		bool m_save_model_as_fp16 = false;
		
		// training params
		double m_learning_rate = 1e-3;
		bool m_use_opt_scheduler = true;
		uint m_opt_schedule_step = 5;
		float m_opt_schedule_gamma = 0.5f;
		double m_opt_weight_decay = 1e-2;
		bool m_use_warmup = false;
		uint m_warmup_epochs = 5;
		bool m_auto_cast_half_precision = false;
		bool m_use_split_patches = false;
		ImageSizeType m_image_patch_size = { 512, 512 };
		float m_background_loss_weight = 0.1f;

		// training input params
		rg::TrainingItem::Collection m_training_items;
		rg::TrainingItem::Collection m_validation_items;
		ImageSizeType m_raw_img_size;
		rg::ImageFormat m_raw_img_format = ImageFormat::Short;
		rg::String m_training_transform_path;
		rg::String m_validation_transform_path;
		rg::TransformTargetType m_transform_target = rg::TransformTargetType::Label;

		rg::LearningImageAdjustParamPtr m_input_adjust_param;
		rg::LearningImageAdjustParamPtr m_label_adjust_param;

		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}
