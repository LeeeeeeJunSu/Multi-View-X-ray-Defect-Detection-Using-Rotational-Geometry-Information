#pragma once
#include <memory>

namespace rg
{
	namespace rad
	{
		namespace bhc
		{
			// BHC 보정 알고리즘 식별자.
			enum class BhcAlgorithm
			{
				EBHC,   // EBHC / sfEBHC (monomial 보정)
				MdBHC   // Multi-material(다중차원) BHC (eq15 보정)
			};

			// EBHC/MdBHC 파라미터의 공통 인터페이스. facade(BHCFilter)가 이 타입으로 받아
			// algorithm() 으로 분기해 알맞은 보정 경로로 위임한다.
			// (EBHCParameter / MdBHCParameter 가 파생한다. 파라미터 데이터 모델 자체는 서로 다르다.)
			class BhcParameter
			{
			public:
				virtual ~BhcParameter() {}
				virtual BhcAlgorithm algorithm() const = 0;
			};

			using BhcParameterPtr = std::shared_ptr<BhcParameter>;
		}
	}
}
