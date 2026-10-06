#pragma once
#include "RigelRad/RgThreeDGeometry.h"



namespace rg
{
	namespace rad
	{
		class RIGELRAD_API Stackgram
		{
		public:
			Stackgram();
			~Stackgram();

		public:
			void initialize(
				rg::Image<float, 3>* projection,
				rg::rad::ThreeDGeometry* geometry,
				rg::Image<float, 3>* vol);
			void cleanUp();

			bool initialized() const { return m_initalized; }
			void execute(uint sliceIdx);

			typename rg::Image<float, 3>::Pointer getStackgram() const { return m_stackgram; };

			std::vector<float> getStackgramDataAt(uint x, uint y) const;

			void projectStackOnto(rg::Image<float, 2>* slice);

		private:
			bool m_initalized;
			typename rg::Image<float, 3>* m_projectionStack;
			rg::rad::ThreeDGeometry* m_geometry;
			typename rg::Image<float, 3>::Pointer m_stackgram;
		};




		template <typename T>
		class RIGELRAD_API StackgramDissimilarityAnalysis
		{
		public:
			using Self = StackgramDissimilarityAnalysis<T>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(StackgramDissimilarityAnalysis);

		public:
			StackgramDissimilarityAnalysis();
			~StackgramDissimilarityAnalysis();

		public:
			void initialize(
				rg::Image<T, 3>* projection,
				rg::rad::ThreeDGeometry* geometry,
				rg::ImageInfo<3>* volInfo);

			void cleanUp();

			bool initialized() const;

			RgSignal<void(float progress)>& getProgressEvent();


		public:
			// Calculates only the central ROI histogram and trimmed maximum.
			void run(Win32Event& stopEvent);

			HistogramPtr getDissimilarityHistogram() const;
			float getMaximumDissimilarity() const;


		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};




	}
}
