#pragma once
#include "XrayVoxelDataObject.h"
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

/** @brief MC 기반 QA 합성 촬영과 검출기 응답. */
namespace qasim
{
	/** @brief 촬영 영상의 QA 역할. */
	enum class Role
	{
		Flat, ///< 균일 조사.
		Edge, ///< Slanted Edge.
		Wire, ///< Duplex Wire.
		LowContrast, ///< 저대비 PMMA 단차.
		Dark, ///< 무조사 암영상.
		Exposure, ///< FFC 상대 노출 단계.
		LagOn, ///< Lag 기준 ON 조사.
		LagOff ///< 조사 종료 후 잔류 영상.
	};
	/** @brief 요청 촬영 조건과 독립된 선원의 실제 상태.
	 * @details Geant4의 균일 원판 초점을 사용하며 크기는 직경이다. */
	struct SourceState
	{
		double relativeOutputScale = 1.0; ///< 기준 대비 광자 출력 배율, 양수.
		double focalSpotSizeMm = 0.5; ///< 균일 원판 직경(mm), 양수.
	};
	/** @brief 모든 촬영에 적용하는 검출기 응답.
	 * @details gain은 기준 open field에서 한 번 교정하고 열화 시점에서 유지한다. */
	struct DetectorState
	{
		double gainDnPerEnergy = 1.0; ///< 누적 에너지 단위당 DN. 프레임별 정규화 금지.
		double gaussianSigmaMm = 0.05; ///< 검출기 Gaussian 표준편차(mm).
		double offsetDn = 100.0; ///< 암전류 기준 DN.
		double electronicSigmaDn = 2.0; ///< 전자잡음 표준편차(DN).
		double lagAmplitude = 0.01; ///< 조사 종료 직후 잔류 신호 비율.
		double lagTauMs = 50.0; ///< 잔류 신호 시정수(ms).
	};
	/** @brief 재현 가능한 촬영 프로토콜과 장비 상태.
	 * @details 기본값은 pilot용이며 교정되지 않은 gain을 production 값으로 주장하지 않는다. */
	struct Config
	{
		std::string stateId = "S01"; ///< 장비 시점 식별자.
		std::string protocolId = "qa-s01-v1"; ///< 열화값과 seed를 포함하지 않는 비교 프로토콜.
		double requestedKvp = 80.0; ///< 요청 관전압(kVp), spectrum과 일치시켜야 한다.
		double requestedMas = 1.0; ///< 요청 노출(mAs), 절대 fluence 교정값이 아니다.
		std::uint64_t referencePhotons = 1000000; ///< 기준 상대 노출 1의 광자수.
		std::uint64_t batchPhotons = 1000000; ///< Geant4 1회 run의 최대 광자수.
		unsigned width = 1024; ///< 검출기 가로 픽셀수.
		unsigned height = 1024; ///< 검출기 세로 픽셀수.
		double pitchMm = 0.1; ///< 정방 픽셀 pitch(mm).
		double sourceObjectDistanceMm = 600; ///< 선원에서 팬텀 중심까지 거리(mm).
		double sourceDetectorDistanceMm = 900; ///< 선원에서 검출기까지 거리(mm).
		double edgeSpacingMm = 0.02; ///< Edge isotropic 복셀 pitch(mm).
		double wireSpacingMm = 0.01; ///< Wire isotropic 복셀 pitch(mm).
		double edgeThicknessMm = 1; ///< Steel Edge 두께(mm).
		double phantomAngleDeg = 5; ///< detector 평면 내 Edge/Wire 회전(deg).
		double wireLengthMm = 10; ///< Wire 길이(mm).
		double wireSupportThicknessMm = 1; ///< PMMA Wire 지지체 두께(mm).
		double lowContrastBaseMm = 10; ///< PMMA 기본 두께(mm).
		double lowContrastStepMm = 1; ///< 추가 PMMA 단차(mm).
		std::uint64_t maximumVoxels = 2000000000; ///< 팬텀별 label voxel 상한(1..INT_MAX); 가용 RAM도 할당 전에 검사한다.
		long seed = 821; ///< 양의 재현 seed.
		SourceState source; ///< 해당 시점의 선원 상태.
		DetectorState detector; ///< 해당 시점의 검출기 상태.
	};
	/** @brief 개별 촬영과 적분 구간.
	 * @details 시간은 상대 시간이며 OFF 기준은 0ms이다. */
	struct Shot
	{
		std::string id; ///< dataset 내 촬영 역할 식별자(예: flat-1).
		std::string acquisitionId; ///< 실제 촬영 생성 시 부여하는 UUIDv4; QA 재조회에서 유지한다.
		Role role = Role::Flat; ///< QA 역할.
		double relativeExposure = 1; ///< 요청 상대 노출.
		unsigned repeat = 0; ///< 동일 조건의 독립 반복 번호(0부터).
		long seed = 1; ///< 독립 MC 및 전자잡음 seed.
		double startMs = 0; ///< OFF 기준 적분 시작(ms).
		double endMs = 10; ///< OFF 기준 적분 종료(ms).
	};
	/** @brief 완성된 한 촬영의 uint16 영상.
	 * @details pixels는 행 우선이며 MC 원본을 소유하지 않는다. */
	struct Frame
	{
		Shot shot; ///< 촬영 descriptor.
		std::uint64_t photons = 0; ///< 실제 MC 광자수(암영상·Lag OFF는 0).
		std::vector<std::uint16_t> pixels; ///< 반올림·클리핑한 DN.
	};
	/** @brief 취소 predicate. true이면 결과를 게시하지 않는다. */
	using Cancel = std::function<bool()>;
	/** @brief 완료 촬영수 기반 진행률(0~1) callback. */
	using Progress = std::function<void(double)>;
	/** @brief 실제 MC 에너지 누적 영상과 내부 진행률 callback. */
	using Transport = std::function<std::vector<float>(const Config&, const Shot&, std::uint64_t, const Progress&)>;

	/** @brief 촬영 및 장비 설정을 검사한다.
	 *
	 * @param config 검사할 설정.
	 * @throws std::invalid_argument 범위·유한성·필수값이 잘못되었다. */
	RIGELSIM_API void validate(const Config& config);
	/** @brief 기준 광자수에 요청 노출과 선원 출력비를 곱해 반올림한다.
	 *
	 * @param config 기준 광자수와 선원 상태.
	 * @param relativeExposure 양의 요청 상대노출.
	 *
	 * @return 1 이상의 실제 광자수.
	 * @throws std::invalid_argument 잘못된 배율 또는 반올림 결과 0.
	 *
	 * @throws std::overflow_error uint64 범위를 벗어난다. */
	RIGELSIM_API std::uint64_t photonCount(const Config& config, double relativeExposure);
	/** @brief 58개 독립 촬영 descriptor를 생성한다.
	 *
	 * @param seed 양의 기준 seed.
	 * @return 순서가 고정된 58개 descriptor; acquisitionId는 acquire가 부여한다.
	 *
	 * @throws std::invalid_argument seed가 양수가 아니다. */
	RIGELSIM_API std::vector<Shot> makeS01(long seed);
	/** @brief role의 안정된 저장 문자열을 반환한다.
	 *
	 * @param role 촬영 역할.
	 * @return 정적 문자열.
	 * @throws std::invalid_argument 정의되지 않은 enum 값. */
	RIGELSIM_API const char* roleName(Role role);
	/** @brief 지수 잔류 신호의 적분 평균 비율을 계산한다.
	 *
	 * @param a OFF 이후 적분 시작(ms), 0 이상.
	 * @param b 적분 종료(ms), a보다 커야 한다.
	 *
	 * @param amplitude 초기 잔류 비율(0~1).
	 * @param tau 양의 시정수(ms).
	 *
	 * @return 평균 잔류 비율.
	 * @throws std::invalid_argument 비유한 또는 범위 밖 입력. */
	RIGELSIM_API double lagFraction(double a, double b, double amplitude, double tau);
	/** @brief 에너지 영상에 blur 1회·고정 gain·전자잡음·offset·u16 변환을 적용한다.
	 * @details 추가 Poisson 잡음이나 프레임별 정규화가 없다. 가장자리 blur는 clamp 경계조건을 사용한다.
	 *
	 * @param energy 행 우선 누적 에너지.
	 * @param width 가로 픽셀수.
	 * @param height 세로 픽셀수.
	 *
	 * @param pitchMm 정방 픽셀 간격(mm).
	 * @param detector 고정 gain과 검출기 상태.
	 * @param seed 전자잡음 seed.
	 *
	 * @return 입력과 같은 크기의 DN 영상.
	 * @throws std::invalid_argument 크기·상태 또는 픽셀의 유한성이 잘못되었다. */
	RIGELSIM_API std::vector<std::uint16_t> applyDetector(const std::vector<float>& energy,
		unsigned width, unsigned height, double pitchMm, const DetectorState& detector, long seed);
	/** @brief 최소 bounding volume의 재질 label 팬텀을 생성한다.
	 * @details 메모리 상한을 할당 전에 검사한다. Flat 계열은 작은 공기 voxel을 사용한다.
	 *
	 * @param config 팬텀 형상·pitch·메모리 한도.
	 * @param role 생성할 팬텀 역할.
	 *
	 * @param cancel 선택적 취소 predicate.
	 * @return host label 영상과 ordered material 이름의 소유 객체.
	 *
	 * @throws std::length_error 메모리 또는 복셀수 한도를 초과한다.
	 * @throws std::runtime_error 취소되었다. */
	RIGELSIM_API XrayVoxelDataObjectPtr makePhantom(const Config& config, Role role, const Cancel& cancel = {});
	/** @brief 동일 검출기 조건의 Geant4 에너지 누적 촬영을 수행한다.
	 * @details 필터가 이미 반영된 CSV를 그대로 사용한다. MC 자체 detector blur는 None이다.
	 *
	 * @param config 촬영 설정.
	 * @param shot 역할과 독립 seed.
	 * @param photons 실제 광자수.
	 *
	 * @param spectrumPath spectrum CSV 경로.
	 * @param cancel 선택적 취소 predicate.
	 *
	 * @param progress 선택적 0~1 진행률 callback.
	 * @return 행 우선 float 누적 에너지 영상.
	 *
	 * @throws std::invalid_argument 잘못된 설정·스펙트럼 또는 100만 batch 초과.
	 *
	 * @throws std::runtime_error MC 실패·취소·출력 크기 불일치. 부분 영상은 반환하지 않는다. */
	RIGELSIM_API std::vector<float> transport(const Config& config, const Shot& shot,
		std::uint64_t photons, const rg::String& spectrumPath, const Cancel& cancel = {}, const Progress& progress = {});
}
