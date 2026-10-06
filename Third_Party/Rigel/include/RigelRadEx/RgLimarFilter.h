#ifndef __RIGELEX_STREAK_ARTIFACT_REDUCTION_FILTER__
#define __RIGELEX_STREAK_ARTIFACT_REDUCTION_FILTER__
#include "RgFilterObject.h"




namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API LIMARFilter : public FilterObject
		{
		public:
			using Self = LIMARFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(LIMARFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~LIMARFilter();

		public:
			Image3DPtr getInputProjection() const;
			void setInputProjection(Image3DPtr val);

			Image3DPtr getOutputProjection() const;
			void setOutputProjection(Image3DPtr val);

			void setMetalProjection(Image3DPtr val);
			Image3DPtr getMetalProjection() const;

		public:
			void execute(Win32Event& stopEvent) override;

		protected:
			LIMARFilter();
			LIMARFilter(const LIMARFilter& rhs) = delete;
			LIMARFilter& operator=(const LIMARFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

#endif