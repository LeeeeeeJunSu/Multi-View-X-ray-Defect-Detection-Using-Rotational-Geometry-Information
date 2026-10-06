#pragma once
#include "RgResponseMapBasedDetector.h"


namespace rg
{
	template <typename T, uint Dim>
	class RIGELANALYSIS_API DoHFeatureDetector : public ResponseMapBasedDetector<T, Dim>
	{
	public:
	public:
		using Base = ResponseMapBasedDetector<T, Dim>;
		using Self = DoHFeatureDetector;
		using Pointer = std::shared_ptr<Self>;
		using FeatureDetector<T, Dim>::detect;
		using Base::detect;
		struct Config : public Base::CommonConfig {};

		rgClassNameMacro(DoHFeatureDetector);
		static Pointer New(const typename Self::Config& config);

	public:
		~DoHFeatureDetector() override;

		void detect(rg::Image<T, Dim>* input, std::vector<FeaturePoint<Dim>>& features, rg::MaskImage<Dim>* mask = nullptr) override;

	protected:
		DoHFeatureDetector(const Config& config);
		DoHFeatureDetector(const DoHFeatureDetector&) = delete;
		DoHFeatureDetector& operator=(const DoHFeatureDetector&) = delete;
		DoHFeatureDetector(DoHFeatureDetector&&) noexcept;
		DoHFeatureDetector& operator=(DoHFeatureDetector&&) noexcept;

	private:
		uint computeNmsRadius(float sigma, float radius) const override;
	};


}
