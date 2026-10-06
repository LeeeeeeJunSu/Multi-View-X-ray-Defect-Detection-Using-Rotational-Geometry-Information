#pragma once
#include "RgDrawingSource.h"
#include "RigelCore/RgSignal.hpp"




namespace rg
{
	rgPointerDeclaration(ImageDrawingSource);

	enum class ImagePixelMapMode
	{
		Passthrough = 0,
		Linear = 1,
		Gamma = 2,
		PiecewiseLinear = 3
	};


	// ------------------------------------------------------------------
	//						Image Drawing Source
	// ------------------------------------------------------------------
	class RIGELVIZ_API ImageDrawingSource : public DrawingSource
	{
	public:
		using Self = ImageDrawingSource;

		rgNewMacro(Self);

	public:
		RgFastSignal<void(const RgSize2u&)> ResizedEvent;

	public:
		ImageDrawingSource();

		virtual ~ImageDrawingSource() {}

	public:
		bool equals(ImageDrawingSourcePtr other) const;

		DrawingSourcePtr copyBase() const override;

		void copyBaseOf(const DrawingSource* other) override;

		ImageDrawingSourcePtr copy() const;

		void copyOf(const Self* val);

	public:
		const RgSize2u& getImageSize() const;

		RgImage2rgbaPtr getImage() const;
		BufferedImage2Ptr getSourceImage() const;
		const RgBox2f& getSourceImageRect() const;

		void resize(const RgSize2u& size);
		void setSourceImage(BufferedImage2Ptr image);
		void setSourceImage(BufferedImage2Ptr image, const RgBox2f& imageRectInRoot);
		void clearSourceImage();
		bool usingSourceImage() const;

		void setPixelMap(ImagePixelMapMode mode, float minVal, float maxVal, float gamma = 1.0f);
		ImagePixelMapMode getPixelMapMode() const;
		float getPixelMapMin() const;
		float getPixelMapMax() const;
		float getPixelMapGamma() const;
		void setPiecewiseLut(RgImage2rgbaPtr lut);
		RgImage2rgbaPtr getPiecewiseLut() const;
		void clearPiecewiseLut();

	public:
		bool valid() const { return getImageSize().getArea() > 1; }
		DrawingSourceKind getDrawingSourceKind() const override { return DrawingSourceKind::Image; }

	public:
		void setTexColorOrder(viz::TexColorOrder val);
		viz::TexColorOrder getTexColorOrder() const;

		bool antiAliasing() const;
		void antiAliasing(bool val);

		bool isPixelOriginCenter() const;
		void setPixelOriginCenter(bool val);

	protected:
		friend class cereal::access;

		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const
		{
			archive(rgMakeNvp2("texColor", (int)m_texOrder));
			archive(rgMakeNvp2("image", m_image));
			archive(rgMakeNvp2("AntiAliasing", m_antiAliasing));
			archive(rgMakeNvp2("PixelOriginCenter", m_pixelOriginCenter));
		}

		template <typename InputArchive>
		void load(InputArchive& archive, const uint version)
		{
			int val = 0;
			archive(rgMakeNvp2("texColor", val));
			m_texOrder = (viz::TexColorOrder)val;
			archive(rgMakeNvp2("image", m_image));
			archive(rgMakeNvp2("AntiAliasing", m_antiAliasing));
			archive(rgMakeNvp2("PixelOriginCenter", m_pixelOriginCenter));
		}

	private:
		RgImage2rgbaPtr m_image;
		RgImage2rgbaPtr m_piecewiseLut;
		BufferedImage2Ptr m_sourceImage;
		RgSize2u m_sourceImageSize;
		RgBox2f m_sourceImageRect;
		ImagePixelMapMode m_pixelMapMode;
		float m_pixelMapMin;
		float m_pixelMapMax;
		float m_pixelMapGamma;
		viz::TexColorOrder m_texOrder;
		bool m_antiAliasing;
		bool m_pixelOriginCenter;
	};
}

