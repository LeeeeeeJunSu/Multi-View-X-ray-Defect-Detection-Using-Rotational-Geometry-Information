#pragma once
#include "RigelCore/RgImage.h"
#include "RigelCore/RgRotatedBox.hpp"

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
		std::vector<double> profile;
		std::vector<double> peak_detection_profile;
		std::vector<SRbWirePairMeasurement> wire_pairs;
		double srb_mm = 0.0;
		double srb_lp_per_mm = 0.0;
		int srb_pair_index = -1;
		bool is_srb_interpolated = false;
		bool srb_uses_zero_r_pair = false;

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;
	};

	struct RIGELANALYSIS_API SRbAnalysisParam
	{
		RotatedBox profile_box;
		double angle_range_deg = 5.0;
		double dip_threshold_percent = 20.0;
		SRbWirePairMappingMode wire_pair_mapping_mode = SRbWirePairMappingMode::RequireFullPhantom;
		SRbPhantomSpec phantom;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp(profile_box),
				rgMakeNvp(angle_range_deg),
				rgMakeNvp(dip_threshold_percent),
				rgMakeNvp(wire_pair_mapping_mode),
				rgMakeNvp(phantom));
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
