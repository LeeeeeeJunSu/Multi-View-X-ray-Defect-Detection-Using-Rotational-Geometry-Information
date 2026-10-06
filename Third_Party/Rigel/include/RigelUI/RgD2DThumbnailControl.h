#pragma once

/**
 * @file RgD2DThumbnailControl.h
 * @brief 대량의 썸네일 항목을 표시하고 비동기 이미지 요청/선택 상태를 관리하는 컨트롤을 정의한다.
 */

#include "RigelUI/RgD2DControl.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		struct D2DThumbnailGenerationSnapshot;

		rgPointerDeclaration(D2DThumbnailControl);

		/**
		 * @brief 썸네일 항목의 배치 방식을 나타낸다.
		 */
		enum class D2DThumbnailLayoutMode
		{
			/// 가로/세로 격자 형태로 항목을 배치한다.
			Grid,
			/// 항목을 세로 목록으로 배치한다.
			VerticalList,
			/// 항목을 가로 목록으로 배치한다.
			HorizontalList
		};

		enum class D2DThumbnailScrollAlignment
		{
			Nearest,
			Start,
			Center,
			End
		};

		/**
		 * @brief 썸네일 선택 동작 방식을 나타낸다.
		 */
		enum class D2DThumbnailSelectionMode
		{
			/// 하나의 항목만 선택한다.
			Single,
			/// 여러 항목을 독립적으로 선택한다.
			Multiple,
			/// Shift 확장 선택을 포함한 목록형 선택을 지원한다.
			Extended
		};

		/**
		 * @brief 썸네일 이미지의 로딩 상태를 나타낸다.
		 */
		enum class D2DThumbnailLoadState
		{
			/// 이미지가 아직 없다.
			Empty,
			/// 이미지 요청이 대기 중이다.
			Queued,
			/// 이미지 로딩이 진행 중이다.
			Loading,
			/// 이미지가 준비되었다.
			Ready,
			/// 이미지 로딩에 실패했다.
			Failed
		};

		/**
		 * @brief 썸네일 컨트롤에 표시할 항목의 메타데이터이다.
		 */
		struct RIGELUI_API D2DThumbnailItem
		{
			/// 호출자가 항목 식별에 사용할 수 있는 인덱스이다.
			size_t UserIndex = 0;
			/// 항목 아래에 표시할 텍스트이다.
			String Text;
			/// 이미지 요청과 결과 매칭에 사용할 소스 키이다.
			String SourceKey;
			/// 항목 선택 가능 여부이다.
			bool Selectable = true;
			/// 항목 활성화 여부이다.
			bool Enabled = true;
		};

		/**
		 * @brief 썸네일로 사용할 BGRA 32비트 이미지 버퍼이다.
		 */
		struct RIGELUI_API D2DThumbnailImage
		{
			/// 이미지 너비(픽셀)이다.
			int Width = 0;
			/// 이미지 높이(픽셀)이다.
			int Height = 0;
			/// 한 행의 바이트 수이다.
			int Stride = 0;
			/// BGRA 32비트 픽셀 버퍼이다.
			std::vector<unsigned char> Bgra32;
		};

		/**
		 * @brief 외부 로더에 전달되는 단일 썸네일 요청이다.
		 */
		struct RIGELUI_API D2DThumbnailRequest
		{
			/// 컨트롤 내부 항목 인덱스이다.
			size_t ItemIndex = 0;
			/// 호출자가 지정한 항목 인덱스이다.
			size_t UserIndex = 0;
			/// 요청 대상 이미지의 소스 키이다.
			String SourceKey;
			/// 요청 세대 값이다.
			uint64_t Generation = 0;
			/// 요청 우선순위이다. 값이 작을수록 우선순위가 높다.
			int Priority = 0;
		};

		/**
		 * @brief 한 번에 외부 로더로 전달되는 썸네일 요청 묶음이다.
		 */
		struct RIGELUI_API D2DThumbnailRequestBatch
		{
			/// 요청 묶음의 세대 값이다.
			uint64_t Generation = 0;
			/// 요청 목록이다.
			/// Current visible/prefetch work scope. Loaders may cancel queued work outside this set.
			std::vector<D2DThumbnailRequest> DesiredRequests;
			std::vector<D2DThumbnailRequest> Requests;
		};

		/**
		 * @brief 썸네일 선택 변경 이벤트에 전달되는 선택 변화 정보이다.
		 */
		struct RIGELUI_API D2DThumbnailSelectionChangedEventArgs
		{
			/// 현재 포커스/기준 항목의 내부 인덱스이다.
			/// Current/focused item after the selection change. This item can be invalid or not selected.
			size_t CurrentItemIndex = (std::numeric_limits<size_t>::max)();
			/// 현재 포커스/기준 항목의 사용자 인덱스이다.
			/// User index for CurrentItemIndex. This value can be invalid or refer to a non-selected item.
			size_t CurrentUserIndex = (std::numeric_limits<size_t>::max)();
			/// 변경 후 선택된 내부 항목 인덱스 목록이다.
			std::vector<size_t> SelectedItemIndices;
			/// 변경 후 선택된 사용자 인덱스 목록이다.
			std::vector<size_t> SelectedUserIndices;
			/// 이번 변경으로 추가된 내부 항목 인덱스 목록이다.
			std::vector<size_t> AddedItemIndices;
			/// 이번 변경으로 제거된 내부 항목 인덱스 목록이다.
			std::vector<size_t> RemovedItemIndices;
		};

		struct RIGELUI_API D2DThumbnailCurrentChangedEventArgs
		{
			size_t PreviousItemIndex = (std::numeric_limits<size_t>::max)();
			size_t PreviousUserIndex = (std::numeric_limits<size_t>::max)();
			size_t CurrentItemIndex = (std::numeric_limits<size_t>::max)();
			size_t CurrentUserIndex = (std::numeric_limits<size_t>::max)();
		};

		struct RIGELUI_API D2DThumbnailDeleteRequestEventArgs
		{
			std::vector<size_t> ItemIndices;
			std::vector<size_t> UserIndices;
			std::vector<String> SourceKeys;
		};

		struct RIGELUI_API D2DThumbnailRetryRequestedEventArgs
		{
			std::vector<size_t> ItemIndices;
			std::vector<size_t> UserIndices;
			std::vector<String> SourceKeys;
		};

		struct RIGELUI_API D2DThumbnailContextMenuRequestedEventArgs
		{
			// Root/client coordinates from the routed RigelUI input stream.
			float X = 0.0f;
			float Y = 0.0f;
			bool HasItem = false;
			size_t ItemIndex = (std::numeric_limits<size_t>::max)();
			size_t UserIndex = (std::numeric_limits<size_t>::max)();
			String SourceKey;
			bool ItemEnabled = false;
			bool ItemSelectable = false;
			std::vector<size_t> SelectedItemIndices;
			std::vector<size_t> SelectedUserIndices;
			std::vector<String> SelectedSourceKeys;
		};

		struct RIGELUI_API D2DThumbnailTooltipRequest
		{
			float X = 0.0f;
			float Y = 0.0f;
			size_t ItemIndex = (std::numeric_limits<size_t>::max)();
			size_t UserIndex = (std::numeric_limits<size_t>::max)();
			String SourceKey;
			String Text;
			bool ItemEnabled = false;
			bool ItemSelectable = false;
		};

		using D2DThumbnailTooltipProvider = std::function<String(const D2DThumbnailTooltipRequest&)>;

		struct RIGELUI_API D2DThumbnailCacheStats
		{
			size_t ItemCount = 0;
			size_t CpuImageCount = 0;
			size_t D2DBitmapCount = 0;
			size_t CpuCacheBytes = 0;
			size_t MaxCpuCacheBytes = 0;
			size_t D2DBitmapCacheBytes = 0;
			size_t MaxD2DBitmapCacheBytes = 0;
			size_t EmptyCount = 0;
			size_t QueuedCount = 0;
			size_t LoadingCount = 0;
			size_t ReadyCount = 0;
			size_t FailedCount = 0;
		};

		struct RIGELUI_API D2DThumbnailRequestStats
		{
			size_t VisibleFirst = (std::numeric_limits<size_t>::max)();
			size_t VisibleLast = (std::numeric_limits<size_t>::max)();
			size_t PrefetchFirst = (std::numeric_limits<size_t>::max)();
			size_t PrefetchLast = (std::numeric_limits<size_t>::max)();
			size_t VisibleItemCount = 0;
			size_t PrefetchItemCount = 0;
			size_t LastRequestCount = 0;
			uint64_t Generation = 0;
		};

		struct RIGELUI_API D2DThumbnailItemDebugState
		{
			size_t ItemIndex = 0;
			size_t UserIndex = 0;
			String SourceKey;
			D2DThumbnailLoadState State = D2DThumbnailLoadState::Empty;
			bool HasCpuImage = false;
			bool HasD2DBitmap = false;
			size_t CpuBytes = 0;
			size_t BitmapBytes = 0;
			uint64_t Generation = 0;
			uint64_t LastCpuAccessTick = 0;
			uint64_t LastBitmapAccessTick = 0;
			uint64_t LastVisibleFrame = 0;
		};

		/**
		 * @brief 이미지 썸네일 목록을 표시하고 선택, 스크롤, 캐시, 비동기 요청을 관리하는 컨트롤이다.
		 *
		 * D2DThumbnailControl은 항목 메타데이터와 실제 썸네일 이미지 버퍼를 분리해 관리한다.
		 * 표시 영역에 필요한 항목을 계산해 ThumbnailRequestEvent로 외부 로더에 요청하고,
		 * 수신된 BGRA 이미지를 CPU/D2D 비트맵 캐시에 보관한다. 단일/다중/확장 선택과
		 * 격자/목록 배치를 지원하므로 이미지 시퀀스, 파일 목록, 검사 결과 미리보기 같은
		 * 대량 항목 UI의 기본 구성 요소로 사용된다.
		 */
		class RIGELUI_API D2DThumbnailControl : public D2DControl
		{
		public:
			/// 이 클래스 타입이다.
			using Self = D2DThumbnailControl;
			/// 이 클래스의 공유 포인터 타입이다.
			using Pointer = D2DThumbnailControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DThumbnailControl);

			/**
			 * @brief 컨트롤을 소멸하고 내부 캐시를 해제한다.
			 */
			~D2DThumbnailControl() override;

			/**
			 * @brief 유효하지 않은 항목 인덱스 값을 반환한다.
			 * @return 유효하지 않은 항목 인덱스이다.
			 */
			static size_t invalidIndex();
			/**
			 * @brief 썸네일 이미지 버퍼가 표시 가능한 형식인지 검사한다.
			 * @param image 검사할 이미지 버퍼이다.
			 * @return 이미지 크기, stride, 버퍼 크기가 유효하면 true이다.
			 */
			static bool validateImage(const D2DThumbnailImage& image);

			/**
			 * @brief 모든 항목과 썸네일 캐시를 제거한다.
			 */
			void clearItems();
			/**
			 * @brief 표시할 항목 목록을 설정한다.
			 * @param items 새 항목 목록이다.
			 * @param preserveSelectionBySourceKey true이면 SourceKey가 같은 항목의 선택을 보존한다.
			 */
			void setItems(const std::vector<D2DThumbnailItem>& items, bool preserveSelectionBySourceKey = false);
			/**
			 * @brief 항목 수를 반환한다.
			 * @return 현재 항목 수이다.
			 */
			size_t numberOfItems() const;
			/**
			 * @brief 지정한 항목 정보를 반환한다.
			 * @param index 조회할 항목 인덱스이다.
			 * @return 항목 정보 참조이다.
			 */
			const D2DThumbnailItem& getItem(size_t index) const;

			/**
			 * @brief 이동 가능한 이미지 버퍼를 지정한 항목의 썸네일로 설정한다.
			 * @param index 대상 항목 인덱스이다.
			 * @param sourceKey 요청 시 사용한 소스 키이다.
			 * @param generation 요청 세대 값이다.
			 * @param image 설정할 이미지 버퍼이다.
			 * @return 대상 항목과 요청 정보가 일치해 이미지가 반영되면 true이다.
			 */
			bool setThumbnailImage(size_t index, const String& sourceKey, uint64_t generation, D2DThumbnailImage&& image);
			/**
			 * @brief 복사 가능한 이미지 버퍼를 지정한 항목의 썸네일로 설정한다.
			 * @param index 대상 항목 인덱스이다.
			 * @param sourceKey 요청 시 사용한 소스 키이다.
			 * @param generation 요청 세대 값이다.
			 * @param image 설정할 이미지 버퍼이다.
			 * @return 대상 항목과 요청 정보가 일치해 이미지가 반영되면 true이다.
			 */
			bool setThumbnailImage(size_t index, const String& sourceKey, uint64_t generation, const D2DThumbnailImage& image);
			/**
			 * @brief 지정한 항목의 썸네일 로딩 실패 상태를 설정한다.
			 * @param index 대상 항목 인덱스이다.
			 * @param sourceKey 요청 시 사용한 소스 키이다.
			 * @param generation 요청 세대 값이다.
			 * @return 대상 항목과 요청 정보가 일치해 실패 상태가 반영되면 true이다.
			 */
			bool setThumbnailFailed(size_t index, const String& sourceKey, uint64_t generation);
			/**
			 * @brief Marks an empty or queued thumbnail as loading when index, source key, and generation still match.
			 * @return true only when the load state changes to Loading.
			 */
			bool setThumbnailLoading(size_t index, const String& sourceKey, uint64_t generation, int priority = 0);
			bool clearThumbnailRequest(size_t index, const String& sourceKey, uint64_t generation);
			/**
			 * @brief 실패한 항목 중 지정한 인덱스들을 다시 요청 가능 상태로 만든다.
			 * @param indices 재시도할 항목 인덱스 목록이다.
			 */
			void retryFailedItems(const std::vector<size_t>& indices);
			/**
			 * @brief 실패한 모든 항목을 다시 요청 가능 상태로 만든다.
			 */
			void retryAllFailedItems();
			/**
			 * @brief Emits RetryRequestedEvent for failed items only without changing load state.
			 * @details Event args are sorted by item index. Returns false when no failed item is found.
			 */
			bool requestRetryFailedItems(const std::vector<size_t>& indices);
			/**
			 * @brief Emits RetryRequestedEvent for every failed item without changing load state.
			 * @details Event args are sorted by item index. Returns false when no failed item is found.
			 */
			bool requestRetryAllFailedItems();

			/**
			 * @brief 썸네일 이미지 표시 영역의 기본 크기를 설정한다.
			 * @param width 썸네일 너비이다.
			 * @param height 썸네일 높이이다.
			 */
			void setThumbnailSize(float width, float height);
			/**
			 * @brief 썸네일 이미지 표시 영역의 기본 크기를 반환한다.
			 * @return 썸네일 크기이다.
			 */
			RgSize2f getThumbnailSize() const;
			/**
			 * @brief 항목 배치 방식을 설정한다.
			 * @param mode 적용할 배치 방식이다.
			 */
			void setLayoutMode(D2DThumbnailLayoutMode mode);
			/**
			 * @brief 항목 배치 방식을 반환한다.
			 * @return 현재 배치 방식이다.
			 */
			D2DThumbnailLayoutMode getLayoutMode() const;
			/**
			 * @brief 격자 배치에서 사용할 열 수를 설정한다.
			 * @param count 열 수이다.
			 */
			void setColumnCount(size_t count);
			/**
			 * @brief 격자 배치의 열 수를 반환한다.
			 * @return 현재 열 수이다.
			 */
			size_t getColumnCount() const;
			/**
			 * @brief 항목 사이 간격을 설정한다.
			 * @param spacing 간격 값이다.
			 */
			void setItemSpacing(float spacing);
			/**
			 * @brief 항목 사이 간격을 반환한다.
			 * @return 현재 간격 값이다.
			 */
			float getItemSpacing() const;
			/**
			 * @brief 항목 라벨 표시 여부를 설정한다.
			 * @param show true이면 라벨을 표시한다.
			 */
			void setShowLabels(bool show);
			/**
			 * @brief 항목 라벨 표시 여부를 반환한다.
			 * @return 라벨을 표시하면 true이다.
			 */
			bool getShowLabels() const;
			/**
			 * @brief 항목 라벨 영역 높이를 설정한다.
			 * @param height 라벨 높이이다.
			 */
			void setLabelHeight(float height);
			/**
			 * @brief 항목 라벨 영역 높이를 반환한다.
			 * @return 현재 라벨 높이이다.
			 */
			float getLabelHeight() const;

			/**
			 * @brief CPU 이미지 캐시의 최대 바이트 수를 설정한다.
			 * @param bytes 최대 캐시 크기이다.
			 */
			void setMaxCpuCacheBytes(size_t bytes);
			/**
			 * @brief CPU 이미지 캐시의 최대 바이트 수를 반환한다.
			 * @return 최대 캐시 크기이다.
			 */
			size_t getMaxCpuCacheBytes() const;
			/**
			 * @brief D2D 비트맵 캐시의 최대 바이트 수를 설정한다.
			 * @param bytes 최대 캐시 크기이다.
			 */
			void setMaxD2DBitmapCacheBytes(size_t bytes);
			/**
			 * @brief D2D 비트맵 캐시의 최대 바이트 수를 반환한다.
			 * @return 최대 캐시 크기이다.
			 */
			size_t getMaxD2DBitmapCacheBytes() const;
			/**
			 * @brief 한 프레임에서 생성할 D2D 비트맵 수의 상한을 설정한다.
			 * @param count 생성 상한이다.
			 */
			void setMaxBitmapCreatesPerFrame(size_t count);
			/**
			 * @brief 한 프레임에서 생성할 D2D 비트맵 수의 상한을 반환한다.
			 * @return 생성 상한이다.
			 */
			size_t getMaxBitmapCreatesPerFrame() const;
			/**
			 * @brief 현재 CPU 이미지 캐시 사용량을 반환한다.
			 * @return 캐시 사용량(바이트)이다.
			 */
			size_t getCpuCacheBytes() const;
			/**
			 * @brief 현재 D2D 비트맵 캐시 사용량을 반환한다.
			 * @return 캐시 사용량(바이트)이다.
			 */
			size_t getD2DBitmapCacheBytes() const;
			/// Returns cache byte totals and item state counts at the time of the call.
			D2DThumbnailCacheStats getCacheStats() const;
			/// Returns visible/prefetch ranges, geometric item counts, last emitted request count, and generation.
			/// LastRequestCount is reset to 0 when a request check emits no batch.
			D2DThumbnailRequestStats getRequestStats() const;
			/// Returns the current global request generation.
			uint64_t getGeneration() const;
			/// Returns per-item runtime/cache state for diagnostics. This is a snapshot copy.
			std::vector<D2DThumbnailItemDebugState> getDebugSnapshot() const;

			/**
			 * @brief 선택 방식을 설정한다.
			 * @param mode 적용할 선택 방식이다.
			 */
			void setSelectionMode(D2DThumbnailSelectionMode mode);
			/**
			 * @brief 선택 방식을 반환한다.
			 * @return 현재 선택 방식이다.
			 */
			D2DThumbnailSelectionMode getSelectionMode() const;
			void setTooltipProvider(D2DThumbnailTooltipProvider provider);
			void clearTooltipProvider();
			bool setCurrentItem(size_t index, bool notify = true, bool ensureVisible = true);
			bool clearCurrentItem(bool notify = true);
			size_t getCurrentItemIndex() const;
			size_t getCurrentUserIndex() const;
			/**
			 * @brief 단일 항목을 선택한다.
			 * @param index 선택할 항목 인덱스이다.
			 * @param notify true이면 선택 변경 이벤트를 발생시킨다.
			 * @param ensureVisible true이면 선택 항목이 보이도록 스크롤한다.
			 * @return 선택 상태가 변경되면 true이다.
			 */
			/// Returns true when either selection state or current item state changes.
			bool selectItem(size_t index, bool notify = true, bool ensureVisible = true);
			/**
			 * @brief 선택 항목 목록을 한 번에 설정한다.
			 * @param indices 선택할 항목 인덱스 목록이다.
			 * @param notify true이면 선택 변경 이벤트를 발생시킨다.
			 * @return 선택 상태가 변경되면 true이다.
			 */
			/// Returns true when selection changes or current fallback state changes.
			bool setSelectedItems(const std::vector<size_t>& indices, bool notify = true);
			/**
			 * @brief 모든 선택을 해제한다.
			 * @param notify true이면 선택 변경 이벤트를 발생시킨다.
			 */
			void clearSelection(bool notify = true);
			/**
			 * @brief 선택된 내부 항목 인덱스 목록을 반환한다.
			 * @return 선택된 항목 인덱스 목록이다.
			 */
			const std::vector<size_t>& getSelectedItemIndices() const;
			/**
			 * @brief 선택된 사용자 인덱스 목록을 반환한다.
			 * @return 선택된 사용자 인덱스 목록이다.
			 */
			std::vector<size_t> getSelectedUserIndices() const;
			/**
			 * @brief 지정한 항목이 선택되어 있는지 확인한다.
			 * @param index 검사할 항목 인덱스이다.
			 * @return 선택된 항목이면 true이다.
			 */
			bool isItemSelected(size_t index) const;
			size_t getSelectedItemCount() const;
			bool hasSelection() const;
			bool requestDeleteSelectedItems();

			/**
			 * @brief 지정한 항목의 썸네일 로딩 상태를 반환한다.
			 * @param index 조회할 항목 인덱스이다.
			 * @return 로딩 상태이다.
			 */
			D2DThumbnailLoadState getThumbnailState(size_t index) const;
			/**
			 * @brief 지정한 항목이 CPU 이미지 버퍼를 보유하는지 확인한다.
			 * @param index 조회할 항목 인덱스이다.
			 * @return CPU 이미지 버퍼가 있으면 true이다.
			 */
			bool hasCpuImage(size_t index) const;
			/**
			 * @brief 지정한 항목이 D2D 비트맵을 보유하는지 확인한다.
			 * @param index 조회할 항목 인덱스이다.
			 * @return D2D 비트맵이 있으면 true이다.
			 */
			bool hasD2DBitmap(size_t index) const;

			/**
			 * @brief 스크롤 오프셋을 설정한다.
			 * @param x 가로 스크롤 오프셋이다.
			 * @param y 세로 스크롤 오프셋이다.
			 */
			void setScrollOffset(float x, float y);
			/**
			 * @brief 가로 스크롤 오프셋을 반환한다.
			 * @return 가로 스크롤 오프셋이다.
			 */
			float getScrollX() const;
			/**
			 * @brief 세로 스크롤 오프셋을 반환한다.
			 * @return 세로 스크롤 오프셋이다.
			 */
			float getScrollY() const;
			/**
			 * @brief Scrolls the requested item into the viewport using the requested alignment.
			 * @details VerticalList changes Y only, HorizontalList changes X only, and Grid can change both axes.
			 * Disabled or non-selectable items are valid scroll targets because the operation is geometry based.
			 * Nearest is a no-op when the item is fully inside the viewport; if the item is larger than the viewport,
			 * Nearest aligns to the item start. Start, Center, and End use their alignment target and then clamp.
			 * @return true only when the actual scroll offset changes.
			 */
			bool scrollToItem(size_t index, D2DThumbnailScrollAlignment alignment);
			/**
			 * @brief 지정한 항목이 보이도록 스크롤 위치를 조정한다.
			 * @param index 대상 항목 인덱스이다.
			 * @return 스크롤 위치가 변경되면 true이다.
			 */
			bool ensureItemVisible(size_t index);
			/**
			 * @brief 현재 뷰포트에 보이는 항목 범위를 구한다.
			 * @param firstItem 첫 보이는 항목 인덱스를 받는다.
			 * @param lastItem 마지막 보이는 항목 인덱스를 받는다.
			 * @return 보이는 항목이 있으면 true이다.
			 */
			/// Returns the row-major item range that intersects the current viewport. This is not a prefetch range.
			bool getVisibleItemRange(size_t& firstItem, size_t& lastItem) const;
			/// Returns the number of item rectangles that intersect the current viewport. On failure, count is set to 0.
			bool getVisibleItemCount(size_t& count) const;
			/// Returns the visible range expanded for prefetch. This range can include items outside the viewport.
			bool getPrefetchItemRange(size_t& firstItem, size_t& lastItem) const;
			/**
			 * @brief 지정한 항목의 배치 영역을 구한다.
			 * @param index 대상 항목 인덱스이다.
			 * @param bounds 항목 영역을 받을 박스이다.
			 * @return 영역을 구할 수 있으면 true이다.
			 */
			bool getItemBounds(size_t index, RgBox2f& bounds) const;
			/**
			 * @brief 좌표에 있는 항목을 찾는다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @param itemIndex 찾은 항목 인덱스를 받는다.
			 * @return 항목이 발견되면 true이다.
			 */
			/// Hit testing is clipped to the viewport. Scrollbar/outside-viewport coordinates return false.
			/// Disabled or non-selectable items are returned when their geometry is hit.
			bool hitTestItem(float x, float y, size_t& itemIndex) const;
			/// Returns true when CurrentItemIndex refers to an item in the current item list.
			bool hasCurrentItem() const;
			/// Returns the current item's arranged bounds, or false when there is no current item.
			bool getCurrentItemBounds(RgBox2f& bounds) const;
			D2DControlCursor getCursor(float x, float y) const override;
			String getTooltipText(float x, float y) const override;

			/**
			 * @brief 사용 가능한 영역에서 필요한 크기를 계산한다.
			 * @param context 렌더링 컨텍스트이다.
			 * @param availableSize 사용 가능한 크기이다.
			 * @return 원하는 크기이다.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			/**
			 * @brief 컨트롤의 최종 배치 영역을 설정한다.
			 * @param bounds 배치 영역이다.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;
			/**
			 * @brief 마우스 누름 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseDown(float x, float y) override;
			/**
			 * @brief 마우스 더블 클릭 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseDoubleClick(float x, float y) override;
			/**
			 * @brief 마우스 이동 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseMove(float x, float y) override;
			bool handleMouseUp(float x, float y) override;
			bool handleContextMenu(float x, float y) override;
			/**
			 * @brief 마우스 휠 입력을 처리한다.
			 * @param wheelDelta 휠 이동량이다.
			 * @param horizontal true이면 가로 스크롤 입력이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			/**
			 * @brief 키 누름 입력을 처리한다.
			 * @param key 가상 키 코드이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleKeyDown(WPARAM key) override;
			/**
			 * @brief Shift 상태를 포함한 키 누름 입력을 처리한다.
			 * @param key 가상 키 코드이다.
			 * @param shiftPressed Shift 키가 눌린 상태이면 true이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;
			bool isMouseCaptureActive() const override;
			bool cancelPointerState() override;
			/**
			 * @brief 썸네일 항목과 스크롤바를 그린다.
			 * @param context 렌더링 컨텍스트이다.
			 */
			void draw(const D2DRenderContext& context) const override;

			/// 표시 영역에 필요한 썸네일 로드를 요청할 때 발생한다.
			RgFastSignal<void(const D2DThumbnailRequestBatch&)> ThumbnailRequestEvent;
			/// 선택 항목이 변경될 때 발생한다.
			RgFastSignal<void(const D2DThumbnailSelectionChangedEventArgs&)> SelectionChangedEvent;
			RgFastSignal<void(const D2DThumbnailCurrentChangedEventArgs&)> CurrentChangedEvent;
			RgFastSignal<void(const D2DThumbnailDeleteRequestEventArgs&)> DeleteRequestedEvent;
			RgFastSignal<void(const D2DThumbnailRetryRequestedEventArgs&)> RetryRequestedEvent;
			RgFastSignal<void(const D2DThumbnailContextMenuRequestedEventArgs&)> ContextMenuRequestedEvent;
			/// 항목이 클릭될 때 발생한다. 인자는 내부 항목 인덱스와 사용자 인덱스이다.
			RgFastSignal<void(size_t, size_t)> ItemClickedEvent;
			/// 항목이 활성화될 때 발생한다. 인자는 내부 항목 인덱스와 사용자 인덱스이다.
			RgFastSignal<void(size_t, size_t)> ItemActivatedEvent;

		protected:
			D2DThumbnailControl();

		private:
			struct LayoutMetrics
			{
				D2D1_RECT_F Bounds = D2D1::RectF();
				float ViewportWidth = 0.0f;
				float ViewportHeight = 0.0f;
				float ContentWidth = 0.0f;
				float ContentHeight = 0.0f;
				float CellWidth = 0.0f;
				float CellHeight = 0.0f;
				size_t Columns = 1;
				size_t Rows = 0;
				bool HasHorizontalScrollBar = false;
				bool HasVerticalScrollBar = false;
			};

			struct RuntimeState;

			LayoutMetrics layoutMetrics() const;
			D2D1_RECT_F itemRectD2D(size_t index) const;
			D2D1_RECT_F itemImageSlotD2D(const D2D1_RECT_F& itemRect) const;
			D2D1_RECT_F retryAffordanceRectD2D(const D2D1_RECT_F& imageSlot) const;
			D2D1_RECT_F fitImageRectD2D(const D2DThumbnailImage& image, const D2D1_RECT_F& slot) const;
			D2D1_RECT_F viewportRectD2D(const LayoutMetrics& metrics) const;
			D2D1_RECT_F verticalScrollbarRect(const LayoutMetrics& metrics) const;
			D2D1_RECT_F horizontalScrollbarRect(const LayoutMetrics& metrics) const;
			bool hitTestVerticalScrollbar(const LayoutMetrics& metrics, float x, float y) const;
			bool hitTestHorizontalScrollbar(const LayoutMetrics& metrics, float x, float y) const;
			bool scrollVerticalToTrackPosition(float y);
			bool scrollHorizontalToTrackPosition(float x);
			void clampScrollOffset();
			void resetRuntimeForPixelGeometry();
			D2DThumbnailGenerationSnapshot generationSnapshot() const;
			void clearCpuImage(RuntimeState& state) const;
			void clearBitmap(RuntimeState& state) const;
			void clearAllBitmaps() const;
			bool hasCpuImage(const RuntimeState& state) const;
			bool hasBitmap(const RuntimeState& state) const;
			bool isRetryAffordanceEnabled(size_t index) const;
			bool hitTestRetryAffordance(size_t index, float x, float y) const;
			size_t retryHitItemIndex(float x, float y) const;
			void drawThumbnailPlaceholder(const D2DRenderContext& context, const D2DControlThemeTokens& tokens, const D2D1_RECT_F& imageSlot, D2DThumbnailLoadState state, bool retryEnabled, bool retryHovered) const;
			size_t imageByteSize(const D2DThumbnailImage& image) const;
			size_t bitmapByteSize(const D2DThumbnailImage& image) const;
			void prepareVisibleBitmaps(const D2DRenderContext& context) const;
			void enforceCpuCacheLimit() const;
			void enforceD2DBitmapCacheLimit() const;
			bool isProtectedCacheItem(size_t index, size_t first, size_t last) const;
			void requestVisibleThumbnailsIfNeeded();
			bool shouldRequestThumbnail(size_t index, int priority) const;
			bool shouldKeepThumbnailWork(size_t index) const;
			void requestThumbnailForItem(size_t index, int priority, bool includeQueued);
			D2D1_RECT_F prefetchRectD2D(const LayoutMetrics& metrics) const;
			size_t countItemsIntersectingRange(size_t first, size_t last, const D2D1_RECT_F& rect) const;
			void appendDesiredRequestsForIntersectingItems(std::vector<D2DThumbnailRequest>& desiredRequests, std::vector<size_t>& desired, size_t first, size_t last, const D2D1_RECT_F& rect, int priority) const;
			void appendRequestsForIntersectingItems(std::vector<D2DThumbnailRequest>& requests, std::vector<size_t>& requested, size_t first, size_t last, const D2D1_RECT_F& rect, int priority);
			bool isItemSelectable(size_t index) const;
			size_t selectedUserIndex(size_t index) const;
			bool setCurrentItemInternal(size_t index, bool notify, bool ensureVisible);
			bool clearCurrentItemInternal(bool notify);
			bool applySelection(const std::vector<size_t>& indices, bool notify);
			bool handleSelectionClick(size_t index);
			bool moveToKeyboardTarget(size_t target, bool shiftPressed, bool ctrlPressed);
			bool handleSpaceKey(bool shiftPressed, bool ctrlPressed);
			bool selectAllItemsByKeyboard();
			size_t firstSelectableItem() const;
			size_t lastSelectableItem() const;
			size_t keyboardMoveTarget(WPARAM key) const;
			size_t selectableAtOrPast(ptrdiff_t index, int direction) const;
			size_t keyboardPageStep() const;
			void fillSelectedSnapshot(D2DThumbnailContextMenuRequestedEventArgs& args) const;
			bool emitRetryRequested(const std::vector<size_t>& indices);
			void invalidateCachesForGeometryChange(bool thumbnailPixelsChanged);

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
			std::vector<D2DThumbnailItem> m_items;
			mutable std::vector<RuntimeState> m_runtimeStates;
			size_t m_maxCpuCacheBytes;
			size_t m_maxD2DBitmapCacheBytes;
			size_t m_maxBitmapCreatesPerFrame;
			size_t m_lastRequestCount;
			size_t m_lastDesiredRequestCount;
			mutable uint64_t m_accessTick;
			mutable uint64_t m_frameCounter;
			mutable size_t m_cpuCacheBytes;
			mutable size_t m_d2dBitmapCacheBytes;
			mutable ID2D1RenderTarget* m_lastRenderTarget;
			D2DThumbnailTooltipProvider m_tooltipProvider;
		};
	}
}
