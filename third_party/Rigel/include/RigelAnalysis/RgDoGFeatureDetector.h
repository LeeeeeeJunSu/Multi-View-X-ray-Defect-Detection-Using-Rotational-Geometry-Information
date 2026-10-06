#pragma once
#include "RgResponseMapBasedDetector.h"


namespace rg
{
	template <typename T, uint Dim>
	class RIGELANALYSIS_API DoGFeatureDetector : public ResponseMapBasedDetector<T, Dim> {
	public:
		using Base = ResponseMapBasedDetector<T, Dim>;
		using Self = DoGFeatureDetector;
		using Pointer = std::shared_ptr<Self>;
		using FeatureDetector<T, Dim>::detect;
		using Base::detect;

	public:
		struct Config : public Base::CommonConfig {
			float sigmaRatio = 1.6f;
		};

	public:
		
		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(DoGFeatureDetector);
		static Pointer New(const typename Self::Config& config);

	public:
		~DoGFeatureDetector() override;

		void detect(rg::Image<T, Dim>* input, std::vector<FeaturePoint<Dim>>& features, rg::MaskImage<Dim>* mask = nullptr) override;

	protected:
		DoGFeatureDetector(const Config& config);
		DoGFeatureDetector(const DoGFeatureDetector&) = delete;
		DoGFeatureDetector& operator=(const DoGFeatureDetector&) = delete;
		DoGFeatureDetector(DoGFeatureDetector&&) noexcept;
		DoGFeatureDetector& operator=(DoGFeatureDetector&&) noexcept;

	private:
		uint computeNmsRadius(float sigma, float radius) const override;
	};


}
