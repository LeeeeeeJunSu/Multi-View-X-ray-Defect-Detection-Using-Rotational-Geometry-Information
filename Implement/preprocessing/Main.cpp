#include "Preprocessing.h"
#include "RuntimePaths.h"
#include <iostream>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgJson.h>

namespace
{
struct Runtime
{
    Runtime()
    {
        const auto logs = xray::outputPath(L"preprocessing", L"logs");
        rg::Directory::ensureExists(logs);
        rg::InitOptions options;
        options.interactiveSession = false;
        options.logDirectory = logs.c_str();
        rgInit(options);
    }
    ~Runtime()
    {
        rgExit();
    }
};
} // namespace

int wmain(int argc, wchar_t** argv)
{
    if (argc == 2 && rg::String(argv[1]) == L"--help")
    {
        std::wcout << L"Usage: preprocessing [config.json] [--validate]\n"
                      L"No arguments: Data/input/preprocessing/config.json.\n"
                      L"Applies Rigel AIE to every complete projection without changing detector geometry.\n"
                      L"--validate checks the completed source dataset and all images without applying AIE.\n";
        return 0;
    }
    try
    {
        Runtime runtime;
        auto configPath = xray::preprocessing::defaultConfigPath();
        int next = 1;
        if (argc > next && argv[next][0] != L'-')
            configPath = argv[next++];
        bool validateOnly = false;
        if (argc > next)
        {
            if (rg::String(argv[next++]) != L"--validate")
                throw rg::Exception(L"Expected [config.json] [--validate].");
            validateOnly = true;
        }
        if (argc != next)
            throw rg::Exception(L"Too many preprocessing arguments.");
        const auto settings = xray::preprocessing::loadSettings(configPath);
        std::wcout << L"Config: " << settings.configPath.c_str() << L"\n";
        const auto directory = xray::preprocessing::processDataset(settings, validateOnly);
        std::wcout << L"Saved/validated dataset: " << directory.c_str() << L"\n";
        return 0;
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << L"Error: " << error.getDescription().c_str() << L"\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << "\n";
    }
    return 1;
}
