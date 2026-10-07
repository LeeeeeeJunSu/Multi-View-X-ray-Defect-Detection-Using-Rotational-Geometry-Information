#pragma once

#include "RigelVisionStudio/RgVisionStudioApplication.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DStringResolver.h"
#include <memory>

namespace rg
{
	namespace rvs
	{
		rgPointerDeclaration(StudioRawVolumeInputPM);
		/**
		 * @brief RAW 3D 볼륨 metadata 확인 대화상자의 상태와 검증을 관리한다.
		 * @details 사용자가 선택한 format, size, spacing을 정확한 파일 byte 수와 함께 검증한다.
		 * 성공한 입력은 getInputInfo()로 조회하며 취소와 검증 실패는 구분해 보관한다.
		 * @ingroup Pipeline
		 */
		class RIGELVISIONSTUDIO_PM_API StudioRawVolumeInputPM : public Object
		{
		public:
			using Self = StudioRawVolumeInputPM;
			rgClassNameMacro(StudioRawVolumeInputPM);
			/**
			 * @brief 파일 검사 결과를 초기값으로 사용하는 PM을 생성한다.
			 * @param fileName 검증할 RAW 파일 경로.
			 * @param inspection 초기 제안값과 진단.
			 * @return 생성된 PM.
			 */
			static StudioRawVolumeInputPMPtr New(const String& fileName,
				const StudioRawImage3DInspection& inspection);
			/** @brief PM과 보유 상태를 소멸한다. */
			~StudioRawVolumeInputPM() override;
			/** @brief 현재 입력 metadata를 반환한다. @return format, size, spacing. */
			const StudioRawImage3DInfo& getInputInfo() const;
			/** @brief 현재 검증 진단을 반환한다. @return 빈 문자열이면 진단이 없다. */
			const String& getDiagnostic() const;
			/** @brief 입력이 검증되어 승인되었는지 반환한다. @return 승인되었으면 true. */
			bool wasAccepted() const;
			/** @brief 대화상자를 닫아야 하는지 반환한다. @return 승인 또는 취소되었으면 true. */
			bool shouldClose() const;
			/**
			 * @brief 사용자 입력을 검증하고 승인 상태로 전환한다.
			 * @param format voxel pixel format.
			 * @param width 볼륨 width.
			 * @param height 볼륨 height.
			 * @param depth 볼륨 depth.
			 * @param spacingX X축 voxel spacing.
			 * @param spacingY Y축 voxel spacing.
			 * @param spacingZ Z축 voxel spacing.
			 * @return 형식, geometry, 파일 byte 수가 모두 유효하면 true.
			 */
			bool acceptInput(ImageFormat format, double width, double height, double depth,
				double spacingX, double spacingY, double spacingZ);
			/** @brief 입력을 거부하고 진단을 갱신한다. @param diagnostic 표시할 진단. */
			void rejectInput(const String& diagnostic);
			/** @brief 승인하지 않고 대화상자를 닫도록 상태를 전환한다. */
			void cancel();
			/** @brief 승인, 거부, 취소로 상태가 바뀌면 발생한다. */
			RgFastSignal<void()> StateChanged;
		protected:
			/** @brief 파일 경로와 검사 결과로 PM을 초기화한다. @param fileName RAW 경로. @param inspection 초기 검사 결과. */
			StudioRawVolumeInputPM(const String& fileName, const StudioRawImage3DInspection& inspection);
		private:
			struct State;
			std::unique_ptr<State> m_state;
		};

		rgPointerDeclaration(StudioRawVolumeInputView);
		/**
		 * @brief RAW 3D format, size, spacing을 편집하는 RigelUI View이다.
		 * @details commitAndAccept()가 editor 값을 확정한 뒤 PM 검증을 호출한다.
		 * @ingroup Pipeline
		 */
		class RIGELVISIONSTUDIO_PM_API StudioRawVolumeInputView : public Object
		{
		public:
			using Self = StudioRawVolumeInputView;
			rgClassNameMacro(StudioRawVolumeInputView);
			/** @brief 지정한 PM을 표시하는 View를 생성한다. @param pm 표시할 PM. @return 생성된 View. */
			static StudioRawVolumeInputViewPtr New(StudioRawVolumeInputPMPtr pm);
			static StudioRawVolumeInputViewPtr New(
				StudioRawVolumeInputPMPtr pm,
				pipelineui::D2DStringResolver strings);
			/** @brief View와 PM signal 연결을 해제한다. */
			~StudioRawVolumeInputView() override;
			/** @brief 대화상자에 배치할 루트 control을 반환한다. @return 루트 control. */
			pipelineui::D2DControlPtr getRootControl() const;
			/** @brief 모든 editor를 commit하고 PM 승인을 요청한다. @return 검증과 승인에 성공하면 true. */
			bool commitAndAccept();
			/** @brief PM 상태에서 control 값을 다시 구성한다. */
			void refresh();
		protected:
			explicit StudioRawVolumeInputView(StudioRawVolumeInputPMPtr pm);
			/** @brief 지정한 PM과 연결된 View를 초기화한다. @param pm 연결할 PM. */
			explicit StudioRawVolumeInputView(
				StudioRawVolumeInputPMPtr pm,
				pipelineui::D2DStringResolver strings);
		private:
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
