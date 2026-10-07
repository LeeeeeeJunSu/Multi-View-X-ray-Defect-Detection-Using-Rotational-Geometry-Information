#pragma once
#include <cstddef>
#include <vector>


namespace rg
{
	struct RIGELIMAGEPROCESSING_API ImageBatteryAxiClearProfile
	{
		RgPoint2f Center;
		float RadiusStart = 0.0f;
		float RadiusStep = 0.0f;
		std::vector<float> Values;
	};

	struct RIGELIMAGEPROCESSING_API ImageBatteryAxiClearPeakValley
	{
		size_t LeftPeakIndex = 0;
		size_t RightPeakIndex = 0;
		size_t ValleyIndex = 0;

		float LeftPeakRadius = 0.0f;
		float RightPeakRadius = 0.0f;
		float ValleyRadius = 0.0f;

		float LeftPeakValue = 0.0f;
		float RightPeakValue = 0.0f;
		float ValleyValue = 0.0f;

		float PeakValleyContrast = 0.0f;
	};

	struct RIGELIMAGEPROCESSING_API ImageBatteryAxiClearParameter
	{
		RgPoint2f Center;
		ImageBatteryAxiClearProfile Profile;
		std::vector<ImageBatteryAxiClearPeakValley> PeakValleys;

		float Period = 0.0f;
		float PeriodScore = 0.0f;
		int Lag = 0;
		int MaxLag = 0;

		size_t ProfileBeginIndex = 0;
		size_t ProfileEndIndex = 0;
		float ProfileBeginRadius = 0.0f;
		float ProfileEndRadius = 0.0f;

		float PeakValleyContrast = 0.0f;
		float MeanPeakValleyContrast = 0.0f;
	};

	///-------------------------------------------------------------------------------------------------
	/// @brief 각형·파우치형 배터리 단면 영상에서 추정한 VertClear 필터 파라미터.
	/// @details 전극 구조의 주기와 피크-밸리 대비, 배터리 밴드의 위치를 담는다.
	///          필터 강도(window·noise level)는 이 값들로부터 유도된다.
	struct RIGELIMAGEPROCESSING_API ImageBatteryVertClearParameter
	{
		/// 전극 주기(픽셀). PeriodValid 가 false 이면 0이다.
		float Period = 0.0f;
		/// 주기 추정의 자기상관 점수.
		float PeriodScore = 0.0f;
		/// 주기 추정 성공 여부. false 여도 필터는 하한 파라미터로 동작한다.
		bool PeriodValid = false;

		/// 전극 피크-밸리 대비의 중앙값. 노이즈 레벨 유도의 기준이 된다.
		float PeakValleyContrast = 0.0f;
		float MeanPeakValleyContrast = 0.0f;
		/// 대비를 구하지 못해 프로파일 잔차 기반 폴백을 사용했는지 여부.
		bool ContrastFromFallback = false;

		/// 세로 방향 필터 강도 전이 구간. 배터리 영역과 공기 영역을 가른다.
		int BeginY = 0;
		int EndY = 0;
		/// 배터리(젤리롤)가 영상 상단에 있는지 여부.
		bool BatteryOnTop = true;

		/// 입력 영상의 극성. true 면 감쇠 영상(배터리=밝음)이다.
		bool AttenuationImage = true;
		/// 주기에서 유도한 패치 X 반경.
		int PatchRadiusX = 15;

		/// 필터를 적용할 수 있는 구조를 찾았는지 여부. false 이면 필터는 항등 통과한다.
		bool Filterable = false;

		/// 전극 스트라이프의 기울기(픽셀/행). y 가 1 증가할 때 스트라이프가 x 방향으로 이동하는 양이다.
		/// 필터는 세로 탐색 창을 이 기울기만큼 시어(shear)해 기울어진 전극을 따라간다. 0 이면 수직이다.
		float TiltX = 0.0f;

		/// 패치 Y 반경. 세로 방향 패치 높이는 2·PatchRadiusY+1 이다.
		/// 기본 2. 1 로 줄이면 커널 비용이 약 5/3 줄지만 평탄 영역의 잡음 저감이 다소 약해진다.
		/// 속도가 더 필요한 곳에서만 명시적으로 낮춘다.
		int PatchRadiusY = 2;
	};

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageBatteryDenoiser
	{
	public:
		static RgPoint2f estimateAxiclearCenter(Image<T, 2>* src);
		static ImageBatteryAxiClearProfile estimateAxiclearProfile(Image<T, 2>* src, const RgPoint2f& center = RgPoint2f());
		static ImageBatteryAxiClearParameter estimateAxiclearParameter(Image<T, 2>* src, const RgPoint2f& center = RgPoint2f());

		///-------------------------------------------------------------------------------------------------
		/// @param maxAngleDegree
		///        접선(원주) 방향 탐색 호의 상한 각도. 접선 방향 변화량이 낮은 영역(링 내부)에서만
		///        이 각도까지 확장되며, 전극 끝단처럼 급변하는 영역은 5도로 자동 제한된다(적응 맵).
		/// @param tangentialSpacingPx
		///        적응 맵이 접선 방향 변화량을 측정하는 호 간격(픽셀). 전극 주기에서 유도하는 것을
		///        권장하며(파라미터 오버로드가 자동 전달), 기본값 16은 주기 미상 시의 폴백이다.
		static void imageAxiclear(Image<T, 2>* src,
			Image<T, 2>* dst,
			int window_rad_x,
			int window_rad_y,
			int patch_rad,
			float noiseLevel,
			const RgPoint2f& center,
			Stream* s,
			float maxAngleDegree = 10.0f,
			float tangentialSpacingPx = 16.0f);

		static void imageAxiclear(
			Image<T, 2>* src,
			Image<T, 2>* dst,
			const ImageBatteryAxiClearParameter& parameter,
			float denoiseStrength,
			float smoothingRange,
			Stream* s);
		
		static void imageVertclear(
			Image<T, 2>* src,
			Image<T, 2>* dst,
			int window_rad_x,
			int window_rad_y,
			float minNoiseLevel,
			float maxNoiseLevel,
			bool attenuationImage,
			Stream* s);

		///-------------------------------------------------------------------------------------------------
		/// @brief 입력 영상에서 VertClear 필터 파라미터를 자동으로 추정한다.
		/// @details 배터리 밴드를 64행 부분밴드로 나눠 각각의 열평균 프로파일을 전극 끝 쪽부터 위상 정렬하며
		///          누적한 프로파일에서 전극 주기와 피크-밸리 대비를 잰다. 전극 스트라이프가 수 도 기울어
		///          있어도 대비가 씻기지 않는다.
		/// @param attenuationImage 입력 극성. true 면 감쇠 영상(배터리=밝음)이다.
		static ImageBatteryVertClearParameter estimateVertclearParameter(
			Image<T, 2>* src,
			bool attenuationImage = true);

		///-------------------------------------------------------------------------------------------------
		/// @brief 추정된 파라미터로 VertClear 필터를 적용한다.
		/// @param denoiseStrength 잡음 저감 강도(0~1). 클수록 강하게 평활한다.
		/// @param smoothingRange  평활 범위(0~1). 클수록 넓은 세로 구간을 참조한다.
		static void imageVertclear(
			Image<T, 2>* src,
			Image<T, 2>* dst,
			const ImageBatteryVertClearParameter& parameter,
			float denoiseStrength,
			float smoothingRange,
			Stream* s);
	};
}





template <typename T>
void rgImageBatteryAxiClear(
	rg::Image<T, 2>* src,
	rg::Image<T, 2>* dst,
	const rg::ImageBatteryAxiClearParameter& parameter,
	float denoiseStrength = 0.5f,
	float smoothingRange = 0.5f,
	rg::Stream* s = nullptr)
{
	rg::ImageBatteryDenoiser<T>::imageAxiclear(src, dst, parameter, denoiseStrength, smoothingRange, s);
}



/**
 * @ingroup IPFunction
 * @brief 원통형 배터리 단면 영상의 잡음을 저감하기 위한 AxiClear 필터를 적용한다.
 *
 * 본 함수는 원통형 배터리 단면 영상에서 중심을 기준으로 형성되는
 * 전극의 방사형 구조를 고려하여 잡음을 감소시키는 AxiClear 필터를 적용한다.
 *
 * 배터리 단면에 특화된 구조 보존 특성을 가지며,
 * 일반적인 2D 평면 필터에 비해 반복적인 층 구조를 보다 안정적으로 유지하도록
 * 설계된 전용 필터이다.
 *
 * @tparam T
 *         영상의 픽셀 타입 (예: uint8, uint16, float 등)
 *
 * @param src
 *        입력 영상 포인터.
 *        원통형 배터리의 단면 영상이 입력으로 주어져야 한다.
 *
 * @param dst
 *        출력 영상 포인터.
 *        필터링 결과가 저장되며, src와 동일한 크기를 가져야 한다.
 *
 * @param window_rad_x
 *        필터 적용 시 고려되는 주변 영역의 범위를 제어하는 파라미터.
 *        값이 클수록 넓은 영역을 참고하여 잡음을 저감한다.
 *
 * @param window_rad_y
 *        방사형 구조를 따라 탐색하는 범위를 제어하는 파라미터.
 *        값이 클수록 더 넓은 구조를 고려한 처리가 수행된다.
 *
 * @param patch_rad
 *        국소 구조를 분석하는 단위 크기를 제어하는 파라미터.
 *        값이 클수록 구조 보존 효과는 증가하나 연산 비용이 증가할 수 있다.
 *
 * @param noiseLevel
 *        입력 영상의 노이즈 강도를 나타내는 파라미터.
 *        값이 클수록 더 강한 잡음 저감 효과가 적용된다.
 *
 * @param center
 *        이미지 상에서 원통형 배터리의 중심 좌표.
 *        방사형 구조를 정의하는 기준점으로 사용되며,
 *        필터의 성능에 매우 중요한 영향을 미치는 파라미터이다.
 *
 *        (0,0)이 전달될 경우, 필터 내부에서 배터리 중심을 자동으로 검출한다.
 *        보다 정밀한 제어가 필요한 경우,
 *        외부에서 정확한 중심 좌표를 직접 전달하는 것을 권장한다.
 *
 * @param s
 *        연산에 사용할 스트림 객체.
 *        병렬 또는 비동기 실행 환경에서 사용될 수 있다.
 *
 * @note
 * - center 좌표의 정확도는 필터 성능에 직접적인 영향을 미친다.
 * - 자동 검출된 중심은 일반적인 경우에 대해 안정적으로 동작하지만,
 *   배터리 위치가 치우쳐 있거나 영상 품질이 낮은 경우
 *   외부에서 중심 좌표를 명시적으로 지정하는 것이 바람직하다.
 *
 * @warning
 * - 잘못된 center 좌표가 전달될 경우
 *   방사형 구조 가정이 깨져 아티팩트가 발생할 수 있다.
 */

template <typename T>
void rgImageBatteryAxiClear(
	rg::Image<T, 2>* src, 
	rg::Image<T, 2>* dst, 
	int window_rad_x, 
	int window_rad_y, 
	int patch_rad, 
	float noiseLevel, 
	const RgPoint2f& center = RgPoint2f(), 
	rg::Stream* s = nullptr)
{
	rg::ImageBatteryDenoiser<T>::imageAxiclear(src, dst, window_rad_x, window_rad_y, patch_rad, noiseLevel, center, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief 각형·파우치형 배터리 단면 영상의 잡음을 저감하기 위한 VertClear 필터를 적용한다.
///
/// 전극이 세로 방향으로 연속된다는 성질을 이용해, 세로로 긴 탐색 창에서 유사한 패치를 찾아 평균한다.
/// 탐색 창 크기와 잡음 레벨은 @p parameter 에 담긴 전극 주기·대비로부터 자동 유도되므로
/// 해상도나 전극 간격이 다른 영상에도 그대로 적용할 수 있다.
///
/// @param parameter        rgEstimateBatteryVertClearParameter 로 추정한 필터 파라미터.
/// @param denoiseStrength  잡음 저감 강도(0~1). 클수록 강하게 평활한다.
/// @param smoothingRange   평활 범위(0~1). 클수록 넓은 세로 구간을 참조한다.
///
/// @note 구조(전극 주기·대비)를 찾지 못하면 필터를 적용하지 않고 입력을 그대로 출력한다.
template <typename T>
void rgImageBatteryVertClear(
	rg::Image<T, 2>* src,
	rg::Image<T, 2>* dst,
	const rg::ImageBatteryVertClearParameter& parameter,
	float denoiseStrength = 0.5f,
	float smoothingRange = 0.5f,
	rg::Stream* s = nullptr)
{
	rg::ImageBatteryDenoiser<T>::imageVertclear(src, dst, parameter, denoiseStrength, smoothingRange, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief 입력 영상에서 VertClear 필터 파라미터를 추정한다.
/// @param attenuationImage 입력 극성. true 면 감쇠 영상(배터리=밝음)이다.
template <typename T>
rg::ImageBatteryVertClearParameter rgEstimateBatteryVertClearParameter(
	rg::Image<T, 2>* src,
	bool attenuationImage = true)
{
	return rg::ImageBatteryDenoiser<T>::estimateVertclearParameter(src, attenuationImage);
}

///-------------------------------------------------------------------------------------------------
/// @param attenuationImage
///        입력 영상의 극성. true 면 감쇠 영상(배터리=밝음, 공기=어두움) 규약으로 동작한다.
///        false 면 intensity 영상(공기=밝음) 규약으로 위치 판정·경계 검출·필터 강도 맵을 반전해 적용한다.
template <typename T>
void rgImageBatteryVertClear(
	rg::Image<T, 2>* src,
	rg::Image<T, 2>* dst,
	int window_rad_x,
	int window_rad_y,
	float minNoiseLevel,
	float maxNoiseLevel,
	bool attenuationImage = true,
	rg::Stream* s = nullptr)
{
	rg::ImageBatteryDenoiser<T>::imageVertclear(src, dst, window_rad_x, window_rad_y, minNoiseLevel, maxNoiseLevel, attenuationImage, s);
}
