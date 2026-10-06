#pragma once
#include "RgResponseMapBasedDetector.h"



namespace rg
{
	struct InternalLoGFeatureDetectorAccess;

	template <typename T, uint Dim>
	class RIGELANALYSIS_API LoGFeatureDetector : public ResponseMapBasedDetector<T, Dim>
	{
		// 내부 생성 경로(internal/RgInternalLoGFeatureDetector.h)의 접근자. #581
		friend struct InternalLoGFeatureDetectorAccess;
	public:
		using Base = ResponseMapBasedDetector<T, Dim>;
		struct Config : public Base::CommonConfig {};
		// 상위 클래스의 detect 이름들을 현재 스코프로 가져옵니다.
		using FeatureDetector<T, Dim>::detect;
		using Base::detect;

	public:
		using Self = LoGFeatureDetector;
		using Pointer = std::shared_ptr<Self>;
		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(LoGFeatureDetector);
		static Pointer New(const typename Self::Config& config);
	public:
		virtual ~LoGFeatureDetector() override;	

	public:
		void detect(rg::Image<T, Dim>* input, std::vector<FeaturePoint<Dim>>& features, rg::MaskImage<Dim>* mask = nullptr) override;

		std::vector<FeaturePoint<Dim>> detect(rg::Image<T, Dim>* input, rg::MaskImage<Dim>* mask = nullptr);

	protected:
		// 내부 생성 경로 — 게이트 없음. New() 는 향후 라이선스 게이트가 걸릴 수 있는 공개 진입점이고,
		// 사내 제품 코드는 rgInternalNewLoGFeatureDetector 를 통해 이 경로를 쓴다. #581
		static Pointer newInternal(const Config& config);

		LoGFeatureDetector(const Config& config);
		LoGFeatureDetector(LoGFeatureDetector&&) noexcept;
		LoGFeatureDetector& operator=(LoGFeatureDetector&&) noexcept;
		LoGFeatureDetector(const LoGFeatureDetector&) = delete;
		LoGFeatureDetector& operator=(const LoGFeatureDetector&) = delete;

	private:
		uint computeNmsRadius(float sigma, float radius) const override;
	};




}
