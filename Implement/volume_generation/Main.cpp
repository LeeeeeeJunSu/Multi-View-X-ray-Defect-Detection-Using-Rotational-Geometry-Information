#include "VolumeGeneration.h"
#include "RuntimePaths.h"
#include <iostream>

namespace
{
struct Runtime
{
    Runtime()
    {
        rg::InitOptions options;
        options.interactiveSession = false;
        const auto logs = xray::outputPath(L"volume_generation", L"logs");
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
        std::wcout << L"Usage: volume_generation [config.json] [--validate]\n"
                      L"No arguments: Data/input/volume_generation/config.json and its execution_mode.\n"
                      L"Generate material-index RAW: box/cylinder or layered Z-cylinder with typed defects.\n"
                      L"Defect sizes are longest principal-axis diameters in millimetres.\n";
        return 0;
    }
    try
    {
        Runtime runtime;
        auto config = xray::volume_generation::defaultConfigPath();
        int next = 1;
        if (argc > next && argv[next][0] != L'-')
            config = argv[next++];
        bool validateOnly = false;
        if (argc > next)
        {
            if (rg::String(argv[next++]) != L"--validate")
                throw rg::Exception(L"Expected [config.json] [--validate]. Use --help for usage.");
            validateOnly = true;
        }
        if (argc != next)
            throw rg::Exception(L"Too many arguments. Use --help for usage.");
        auto settings = xray::volume_generation::loadSettings(config);
        if (validateOnly)
            settings.executionMode = L"validate";
        if (settings.executionMode == L"validate")
        {
            xray::volume_generation::validateSettings(settings);
            std::wcout << L"Volume configuration is valid. Random packing is checked during generation.\n";
            if (settings.objectShape == L"layered_cylinder")
            {
                const auto bytes = static_cast<std::uint64_t>(settings.volumeSize[0]) * settings.volumeSize[1] *
                                   settings.volumeSize[2];
                std::wcout << L"Normal samples: " << xray::volume_generation::normalSampleCount(settings)
                           << L", defective samples: "
                           << settings.volumeCount - xray::volume_generation::normalSampleCount(settings)
                           << L". RAW bytes per volume: " << bytes << L", total: " << bytes * settings.volumeCount
                           << L".\n"
                              L"Material densities are metadata; RigelSim resolves material physics by name.\n";
                if (settings.defectPlacement.enabled)
                    std::wcout << L"Every defect and its changed voxel cells must fit fully inside "
                               << (settings.defectPlacement.requireAllViews ? L"each of " : L"at least one of ")
                               << settings.defectPlacement.viewCount << L" central-Z detector views.\n";
            }
            return 0;
        }
        const auto output = xray::volume_generation::generateDataset(settings);
        std::wcout << L"Saved volume dataset: " << output.c_str() << L"\n";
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
