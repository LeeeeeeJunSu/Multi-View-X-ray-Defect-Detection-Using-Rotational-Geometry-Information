#pragma once

#include "RigelUI/RgD2DLayout.h"

#include <memory>

/**
 * @file RgD2DGroupBox.h
 * @brief Decorator-style Direct2D group box control.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DGroupBox);

		enum class D2DGroupBoxBorderStyle
		{
			None,
			Box,
			HeaderGap
		};

		enum class D2DGroupBoxHeaderAlignment
		{
			Left,
			Center,
			Right
		};

		class RIGELUI_API D2DGroupBox : public D2DDecorator
		{
		public:
			using Self = D2DGroupBox;
			using Pointer = D2DGroupBoxPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DGroupBox);

			~D2DGroupBox() override;

			void setTitle(const String& title);
			const String& getTitle() const;

			void setPadding(const D2DThickness& padding);
			const D2DThickness& getPadding() const;

			void setBorderStyle(D2DGroupBoxBorderStyle style);
			D2DGroupBoxBorderStyle getBorderStyle() const;

			void setHeaderAlignment(D2DGroupBoxHeaderAlignment alignment);
			D2DGroupBoxHeaderAlignment getHeaderAlignment() const;

			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			void arrange(const D2D1_RECT_F& bounds) override;
			void draw(const D2DRenderContext& context) const override;

		protected:
			D2DGroupBox();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
