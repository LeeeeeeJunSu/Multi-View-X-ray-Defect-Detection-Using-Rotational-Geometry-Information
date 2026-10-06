#pragma once
#include "RgLearningDef.h"
#include "RigelCore/RgVector.hpp"

namespace rg
{
	class RIGELLEARNINGCOMMON_API DataAugmentationSpec
	{
	public:
		DataAugmentationSpec();
		~DataAugmentationSpec();

	public:
		__declspec(property(get = getEnabled, put = setEnabled)) bool Enabled;
		__declspec(property(get = getHorizontalFlip, put = setHorizontalFlip)) bool HorizontalFlip;
		__declspec(property(get = getVerticalFlip, put = setVerticalFlip)) bool VerticalFlip;
		__declspec(property(get = getTranslation, put = setTranslation)) const RgVec2f& Translation;
		__declspec(property(get = getRotationDegree, put = setRotationDegree)) float RotationDegree;
		__declspec(property(get = getScale, put = setScale)) const RgVec2f& Scale;
		__declspec(property(get = getIntensityGain, put = setIntensityGain)) float IntensityGain;
		__declspec(property(get = getIntensityBias, put = setIntensityBias)) float IntensityBias;
		__declspec(property(get = getNoiseStd, put = setNoiseStd)) float NoiseStd;

		bool getEnabled() const { return m_enabled; }
		void setEnabled(bool val) { m_enabled = val; }
		bool getHorizontalFlip() const { return m_horizontal_flip; }
		void setHorizontalFlip(bool val) { m_horizontal_flip = val; }
		bool getVerticalFlip() const { return m_vertical_flip; }
		void setVerticalFlip(bool val) { m_vertical_flip = val; }
		const RgVec2f& getTranslation() const { return m_translation; }
		void setTranslation(const RgVec2f& val) { m_translation = val; }
		float getRotationDegree() const { return m_rotation_degree; }
		void setRotationDegree(float val) { m_rotation_degree = val; }
		const RgVec2f& getScale() const { return m_scale; }
		void setScale(const RgVec2f& val) { m_scale = val; }
		float getIntensityGain() const { return m_intensity_gain; }
		void setIntensityGain(float val) { m_intensity_gain = val; }
		float getIntensityBias() const { return m_intensity_bias; }
		void setIntensityBias(float val) { m_intensity_bias = val; }
		float getNoiseStd() const { return m_noise_std; }
		void setNoiseStd(float val) { m_noise_std = val; }

		bool hasReflectTransform() const;
		bool hasAffineTransform() const;
		bool hasGeometricTransform() const;
		bool hasIntensityTransform() const;
		bool hasNoiseTransform() const;
		bool hasInputIntensityTransform() const;
		bool operator==(const DataAugmentationSpec& other) const;
		bool operator!=(const DataAugmentationSpec& other) const { return !(*this == other); }

	private:
		bool m_enabled = false;
		bool m_horizontal_flip = false;
		bool m_vertical_flip = false;
		RgVec2f m_translation = rgVec2f(0.0f, 0.0f);
		float m_rotation_degree = 0.0f;
		RgVec2f m_scale = rgVec2f(1.0f, 1.0f);
		float m_intensity_gain = 1.0f;
		float m_intensity_bias = 0.0f;
		float m_noise_std = 0.0f;
	};
}
