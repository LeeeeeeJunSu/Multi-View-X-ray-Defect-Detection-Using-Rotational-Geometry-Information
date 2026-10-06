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
		/// 		This object is used to store 3D volume objects represented by attenuation coefficients.
		/// 		The VolumeSink object allows setting a VolumeList instead of a single volume, 
		/// 		enabling simultaneous reconstruction of multiple ROIs.
		///		
		///	@image html "rad4.6_Large_volume_reconstruction_FDK_Sink.png" width=700px
		/// @image latex "rad4.6_Large_volume_reconstruction_FDK_Sink.png" width=1.0\textwidth
		///
		/// 
		template <typename InternalType>
		class RIGELRADEX_API AttenuationVolumeSink : public IVolumeSink<InternalType>
		{
		public:
			using Self = AttenuationVolumeSink<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			using OutputPixelType = InternalType;
			using VolumeType = rg::Image<InternalType, 3>;
			using SuperClass = IVolumeSink<InternalType>;
			using InternalVolumeListPtr = typename SuperClass::InternalVolumeListPtr;


		public:
			/// @brief	Destructor
			virtual ~AttenuationVolumeSink() {}

		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns whether the current object is storing the Attenuation image. 
			///
			/// @return	Only classes of type AttenuationVolumeSink will return true. This object always returns true as it is used to store attenuation images.

			bool attenuationSink() const override { return true; }

			///-------------------------------------------------------------------------------------------------
			/// @brief	Set the VolumeList to storse the results. The reconstructed output will be stored in the Volumes of the VolumeList
			/// 		When reconstructing multiple volumes, use this version of the function.
			///
			/// @param	entireVolume	The entire volume list.

			void setOutput(typename VolumeList<OutputPixelType>::Pointer entireVolume);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Set the Volume object to store the results. The reconstructed output will be stored in the Volume
			/// 		When reconstructing single volumes, use this version of the function.
			/// 		This function is implemented to internally invoke the function that handles multiple volumes
			///
			/// @param	entireVolume	The entire volume.

			void setOutput(typename rg::Image<OutputPixelType, 3>::Pointer entireVolume);

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns a vector of all Volume information in the configured VolumeList
			///
			/// @return	The output volume information list.
			std::vector<rg::ImageInfo<3>::Pointer> getOutputInfoList() const override;


			const std::vector<uint>& getGeometryIDList() const override;

		public: 
			/// @brief	Internal Use !!!
			typename VolumeList<OutputPixelType>::Pointer getInternalVolumeList() const { return m_entireVolumeList; }

			/// @brief	Internal Use !!!
			void internal_execute(InternalVolumeListPtr partialVolume, StreamPtr* streams, int numStreams) override;

			void setAttenuationGain(float gain);

		protected:
			AttenuationVolumeSink();;

		private:
			typename VolumeList<OutputPixelType>::Pointer m_entireVolumeList;
			typename VolumeList<OutputPixelType>::Pointer m_originalVolumeList;

		private:
			float m_attenuationGain;
		};
}
}