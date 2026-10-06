#pragma once
#include "RigelViz/RgGraphicCollection.h"			// RIGELVIZ_API, GraphicCollectionPtr, rgba
// 배포 헤더 규칙: 등록 모듈에서는 공개 헤더만 include 한다(내부 Transform 계층은 cpp 전용).
#include "RigelRegistration/RgRegistrationDef.h"		// CorrespondenceDirectionType
#include "RigelRegistration/RgRegistrationResult.h"	// RegistrationResult
#include "RigelCore/RgPointSet.h"					// RgPointSet2 (PointSet<float,2>)
#include "RigelCore/RgImage.h"						// RgImage2rgbaPtr, RgImage2fPtr, RgImage2f




namespace rg
{
	// 배포 헤더 규칙: 내부 Transform 계층 헤더를 include 하지 않고 전방 선언만 둔다.
	// shared_ptr 파라미터로만 쓰므로 불완전 타입으로 충분하다.
	template <typename T, uint InputDim, uint OutputDim>
	class Transform;

	namespace viz
	{
		/// @ingroup VizEnum
		/// @brief `RegistrationOverlayMode` 열거형은 이미지 정합 결과를 겹쳐 그리는 합성 방식을 선택합니다.
		enum class RegistrationOverlayMode
		{
			FalseColor,		///< fixed는 R 채널, 워프된 moving은 G 채널로 합성합니다.
			Checkerboard,	///< fixed와 워프된 moving을 타일 교차 체커보드로 합성합니다.
			AbsDiff			///< 절대 차 영상을 Rainbow 히트맵으로 표시합니다.
		};

		/// @ingroup VizClass
		/// @brief `RegistrationVizOptions` 구조체는 점집합 정합 시각화의 표시 옵션을 담습니다.
		struct RegistrationVizOptions
		{
			/// @brief 공분산 타원 스케일(n-시그마). 기본 3σ.
			float sigmaScale = 3.0f;
			/// @brief 이 Huber 가중치 미만이면 이상치 대응으로 강조합니다. 기본 0.5.
			float outlierWeightThreshold = 0.5f;
			/// @brief true면 대응을 화살표로, false면 선분으로 그립니다. 기본 선분.
			bool useArrowsForCorrespondence = false;
			/// @brief 공분산이 있을 때 translation 공분산 타원을 그립니다. 기본 true.
			bool drawCovarianceEllipse = true;
			/// @brief 잔차 컬러맵 최소값. 음수면 자동(잔차 최소).
			float residualColorMin = -1.0f;
			/// @brief 잔차 컬러맵 최대값. 음수면 자동(잔차 최대).
			float residualColorMax = -1.0f;
			/// @brief 점 반지름(픽셀).
			float pointRadius = 2.0f;
			/// @brief 빈 캔버스 렌더 시 점 주위 여백(픽셀).
			float canvasMargin = 10.0f;
			/// @brief 변환된 내부 fixed 점 색상.
			rgba fixedPointColor = rgba(80, 160, 255, 255);
			/// @brief 내부 moving 점 색상.
			rgba movingPointColor = rgba(255, 200, 60, 255);
			/// @brief 이상치 대응 선 색상.
			rgba outlierColor = rgba(230, 30, 30, 255);
			/// @brief 공분산 타원 선 색상.
			rgba covarianceEllipseColor = rgba(180, 60, 220, 255);
		};

		/// @ingroup VizClass
		/// @brief `RegistrationVizStatus` 구조체는 어떤 시각화 요소가 실제로 생성되었는지(우아한 축퇴 여부)를 보고합니다.
		struct RegistrationVizStatus
		{
			/// @brief getTransform()을 Transform<float,2,2>로 다운캐스트하는 데 성공했는지 여부.
			bool transformResolved = false;
			/// @brief 진단 대응(대응·잔차)이 존재하여 그려졌는지 여부.
			bool hasCorrespondence = false;
			/// @brief 공분산 타원이 그려졌는지 여부.
			bool hasCovarianceEllipse = false;
			/// @brief translation 슬롯을 식별하여 공분산 부분행렬을 얻었는지 여부.
			/// 	   사용자 주입 transform, 그리고 MovingToFixed + Rigid(역변환이 concrete 타입으로
			/// 	   노출되지 않는 경우)에서는 false가 되어 타원이 생략됩니다(v1 제약).
			bool translationSlotIdentified = false;
			/// @brief 그려진 내부 fixed(변환) 점 개수.
			size_t numFixedPoints = 0;
			/// @brief 그려진 내부 moving 점 개수.
			size_t numMovingPoints = 0;
			/// @brief 그려진 대응 선(또는 화살표) 개수.
			size_t numCorrespondenceLines = 0;
			/// @brief 결과가 실제로 사용한 내부 최적화 방향.
			CorrespondenceDirectionType directionUsed = CorrespondenceDirectionType::FixedToMoving;
			/// @brief 그려진 점들의 경계 상자(그리기 공간 좌표).
			float minX = 0.0f;
			/// @brief 그려진 점들의 경계 상자(그리기 공간 좌표).
			float minY = 0.0f;
			/// @brief 그려진 점들의 경계 상자(그리기 공간 좌표).
			float maxX = 0.0f;
			/// @brief 그려진 점들의 경계 상자(그리기 공간 좌표).
			float maxY = 0.0f;
		};


		///-------------------------------------------------------------------------------------------------
		/// @ingroup VizFunction
		/// @brief 2D 점집합 정합 결과를 내부 moving 그리기 공간에 시각화하는 그래픽을 만듭니다.
		/// 		그리기 공간은 내부 moving 공간입니다. 내부 fixed 점들은 내부 최적화 변환으로 옮겨져
		/// 		(T(fixed)) 내부 moving 점들과 함께 그려지므로, 대응 선의 길이가 잔차 정의
		/// 		‖T(fᵢ) − m_j‖와 정확히 일치합니다. 내부 fixed/moving 역할은 결과의
		/// 		getCorrespondenceDirectionUsed()에 따라 사용자 fixed/moving 인자에 매핑됩니다
		/// 		(MovingToFixed면 내부 fixed = 사용자 moving).
		///
		/// 		우아한 축퇴: 진단 대응(getDiagCorrespondence)이 비어 있으면(Release / Powell / opt-out)
		/// 		점만 그리고 대응·잔차는 생략합니다. 공분산(getParameterCovariance)이 비어 있거나
		/// 		translation 슬롯을 식별하지 못하면(사용자 주입 transform 등) 타원을 생략합니다.
		/// 		getTransform()을 선형 변환으로 다운캐스트하지 못하면 내부 fixed 점을 변환 없이 그립니다.
		/// 		실제로 생성된 요소는 outStatus로 보고합니다.
		///
		/// 		알려진 제약(v1): MovingToFixed 방향 + TranslationRotation(Rigid) 결과에서는
		/// 		getTransform()이 역변환 생성 경로상 concrete 타입이 아닌 기본 MatrixBasedTransform으로
		/// 		노출되어 translation 슬롯 식별에 실패하고 공분산 타원이 생략됩니다(틀린 그림이 아니라
		/// 		관측 가능한 축퇴 — outStatus->translationSlotIdentified == false).
		///
		/// 		대응·잔차·가중치 진단은 Debug 빌드에서 setDebugCorrespondenceDiagEnabled(true)와 함께
		/// 		LM/ClosedForm 경로로 정합했을 때만 채워집니다. 공분산은 LM 경로에서
		/// 		setCovarianceEstimationEnabled(true)일 때만 채워집니다.
		///
		/// @param	result	The registration result (must not be null).
		/// @param	fixed	The user fixed point set (must not be null).
		/// @param	moving	The user moving point set (must not be null).
		/// @param	options	The visualization options.
		/// @param	outStatus	(Optional) receives which elements were produced.
		///
		/// @return	A graphic collection in the internal-moving drawing space (pixel index coordinates).
		RIGELVIZ_API GraphicCollectionPtr rgBuildPointSetRegistrationGraphics(
			const RegistrationResult<2>* result,
			RgPointSet2* fixed,
			RgPointSet2* moving,
			const RegistrationVizOptions& options = RegistrationVizOptions(),
			RegistrationVizStatus* outStatus = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup VizFunction
		/// @brief 점집합 정합 그래픽을 자동 크기의 빈 캔버스에 렌더링합니다(OpenGL offscreen).
		/// 		캔버스 크기는 그려지는 점 범위에 여백을 더해 결정합니다. 캔버스 원점은 (0,0)으로
		/// 		고정되므로(픽셀 인덱스 공간 규약) 음수 좌표에 있는 점은 잘릴 수 있습니다. 음수 좌표
		/// 		점집합은 배경 이미지 오버로드를 쓰거나 좌표를 미리 시프트하십시오.
		///
		/// @param	result	The registration result.
		/// @param	fixed	The user fixed point set.
		/// @param	moving	The user moving point set.
		/// @param	options	The visualization options.
		/// @param	memType	The memory type of the rendered image.
		///
		/// @return	A rendered RGBA image.
		RIGELVIZ_API RgImage2rgbaPtr rgRenderPointSetRegistration(
			const RegistrationResult<2>* result,
			RgPointSet2* fixed,
			RgPointSet2* moving,
			const RegistrationVizOptions& options = RegistrationVizOptions(),
			RgMemType memType = RgMemHost);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup VizFunction
		/// @brief 점집합 정합 그래픽을 배경 이미지 위에 렌더링합니다(OpenGL offscreen).
		///
		/// @param	result	The registration result.
		/// @param	fixed	The user fixed point set.
		/// @param	moving	The user moving point set.
		/// @param	background	The background image (windowed for display).
		/// @param	windowMin	The display window minimum.
		/// @param	windowMax	The display window maximum.
		/// @param	options	The visualization options.
		///
		/// @return	A rendered RGBA image.
		RIGELVIZ_API RgImage2rgbaPtr rgRenderPointSetRegistration(
			const RegistrationResult<2>* result,
			RgPointSet2* fixed,
			RgPointSet2* moving,
			RgImage2fPtr background,
			float windowMin,
			float windowMax,
			const RegistrationVizOptions& options = RegistrationVizOptions());

		///-------------------------------------------------------------------------------------------------
		/// @ingroup VizFunction
		/// @brief fixed 이미지와, 결과 변환으로 워프한 moving 이미지를 겹쳐 그린 오버레이를 만듭니다.
		/// 		moving을 result->getImageWarpTransform()(fixed→moving)으로 fixed 격자에 워프한 뒤
		/// 		mode에 따라 합성합니다. 두 입력의 크기가 다르거나, 워프 변환이 float 2D 변환
		/// 		인터페이스로 다운캐스트되지 않거나, 워프가 실패하면 예외를 던집니다. 선형 변환뿐
		/// 		아니라 비선형 변위장 변환도 지원합니다(워프는 각 변환의 transformImage에 위임).
		/// 		fixed와 moving은 동일한 크기·기하여야 합니다(v1 제약, host 계산).
		///
		/// 		워프에 쓰는 변환은 getTransform()이 아니라 getImageWarpTransform()입니다. 두 값은
		/// 		대부분 같지만, 결과 변환이 이미지 워프에 필요한 성분을 일부러 제외하는 경로에서는
		/// 		다릅니다. PointSetNonRigidRegistration에 setInitialTransform()으로 초기 선형변환을
		/// 		주입하면 getTransform()은 초기변환을 뺀 순수 변위장이고, getImageWarpTransform()이
		/// 		초기변환까지 합성한 변환입니다. 워프 변환을 만들 수 없는 결과(합성 불가한 비선형
		/// 		초기변환 등)는 조용히 어긋난 오버레이를 만드는 대신 예외로 거부합니다.
		///
		/// @param	fixed	The fixed image.
		/// @param	moving	The moving image (warped onto the fixed grid).
		/// @param	result	The registration result (its image warp transform warps moving).
		/// @param	mode	The overlay compositing mode.
		/// @param	windowMin	The display window minimum used to map intensities.
		/// @param	windowMax	The display window maximum used to map intensities.
		/// @param	checkerboardTileSize	The tile size for the Checkerboard mode (pixels).
		///
		/// @return	A composited RGBA overlay image.
		RIGELVIZ_API RgImage2rgbaPtr rgBuildImageRegistrationOverlay(
			RgImage2f* fixed,
			RgImage2f* moving,
			const RegistrationResult<2>* result,
			RegistrationOverlayMode mode,
			float windowMin,
			float windowMax,
			uint checkerboardTileSize = 16);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup VizFunction
		/// @brief 워프 변환을 직접 지정해 이미지 정합 오버레이를 만듭니다.
		/// 		RegistrationResult를 거치지 않고, 호출자가 직접 만들거나 합성한 fixed→moving 변환으로
		/// 		moving을 fixed 격자에 워프합니다. 합성 방식·예외 조건·크기 제약은 RegistrationResult
		/// 		오버로드와 같습니다.
		///
		/// 		정합 결과를 그대로 그릴 때는 RegistrationResult 오버로드를 쓰십시오. 이 오버로드는
		/// 		변환을 직접 다루는 경우(여러 변환을 합성했거나, 정합 결과가 없는 변환을 검증할 때)를
		/// 		위한 것입니다.
		///
		/// @param	fixed	The fixed image.
		/// @param	moving	The moving image (warped onto the fixed grid).
		/// @param	warpTransform	The fixed→moving transform used to warp moving (must not be null).
		/// @param	mode	The overlay compositing mode.
		/// @param	windowMin	The display window minimum used to map intensities.
		/// @param	windowMax	The display window maximum used to map intensities.
		/// @param	checkerboardTileSize	The tile size for the Checkerboard mode (pixels).
		///
		/// @return	A composited RGBA overlay image.
		RIGELVIZ_API RgImage2rgbaPtr rgBuildImageRegistrationOverlay(
			RgImage2f* fixed,
			RgImage2f* moving,
			const std::shared_ptr<Transform<float, 2, 2>>& warpTransform,
			RegistrationOverlayMode mode,
			float windowMin,
			float windowMax,
			uint checkerboardTileSize = 16);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup VizFunction
		/// @brief translation 공분산(2×2 대칭)을 타원의 (반축, 각)으로 변환하는 독립 헬퍼입니다.
		/// 		[[sxx, sxy],[sxy, syy]]의 2×2 대칭 폐형식 고유분해로 고유값 λ₁≥λ₂와 주축 각을 구하고,
		/// 		반축 길이 = sigmaScale·√λ, 주축 각(도)을 돌려줍니다. GraphicEllipse의 size는 지름이므로
		/// 		타원 size = 2×반축으로 지정해야 합니다. 공분산이 유한하지 않거나 음의 정부호이면 false를
		/// 		돌려줍니다(작은 음수 고유값은 0으로 클램프). sigmaScale이 0 이하이면 false를 돌려줍니다.
		///
		/// @param	sxx	The translation covariance (0,0) entry.
		/// @param	sxy	The translation covariance (0,1)=(1,0) entry.
		/// @param	syy	The translation covariance (1,1) entry.
		/// @param	sigmaScale	The n-sigma scale.
		/// @param	outSemiMajor	Receives the major semi-axis length (sigmaScale·√λ₁).
		/// @param	outSemiMinor	Receives the minor semi-axis length (sigmaScale·√λ₂).
		/// @param	outAngleInDegree	Receives the major-axis angle in degrees.
		///
		/// @return	True when a valid ellipse was produced.
		RIGELVIZ_API bool rgCovarianceToEllipse(
			float sxx, float sxy, float syy, float sigmaScale,
			float& outSemiMajor, float& outSemiMinor, float& outAngleInDegree);
	}
}
