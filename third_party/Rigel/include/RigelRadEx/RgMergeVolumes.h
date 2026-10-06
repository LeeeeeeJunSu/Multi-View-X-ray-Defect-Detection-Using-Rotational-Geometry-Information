#pragma once
#include "RigelRegistration/RgRegistrationResult.h"




namespace rg
{
	namespace rad
	{
		enum class RegistrationFailureOption {
			ContinueExecution,
			StopExecution,
		};

		template <typename T>
		class RIGELRADEX_API MergeVolumesResult : public Object
		{
		public:
			using Self = MergeVolumesResult<T>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(MergeVolumesResult);

		public:
			virtual ~MergeVolumesResult();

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
			template <typename T> friend class  MergeVolumes;

			MergeVolumesResult();

			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		



		template <typename T>
		class RIGELRADEX_API MergeVolumes
		{
		public:
			using Self = MergeVolumes<T>;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MergeVolumes);
			rgNewMacro(Self);

		public:
			using ImageType = rg::Image<T, 3>;
			using ImagePtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~MergeVolumes();

		public:
			void setTransformType(rg::TransformModelType val);
			rg::TransformModelType getTransformType() const;

			void setNumberOfIteration(uint val);
			uint getNumberOfIteration() const;

			void setRegistrationSamplingRatio(float val);
			float getRegistrationSamplingRatio() const;

			void setCropRatioOfMatchingRegion(const RgVec3f& val);
			const RgVec3f& getCropRatioOfMatchingRegion() const;

			void setRegistrationFailureOption(RegistrationFailureOption val);
			RegistrationFailureOption getRegistrationFailureOption() const;

			void setKeepOverlappedVolumes(bool val);
			bool getKeepOverlappedVolumes() const;

			void setStepLengthType(rg::StepLengthType val);
			rg::StepLengthType getStepLengthType() const;

		public:
			typename MergeVolumesResult<T>::Pointer execute(const std::vector<ImagePtr>& volList);

		private:
			MergeVolumes();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
