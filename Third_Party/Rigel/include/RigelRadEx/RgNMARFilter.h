#ifndef __RIGELEX_NMAR_FILTER__
#define __RIGELEX_NMAR_FILTER__
#include "RgFilterObject.h"



namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API NMARFilter : public FilterObject
		{
		public:
			using Self = NMARFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(NMARFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~NMARFilter();

		public:
			Image3DPtr getInputProjection() const;
			void setInputProjection(Image3DPtr val);

			Image3DPtr getOutputProjection() const;
			void setOutputProjection(Image3DPtr val);

			void setMetalProjection(Image3DPtr val);
			Image3DPtr getMetalProjection() const;

			void setPriorImageProjection(Image3DPtr val);
			Image3DPtr getPriorImageProjection() const;

			void setEpsilon(float val);
			float getEpsilon() const;

		public:
			void execute(Win32Event& stopEvent) override;


		protected:
			NMARFilter();
			NMARFilter(const NMARFilter& rhs) = delete;
			NMARFilter& operator=(const NMARFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};


	}
}

#endif