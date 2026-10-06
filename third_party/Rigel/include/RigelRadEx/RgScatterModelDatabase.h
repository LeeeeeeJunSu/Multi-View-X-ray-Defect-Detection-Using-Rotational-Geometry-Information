#pragma once
#include "RigelRad/RgXraySpectrum.h"
#include "RigelRadEx/RgScatterModel.h"
#include "RgModelDatabaseT.hpp"



namespace rg
{
	namespace rad
	{
		//rgPointerDeclaration(ScatterModelDatabase);

		// SM_<MAT><t>x<n>_E<kVp>_SOD<sod>_SDD<sdd>[_F<filter1>][_F<filter2>]... .bin

		struct ScatterModelMeta
		{
			rg::String material;
			float      sheetThickness;
			int        sheetCount;
			float      energy_kVp;
			double     SOD;
			double     SDD;
			rg::String filename;
			rg::String fullpath;
			std::vector<XrayFilterMaterialInfo> filters;

			bool operator==(const ScatterModelMeta& other) const
			{
				return material == other.material &&
					sheetThickness == other.sheetThickness &&
					sheetCount == other.sheetCount &&
					energy_kVp == other.energy_kVp &&
					SOD == other.SOD &&
					SDD == other.SDD &&
					filters == other.filters;
			}
		};


		struct RIGELRADEX_API ScatterFilenamePolicy
		{
			static bool parseFilename(
				const rg::String& filename,
				ScatterModelMeta& outMeta);

			static rg::String makeFilename(
				const rg::rad::ScatterModel* model);
		};



		// -------------------------------------------------
		// Database alias
		// -------------------------------------------------
		using ScatterModelDatabase =
			ModelDatabaseT<
			rg::rad::ScatterModel,
			ScatterModelMeta,
			ScatterFilenamePolicy>;

		using ScatterModelDatabasePtr = std::shared_ptr<ScatterModelDatabase>;
	}
}



