#pragma once

#include "RigelCore/RigelCore.h"
#include "RigelCore/RgString.h"
#include "RigelUI/RgD2DStringResolver.h"

#include <functional>
#include <memory>
#include <vector>

namespace rg
{
	namespace rvs
	{
		class RIGELVISIONSTUDIO_API StudioLocalization
			: public std::enable_shared_from_this<StudioLocalization>
		{
		public:
			using Pointer = std::shared_ptr<StudioLocalization>;
			using MissingStringDiagnosticCallback = std::function<void(const String&, const String&)>;

			static Pointer New(const String& activeLocaleId, const String& catalogRoot);
			~StudioLocalization();

			bool loadDomain(const String& domain);
			String resolve(
				const String& domain,
				const String& key,
				const String& englishFallback) const;
			pipelineui::D2DStringResolver createResolver(const String& domain);

			const String& getActiveLocaleId() const;
			const String& getCatalogRoot() const;
			const String& getDiagnostic() const;
			const std::vector<String>& getDiagnostics() const;
			void setMissingStringDiagnosticCallback(MissingStringDiagnosticCallback callback);

		private:
			StudioLocalization(const String& activeLocaleId, const String& catalogRoot);

			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};

		using StudioLocalizationPtr = StudioLocalization::Pointer;

		RIGELVISIONSTUDIO_API String NormalizeStudioLocaleId(const String& localeId);
		RIGELVISIONSTUDIO_API bool IsSupportedStudioLocaleId(const String& localeId);
		RIGELVISIONSTUDIO_API Language StudioLocaleToCoreLanguage(const String& localeId);
		RIGELVISIONSTUDIO_API String MakeStudioStringTableName(
			const String& domain,
			const String& localeId);
		RIGELVISIONSTUDIO_API String DefaultStudioLocalizationCatalogRoot();
	}
}
