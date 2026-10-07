#pragma once
#include "QaSimulation.h"
#include "RigelPipeline/RgPipelineImageProvider.h"

namespace qasim
{
	/** @brief 한 번의 독립 실행에서 생성한 S01 데이터셋.
	 * @details runtime-only 데이터로 copy/package에 자동 직렬화하지 않는다. */
	struct Dataset
	{
		Config config; ///< 사용한 프로토콜과 장비 상태.
		std::string generation; ///< 실행마다 새로 생성되는 UUID.
		std::string offTimeUtc; ///< Lag 종료 기준 UTC ISO8601.
		std::string spectrumBytes; ///< 실제 사용한 CSV 원본 bytes.
		std::string spectrumHash; ///< CSV SHA256.
		double lagReferenceVariance = 0; ///< 별도 MC 2회로 추정한 픽셀당 에너지 평균의 평균 분산.
		std::vector<Frame> frames; ///< 58개 최종 uint16 영상. 완료 전에는 게시하지 않는다.
	};
	/** @brief 검증된 저장 데이터셋의 file provider와 metadata.
	 * @details 영상은 기존 provider가 필요할 때 읽는다. 별도 raw reader를 사용하지 않는다. */
	struct LoadedDataset
	{
		Dataset metadata; ///< 픽셀 버퍼를 제외한 데이터셋 설정과 촬영 목록.
		rg::PipelineImage2DProviderPtr provider; ///< 파일 기반 lazy provider.
	};
	/** @brief 독립 MC 반복과 별도 Lag reference 2회로 S01을 생성한다.
	 * @details transport callback은 testing seam이며 실제 실행은 qasim::transport를 사용한다.
	 * 취소/실패는 예외로 반환하고 부분 데이터셋은 반환하지 않는다.
	 *
	 * @param config 공통 설정.
	 * @param spectrumBytes 실제 사용한 CSV bytes.
	 *
	 * @param transport 소유권을 반환하는 에너지 영상 callback.
	 * @param cancel 선택적 취소 predicate.
	 *
	 * @param progress 기대값 촬영을 포함하는 전체 진행률.
	 * @return 새로운 UUID generation의 완료 데이터셋.
	 *
	 * @throws std::exception 입력·MC·검출기 응답 실패 또는 취소. */
	RIGELSIM_API Dataset acquire(const Config& config, const std::string& spectrumBytes,
		const Transport& transport, const Cancel& cancel = {}, const Progress& progress = {});
	/** @brief 새 generation 폴더에 raw와 완료 manifest를 원자적으로 게시한다.
	 * @details 실패한 staging 폴더는 진단용으로 남고 loader는 이를 거부한다.
	 *
	 * @param dataset 58개 완료 프레임.
	 * @param root 출력 부모 경로.
	 * @param cancel 선택적 취소 predicate.
	 *
	 * @return 완성된 generation 폴더의 절대경로.
	 * @throws std::exception 무결성·중복 generation·I/O·취소 오류. */
	RIGELSIM_API rg::String writeDataset(const Dataset& dataset, const rg::String& root, const Cancel& cancel = {});
	/** @brief 완료 manifest/파일 크기/hash/상대경로를 검증하고 file provider를 만든다.
	 *
	 * @param directory 게시된 generation 폴더.
	 * @return 검증 metadata와 기존 lazy file provider.
	 *
	 * @throws std::exception 미완료·손상·지원하지 않는 schema 또는 경로 오류. */
	RIGELSIM_API LoadedDataset loadDataset(const rg::String& directory);
}
