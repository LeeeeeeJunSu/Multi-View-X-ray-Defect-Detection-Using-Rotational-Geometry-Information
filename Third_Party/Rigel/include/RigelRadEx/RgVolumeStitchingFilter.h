#ifndef __RIGELEX_VOLUME_STITCHING_FILTER__
#define __RIGELEX_VOLUME_STITCHING_FILTER__
#include "RgFilterObject.h"
#include "RigelRegistration/RgRegistrationResult.h"




namespace rg
{
	namespace rad
	{
		enum class VolumeStitchingFailureOption {
			ContinueExecution,
			StopExecution,
		};



		template <typename T>
		class RIGELRADEX_API VolumeStitchingResult : public Object
		{
		public:
			using Self = VolumeStitchingResult<T>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(VolumeStitchingResult);

		public:
			virtual ~VolumeStitchingResult();

		public:
			typename rg::Image<T, 3>::Pointer getMergedVolume() const;
			uint numOfVolumes() const;

			uint numOfRegistrationResult() const;
			RegistrationResult<3>::Pointer getRegistrationResult(int idx) const;
			typename rg::Image<T, 3>::Pointer getOverlappedVolume1(int idx) const;
			typename rg::Image<T, 3>::Pointer getOverlappedVolume2(int idx) const;
			RgMatrix4x4f getPoseMatrix(int idx) const;
			RgVec3f getTranslation(int idx) const;
			double getElapsedSeconds() const;

		protected:
			template <typename T> friend class  VolumeStitchingFilter;

			VolumeStitchingResult();

			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};





		template <typename T>
		class RIGELRADEX_API VolumeStitchingFilter : public FilterObject
		{
		public:
			using Self = VolumeStitchingFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(VolumeStitchingFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~VolumeStitchingFilter();

		public:
			void setTransformType(rg::TransformModelType val);
			rg::TransformModelType getTransformType() const;

			void setNumberOfIteration(uint val);
			uint getNumberOfIteration() const;

			void setRegistrationSamplingRatio(float val);
			float getRegistrationSamplingRatio() const;

			void setCropRatioOfMatchingRegion(const RgVec3f& val);
			const RgVec3f& getCropRatioOfMatchingRegion() const;

			void setVolumeStitchingFailureOption(VolumeStitchingFailureOption val);
			VolumeStitchingFailureOption getVolumeStitchingFailureOption() const;

			void setKeepOverlappedVolumes(bool val);
			bool getKeepOverlappedVolumes() const;

			void setStepLengthType(rg::StepLengthType val);
			rg::StepLengthType getStepLengthType() const;

			void setOutOfRegionValue(T val);
			T getOutOfRegionValue() const;

			void setSourceVolumeList(const std::vector<Image3DPtr>& volList);

			void setVolumeFlip(bool flipX, bool flipY, bool flipZ);
			bool getVolumeFlipX() const;
			bool getVolumeFlipY() const;
			bool getVolumeFlipZ() const;

		public:
			void execute(Win32Event& stopEvent) override;

			typename VolumeStitchingResult<T>::Pointer getResult() const;

		protected:
			VolumeStitchingFilter();
			VolumeStitchingFilter(const VolumeStitchingFilter& rhs) = delete;
			VolumeStitchingFilter& operator=(const VolumeStitchingFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}


#endif