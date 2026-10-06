#pragma once
#include "RgThreeDGeometry.h"




namespace rg
{
	namespace rad
	{
		enum class StackgramReferenceType { Mean, Minimum, Maximum };


		template <typename T>
		class RIGELRAD_API NonlinearBackprojection
		{
		public:
			static void execute(rg::Image<T, 2>* projection, ThreeDGeometry* g,
				const NonLinearBackprojectionParam& param,
				rg::Image<T, 3>* refVolume,
				rg::Image<T, 3>* volume,
				rg::Stream* stream = nullptr);

		};



		template <typename T>
		class RIGELRAD_API ReferenceVolumeGenerator
		{
		public:
			static void execute(
				rg::Image<T, 2>* projection, 
				ThreeDGeometry* g,
				StackgramReferenceType refType,
				rg::Image<T, 3>* refVolume);
		};
	}
}




template <typename T>
void rgNonlinearBackprojection(
	rg::Image<T, 2>* projection, 
	rg::rad::ThreeDGeometry* g,
	const rg::rad::NonLinearBackprojectionParam& param, 
	rg::Image<T, 3>* refVolume, 
	rg::Image<T, 3>* volume, 
	rg::Stream* stream = nullptr)
{rg::rad::NonlinearBackprojection<T>::execute(projection, g, param, refVolume, volume, stream);}




template <typename T>
void rgReferenceVolumeGeneration(
	rg::Image<T, 2>* projection,
	rg::rad::ThreeDGeometry* g,
	rg::rad::StackgramReferenceType refType,
	rg::Image<T, 3>* refVolume)
{rg::rad::ReferenceVolumeGenerator<T>::execute(projection, g, refType, refVolume);}