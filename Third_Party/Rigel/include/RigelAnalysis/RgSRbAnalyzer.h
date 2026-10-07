#pragma once
#include "RigelCore/RgImage.h"
#include "RigelCore/RgRotatedBox.hpp"

#include <exception>
#include <string>

namespace rg {

	rgPointerDeclaration(SRbAnalysisResult);

	struct SRbWirePairSpec
	{
		uint32_t pair_index = 0;
		double wire_diameter_mm = 0.0;
		double lp_per_mm = 0.0;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp(pair_index),
				rgMakeNvp(wire_diameter_mm),
				rgMakeNvp(lp_per_mm));
		}
	};

	class RIGELANALYSIS_API SRbPhantomSpec
	{
	public:
		String name;
		std::vector<SRbWirePairSpec> pairs;

	public:
		bool isValid() const;

		bool savePresetJson(const String& filename) const;
		static SRbPhantomSpec loadPresetJson(const String& filename);

		static SRbPhantomSpec createDuplexWireIQI13D();
		static SRbPhantomSpec createDuplexWireIQI15D();
		static SRbPhantomSpec createDuplexWireIQI17D();

	private:
		friend class cereal::access;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp(name),
				rgMakeNvp(pairs));
		}
	};

	enum class SRbAnalysisStatus
	{
		Success,
		InvalidInput,
		InvalidPhantomSpec,
		AngleDetectionFailed,
		WirePairDetectionFailed,
		NotImplemented
	};

	enum class SRbWirePairMappingMode
	{
		RequireFullPhantom,
		AlignDetectedToFinestPairs
	};

	/// Outcome of comparing the integrated band width against the projected wire length.
	enum class SRbBandLengthRatioState
	{
		/// The wire length was not supplied, so the ratio carries no meaning.
		NotEvaluated,
		InRange,
		OutOfRange
	};

	/**
	 * @brief SRb 판독 방식.
	 *
	 * Discrete 는 규격의 판독 절차다. 굵은 쌍부터 훑어 처음으로 분리되지 않은 쌍의 표값을 그대로
	 * 보고한다. Interpolated 는 임계를 가로지르는 두 쌍 사이를 선형 보간해 표에 없는 값을 낸다.
	 */
	enum class SRbReadingMode
	{
		Interpolated,
		Discrete
	};

	struct SRbWirePairMeasurement
	{
		uint32_t pair_index = 0;
		double center_position_mm = 0.0;
		uint32_t peak_count = 0;
		bool valid = false;
		bool has_dip = false;
		bool is_srb_interpolation_pair = false;
		double left_peak_position_mm = 0.0;
		double right_peak_position_mm = 0.0;
		double dip_position_mm = 0.0;
		double left_peak_value = 0.0;
		double right_peak_value = 0.0;
		double dip_value = 0.0;
		double dip = 0.0;
		double air_value = 0.0;
		double background = 0.0;
		double r = 0.0;
		/// Contrast-to-noise ratio of this wire pair, measured against the profile's common air
		/// baseline: the air baseline minus the mean of peak_values, divided by the shared robust
		/// noise of the air region. Clamped at zero. Zero unless wire_cnr_is_valid is set.
		double wire_cnr = 0.0;
		bool wire_cnr_is_valid = false;
		std::vector<double> peak_positions_mm;
		std::vector<double> peak_values;
	};

	class RIGELANALYSIS_API SRbAnalysisResult : public Object
	{
	public:
		using Self = SRbAnalysisResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(SRbAnalysisResult);

	public:
		SRbAnalysisResult() = default;
		virtual ~SRbAnalysisResult() = default;

	public:
		bool is_valid = false;
		bool is_partial_phantom = false;
		SRbAnalysisStatus status = SRbAnalysisStatus::InvalidInput;
		RotatedBox input_profile_box;
		RotatedBox detected_profile_box;
		double detected_angle_deg = 0.0;
		size_t expected_wire_pair_count = 0;
		double profile_spacing_mm = 0.0;
		/// Number of image rows the integrated profile asks for. It follows the sampler's own truncation
		/// of the requested band thickness and is never lowered to fit the image.
		uint32_t profile_band_px = 0;
		/// Part of the requested integration band lies outside the image, so the columns it covers were
		/// averaged over fewer rows than profile_band_px. The band width is not lowered; this is a
		/// diagnostic only.
		bool band_outside_image = false;
		/// The band is thinner than the diagnostic minimum. The measurement still runs.
		bool band_below_minimum = false;
		/// Band width as a percentage of the projected wire length. Zero when the wire length is unknown.
		double band_length_ratio_percent = 0.0;
		SRbBandLengthRatioState band_length_ratio_state = SRbBandLengthRatioState::NotEvaluated;
		/// Contrast-to-noise ratio of the integrated profile: the coarsest measured pair's background
		/// divided by the robust noise of the air region. Zero unless profile_cnr_is_valid is set.
		double profile_cnr = 0.0;
		bool profile_cnr_is_valid = false;
		/// The profile CNR is valid but below the diagnostic minimum. The measurement still runs.
		bool profile_cnr_below_minimum = false;
		/// Wire CNR of the pair the SRb reading came from. That is the pair at srb_pair_index when a
		/// pair was read directly, and otherwise the coarser of the two interpolation pairs. Zero
		/// unless srb_pair_wire_cnr_is_valid is set.
		double srb_pair_wire_cnr = 0.0;
		bool srb_pair_wire_cnr_is_valid = false;
		/// Smallest wire_cnr among the pairs that carry one. Zero unless minimum_wire_cnr_is_valid is set.
		double minimum_wire_cnr = 0.0;
		bool minimum_wire_cnr_is_valid = false;
		std::vector<double> profile;
		std::vector<double> peak_detection_profile;
		std::vector<SRbWirePairMeasurement> wire_pairs;
		double srb_mm = 0.0;
		double srb_lp_per_mm = 0.0;
		int srb_pair_index = -1;
		/// True when the reported SRb was produced by linear interpolation between two pairs. It is not
		/// the standard's reading, which takes the first unresolved pair's table value - that is
		/// SRbReadingMode::Discrete.
		bool is_srb_interpolated = false;
		bool srb_uses_zero_r_pair = false;
		/// Estimated image mm per phantom mm, taken from the wire pair matching. Zero when no pair matched.
		double projection_scale = 0.0;
		/// The reading was finer than one image pixel and was raised to the pixel size.
		bool srb_clamped_to_pixel_size = false;
		/// Total unsharpness: twice the reported SRb. Zero when there is no reading.
		double unsharpness_mm = 0.0;
		SRbReadingMode reading_mode_used = SRbReadingMode::Interpolated;

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;
	};

	struct RIGELANALYSIS_API SRbAnalysisParam
	{
		RotatedBox profile_box;
		double angle_range_deg = 5.0;
		double dip_threshold_percent = 20.0;
		SRbWirePairMappingMode wire_pair_mapping_mode = SRbWirePairMappingMode::RequireFullPhantom;
		/// Wire length projected onto the image plane, in mm. Zero means unknown, which turns the band
		/// length ratio diagnostic off. It is not part of the phantom preset because the projected
		/// length depends on the magnification.
		double wire_length_mm = 0.0;
		SRbReadingMode reading_mode = SRbReadingMode::Interpolated;
		SRbPhantomSpec phantom;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp(profile_box),
				rgMakeNvp(angle_range_deg),
				rgMakeNvp(dip_threshold_percent),
				rgMakeNvp(wire_pair_mapping_mode));
			// 하위 호환: 구 아카이브에는 wire_length_mm·reading_mode 가 없다. cereal JSON 입력
			// 아카이브는 NVP 가 없으면 던지지만 던지기 전에 탐색 위치를 되돌리므로 뒤 필드는 그대로
			// 읽힌다. 출력 아카이브는 여기서 던지지 않는다.
			try
			{
				archive(rgMakeNvp(wire_length_mm));
			}
			catch (const std::exception& ex)
			{
				const std::string message = ex.what();
				if (message.find("provided NVP (wire_length_mm) not found") == std::string::npos)
					throw;
				wire_length_mm = 0.0;
			}
			try
			{
				archive(rgMakeNvp(reading_mode));
			}
			catch (const std::exception& ex)
			{
				const std::string message = ex.what();
				if (message.find("provided NVP (reading_mode) not found") == std::string::npos)
					throw;
				reading_mode = SRbReadingMode::Interpolated;
			}
			archive(rgMakeNvp(phantom));
		}
	};

	template <typename T>
	class RIGELANALYSIS_API SRbAnalyzer
	{
	public:
		static SRbAnalysisResultPtr execute(rg::Image<T, 2>* img, const SRbAnalysisParam& param);
	};

} // namespace rg

template <typename T>
inline rg::SRbAnalysisResultPtr rgSRbAnalyze(rg::Image<T, 2>* img, const rg::SRbAnalysisParam& param)
{
	return rg::SRbAnalyzer<T>::execute(img, param);
}
