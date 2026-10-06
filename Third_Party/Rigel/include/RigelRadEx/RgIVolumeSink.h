#ifndef __RIGEL_VOLUME_SINK_HEADER__
#define __RIGEL_VOLUME_SINK_HEADER__
#include "RigelCore/RgStream.h"
#include "RigelRad/RgFieldOfViewFilter.h"
#include "RgIVolumePostProcessing.h"
#include "RgVolumeList.h"



namespace rg
{
	namespace rad
	{
		template <typename T>
		struct IVolumeSinkCallback
		{
			virtual void OnBeforeUploadAttenuation(typename VolumeList<T>::Pointer volList) = 0;

			virtual void OnBeforeUploadHU(uint volID, rg::Image<short, 2>* slice, Stream* s) = 0;
		};


		template <typename T>
		struct InternalVolumePreprocessor
		{
		public:
			using Self = InternalVolumePreprocessor<T>;
			using Pointer = std::shared_ptr<Self>;
			using InternalVolumeListPtr = typename rg::rad::VolumeList<T>::Pointer;
			virtual void execute(typename VolumeList<T>::Pointer gpuVolList, StreamPtr* s, int NumOfStreams) = 0;
		};


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	InternalType	Input pixel type (float or RgHalf)
		///							
		/// @brief	A IVolumeSink.
		/// 		This class implements functionality for storing reconstructed 3D volume data.
		/// 		The reconstructed data can be represented as an attenuation coefficient image, 
		/// 		a linearly transformed signed 16-bit image, or an image expressed in CT numbers
		/// 		The VolumeSink object allows setting a VolumeList instead of a single volume, 
		/// 		enabling simultaneous reconstruction of multiple ROIs.
		///		
		///	@image html "rad4.6_Large_volume_reconstruction_FDK_Sink.png" width=700px
		/// @image latex "rad4.6_Large_volume_reconstruction_FDK_Sink.png" width=1.0\textwidth

		template <typename InternalType>
		class RIGELRADEX_API IVolumeSink
		{
		public:
			using Self = IVolumeSink<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			using InternalVolumeListType = VolumeList<InternalType>;
			using InternalVolumeListPtr = typename VolumeList<InternalType>::Pointer;
			using InternalVolumePreprocessorPtr = typename InternalVolumePreprocessor<InternalType>::Pointer;
			using IVolumePostprocessorPtr = typename IVolumePostProcessing<InternalType>::Pointer;

		public:
			IVolumeSink();
			virtual ~IVolumeSink();

		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets fov masking parameter
			/// 		If not set, it does not perform masking.
			///
			/// @param 	val	pointer to the the FieldOfViewParam.

			virtual void setFovMaskingParam(rg::rad::FieldOfViewParam* val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns whether the current object is storing the Attenuation image. 
			///
			/// @return	Only classes of type AttenuationVolumeSink will return true

			virtual bool attenuationSink() const { return false; }

			///-------------------------------------------------------------------------------------------------
			/// @brief	It returns a vector of all Volume information in the configured VolumeList
			///
			/// @return	The output volume information list.

			virtual std::vector<rg::ImageInfo<3>::Pointer> getOutputInfoList() const = 0;

			virtual const std::vector<uint>& getGeometryIDList() const = 0;

			void addPostProcessingFilter(IVolumePostprocessorPtr val);

			void insertPostProcessingFilter(int pos, IVolumePostprocessorPtr val);

			void removePostProcessingFilter(int pos);

			uint numOfPostProcessingFilter() const;

			String getNameOfPostProcessingFilter(int pos) const;

			void setMetalReplacementVolumeList(InternalVolumeListPtr val);

			void setCallback(IVolumeSinkCallback<InternalType>* callback);

		public:
			/// @brief	Internal use !!!
			void execute(InternalVolumeListPtr partialVolume, StreamPtr* streams, int numStreams);

			/// @brief	Internal use !!!
			void execute(InternalVolumeListPtr partialVolume, std::vector<rg::StreamPtr>& streams) {execute(partialVolume, &streams[0], (int)streams.size());}

			/// @brief	Internal use !!!
			InternalVolumeListPtr getInternalVolumeList() const;

			void addPreprocessor(InternalVolumePreprocessorPtr val);

		private:
			/// @brief	Internal use !!!
			virtual void internal_execute(InternalVolumeListPtr partialVolume, StreamPtr* streams, int numStreams) = 0;

			void replaceMetalParts(InternalVolumeListPtr partialGpuVolume, InternalVolumeListPtr metalHostVolume, StreamPtr* streams, int numStreams);

		protected:
			std::vector<IVolumePostprocessorPtr> m_postProcessorList;
			InternalVolumeListPtr m_metalReplacementVolumeList;
			bool m_fovMasking;
			rg::rad::FieldOfViewParam m_fovParam;
			IVolumeSinkCallback<InternalType>* m_volumeCallback;
			std::vector<InternalVolumePreprocessorPtr> m_preprocessorList;
		};



	}
}

#endif