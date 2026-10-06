#pragma once
#include "RigelImageProcessing/RgImageProject.h"

namespace rg
{
	enum class AccumulationAxis
	{
		Vertical, Horizontal, 		// 2d projection (same as Rz respectively)
		RxVertical, RxHorizontal, 	// 3d projection (x axis rotation)
		RyVertical, RyHorizontal, 	// 3d projection (y axis rotation)
		RzVertical, RzHorizontal, 	// 3d projection (z axis rotation)
	};

	class RIGELIMAGEPROCESSING_API ImageRotatedProject
	{
	public:
		struct RIGELIMAGEPROCESSING_API RotationInfo
		{
			RotationInfo(void);
			RotationInfo(float start, float rotate, float step);
			std::vector<float> getAngles() const;
			void getAngles(std::vector<float>& angles) const;
			float StartAngle = 0.f;
			float RotationAngle = 0.f;
			float AngleStep = 1.f;
		};

	public:
		template<typename TInput> struct OutputTypeHolder;
		template<typename TInput> using OutputType = typename OutputTypeHolder<TInput>::type;

		template<typename TInput, typename TOutput = OutputType<TInput>>
		static void execute(rg::Image<TInput, 2>* input, const RgIndex2u& center, const RotationInfo& rotateInfo, rg::AccumulationAxis axis, rg::ProjectionMethod method, rg::Image<TOutput, 1>* output, rg::Stream* s = nullptr);

		template<typename TInput, typename TOutput = OutputType<TInput>>
		static void execute(rg::Image<TInput, 3>* input, const RgIndex3u& center, const RotationInfo& rotateInfo, rg::AccumulationAxis axis, rg::ProjectionMethod method, rg::Image<TOutput, 2>* output, rg::Stream* s = nullptr);

		static RgSize1u getProjectionSize(const RgSize2u& orgSize, rg::AccumulationAxis axis);
		static RgSize2u getProjectionSize(const RgSize3u& orgSize, rg::AccumulationAxis axis);

	private:
		template<> struct OutputTypeHolder<uchar> { using type = uint; }; // uchar -> uint
		template<> struct OutputTypeHolder<ushort> { using type = uint; }; // ushort -> uint
		template<> struct OutputTypeHolder<short> { using type = int; }; // short -> int
		template<> struct OutputTypeHolder<uint> { using type = uint; }; // uint -> uint
		template<> struct OutputTypeHolder<int> { using type = int; }; // int -> int
		template<> struct OutputTypeHolder<float> { using type = float; }; // float -> float
	};
}

inline rg::ImageRotatedProject::RotationInfo rgProjectRotationInfo(float start, float rotate, float step) { return rg::ImageRotatedProject::RotationInfo(start, rotate, step); }

template<typename TInput, typename TOutput = rg::ImageRotatedProject::OutputType<TInput>, uint Dim>
inline void rgImageRotatedProject(rg::Image<TInput, Dim>* input, const rg::Index<uint, Dim>& center, const rg::ImageRotatedProject::RotationInfo& rotateInfo, rg::AccumulationAxis axis, rg::ProjectionMethod method, rg::Image<TOutput, Dim - 1>* output, rg::Stream* s = nullptr)
{
	rg::ImageRotatedProject::execute(input, center, rotateInfo, axis, method, output, s);
}

template<typename TInput, typename TOutput = rg::ImageRotatedProject::OutputType<TInput>, uint Dim>
inline typename rg::Image<TOutput, Dim - 1>::Pointer rgImageRotatedProject(rg::Image<TInput, Dim>* input, const rg::Index<uint, Dim>& center, const rg::ImageRotatedProject::RotationInfo& rotateInfo, rg::AccumulationAxis axis, rg::ProjectionMethod method, rg::Stream* s = nullptr)
{
	auto output = rg::Image<TOutput, Dim - 1>::New(input->MemType, rg::ImageRotatedProject::getProjectionSize(input->Size, axis), input->DeviceID);
	rg::ImageRotatedProject::execute(input, center, rotateInfo, axis, method, output.get(), s);
	return output;
}
