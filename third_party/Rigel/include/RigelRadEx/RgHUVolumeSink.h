#pragma once
#include "RgIVolumeSink.h"


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	InternalType	Input pixel type (float or RgHalf)
		///							
		/// @brief	A AttenuationVolumeSink.
		/// 		This class implements functionality for storing reconstructed 3D volume data.
		/// 		This object is used to store 3D volume objects represented by CT number.
		/// 		The VolumeSink object allows setting a VolumeList instead of a single volume, 
		/// 		enabling simultaneous reconstruction of multiple ROIs.
		///		
		///	@image html "rad4.6_Large_volume_reconstruction_FDK_Sink.png" width=700px
		/// @image latex "rad4.6_Large_volume_reconstruction_FDK_Sink.png" width=1.0\textwidth

		template <typename InternalType>
		class RIGELRADEX_API HUVolumeSink : public IVolumeSink<InternalType>
		{
		public:
			using Self = HUVolumeSink<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			using SuperClass = IVolumeSink<InternalType>;
			rgNewMacro(Self);
			using OutputPixelType = short;
			using SuperClass = IVolumeSink<InternalType>;
			using InternalVolumeListPtr = typename SuperClass::InternalVolumeListPtr;

		public:
			virtual ~HUVolumeSink() {}

		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns a vector of all Volume information in the configured VolumeList
			///
			/// @return	The output volume information list.
			
			std::vector<rg::ImageInfo<3>::Pointer> getOutputInfoList() const override;

			const std::vector<uint>& getGeometryIDList() const override;
			
			///-------------------------------------------------------------------------------------------------
			/// @brief	Set the VolumeList to store the results. The reconstructed output will be stored in the Volumes of the VolumeList
			/// 		When reconstructing multiple volumes, use this version of the function.
			///
			/// @param	entireVolume	The entire volume list.

			void setOutput(VolumeList<OutputPixelType>::Pointer entireVolume);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Set the Volume object to store the results. The reconstructed output will be stored in the Volume
			/// 		When reconstructing single volumes, use this version of the function.
			/// 		This function is implemented to internally invoke the function that handles multiple volumes
			///
			/// @param	entireVolume	The entire volume.
			void setOutput(rg::Image<OutputPixelType, 3>::Pointer entireVolume);

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets attenuation coefficient of water to convert to CT number
			///
			/// @param	val	The attenuation coefficient value of water.

			void setWaterCoefficient(float val) { m_muWater = val; }

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets attenuation coefficient of water to convert to CT number
			///
			/// @return	The attenuation coefficient value of water.

			float getWaterCoefficient() const { return m_muWater; }



		public:
			/// @brief	Internal Use !!!
			void internal_execute(InternalVolumeListPtr partialVolume, StreamPtr* streams, int numStreams) override;

		protected:

			/// @brief	Default constructor
			HUVolumeSink() {
				m_muWater = 0.01f;
			}
		private:
			VolumeList<OutputPixelType>::Pointer m_entireVolumeList;
			VolumeList<OutputPixelType>::Pointer m_originalVolumeList;
			float m_muWater;
		};


	}
}
