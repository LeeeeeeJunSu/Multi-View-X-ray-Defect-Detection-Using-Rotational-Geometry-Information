///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgFunctional.hpp

#ifndef __RG_FUNCTIONAL__
#define __RG_FUNCTIONAL__
#include "RgRGB.hpp"
#include "RgComplex.hpp"


namespace rg
{
	template <typename T>
	struct GainOffset
	{
		float gain;
		T offset;
		GainOffset(const float& gain_, const T& offset_) :gain(gain_), offset(offset_) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return T(a * gain) + offset; }
	};

	template <typename T>
	struct Replace
	{
		T FromVal, ToVal;
		Replace(const T& from_, const T& to_) :FromVal(from_), ToVal(to_) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return a == FromVal ? ToVal : a; }
	};


	template <typename T>
	struct ReplaceNanTo
	{
		T m_val;
		_DEV_HOST_DEVICE_ ReplaceNanTo(T v) : m_val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return (true == isnan((float)a)) ? m_val : a; }
	};

	template <typename T>
	struct ReplaceInfTo
	{
		T m_val;
		_DEV_HOST_DEVICE_ ReplaceInfTo(T v) : m_val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return (true == isinf((float)a)) ? m_val : a; }
	};

	template <typename T>
	struct ReplaceSpecialTo
	{
		T m_val;
		_DEV_HOST_DEVICE_ ReplaceSpecialTo(T v) : m_val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return (true == isnan((float)a) || true == isinf((float)a)) ? m_val : a; }
	};
	

	template <typename T>
	struct AddConstant {
		T val;
		_DEV_HOST_DEVICE_ AddConstant(T v) : val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return a + val; }
	};

	template <typename T>
	struct SubConstant {
		T val;
		_DEV_HOST_DEVICE_ SubConstant(T v) : val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return a - val; }
	};

	template <typename T>
	struct MulConstant {
		float val;
		_DEV_HOST_DEVICE_ MulConstant(float v) : val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return T(a * val); }
	};



	template <>
	struct MulConstant<rg::complex<float>> {
		float val;
		MulConstant(float v) : val(v) {}
		_DEV_HOST_DEVICE_ rg::complex<float> operator()(const rg::complex<float>&a) { 
			return rg::complex<float>(a.real * val, a.imag * val);
		}
	};

	template <typename T>
	struct MulConstantT {
		T val;
		_DEV_HOST_DEVICE_ MulConstantT(T v) : val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return a * val; }
	};


	template <typename T>
	struct MinConstantT {
		T val;
		_DEV_HOST_DEVICE_ MinConstantT(T v) : val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return a < val ? a : val; }
	};

	template <typename T>
	struct MaxConstantT {
		T val;
		_DEV_HOST_DEVICE_ MaxConstantT(T v) : val(v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return a > val ? a : val; }
	};

	template <typename T>
	struct ClampConstantT {
		T min_val, max_val;
		_DEV_HOST_DEVICE_ ClampConstantT(T min_v, T max_v) : min_val(min_v), max_val(max_v) {}
		_DEV_HOST_DEVICE_ T operator()(const T&d) {
			const T t = d < min_val ? min_val : d;
			return t > max_val ? max_val : t;
		}
	};


	template <typename T>
	struct PowX
	{
		float power;
		_DEV_HOST_DEVICE_ PowX(float n) : power(n) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return (T)::pow((float)a, (float)power); }
	};

	template <typename T>
	struct PowY
	{
		float base;
		_DEV_HOST_DEVICE_ PowY(float n) : base(n) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return (T)::pow((float)base, (float)a); }
	};


	template <typename T>	struct NoOp { 
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return a; } 
		_DEV_HOST_DEVICE_ T operator()(int x, const T&a) { return a; }
		_DEV_HOST_DEVICE_ T operator()(int x, int y, const T&a) { return a; }
		_DEV_HOST_DEVICE_ T operator()(int x, int y, int z, const T&a) { return a; }
	};


	template <typename T>	struct pNorm { 
		float p;
		_DEV_HOST_DEVICE_ pNorm(uint _p) : p((float)_p) {}
		_DEV_HOST_DEVICE_ float operator()(const T&a) { return pow(fabs((float)a), p); } 
		_DEV_HOST_DEVICE_ float operator()(int x, const T&a) { return pow(fabs((float)a), p); }
		_DEV_HOST_DEVICE_ float operator()(int x, int y, const T&a) { return pow(fabs((float)a), p); }
		_DEV_HOST_DEVICE_ float operator()(int x, int y, int z, const T&a) { return pow(fabs((float)a), p); }
	};

	template <typename T>	struct Pow2 { 
		_DEV_HOST_DEVICE_ float operator()(const T&a) { return (float)a * (float)a; } 
		_DEV_HOST_DEVICE_ float operator()(int x, const T&a) { return (float)a * (float)a; }
		_DEV_HOST_DEVICE_ float operator()(int x, int y, const T&a) { return (float)a * (float)a; }
		_DEV_HOST_DEVICE_ float operator()(int x, int y, int z, const T&a) { return (float)a * (float)a; }
	};

	template <typename T>	struct Sqrt { _DEV_HOST_DEVICE_ float operator()(const T&a) { return ::sqrtf((float)a); } };
	template <typename T>	struct Log { _DEV_HOST_DEVICE_ T operator()(const T&a) { return (T)::logf((float)a); } };
	template <typename T>	struct Log2 { _DEV_HOST_DEVICE_ T operator()(const T&a) { return (T)::log2f((float)a); } };
	template <typename T>	struct Log10 { _DEV_HOST_DEVICE_ T operator()(const T&a) { return (T)::log10f((float)a); } };
	template <typename T>	struct Exp { _DEV_HOST_DEVICE_ T operator()(const T&a) { return (T)::expf((float)a); } };

	template <typename T>	struct Abs { 
		_DEV_HOST_DEVICE_ T operator()(const T&a) { return (T)::abs((float)a); } 
		_DEV_HOST_DEVICE_ T operator()(int x, const T&a) { return (T)::abs((float)a); }
		_DEV_HOST_DEVICE_ T operator()(int x, int y, const T&a) { return (T)::abs((float)a); }
		_DEV_HOST_DEVICE_ T operator()(int x, int y, int z, const T&a) { return (T)::abs((float)a); }
	};
	template <typename T>	struct Invert { _DEV_HOST_DEVICE_ T operator()(const T&a) { return T(255) - a; } };

	template <typename T, uint Order>
	struct PolynomialT
	{
		T Coefficients[Order + 1];
		PolynomialT() {
			for (uint i = 0; i < Order + 1; i++)
				Coefficients[i] = T();
		}

		PolynomialT(T* c) {
			for (uint i = 0; i < Order + 1; i++)
				Coefficients[i] = c[i];
		}

		_DEV_HOST_DEVICE_ T operator()(const T& x) {
			T y = Coefficients[0];
			T px = x;
			for (uint i = 0; i < Order; i++) {
				y += Coefficients[i + 1] * px;
				px *= x;
			}
			return y;
		}
	};

	template <typename T>	struct Polynomial2 : public PolynomialT<T, 2>
	{
		Polynomial2(float* c) : PolynomialT<T, 2>(c) {}
		Polynomial2(float c0, float c1, float c2) {
			PolynomialT<T, 2>::Coefficients[0] = c0;
			PolynomialT<T, 2>::Coefficients[1] = c1;
			PolynomialT<T, 2>::Coefficients[2] = c2;
		}
	};

	template <typename T>	struct Polynomial3 : public PolynomialT<T, 3>
	{
		Polynomial3(float* c) : PolynomialT<T, 3>(c) {}
		Polynomial3(float c0, float c1, float c2, float c3) {
			PolynomialT<T, 3>::Coefficients[0] = c0;
			PolynomialT<T, 3>::Coefficients[1] = c1;
			PolynomialT<T, 3>::Coefficients[2] = c2;
			PolynomialT<T, 3>::Coefficients[3] = c3;
		}
	};

	template <typename T>	struct Polynomial4 : public PolynomialT<T, 4>
	{
		Polynomial4(float* c) : PolynomialT<T, 4>(c) {}
		Polynomial4(float c0, float c1, float c2, float c3, float c4) {
			PolynomialT<T, 4>::Coefficients[0] = c0;
			PolynomialT<T, 4>::Coefficients[1] = c1;
			PolynomialT<T, 4>::Coefficients[2] = c2;
			PolynomialT<T, 4>::Coefficients[3] = c3;
			PolynomialT<T, 4>::Coefficients[4] = c4;
		}
	};



	// -------------------------------------------------------
	//			Saturation Arithmatic

	template <typename T>
	struct SaturationAddConstant {
		float val;
		float min_val;
		float max_val;
		_DEV_HOST_DEVICE_ SaturationAddConstant(float v, T minV, T maxV) : val(v), min_val((float)minV), max_val((float)maxV) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			float d = (float)a + val;
			const float t = (d < min_val) ? min_val : d;
			return T(t > max_val ? max_val : t);
		}
	};

	template <typename T>
	struct SaturationSubConstant {
		float val;
		float min_val;
		float max_val;
		_DEV_HOST_DEVICE_ SaturationSubConstant(float v, T minV, T maxV) : val(v), min_val((float)minV), max_val((float)maxV) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			float d = (float)a - val;
			const float t = (d < min_val) ? min_val : d;
			return T(t > max_val ? max_val : t);
		}
	};

	template <typename T>
	struct SaturationMulConstant {
		float val;
		float min_val;
		float max_val;
		_DEV_HOST_DEVICE_ SaturationMulConstant(float v, T minV, T maxV) : val(v), min_val((float)minV), max_val((float)maxV) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			float d = (float)a * val;
			const float t = (d < min_val) ? min_val : d;
			return T(t > max_val ? max_val : t);
		}
	};



	template <typename T>
	struct SaturationAdd {
		float min_val;
		float max_val;
		_DEV_HOST_DEVICE_ SaturationAdd(T minV, T maxV) : min_val(minV), max_val(maxV) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a, const T&b)
		{
			float d = (float)a + (float)b;
			const float t = (d < min_val) ? min_val : d;
			return T(t > max_val ? max_val : t);
		}
	};

	template <typename T>
	struct SaturationSub {
		float min_val;
		float max_val;
		_DEV_HOST_DEVICE_ SaturationSub(T minV, T maxV) : min_val(minV), max_val(maxV) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a, const T&b)
		{			
			float d = (float)a - (float)b;
			const float t = (d < min_val) ? min_val : d;
			return T(t > max_val ? max_val : t);
		}
	};

	template <typename T>
	struct SaturationMul {
		float min_val;
		float max_val;
		_DEV_HOST_DEVICE_ SaturationMul(T minV, T maxV) : min_val(minV), max_val(maxV) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a, const T&b)
		{
			float d = (float)a * (float)b;
			const float t = (d < min_val) ? min_val : d;
			return T(t > max_val ? max_val : t);
		}
	};



	template <typename T>	struct Add { _DEV_HOST_DEVICE_ T operator()(const T&a, const T&b) { return a + b; } };
	template <typename T>	struct Sub { _DEV_HOST_DEVICE_ T operator()(const T&a, const T&b) { return a - b; } };
	template <typename T>	struct Mul { _DEV_HOST_DEVICE_ T operator()(const T&a, const T&b) { return a * b; } };
	template <typename T>	struct MulF { _DEV_HOST_DEVICE_ float operator()(const T& a, const T& b) { return (float)a * (float)b; } };
	template <typename T>	struct Div { 
		Div(T _replaceNanTo) : replaceNanTo(_replaceNanTo) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a, const T&b) { return b != 0 ? (a / b) : replaceNanTo; } 
		T replaceNanTo;
	};
	template <typename T>	struct Max { _DEV_HOST_DEVICE_ T operator()(const T&a, const T&b) { return a > b ? a : b; } };
	template <typename T>	struct Min { _DEV_HOST_DEVICE_ T operator()(const T&a, const T&b) { return a < b ? a : b; } };
	template <typename T>	struct AbsDiff { _DEV_HOST_DEVICE_ T operator()(const T&a, const T&b) { return a > b ? (a-b) : (b-a); } };

	template <typename T>	struct WeightedAdd 
	{ 
		WeightedAdd(float weight1, float weight2) :m_weight1(weight1), m_weight2(weight2){}
		_DEV_HOST_DEVICE_ T operator()(const T&a, const T&b) { return T(a*m_weight1 + b*m_weight2); }
		float m_weight1, m_weight2;
	};

	template <typename T>
	struct SaturatedLinearRemap
	{
		float InputMin, InputMax, OutputMin, OutputMax;
		SaturatedLinearRemap(float InputMin_, float InputMax_, float OutputMin_, float OutputMax_)
			:InputMin(InputMin_), InputMax(InputMax_), OutputMin(OutputMin_), OutputMax(OutputMax_) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			return (T)rg_max(OutputMin, rg_min(OutputMax, ((float)a - InputMin) * ((OutputMax - OutputMin) / (InputMax - InputMin)) + OutputMin));
		}
	};

	template <typename T>
	struct LinearRemap
	{
		float InputMin, InputMax, OutputMin, OutputMax;
		LinearRemap(float InputMin_, float InputMax_, float OutputMin_, float OutputMax_)
			:InputMin(InputMin_), InputMax(InputMax_), OutputMin(OutputMin_), OutputMax(OutputMax_) {}
		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			return (T)(((float)a - InputMin) * ((OutputMax - OutputMin) / (InputMax - InputMin)) + OutputMin);
		}
	};



	template <typename T>
	struct LinearRemapGrayToRgba
	{
		float InputMin, InputMax;
		LinearRemapGrayToRgba(float InputMin_, float InputMax_)
			:InputMin(InputMin_), InputMax(InputMax_) {}
		_DEV_HOST_DEVICE_ uchar operator()(const T&a)
		{
			return (uchar)rg_max(0.0f, rg_min(255.0f, (float)((a - InputMin) * (255.0f / (InputMax - InputMin)) + 0.5f)));
		}
	};

	template <typename T>
	struct LinearColorMap
	{
		float InputMin, InputMax;
		const rg::rgb* colorMap;

		LinearColorMap(float InputMin_, float InputMax_, const rg::rgb* cmap)
			:InputMin(InputMin_), InputMax(InputMax_), colorMap(cmap) {}

		_DEV_HOST_DEVICE_ rg::rgba operator()(const T&a)
		{
			return rg::rgba(colorMap[(uchar)rg_max(0.0f, rg_min(255.0f, (float)((a - InputMin) * (255.0f / (InputMax - InputMin)) + 0.5f)))]);
		}
	};




	template <typename T>
	struct LinearRemapRGB
	{
		float InputMin, InputMax;
		LinearRemapRGB(float InputMin_, float InputMax_)
			:InputMin(InputMin_), InputMax(InputMax_) {}
		_DEV_HOST_DEVICE_ rg::rgba operator()(const rg::rgb& val) {};
	};


	template <>
	struct LinearRemapRGB<rg::rgb>
	{
		float InputMin, InputMax;
		LinearRemapRGB(float InputMin_, float InputMax_)
			:InputMin(InputMin_), InputMax(InputMax_) {}
		_DEV_HOST_DEVICE_ rg::rgba operator()(const rg::rgb& val) {
			return rg::rgba(
				(uchar)rg_max(0.0f, rg_min(255.0f, (((float)val.r - InputMin) * (255.0f / (InputMax - InputMin)) + 0.5f))),
				(uchar)rg_max(0.0f, rg_min(255.0f, (((float)val.g - InputMin) * (255.0f / (InputMax - InputMin)) + 0.5f))),
				(uchar)rg_max(0.0f, rg_min(255.0f, (((float)val.b - InputMin) * (255.0f / (InputMax - InputMin)) + 0.5f))),
				255);
		};
	};
	template <>
	struct LinearRemapRGB<rg::rgba>
	{
		float InputMin, InputMax;
		LinearRemapRGB(float InputMin_, float InputMax_)
			:InputMin(InputMin_), InputMax(InputMax_) {}
		_DEV_HOST_DEVICE_ rg::rgba operator()(const rg::rgba& val) {
			return rg::rgba(
				(uchar)rg_max(0.0f, rg_min(255.0f, (((float)val.r - InputMin) * (255.0f / (InputMax - InputMin)) + 0.5f))),
				(uchar)rg_max(0.0f, rg_min(255.0f, (((float)val.g - InputMin) * (255.0f / (InputMax - InputMin)) + 0.5f))),
				(uchar)rg_max(0.0f, rg_min(255.0f, (((float)val.b - InputMin) * (255.0f / (InputMax - InputMin)) + 0.5f))),
				val.a);
		};
	};




	template <typename T>
	struct SaturatedGammaRemap
	{
		float InputMin, InvInputRange, OutputMin, OutputRange, Gamma;
		SaturatedGammaRemap(float InputMin_, float InputMax_, float OutputMin_, float OutputMax_, float Gamma_)
			:InputMin(InputMin_), InvInputRange(1.0f / (InputMax_ - InputMin_)), OutputMin(OutputMin_), OutputRange(OutputMax_ - OutputMin_), Gamma(Gamma_) {}

		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			return (T)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)a - InputMin)) * InvInputRange, Gamma)) * OutputRange + OutputMin);
		}
	};

	template <typename T>
	struct GammaRemap
	{
		float InputMin, InvInputRange, OutputMin, OutputRange, Gamma;
		GammaRemap(float InputMin_, float InputMax_, float OutputMin_, float OutputMax_, float Gamma_)
			:InputMin(InputMin_), InvInputRange(1.0f / (InputMax_ - InputMin_)), OutputMin(OutputMin_), OutputRange(OutputMax_ - OutputMin_), Gamma(Gamma_) {}

		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			float val = (float)a - InputMin;
			float sign = val < 0 ? -1.0f : 1.0f;
			return (T)(::pow(fabs(val) * InvInputRange, Gamma) * sign * OutputRange + OutputMin);
		}
	};

	template <typename T>
	struct GammaColorMap
	{
		float InputMin, InvInputRange, Gamma;
		const rg::rgb* colorMap;

		GammaColorMap(float InputMin_, float InputMax_, float Gamma_, const rg::rgb* cmap)
			:InputMin(InputMin_), InvInputRange(1.0f / (InputMax_ - InputMin_)), Gamma(Gamma_), colorMap(cmap) {}

		_DEV_HOST_DEVICE_ rg::rgba operator()(const T&a)
		{
			return rg::rgba(colorMap[(uchar)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)a - InputMin)) * InvInputRange, Gamma)) * 255.0f + 0.5f)]);
		}
	};

	
	template <typename T>
	struct GammaRemapGrayToRgba
	{
		float InputMin, InvInputRange, Gamma;
		GammaRemapGrayToRgba(float InputMin_, float InputMax_, float Gamma_)
			:InputMin(InputMin_), InvInputRange(1.0f / (InputMax_ - InputMin_)), Gamma(Gamma_) {}

		_DEV_HOST_DEVICE_ uchar operator()(const T&a)
		{
			return (uchar)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)a - InputMin)) * InvInputRange, Gamma)) * 255.0f + 0.5f);
		}
	};
	

	template <typename T>
	struct GammaRemapRGB
	{
		float InputMin, InvInputRange, Gamma;
		GammaRemapRGB(float InputMin_, float InputMax_, float Gamma_)
			:InputMin(InputMin_), InvInputRange(1.0f / (InputMax_ - InputMin_)), Gamma(Gamma_) {}

		_DEV_HOST_DEVICE_ rg::rgba operator()(const T& val) {};
	};


	template <>
	struct GammaRemapRGB<rgb>
	{
		float InputMin, InvInputRange, Gamma;
		GammaRemapRGB(float InputMin_, float InputMax_, float Gamma_)
			:InputMin(InputMin_), InvInputRange(1.0f / (InputMax_ - InputMin_)), Gamma(Gamma_) {}

		_DEV_HOST_DEVICE_ rg::rgba operator()(const rgb& val) {
			return rg::rgba(
				(uchar)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)val.r - InputMin)) * InvInputRange, Gamma)) * 255.0f + 0.5f),
				(uchar)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)val.g - InputMin)) * InvInputRange, Gamma)) * 255.0f + 0.5f),
				(uchar)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)val.b - InputMin)) * InvInputRange, Gamma)) * 255.0f + 0.5f),
				255);
		};
	};

	template <>
	struct GammaRemapRGB<rgba>
	{
		float InputMin, InvInputRange, Gamma;
		GammaRemapRGB(float InputMin_, float InputMax_, float Gamma_)
			:InputMin(InputMin_), InvInputRange(1.0f / (InputMax_ - InputMin_)), Gamma(Gamma_) {}

		_DEV_HOST_DEVICE_ rg::rgba operator()(const rgba& val) {
			return rg::rgba(
				(uchar)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)val.r - InputMin)) * InvInputRange, Gamma)) * 255.0f + 0.5f),
				(uchar)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)val.g - InputMin)) * InvInputRange, Gamma)) * 255.0f + 0.5f),
				(uchar)(rg_min(1.0f, ::pow(rg_max(0.0f, ((float)val.b - InputMin)) * InvInputRange, Gamma)) * 255.0f + 0.5f),
				val.a);
		};
	};

	

	template <typename T>
	struct Sigmoid
	{
		float OutputMin, OutputRange, Width, Center;
		Sigmoid(float OutputMin_, float OutputMax_, float Width_, float Center_)
			:OutputMin(OutputMin_), OutputRange(OutputMax_ - OutputMin_), 
			Width(Width_), Center(Center_){}

		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			float out = 1.0f / (1.0f + expf(-((float)a - Center) / Width));
			return (T)(out * OutputRange + OutputMin);
		}
	};




	template <typename T, typename AccType>
	struct Accumulate
	{
		AccType ResValue;
		Accumulate() : ResValue(AccType()) {}

		_DEV_HOST_DEVICE_ void operator()(const T& a) 
		{ 
			ResValue += (AccType)a; 
		}
		_DEV_HOST_DEVICE_ void operator()(const AccType& a)
		{
			ResValue += (AccType)a;
		}
		_DEV_HOST_DEVICE_ operator AccType() const { return ResValue; }
	};

	template <typename T>
	struct AccumulatePow
	{
		double ResValue;
		AccumulatePow() : ResValue(0.0) {}
		_DEV_HOST_DEVICE_ void operator()(const T& a) { ResValue += ((double)a * (double)a); }
		_DEV_HOST_DEVICE_ operator double() { return ResValue; }
	};


	template <typename T>
	struct MinElement
	{
		T ResValue;
		MinElement() : ResValue((std::numeric_limits<T>::max)()) {}
		_DEV_HOST_DEVICE_ void operator()(const T& a) { ResValue = ResValue < a ? ResValue : a; }

		_DEV_HOST_DEVICE_ void accumulate(const T& val)
		{
			ResValue = ResValue < val ? ResValue : val;
		}

		_DEV_HOST_DEVICE_ operator T() { return ResValue; }
	};


	template <typename T>
	struct MaxElement
	{
		T ResValue;
		MaxElement() : ResValue((std::numeric_limits<T>::min)()) {}
		_DEV_HOST_DEVICE_ void operator()(const T& a) { ResValue = ResValue > a ? ResValue : a; }

		_DEV_HOST_DEVICE_ void accumulate(const T& val)	{ResValue = ResValue > val ? ResValue : val;}

		_DEV_HOST_DEVICE_ operator T() { return ResValue; }
	};





	template <typename T>
	struct Equal
	{
		T CompValue;
		Equal(T val) : CompValue(val) {}

		_DEV_HOST_DEVICE_ int operator()(const T& a) {	return a == CompValue ? 1 : 0;	}
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) {	return a == CompValue ? 1 : 0;		}
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return a == CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return a == CompValue ? 1 : 0; }
	};

	template <typename T>
	struct NotEqual
	{
		T CompValue;
		NotEqual(T val) : CompValue(val) {}
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return a != CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return a != CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return a != CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return a != CompValue ? 1 : 0; }
	};

	template <typename T>
	struct NotFinite
	{
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return (isnan((float)a) || isinf((float)a)) ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return (isnan((float)a) || isinf((float)a)) ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return (isnan((float)a) || isinf((float)a)) ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return (isnan((float)a) || isinf((float)a)) ? 1 : 0; }
	};

	template <typename T>
	struct Greater
	{
		_DEV_HOST_DEVICE_ bool operator()(const T& v1, const T& v2) { return v1 > v2; }
		_DEV_HOST_DEVICE_ bool operator()(int x, const T& v1, const T& v2) { return v1 > v2; }
		_DEV_HOST_DEVICE_ bool operator()(int x, int y, const T& v1, const T& v2) { return v1 > v2; }
		_DEV_HOST_DEVICE_ bool operator()(int x, int y, int z, const T& v1, const T& v2) { return v1 > v2; }
	};


	template <typename T>
	struct GreaterThan
	{
		T CompValue;
		GreaterThan(T val) : CompValue(val) {}
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return a > CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return a > CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return a > CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return a > CompValue ? 1 : 0; }

	};

	template <typename T>
	struct GreaterThanEqual
	{
		T CompValue;
		GreaterThanEqual(T val) : CompValue(val) {}
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return a >= CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return a >= CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return a >= CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return a >= CompValue ? 1 : 0; }
	};



	template <typename T>
	struct Less
	{
		_DEV_HOST_DEVICE_ bool operator()(const T& v1, const T& v2) { return v1 < v2; }
		_DEV_HOST_DEVICE_ bool operator()(int x, const T& v1, const T& v2) { return v1 < v2; }
		_DEV_HOST_DEVICE_ bool operator()(int x, int y, const T& v1, const T& v2) { return v1 < v2; }
		_DEV_HOST_DEVICE_ bool operator()(int x, int y, int z, const T& v1, const T& v2) { return v1 < v2; }
	};

	template <typename T>
	struct LessThan
	{
		T CompValue;
		LessThan(T val) : CompValue(val) {}
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return a < CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return a < CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return a < CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return a < CompValue ? 1 : 0; }
	};


	template <typename T>
	struct LessThanEqual
	{
		T CompValue;
		LessThanEqual(T val) : CompValue(val) {}
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return a <= CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return a <= CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return a <= CompValue ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return a <= CompValue ? 1 : 0; }
	};


	template <typename T>
	struct Between
	{
		T CompValue1, CompValue2;
		Between(T val1, T val2) : CompValue1(val1), CompValue2(val2) {}
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return (a >= CompValue1 && a < CompValue2) ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return (a >= CompValue1 && a < CompValue2) ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return (a >= CompValue1 && a < CompValue2) ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return (a >= CompValue1 && a < CompValue2) ? 1 : 0; }
	};



	template <typename T>
	struct Even
	{
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return a % 2 == 0 ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return a % 2 == 0 ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return a % 2 == 0 ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return a % 2 == 0 ? 1 : 0; }
	};

	template <typename T>
	struct Odd
	{
		_DEV_HOST_DEVICE_ int operator()(const T& a) { return a % 2 == 1 ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, const T& a) { return a % 2 == 1 ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, const T& a) { return a % 2 == 1 ? 1 : 0; }
		_DEV_HOST_DEVICE_ int operator()(int x, int y, int z, const T& a) { return a % 2 == 1 ? 1 : 0; }
	};



	template <typename T>
	struct ThresholdBinary
	{
		T ThresholdVal;
		T LowVal;
		T HighVal;
		ThresholdBinary(T _ThresholdVal, T _LowVal, T _HighVal)
			: ThresholdVal(_ThresholdVal), LowVal(_LowVal), HighVal(_HighVal) {};

		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			return (T)a > ThresholdVal ? HighVal : LowVal;
		}
	};

	template <typename T>
	struct ThresholdTruncate 	// Truncate too large values
	{
		T ThresholdVal;
		T ResetVal;
		ThresholdTruncate(T _ThresholdVal, T _ResetVal)
			: ThresholdVal(_ThresholdVal), ResetVal(_ResetVal){};

		ThresholdTruncate(T _ThresholdVal)
			: ThresholdVal(_ThresholdVal), ResetVal(_ThresholdVal) {};

		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			return a > ThresholdVal ? ResetVal : a;
		}
	};

	

	template <typename T>
	struct ThresholdTruncateInv	// Truncate too small values
	{
		T ThresholdVal;
		T ResetVal;
		ThresholdTruncateInv(T _ThresholdVal, T _ResetVal)
			: ThresholdVal(_ThresholdVal), ResetVal(_ResetVal) {};

		ThresholdTruncateInv(T _ThresholdVal)
			: ThresholdVal(_ThresholdVal), ResetVal(_ThresholdVal) {};

		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			return a > ThresholdVal ? a : ResetVal;
		}
	};


	template <typename T>
	struct ThresholdToZero	// Truncate too small values to zero
	{
		T ThresholdVal;
		ThresholdToZero(T _ThresholdVal)
			: ThresholdVal(_ThresholdVal) {};

		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			return a > ThresholdVal ? a : T();
		}
	};


	template <typename T>
	struct ThresholdToZeroInv	// Truncate too large values to zero
	{
		T ThresholdVal;
		ThresholdToZeroInv(T _ThresholdVal)
			: ThresholdVal(_ThresholdVal) {};

		_DEV_HOST_DEVICE_ T operator()(const T&a)
		{
			return a > ThresholdVal ? T() : a;
		}
	};


	template <typename T>
	struct HistogramMapping
	{
		const float* m_mapping_table;
		const uint m_num_bins;
		const float m_min_bin;
		const float m_max_bin;
		const float m_interval;
		_DEV_HOST_DEVICE_ HistogramMapping(const float* mapping_table, uint num_bins, float min_bin, float max_bin) : 
			m_mapping_table(mapping_table), 
			m_num_bins(num_bins), 
			m_min_bin(min_bin), 
			m_max_bin(max_bin),
			m_interval((num_bins - 1) / (max_bin - min_bin)) {}
		_DEV_HOST_DEVICE_ T operator()(const T& v)
		{
			float fidx = (v - m_min_bin) * m_interval;
			uint idx = fidx < 0.f ? 0 : (uint)(fidx + 0.5f);
			idx = idx >= m_num_bins ? m_num_bins - 1 : idx;
			return (T)m_mapping_table[idx];
		}
	};
}

#ifdef __SUPPORT_GPU__
#include "RgFunctionalHalf.hpp"
#endif

#endif
