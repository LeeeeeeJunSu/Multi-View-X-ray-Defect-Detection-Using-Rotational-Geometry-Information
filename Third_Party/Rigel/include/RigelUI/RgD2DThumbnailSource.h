#pragma once

/**
 * @file RgD2DThumbnailSource.h
 * @brief D2DThumbnailControl에 lazy thumbnail source를 연결하는 공용 API를 정의한다.
 */

#include "RigelUI/RgD2DThumbnailControl.h"

#include <functional>
#include <memory>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DThumbnailSource);
		rgPointerDeclaration(D2DThumbnailSourceBinding);

		enum class D2DThumbnailGenerationMode
		{
			OnDemand,
			BackgroundPopulate
		};

		struct RIGELUI_API D2DThumbnailSourceRequest
		{
			size_t ItemIndex = 0;
			size_t UserIndex = 0;
			String SourceKey;
			uint64_t Generation = 0;
			int Priority = 0;
			int TargetWidth = 0;
			int TargetHeight = 0;
		};

		class RIGELUI_API D2DThumbnailSource
		{
		public:
			using Pointer = D2DThumbnailSourcePtr;

			virtual ~D2DThumbnailSource();
			virtual size_t numberOfItems() const = 0;
			virtual bool getThumbnailItem(size_t index, D2DThumbnailItem& item) const = 0;
			virtual bool createThumbnail(const D2DThumbnailSourceRequest& request, D2DThumbnailImage& image) = 0;

		protected:
			D2DThumbnailSource();
		};

		struct RIGELUI_API D2DThumbnailTask
		{
			D2DThumbnailTask() = default;
			D2DThumbnailTask(std::function<void()> callback);

			explicit operator bool() const;
			bool shouldRun() const;
			void cancel() const;
			void operator()() const;

			std::function<void()> Callback;
			std::function<bool()> ShouldRun;
			std::function<void()> Cancel;
			int Priority = 0;
			uint64_t BatchSequence = 0;
			size_t RequestOrder = 0;
			size_t ItemIndex = 0;
		};

		using D2DThumbnailExecutor = std::function<void(D2DThumbnailTask)>;
		// Dispatchers must not throw and must run the task on the control owner thread.
		using D2DThumbnailDispatcher = std::function<void(D2DThumbnailTask)>;

		class RIGELUI_API D2DThumbnailSourceBinding
		{
		public:
			using Self = D2DThumbnailSourceBinding;
			using Pointer = D2DThumbnailSourceBindingPtr;

			rgNewMacro(Self);

			~D2DThumbnailSourceBinding();

			bool connect(
				D2DThumbnailControlPtr control,
				D2DThumbnailSourcePtr source,
				D2DThumbnailExecutor executor = D2DThumbnailExecutor(),
				D2DThumbnailDispatcher dispatcher = D2DThumbnailDispatcher(),
				bool preserveSelectionBySourceKey = false);
			void disconnect();
			bool isConnected() const;
			void setGenerationMode(D2DThumbnailGenerationMode mode);
			D2DThumbnailGenerationMode getGenerationMode() const;
			void setDiagnosticsEnabled(bool enabled);
			void setDiagnosticsName(const String& name);

			struct State;

		protected:
			D2DThumbnailSourceBinding();

		private:
			std::shared_ptr<State> m_state;
		};
	}
}
