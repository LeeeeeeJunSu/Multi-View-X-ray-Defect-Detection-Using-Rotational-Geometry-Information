#include "Analysis.h"
#include "RuntimePaths.h"
#include <iostream>

int wmain(int argc, wchar_t** argv)
{
    if (argc == 2 && rg::String(argv[1]) == L"--help")
    {
        std::wcout << L"Usage: analysis_visualization [config.json] [--validate]\n"
                      L"Default: Data/input/analysis_visualization/config.json.\n"
                      L"Analyze completed method masks against explicit data_generation defect annotations.\n";
        return 0;
    }
    int result = 0;
    const auto logs = xray::outputPath(L"analysis_visualization", L"logs");
    rg::InitOptions options;
    options.interactiveSession = false;
    options.logDirectory = logs.c_str();
    bool initialized = false;
    try
    {
        rgInit(options);
        initialized = true;
        auto path = xray::inputPath(L"analysis_visualization", L"config.json");
        int next = 1;
        if (argc > next && argv[next][0] != L'-')
            path = argv[next++];
        bool validate = false;
        if (argc > next)
        {
            if (rg::String(argv[next++]) != L"--validate")
                throw rg::Exception(L"Expected [config.json] [--validate].");
            validate = true;
        }
        if (argc != next)
            throw rg::Exception(L"Too many analysis arguments.");
        auto settings = xray::analysis::loadSettings(path);
        if (validate)
            settings.executionMode = L"validate";
        if (settings.executionMode == L"validate")
        {
            xray::analysis::validateInputs(settings);
            std::wcout << L"Complete method outputs, source pairing, geometry and explicit ground truth are valid.\n";
        }
        else
            std::wcout << L"Analysis saved: " << xray::analysis::analyzeDataset(settings).c_str() << L'\n';
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << error.getDescription().c_str() << L'\n';
        result = 1;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        result = 1;
    }
    if (initialized)
        rgExit();
    return result;
}
