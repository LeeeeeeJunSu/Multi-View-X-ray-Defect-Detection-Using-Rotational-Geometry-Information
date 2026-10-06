#pragma once

namespace rg
{
	namespace test
	{
		// for internal use !!!
		RIGELCORE_API void setDataRootPath(const rg::String& dir);
		RIGELCORE_API rg::String getDataRootPath();

		RIGELCORE_API rg::String getSubDataPath(const rg::String& subdir);
		RIGELCORE_API rg::String getOutputPath(const rg::String& subdir);

		inline rg::String getDataPath(const rg::String& subdir)
		{
#ifdef TEST_DATA_ROOT
			rg::String testDataRoot = TEST_DATA_ROOT;
			if (getDataRootPath() != testDataRoot)
				setDataRootPath(testDataRoot);
#endif
			return getSubDataPath(subdir);
		}

		RIGELCORE_API void printProgress(size_t cur, size_t total, const rg::String& name = L"");

		RIGELCORE_API void printProgress(double progress/*0~1*/, const rg::String& name = L"");
	}
}


