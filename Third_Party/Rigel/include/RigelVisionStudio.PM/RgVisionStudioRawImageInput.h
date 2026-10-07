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
		rgPointerDeclaration(StudioRawImageInputPM);

		class RIGELVISIONSTUDIO_PM_API StudioRawImageInputPM : public Object
		{
		public:
			using Self = StudioRawImageInputPM;
			using Pointer = StudioRawImageInputPMPtr;

			rgClassNameMacro(StudioRawImageInputPM);

			static StudioRawImageInputPMPtr New(
				const String& firstFileName,
				const StudioRawImage2DInspection& inspection);
			~StudioRawImageInputPM() override;

			const String& getFirstFileName() const;
			const StudioRawImage2DInspection& getInspection() const;
			const StudioRawImage2DInfo& getInputInfo() const;
			const String& getDiagnostic() const;
			bool wasAccepted() const;
			bool shouldClose() const;

			bool acceptInput(
				PipelineImage2DFileType pixelType,
				double width,
				double height,
				double spacing);
			void rejectInput(const String& diagnostic);
			void cancel();

			RgFastSignal<void()> StateChanged;

		protected:
			StudioRawImageInputPM(
				const String& firstFileName,
				const StudioRawImage2DInspection& inspection);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};

		rgPointerDeclaration(StudioRawImageInputView);

		class RIGELVISIONSTUDIO_PM_API StudioRawImageInputView : public Object
		{
		public:
			using Self = StudioRawImageInputView;
			using Pointer = StudioRawImageInputViewPtr;

			rgClassNameMacro(StudioRawImageInputView);

			static StudioRawImageInputViewPtr New(StudioRawImageInputPMPtr pm);
			static StudioRawImageInputViewPtr New(
				StudioRawImageInputPMPtr pm,
				pipelineui::D2DStringResolver strings);
			~StudioRawImageInputView() override;

			StudioRawImageInputPMPtr getPM() const;
			pipelineui::D2DControlPtr getRootControl() const;
			bool commitAndAccept();
			void refresh();

		protected:
			explicit StudioRawImageInputView(StudioRawImageInputPMPtr pm);
			explicit StudioRawImageInputView(
				StudioRawImageInputPMPtr pm,
				pipelineui::D2DStringResolver strings);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
