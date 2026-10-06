#pragma once

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup LearningEnum
	/// @brief   Enum representing the various data types that a tensor can hold.
	enum class TensorDataType
	{
		Undefined, ///< Undefined or unsupported data type
		Int8,      ///< 8-bit signed integer
		Int16,     ///< 16-bit signed integer
		Int32,     ///< 32-bit signed integer
		Int64,     ///< 64-bit signed integer
		UInt8,     ///< 8-bit unsigned integer
		UInt16,    ///< 16-bit unsigned integer
		UInt32,    ///< 32-bit unsigned integer
		UInt64,    ///< 64-bit unsigned integer
		Float16,   ///< 16-bit floating point
		Float32,   ///< 32-bit floating point
		Float64,   ///< 64-bit floating point
		ComplexF32, ///< 16-bit complex floating point
		ComplexF64, ///< 32-bit complex floating point
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup LearningEnum
	/// @brief   Enum representing the different orders that a tensor can be stored in.
	enum class TensorOrder
	{
		NCHW, ///< Channel-first order: { channels, height, width }
		NHWC, ///< Channel-last order: { height, width, channels }
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup LearningEnum
	/// @brief   Enum representing the types of devices available for learning tasks.
	enum class LearningDevice
	{
		CPU, ///< CPU
		GPU, ///< GPU
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup LearningEnum
	/// @brief   Enum representing the task mode training or validation.
	enum class TrainingMode
	{
		Training,   ///< Training
		Validation, ///< Validation
	};

	enum class LearningType
	{
		ImageEnhancement,
		ImageSegmentation,
		ObjectDetection,
		Classification,
	};

	enum class LearningNetworkType
	{
		Default = 0,
		UNet,
		NAFNetLite,
	};

	enum class TransformTargetType
	{
		None,	///< No transformation
		Input,	///< Apply transformation to input data
		Label,	///< Apply transformation to label data
	};

	template <uint, uint> class TransformBase;
	template <uint I, uint O>
	using TransformBasePtr = std::shared_ptr<TransformBase<I, O>>;
}

#define STATISTICS_LOSS_NAME	L"Training Loss"
#define STATICTICS_EVAL_NAME	L"Evaluation Score"

#define DENOISING_INPUT_NAME	"input"
#define DENOISING_OUTPUT_NAME	"output"
