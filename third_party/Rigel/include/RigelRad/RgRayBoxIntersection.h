#pragma once



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(FanbeamGeometry);
		rgPointerDeclaration(ThreeDGeometry);


		template <typename T>
		class RIGELRAD_API RayBoxIntersection
		{
		public:
			static void execute(const RgBox2f& box, float boxDensity, FanbeamGeometry* geometry, rg::Image<T, 2>* outputSinogram);
			static void execute(const RgBox2f& box, float boxDensity, FanbeamGeometry* geometry, rg::Image<T, 1>* outputSinogram);
			static void execute(const RgBox3f& box, float boxDensity, ThreeDGeometry* geometry, rg::Image<T, 2>* outputProjection);
		};
	}
}

template <typename T>
inline void rgRayBoxIntersection(const RgBox3f& box, float boxDensity, rg::rad::ThreeDGeometry* geometry, rg::Image<T, 2>* outputProjection)
{rg::rad::RayBoxIntersection<T>::execute(box, boxDensity, geometry, outputProjection);}

template <typename T>
inline void rgRayBoxIntersection(const RgBox2f& box, float boxDensity, rg::rad::FanbeamGeometry* geometry, rg::Image<T, 1>* outputSinogram)
{rg::rad::RayBoxIntersection<T>::execute(box, boxDensity, geometry, outputSinogram);}

template <typename T>
inline void rgRayBoxIntersection(const RgBox2f& box, float boxDensity, rg::rad::FanbeamGeometry* geometry, rg::Image<T, 2>* outputSinogram)
{rg::rad::RayBoxIntersection<T>::execute(box, boxDensity, geometry, outputSinogram);}
