#pragma once
#include "RgProjectionGeometry.hpp"



namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A BatchFDKConebeamReconstruction api.
		class RIGELRAD_API BatchFDKConebeamReconstruction
		{
		public:
			static std::vector<RgImage3fPtr> execute(
				RgImage3usPtr rawImgStack,
				RgImage2usPtr OffsetImg,
				RgImage2usPtr AirrawImg,
				const std::vector<ProjectionGeometry<3>::Pointer>& geometry,
				ImageBase<3>* volumeInfo);


			static std::vector<RgImage3fPtr> execute(
				RgImage3fPtr projStack,
				const std::vector<ProjectionGeometry<3>::Pointer>& geometry,
				ImageBase<3>* volumeInfo);


		public:
			static std::vector<RgImage3fPtr> createVolumeList(
				ImageBase<3>* volumeInfo,
				const size_t count,
				const RgMemType memType,
				const int devID = 0);

		private:
			static void backprojection(RgImage2fPtr proj, const std::vector<ProjectionGeometry<3>::Pointer>& geometry, std::vector<RgImage3fPtr>& volumeList);
		};
	}
}