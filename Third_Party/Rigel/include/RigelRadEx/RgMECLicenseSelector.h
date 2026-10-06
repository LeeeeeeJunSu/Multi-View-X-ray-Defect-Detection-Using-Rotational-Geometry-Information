#pragma once






namespace rg
{
    namespace rad
    {
        class RIGELRADEX_API MECLicenseSelector {
        public:
            // 1. 폴더 내 모든 .dat 라이선스 파일 전체 경로 리스트 반환
            static std::vector<std::wstring> listLicenseFiles(const std::wstring& folderPath);

            // 2. 경로 전체 리스트에서 "이름만" 추출 (확장자 및 경로 제외)
            static std::vector<std::wstring> extractLicenseNames(const std::vector<std::wstring>& fullPaths);

            // 3. 선택된 파일 경로를 기반으로 복호화 및 환경변수 등록
            static bool activateLicenseByPath(
                const std::wstring& licenseFullPath,
                const std::wstring& envVarName = L"LM_LICENSE_FILE",
                bool overwrite = true);

        private:
            static std::wstring getPermanentLicenseDir();
            static std::wstring getPathFromEnv(const std::wstring& varName);
        };
    }
}
