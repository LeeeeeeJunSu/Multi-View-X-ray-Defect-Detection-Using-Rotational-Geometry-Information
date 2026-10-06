#pragma once

namespace rg
{
	namespace viz
	{
		/// @ingroup VizEnum
		/// @brief `PixelMapType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class PixelMapType {
			LinearPixelMap, ///< LinearPixelMap 옵션을 의미합니다.
			GammaPixelMap, ///< GammaPixelMap 옵션을 의미합니다.
			PiecewiseLinearPixelMap ///< PiecewiseLinearPixelMap 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `TexColorOrder` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexColorOrder {
			RGBA, ///< RGBA 옵션을 의미합니다.
			BGRA ///< BGRA 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `ContainerType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class ContainerType {
			Interactive, ///< Interactive 옵션을 의미합니다.
			Static, ///< Static 옵션을 의미합니다.
			CurrentInteracting, ///< CurrentInteracting 옵션을 의미합니다.
			NumOfTypes ///< NumOfTypes 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `Justification` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class Justification {
			Left, ///< Left 옵션을 의미합니다.
			Center, ///< Center 옵션을 의미합니다.
			Right ///< Right 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `VerticalAlign` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class VerticalAlign {
			Top, ///< Top 옵션을 의미합니다.
			Center, ///< Center 옵션을 의미합니다.
			Bottom ///< Bottom 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `OffscreenRenderType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class OffscreenRenderType {
			ImageOnly, ///< ImageOnly 옵션을 의미합니다.
			GraphicsOnly, ///< GraphicsOnly 옵션을 의미합니다.
			ImageAndGraphics ///< ImageAndGraphics 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `PrimitiveTypes` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class PrimitiveTypes {
			Points, ///< Points 옵션을 의미합니다.
			Lines, ///< Lines 옵션을 의미합니다.
			LineLoop, ///< LineLoop 옵션을 의미합니다.
			LineStrip, ///< LineStrip 옵션을 의미합니다.
			Triangles, ///< Triangles 옵션을 의미합니다.
			TriangleStrip, ///< TriangleStrip 옵션을 의미합니다.
			TriangleFan, ///< TriangleFan 옵션을 의미합니다.
			Quads, ///< Quads 옵션을 의미합니다.
			QuadStrip, ///< QuadStrip 옵션을 의미합니다.
			Polygon, ///< Polygon 옵션을 의미합니다.
			NumOfTypes ///< NumOfTypes 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `WindingRules` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class WindingRules {
			Odd, ///< Odd 옵션을 의미합니다.
			NonZero, ///< NonZero 옵션을 의미합니다.
			Positive, ///< Positive 옵션을 의미합니다.
			Negative, ///< Negative 옵션을 의미합니다.
			AbsGeqTwo ///< AbsGeqTwo 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `SnapIndicatorType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class SnapIndicatorType
		{
			Generic, ///< Generic 옵션을 의미합니다.
			Grid, ///< Grid 옵션을 의미합니다.
			Handle, ///< Handle 옵션을 의미합니다.
			Close, ///< Close 옵션을 의미합니다.
			Constraint ///< Constraint 옵션을 의미합니다.
		};
	}
}
