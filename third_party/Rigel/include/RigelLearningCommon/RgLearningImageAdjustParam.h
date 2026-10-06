#pragma once

namespace rg
{
	rgPointerDeclaration(LearningImageAdjustParam);

	class RIGELLEARNINGCOMMON_API LearningImageAdjustParam : public rg::Object
	{
	public:
		using Self = LearningImageAdjustParam;
		rgNewMacro(Self);
		rgClassNameMacro(Self);

	public:
		LearningImageAdjustParam();
		virtual ~LearningImageAdjustParam();

	public:
		__declspec(property(get = getCastingFormat, put = setCastingFormat)) rg::ImageFormat CastingFormat;
		rg::ImageFormat getCastingFormat() const { return m_casting_format; }
		void setCastingFormat(rg::ImageFormat val) { m_casting_format = val; }

		__declspec(property(put = setFixedInputRange, get = getFixedInputRange)) bool FixedInputRange;
		void setFixedInputRange(bool val) { m_fixed_input_range = val; }
		bool getFixedInputRange() const { return m_fixed_input_range; }

		__declspec(property(get = getNormalizeInputMin, put = setNormalizeInputMin)) float NormalizeInputMin;
		float getNormalizeInputMin() const { return m_norm_input_min; }
		void setNormalizeInputMin(float val) { m_norm_input_min = val; }

		__declspec(property(get = getNormalizeInputMax, put = setNormalizeInputMax)) float NormalizeInputMax;
		float getNormalizeInputMax() const { return m_norm_input_max; }
		void setNormalizeInputMax(float val) { m_norm_input_max = val; }

		__declspec(property(get = getNormalizeOutputMin, put = setNormalizeOutputMin)) float NormalizeOutputMin;
		float getNormalizeOutputMin() const { return m_norm_output_min; }
		void setNormalizeOutputMin(float val) { m_norm_output_min = val; }

		__declspec(property(get = getNormalizeOutputMax, put = setNormalizeOutputMax)) float NormalizeOutputMax;
		float getNormalizeOutputMax() const { return m_norm_output_max; }
		void setNormalizeOutputMax(float val) { m_norm_output_max = val; }

		__declspec(property(get = getPaddingStride, put = setPaddingStride)) uint PaddingStride;
		uint getPaddingStride() const { return m_padding_stride; }
		void setPaddingStride(uint val) { m_padding_stride = val; }

	private:
		// image data transform params
		rg::ImageFormat m_casting_format = rg::ImageFormat::Float;
		bool m_fixed_input_range = false;
		float m_norm_input_min;
		float m_norm_input_max;
		float m_norm_output_min = 0.f;
		float m_norm_output_max = 1.f;
		uint m_padding_stride = 128;
	};
}
