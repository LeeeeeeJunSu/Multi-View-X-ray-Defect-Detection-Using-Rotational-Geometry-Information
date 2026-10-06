#pragma once

namespace rg
{
	enum class ProcessorRunMode { Sync, Async, };

	enum class ImageFileType { Raw16U, Raw16, Raw32, Dicom, Tiff, Png, Bmp, };

	enum class TrainingDataType { Training, Label, };

	enum class LearningRateType { Fast, Default, Stable, FineTuning1, FineTuning2 };

	enum class OptScheduleStepType { FiveEpochs, TenEpochs, };

	enum class OptScheduleGammaType { Half, OneFifth, OneTenth, };

	enum class OptWeightDecayType { Default, FineTuning1, FineTuning2, };

	enum class RegistrationTransformKind { BSpline, MatrixBased, };

	enum class MatrixBasedRegistrationTransformType { Translation, Rigid, Similarity, };

	enum class ImagePatchSizeOption { Size256, Size512, Size768, Size1024 };

	enum class ObjectRegionRuleSourceType
	{
		Roi = 0,
		Pipeline,
		WeightMapImage
	};

	enum class ObjectRegionImageScope
	{
		AllImages = 0,
		IncludeImages,
		ExcludeImages
	};

	enum class ObjectRegionRoiRuleKind
	{
		Shared = 0,
		PerImage
	};

	static const LPCWSTR ModelFileExt = L"onnx";

	static const LPCWSTR CkptFileExt = L".pth";
}

#define MIN_COMPUTE_CAPA_MAJOR 6
#define MIN_COMPUTE_CAPA_MINOR 2
