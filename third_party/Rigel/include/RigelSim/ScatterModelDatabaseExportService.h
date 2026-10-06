#pragma once

#include "RigelRadEx/RgScatterModelDatabase.h"

#include <functional>
#include <string>
#include <vector>

struct RIGELSIM_API ScatterModelDatabaseExportResult
{
	size_t requested = 0;
	size_t exported = 0;
	size_t skipped = 0;
	size_t unavailable = 0;
	size_t failed = 0;
	size_t notAttempted = 0;
	rg::String message;
	std::vector<rg::String> residualPaths;
};

class RIGELSIM_API ScatterModelDatabaseExportService
{
public:
	static ScatterModelDatabaseExportResult exportRecords(
		const rg::String& internalDatabaseDirectory,
		const std::vector<std::string>& conditionHashes,
		const rg::String& targetDirectory,
		const std::function<void(const rg::String&)>&
			beforePromote = {});
};
