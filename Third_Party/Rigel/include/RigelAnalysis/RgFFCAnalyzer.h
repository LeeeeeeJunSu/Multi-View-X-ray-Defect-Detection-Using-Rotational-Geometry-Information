#pragma once
#include "RigelCore/RgPointSet.h"

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	FFC 분석에 필요한 입력 데이터를 전달하는 파라미터 구조체입니다.
	/// @details
	///		SNR은 correctedFlat50을 사용하고, Non-Uniformity는 correctedFlat10과
	///		correctedFlat80을 함께 사용합니다. Linearity는 linearity 벡터에 명시적으로
	///		전달된 노출값-영상 쌍만 사용합니다.
	struct FfcAnalysisParam 
	{
		/// @brief	분석에 사용할 관심 영역입니다. 크기가 0이면 correctedFlat50 기준 중앙 100x100 영역을 사용합니다.
		RgImageRegion2u roi;

		/// @brief	10% 노출에서 FFC가 적용된 flat 영상입니다. Non-Uniformity 계산에 사용합니다.
		RgImage2usPtr correctedFlat10;

		/// @brief	50% 노출에서 FFC가 적용된 flat 영상입니다. SNR 계산과 기본 ROI 산정에 사용합니다.
		RgImage2usPtr correctedFlat50;

		/// @brief	80% 노출에서 FFC가 적용된 flat 영상입니다. Non-Uniformity 계산에 사용합니다.
		RgImage2usPtr correctedFlat80;

		/// @brief	Linearity 계산에 사용할 노출값-영상 쌍 목록입니다.
		/// @details
		///		각 항목의 first는 노출값, second는 해당 노출에서 FFC가 적용된 flat 영상입니다.
		///		비어 있으면 Linearity 분석은 수행하지 않습니다.
		std::vector<std::pair<double, RgImage2usPtr>> linearity;
	};



	/// @ingroup AnalTypedef
	/// @brief	FfcAnalysisResult 공유 포인터 타입을 선언합니다.
	rgPointerDeclaration(FfcAnalysisResult);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	FFC 분석 결과를 읽기 전용으로 제공하는 결과 클래스입니다.
	/// @details
	///		결과 값은 FfcAnalyzer가 내부 구현 객체에 기록하며, 외부에서는 getter를 통해서만 조회합니다.
	class RIGELANALYSIS_API FfcAnalysisResult : public Object
	{
	public:
		/// @brief	현재 클래스 타입 별칭입니다.
		using Self = FfcAnalysisResult;

		/// @brief	현재 클래스의 공유 포인터 타입입니다.
		using Pointer = std::shared_ptr<Self>;

		/// @brief	Rigel 객체 생성 매크로입니다. New() 팩토리 함수를 제공합니다.
		rgNewMacro(Self);

		/// @brief	FFC 분석 결과 객체를 해제합니다.
		virtual ~FfcAnalysisResult();

		// -----------------------------------------------------
		// Read-Only Getters
		// -----------------------------------------------------
		// 1. SNR (Signal-to-Noise Ratio)
		/// @brief	SNR 계산에 사용된 ROI 평균 신호값을 반환합니다.
		double getSnrMean() const;

		/// @brief	SNR 계산에 사용된 ROI 표준편차를 반환합니다.
		double getSnrStdDev() const;

		/// @brief	평균을 표준편차로 나눈 SNR 값을 반환합니다.
		double getSnrValue() const;

		// 2. Non-Uniformity (NU)
		// 오차율(%) = | P(x,y) - Med9x9(x,y) | / Med9x9(x,y) * 100 : 1% 이상인 픽셀을 NU Fail로 간주
		/// @brief	10%/80% flat 영상에서 측정된 최대 Non-Uniformity 오차율(%)을 반환합니다.
		double getNuMaxDeviationPercent() const;

		/// @brief	전체 픽셀 수 대비 Non-Uniformity fail 픽셀 비율을 반환합니다.
		double getNuFailRatio() const;

		/// @brief	Non-Uniformity 기준을 초과한 픽셀 개수를 반환합니다.
		int getNuFailPixelCount() const;

		/// @brief	Non-Uniformity 최대 오차율이 기준값 미만인지 반환합니다.
		bool isNuPassed() const;

		/// @brief	Non-Uniformity fail 픽셀 좌표 전체 목록을 반환합니다.
		/// @details
		///		개수는 항상 getNuFailPixelCount() 와 같습니다.
		const std::vector<RgPoint2u>& getNuFailPixelCoords() const;

		/// @brief	Non-Uniformity fail 픽셀의 오차율(%) 목록을 반환합니다.
		/// @details
		///		getNuFailPixelCoords() 와 같은 순서이고 길이도 같습니다.
		const std::vector<float>& getNuFailPixelDeviations() const;

		/// @brief	Non-Uniformity fail 픽셀의 좌표와 오차율(%)을 함께 담은 point data set 을 반환합니다.
		/// @details
		///		좌표는 영상 화소 인덱스이고 값은 오차율(%)입니다. memtype 은 입력 flat 영상의
		///		것을 그대로 두므로, 값을 읽으려면 downloadPoints() / downloadData() 로 내려받습니다.
		///		Non-Uniformity 를 계산하지 않았으면(10%/80% flat 영상이 없으면) null 입니다.
		const RgPointDataSet2fPtr& getNuFailPixelSet() const;

		// 3. Linearity (R-Squared, Max Error)
		/// @brief	Linearity 회귀에 사용된 노출값-평균신호 데이터 목록을 반환합니다.
		const std::vector<std::pair<double, double>>& getLinearityData() const;

		/// @brief	Linearity 1차 회귀의 결정계수(R-squared)를 반환합니다.
		double getLinRSquared() const;

		/// @brief	Linearity 1차 회귀에서 측정된 최대 절대 오차를 반환합니다.
		double getLinMaxError() const;

		/// @brief	결정계수가 기준보다 낮아 다항 보정이 필요하다고 판단되는지 반환합니다.
		bool isLinRequiresPolynomial() const;

	private:
		/// @brief	분석 결과 내부 구현 구조체입니다. 정의는 cpp 파일에 있습니다.
		struct Impl;

		/// @brief	분석 결과 값을 보관하는 내부 구현 객체입니다.
		std::unique_ptr<Impl> m_impl;

		/// @brief	New() 팩토리 사용을 강제하기 위한 private 생성자입니다.
		FfcAnalysisResult();

		/// @brief	FfcAnalyzer가 내부 결과 값을 기록할 수 있도록 접근을 허용합니다.
		friend class FfcAnalyzer;
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	FFC 분석을 수행하는 유틸리티 클래스입니다.
	/// @details
	///		FfcAnalysisParam에 전달된 보정 flat 영상과 ROI를 기준으로 FFC 품질 지표를 계산합니다.
	///		SNR은 correctedFlat50이 있을 때 계산하고, Non-Uniformity는 correctedFlat10과
	///		correctedFlat80이 모두 있을 때 계산합니다. Linearity는 별도의 linearity 벡터에
	///		전달된 노출값-영상 쌍을 사용하며, 10/50/80 flat 입력을 자동으로 재사용하지 않습니다.
	class RIGELANALYSIS_API FfcAnalyzer
	{
	public:
		/// @brief	전달된 파라미터를 사용해 FFC 분석을 실행합니다.
		/// @param	param	분석 ROI, 보정 flat 영상, 선형성 분석용 노출 데이터입니다.
		/// @return	계산된 FFC 분석 결과 객체입니다.
		static FfcAnalysisResultPtr execute(const FfcAnalysisParam& param);
	};
}

/// @ingroup AnalFunction
/// @brief	FFC 분석을 실행하는 전역 inline 편의 함수입니다.
/// @param	param	분석 ROI, 보정 flat 영상, 선형성 분석용 노출 데이터입니다.
/// @return	계산된 FFC 분석 결과 객체입니다.
inline rg::FfcAnalysisResultPtr rgFfcAnalyze(const rg::FfcAnalysisParam& param)
{
	return rg::FfcAnalyzer::execute(param);
}
