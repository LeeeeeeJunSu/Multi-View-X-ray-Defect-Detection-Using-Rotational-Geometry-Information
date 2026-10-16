#include "DataGeneration.h"
#include "RuntimePaths.h"
#include <iostream>
#include <RigelCore/RgJson.h>

namespace
{
struct Runtime
{
    Runtime()
    {
        rg::InitOptions options;
        options.interactiveSession = false;
        const auto logs = xray::outputPath(L"data_generation", L"logs");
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
        std::wcout << L"Usage: data_generation [config.json] [--validate|--prepare]\n"
                      L"No arguments: use Data/input/data_generation/config.json and its execution_mode.\n"
                      L"--validate checks every volume, defect annotation and simulation setting.\n"
                      L"--prepare archives all volumes, projection annotations and jobs without simulation.\n"
                      L"Default runs RigelSim GGEMS GPU Monte Carlo, one process per acquisition.\n";
        return 0;
    }
    try
    {
        Runtime runtime;
        if (argc == 3 && rg::String(argv[1]) == L"--worker")
        {
            rg::JsonDocument job;
            if (!job.load(argv[2]))
                throw rg::Exception(L"Cannot read the acquisition job.");
            const auto settings = xray::generation::loadSettings(job.root().value(L"configuration", L""));
            return xray::generation::runWorker(settings, argv[2]);
        }
        auto configPath = xray::generation::defaultConfigPath();
        int next = 1;
        if (argc > next && argv[next][0] != L'-')
            configPath = argv[next++];
        rg::String modeOverride;
        if (argc > next)
        {
            const rg::String option = argv[next++];
            if (option != L"--validate" && option != L"--prepare")
                throw rg::Exception(L"Expected [config.json] [--validate|--prepare]. Use --help for usage.");
            modeOverride = option == L"--validate" ? L"validate" : L"prepare";
        }
        if (argc != next)
            throw rg::Exception(L"Too many arguments. Use --help for usage.");
        auto settings = xray::generation::loadSettings(configPath);
        if (!modeOverride.empty())
            settings.executionMode = modeOverride;
        std::wcout << L"Config: " << settings.configPath.c_str() << L"\nMode: " << settings.executionMode.c_str()
                   << L"\n";
        if (settings.executionMode == L"validate")
        {
            xray::generation::validateSimulationMaterials(settings);
            xray::generation::validateInputs(settings);
            std::wcout << L"RAW layout, materials and source settings are valid.\n"
                          L"GGEMS availability has not been checked.\n";
            return 0;
        }
        const auto output = xray::generation::generateDataset(settings, settings.executionMode == L"prepare");
        std::wcout << L"Saved dataset: " << output.c_str() << L"\n";
        return 0;
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << L"Error: " << error.getDescription().c_str() << L"\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << '\n';
    }
    return 1;
}
