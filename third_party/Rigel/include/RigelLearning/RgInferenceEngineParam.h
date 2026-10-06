#pragma once
#include "RigelLearningCommon/RgLearningType.h"
#include "RigelLearningCommon/RgTensor.h"

struct OrtCUDAProviderOptionsV2;
struct OrtTensorRTProviderOptionsV2;

namespace rg
{
	enum class ProviderType { CPU, CUDA, TensorRT, };
	using ExtGpuAllocFunc = void* (*)(size_t);
	using ExtGpuFreeFunc = void (*)(void*);
	using ExtGpuClearFunc = void (*)(void);

	rgPointerDeclaration(InferenceEngineParam);
	class RIGELLEARNING_API InferenceEngineParam : public rg::Object
	{
	public:
		using Self = InferenceEngineParam;
		rgClassNameMacro(InferenceEngineParam);
		rgNewMacro(Self);

	public:
		InferenceEngineParam();
		virtual ~InferenceEngineParam();

		void updateCudaProviderOptions(OrtCUDAProviderOptionsV2* options) const;
		void updateTensorRTProviderOptions(OrtTensorRTProviderOptionsV2* options) const;

		rg::InferenceEngineParamPtr copy() const;

	public:
		rgParameterDeclarationMacro(rg::ProviderType, Provider);
		rgParameterDeclarationMacro(rg::String, ModelPath);
		rgParameterDeclarationMacro(rg::LearningType, LearningType);

		// Common options
		rgParameterDeclarationMacro(uint, DeviceID);
		rgParameterDeclarationMacro(bool, ShrinkMemoryAfterCompute);

		// Cpu provider options
		rgParameterDeclarationMacro(int, IntraOpNumThreads);
		rgParameterDeclarationMacro(int, InterOpNumThreads);

		// Cuda provider options
		rgParameterDeclarationMacro(size_t, GpuMemLimit);
		rgParameterDeclarationMacro(ExtGpuAllocFunc, GpuCustomAlloc);
		rgParameterDeclarationMacro(ExtGpuFreeFunc, GpuCustomFree);
		rgParameterDeclarationMacro(ExtGpuClearFunc, GpuCustomClear);

		// TensorRT provider options
		rgParameterDeclarationMacro(size_t, MaxPartitionIterations);
		rgParameterDeclarationMacro(size_t, MaxWorkspaceSize);
		rgParameterDeclarationMacro(bool, EnableFP16);
		rgParameterDeclarationMacro(bool, EnableEngineCache);
		rgParameterDeclarationMacro(rg::String, EngineCachePath);

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}
