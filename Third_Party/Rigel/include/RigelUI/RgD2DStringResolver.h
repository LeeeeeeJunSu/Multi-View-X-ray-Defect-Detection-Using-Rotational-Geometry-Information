#pragma once

#include "RigelCore/RgString.h"

#include <functional>
#include <memory>
#include <utility>

namespace rg
{
	namespace pipelineui
	{
		class D2DStringResolver
		{
		public:
			using Function = std::function<String(const String&, const String&)>;

			D2DStringResolver() = default;
			explicit D2DStringResolver(Function function)
			{
				if (function)
					m_function = std::make_shared<const Function>(std::move(function));
			}

			String resolve(const String& key, const String& englishFallback) const
			{
				return m_function ? (*m_function)(key, englishFallback) : englishFallback;
			}

			explicit operator bool() const
			{
				return static_cast<bool>(m_function);
			}

			bool operator==(const D2DStringResolver& rhs) const
			{
				return m_function == rhs.m_function;
			}

			bool operator!=(const D2DStringResolver& rhs) const
			{
				return false == (*this == rhs);
			}

		private:
			std::shared_ptr<const Function> m_function;
		};
	}
}
