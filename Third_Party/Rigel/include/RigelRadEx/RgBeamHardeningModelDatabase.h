#pragma once
#include "RigelRad/RgXraySpectrum.h"
#include "RgBeamHardeningModel.h"
#include "RgModelDatabaseT.hpp"



namespace rg
{
	namespace rad
	{
		// BHC_<MAT>_E<kVp>[_F<filter1>][_F<filter2>]... .ini

		struct BeamHardeningModelMeta
		{
			// -----------------------------
			// 식별 정보 (파일명에도 포함됨)
			// -----------------------------
			rg::String material;
			double     maxEnergy = 0.0;

			std::vector<XrayFilterMaterialInfo> filters;

			rg::String filename;
			rg::String fullpath;

			// -----------------------------
			// 비교 연산 (정렬 / 검색용)
			// -----------------------------
			bool operator==(const BeamHardeningModelMeta& other) const
			{
				if (material != other.material) return false;
				if (maxEnergy != other.maxEnergy) return false;
				if (filters.size() != other.filters.size()) return false;
				for (size_t i = 0; i < filters.size(); ++i)
				{
					if (filters[i].name != other.filters[i].name)
						return false;
					if (filters[i].thicknessMM != other.filters[i].thicknessMM)
						return false;
				}
				return true;
			}
		};



		// -------------------------------------------------
		// Filename Policy
		// -------------------------------------------------
		struct RIGELRADEX_API BeamHardeningFilenamePolicy
		{
			static bool parseFilename(
				const rg::String& filename,
				BeamHardeningModelMeta& outMeta);

			static rg::String makeFilename(
				const rg::rad::BeamHardeningModel* model);
		};


		// -------------------------------------------------
	// Database alias
	// -------------------------------------------------
		using BeamHardeningModelDatabase =
			ModelDatabaseT<
			rg::rad::BeamHardeningModel,
			BeamHardeningModelMeta,
			BeamHardeningFilenamePolicy>;

		using BeamHardeningModelDatabasePtr = std::shared_ptr<BeamHardeningModelDatabase>;
	}
}