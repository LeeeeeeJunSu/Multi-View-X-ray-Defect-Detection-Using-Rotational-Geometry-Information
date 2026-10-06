#ifndef __RIGELEX_OMAR_FILTER__
#define __RIGELEX_OMAR_FILTER__
#include "RgFilterObject.h"



namespace rg
{
	namespace rad
	{
		// O-MAR 스택 필터. NMARFilter 와 동일한 계층으로, projection 스택의 metal trace 영역에서
		// 오차 사이노그램(FP(basis) - FP(class prior))을 감산한다(멀티 GPU/스트림 분배).
		//   out = input - M·(BasisReprojection - PriorImageProjection)
		template <typename T>
		class RIGELRADEX_API OMARFilter : public FilterObject
		{
		public:
			using Self = OMARFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(OMARFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~OMARFilter();

		public:
			Image3DPtr getInputProjection() const;
			void setInputProjection(Image3DPtr val);

			Image3DPtr getOutputProjection() const;
			void setOutputProjection(Image3DPtr val);

			void setMetalProjection(Image3DPtr val);
			Image3DPtr getMetalProjection() const;

			// basis 재구성(prior 분할 기준 볼륨)의 전방투영. prior FP 와 같은 FP 연산자를 통과해야 한다.
			void setBasisReprojection(Image3DPtr val);
			Image3DPtr getBasisReprojection() const;

			void setPriorImageProjection(Image3DPtr val);
			Image3DPtr getPriorImageProjection() const;

		public:
			void execute(Win32Event& stopEvent) override;


		protected:
			OMARFilter();
			OMARFilter(const OMARFilter& rhs) = delete;
			OMARFilter& operator=(const OMARFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};


	}
}

#endif
