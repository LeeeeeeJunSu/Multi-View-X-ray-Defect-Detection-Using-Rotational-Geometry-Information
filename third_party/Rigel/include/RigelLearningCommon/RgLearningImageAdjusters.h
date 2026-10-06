#pragma once
#include "RgLearningImageAdjustment.h"

namespace rg
{
	rgPointerDeclaration(ImageCasting);
	class RIGELLEARNINGCOMMON_API ImageCasting : public rg::LearningImageAdjustment
	{
	public:
		using Self = ImageCasting;
		rgClassNameMacro(ImageCasting);
		rgNewVariadicMacro(Self);
		ImageCasting(rg::ImageFormat targetFmt);
	
	public:
		ImageTypePtr transformImage(ImageType* inputImg) const final;
		ImageTypePtr transformImage_inverse(ImageType* inputImg) const final;

		__declspec(property(get = getTargetFormat)) rg::ImageFormat TargetFormat;
		rg::ImageFormat getTargetFormat() const { return m_targetFmt; }

	private:
		ImageTypePtr cast(ImageType* inputImg, rg::ImageFormat targetFmt) const;
		const rg::ImageFormat m_targetFmt;
		mutable rg::ImageFormat m_sourceFmt = rg::ImageFormat::Short;
	};



	rgPointerDeclaration(ImageNormalize);
	class RIGELLEARNINGCOMMON_API ImageNormalize : public rg::LearningImageAdjustment
	{
	public:
		using Self = ImageNormalize;
		rgClassNameMacro(ImageNormalize);
		rgNewVariadicMacro(Self);
		ImageNormalize(float outputMin, float outputMax);
	
	public:
		ImageTypePtr transformImage(ImageType* inputImg) const final;
		ImageTypePtr transformImage_inverse(ImageType* inputImg) const final;

		__declspec(property(get = getOutputMin)) float OutputMin;
		float getOutputMin() const { return m_outputMin; }

		__declspec(property(get = getOutputMax)) float OutputMax;
		float getOutputMax() const { return m_outputMax; }

	private:
		ImageTypePtr normalize(ImageType* inputImg, float srcMin, float srcMax, float outMin, float outMax) const;
		ImageTypePtr clipping(ImageType* inputImg, float outMin, float outMax) const;
		const float m_outputMin;
		const float m_outputMax;
		mutable float m_sourceMin = 0.f;
		mutable float m_sourceMax = 0.f;
	};



	rgPointerDeclaration(ImageStridedPadding);
	class RIGELLEARNINGCOMMON_API ImageStridedPadding : public rg::LearningImageAdjustment
	{
	public:
		using Self = ImageStridedPadding;
		rgClassNameMacro(ImageStridedPadding);
		rgNewVariadicMacro(Self);
		ImageStridedPadding(uint stride, RgBorderPaddingMode padding_mode = RgBorderPaddingMode::RgBorderReflect);

	public:
		ImageTypePtr transformImage(ImageType* inputImg) const final;
		ImageTypePtr transformImage_inverse(ImageType* inputImg) const final;

		__declspec(property(get = getStride)) uint Stride;
		uint getStride() const { return m_stride; }

		__declspec(property(get = getOriginalIndex)) ImageType::IndexType OriginIndex;
		ImageType::IndexType getOriginalIndex() const { return m_org_index; }

		__declspec(property(get = getOriginalSize)) ImageType::SizeType OriginSize;
		ImageType::SizeType getOriginalSize() const { return m_org_size; }

	private:
		ImageType::SizeType calcPaddings(const ImageType::SizeType& size) const;
		const uint m_stride;
		const RgBorderPaddingMode m_padding_mode = RgBorderPaddingMode::RgBorderReflect;
		mutable ImageType::IndexType m_org_index;
		mutable ImageType::SizeType m_org_size;
	};



	rgPointerDeclaration(ImageClipping);
	class RIGELLEARNINGCOMMON_API ImageClipping : public rg::LearningImageAdjustment
	{
	public:
		using Self = ImageClipping;
		rgClassNameMacro(ImageClipping);
		rgNewVariadicMacro(Self);
		ImageClipping(float minval, float maxval);

	public:
		ImageTypePtr transformImage(ImageType* inputImg) const final;
		ImageTypePtr transformImage_inverse(ImageType* inputImg) const final;

		__declspec(property(get = getOutputMin)) float OutputMin;
		float getOutputMin() const { return m_outputMin; }

		__declspec(property(get = getOutputMax)) float OutputMax;
		float getOutputMax() const { return m_outputMax; }

	private:
		ImageTypePtr clipping(ImageType* inputImg, float outMin, float outMax) const;
		const float m_outputMin;
		const float m_outputMax;
	};



	rgPointerDeclaration(ImageFixedRemap);
	class RIGELLEARNINGCOMMON_API ImageFixedRemap : public rg::LearningImageAdjustment
	{
	public:
		using Self = ImageFixedRemap;
		rgClassNameMacro(ImageFixedRemap);
		rgNewVariadicMacro(Self);
		ImageFixedRemap(float inputMin, float inputMax, float outputMin, float outputMax);

	public:
		ImageTypePtr transformImage(ImageType* inputImg) const final;
		ImageTypePtr transformImage_inverse(ImageType* inputImg) const final;

		__declspec(property(get = getInputMin)) float InputMin;
		float getInputMin() const { return m_inputMin; }

		__declspec(property(get = getInputMax)) float InputMax;
		float getInputMax() const { return m_inputMax; }

		__declspec(property(get = getOutputMin)) float OutputMin;
		float getOutputMin() const { return m_outputMin; }

		__declspec(property(get = getOutputMax)) float OutputMax;
		float getOutputMax() const { return m_outputMax; }

	private:
		ImageTypePtr normalize(ImageType* inputImg, float srcMin, float srcMax, float outMin, float outMax) const;
		ImageTypePtr clipping(ImageType* inputImg, float outMin, float outMax) const;
		const float m_inputMin;
		const float m_inputMax;
		const float m_outputMin;
		const float m_outputMax;
		mutable float m_sourceMin = 0.f;
		mutable float m_sourceMax = 0.f;
	};




	template <uint InputDim, uint OutputDim> class TransformBase;
	rgPointerDeclaration(ImageRegistrationTransform);
	class RIGELLEARNINGCOMMON_API ImageRegistrationTransform : public rg::LearningImageAdjustment
	{
	public:
		using Self = ImageRegistrationTransform;
		using TransformType = rg::TransformBase<2, 2>;
		using TransformPtr = std::shared_ptr<TransformType>;
		rgClassNameMacro(ImageRegistrationTransform);
		rgNewVariadicMacro(Self);
		ImageRegistrationTransform(TransformPtr transform);

	public:
		ImageTypePtr transformImage(ImageType* inputImg) const final;
		ImageTypePtr transformImage_inverse(ImageType* inputImg) const final;

		__declspec(property(get = getTransform)) TransformPtr Transform;
		TransformPtr getTransform() const { return m_transform; }

	private:
		ImageTypePtr transform(ImageType* inputImg, bool inverse) const;
		const TransformPtr m_transform;
	};
}
