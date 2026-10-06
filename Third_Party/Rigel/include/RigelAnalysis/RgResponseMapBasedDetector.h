#pragma once

#include "RgFeatureDetector.h"
#include <memory>
#include <vector>


namespace rg
{
	template <typename T, uint Dim>
	class ResponseMapGenerationStrategy
	{
	public:
		virtual ~ResponseMapGenerationStrategy(){}

		virtual void createResponseMap(rg::Image<T, Dim>* input, float sigma, bool findBright, rg::Image<float, Dim>* response, rg::MaskImage<Dim>* mask = nullptr) const = 0;
		virtual bool isConfigured() const { return true; }
	};


	template <typename T, uint Dim>
	class RIGELANALYSIS_API ResponseMapBasedDetector : public FeatureDetector<T, Dim>
	{
	public:
		using CommonConfig = typename FeatureDetector<T, Dim>::CommonConfig;

		ResponseMapBasedDetector(const CommonConfig& config, std::unique_ptr<ResponseMapGenerationStrategy<T, Dim>> strategy);

		ResponseMapBasedDetector(const ResponseMapBasedDetector&) = delete;
		ResponseMapBasedDetector& operator=(const ResponseMapBasedDetector&) = delete;
		ResponseMapBasedDetector(ResponseMapBasedDetector&&) noexcept;
		ResponseMapBasedDetector& operator=(ResponseMapBasedDetector&&) noexcept;
		~ResponseMapBasedDetector() override;

		void detect(rg::Image<T, Dim>* input, std::vector<FeaturePoint<Dim>>& features, rg::MaskImage<Dim>* mask = nullptr) override;
		void detect(rg::Image<T, Dim>* input, std::vector<FeaturePoint<Dim>>& features,
			rg::Image<float, Dim>* maxResponse, rg::MaskImage<Dim>* mask = nullptr);

	protected:
		const CommonConfig& config() const;

		virtual uint computeNmsRadius(float sigma, float radius) const = 0;

	private:
		bool isReadyToDetect() const;

		float radiusToSigma(float radius) const;

		float computeRadiusAtScale(uint scaleIdx) const;

		bool shouldRefineSubpixel() const;

		float computeInclusiveCutoff(rg::Image<float, Dim>* maxima, size_t maxFeatures) const;

		void appendScaleFeatures(
			const typename rg::Image<float, Dim>::Pointer& response,
			const typename rg::Image<float, Dim>::Pointer& maxima,
			float sigma,
			float radius,
			rg::Image<T, Dim>* referenceImage,
			std::vector<FeaturePoint<Dim>>& candidates) const;

		bool overlaps(const FeaturePoint<Dim>& lhs, const FeaturePoint<Dim>& rhs) const;

		void suppressAcrossScales(std::vector<FeaturePoint<Dim>>& features) const;

		CommonConfig m_config;
		std::unique_ptr<ResponseMapGenerationStrategy<T, Dim>> m_strategy;
	};
}
