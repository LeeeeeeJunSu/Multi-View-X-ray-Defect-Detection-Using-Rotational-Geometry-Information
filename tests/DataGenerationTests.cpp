#include "DataGeneration.h"
#include "Settings.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <Windows.h>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>

namespace
{
void check(bool condition, const char* message)
{
    if (!condition)
        throw std::runtime_error(message);
}

template <typename F> void mustFail(F action)
{
    bool failed = false;
    try
    {
        action();
    }
    catch (const rg::Exception&)
    {
        failed = true;
    }
    check(failed, "Expected data generation validation failure.");
}

xray::generation::Settings fixture()
{
    auto settings = xray::generation::loadSettings(xray::inputPath(L"01_data_generation", L"config.example.json"));
    settings.outputRoot =
        xray::outputPath(L"01_data_generation", rg::format(L"tests/fixture_%lu", GetCurrentProcessId()));
    check(rg::Directory::ensureExists(settings.outputRoot), "Cannot create test directory.");
    settings.volumePath = settings.outputRoot + L"/볼륨.raw";
    settings.volumeSize = {8, 8, 8};
    settings.voxelSpacingMm = {0.5f, 1.0f, 0.75f};
    settings.photonCounts = {100, 200};
    settings.viewCount = 4;
    settings.detectorSize = {16, 16};
    return settings;
}

template <typename T> void writeRaw(const rg::String& path, std::vector<T> pixels)
{
    check(rg::File::write(path, pixels.data(), pixels.size() * sizeof(T)) == pixels.size() * sizeof(T),
          "RAW fixture write failed.");
}

template <typename T> void checkRawBytes(const rg::String& path, const std::vector<T>& expected)
{
    const auto byteCount = expected.size() * sizeof(T);
    check(rg::File::sizeOf(path) == byteCount, "Input RAW byte count changed.");
    auto raw = RgImage3b::New(RgMemHost, rgSize3u(static_cast<unsigned int>(byteCount), 1, 1));
    raw->load(L"%ls", path.c_str());
    const auto* begin = reinterpret_cast<const unsigned char*>(expected.data());
    check(raw->download() == std::vector<unsigned char>(begin, begin + byteCount), "Input RAW bytes changed.");
}

void testConfiguration()
{
    auto settings = fixture();
    xray::generation::validateSettings(settings);
    check(xray::generation::acquisitionCount(settings) == 8, "Wrong acquisition count.");
    check(xray::generation::viewAngle(settings, 3) == 270, "Full circle must exclude duplicate 360-degree view.");
    check(xray::generation::acquisitionSeed(settings, 7) == settings.baseSeed + 7, "Seeds must differ for each shot.");
    settings.baseSeed = std::numeric_limits<long>::max();
    mustFail([&] { xray::generation::validateSettings(settings); });
    settings = fixture();
    settings.voxelSpacingMm[0] = 0;
    mustFail([&] { xray::generation::validateSettings(settings); });
    settings = fixture();
    settings.photonCounts = {100, 100};
    mustFail([&] { xray::generation::validateSettings(settings); });
    settings = fixture();
    settings.executionMode = L"unknown";
    mustFail([&] { xray::generation::validateSettings(settings); });
    settings = fixture();
    rg::JsonDocument json;
    check(json.load(settings.configPath), "Cannot load example config.");
    json.root().child(L"volume").child(L"size").at(0).assign(8.5);
    const auto invalid = settings.outputRoot + L"/invalid.json";
    json.save(invalid);
    mustFail([&] { xray::generation::loadSettings(invalid); });
}

void testRawTypesAndMaterialAssignment()
{
    auto settings = fixture();
    const size_t count = 512;
    writeRaw<unsigned char>(settings.volumePath, std::vector<unsigned char>(count, 1));
    auto volume = xray::generation::loadMaterialVolume(settings, settings.volumePath);
    check(volume->Spacing[1] == 1.0f && volume->Size[2] == 8, "RAW spatial information was not preserved.");
    for (const auto& type : {L"uint16", L"int16", L"float32"})
    {
        settings.pixelType = type;
        if (settings.pixelType == L"uint16")
            writeRaw<unsigned short>(settings.volumePath, std::vector<unsigned short>(count, 1));
        else if (settings.pixelType == L"int16")
            writeRaw<short>(settings.volumePath, std::vector<short>(count, 1));
        else
            writeRaw<float>(settings.volumePath, std::vector<float>(count, 1));
        volume = xray::generation::loadMaterialVolume(settings, settings.volumePath);
        check(volume->getPixel(rgIndex3u(0, 0, 0)) == 1, "Typed RAW material labels were corrupted.");
    }
    settings.pixelType = L"float32";
    auto values = std::vector<float>(count, 1);
    values[0] = 0.5f;
    writeRaw(settings.volumePath, values);
    mustFail([&] { xray::generation::loadMaterialVolume(settings, settings.volumePath); });
    values[0] = std::numeric_limits<float>::quiet_NaN();
    writeRaw(settings.volumePath, values);
    mustFail([&] { xray::generation::loadMaterialVolume(settings, settings.volumePath); });
    settings.pixelType = L"int16";
    settings.voxelValues = L"intensity";
    settings.materialRanges = {{-1024, 0, 0}, {0, 4096, 1}};
    auto ct = std::vector<short>(count, 1500);
    ct[0] = -1000;
    ct[1] = 0;
    writeRaw(settings.volumePath, ct);
    xray::generation::validateSettings(settings);
    volume = xray::generation::loadMaterialVolume(settings, settings.volumePath);
    check(volume->getPixel(rgIndex3u(0, 0, 0)) == 0 && volume->getPixel(rgIndex3u(1, 0, 0)) == 1,
          "Intensity range boundary mapping is incorrect.");
    ct[0] = 4096;
    writeRaw(settings.volumePath, ct);
    mustFail([&] { xray::generation::loadMaterialVolume(settings, settings.volumePath); });
    settings.materialRanges[1].minimum = -10;
    mustFail([&] { xray::generation::validateSettings(settings); });
    settings = fixture();
    writeRaw<unsigned char>(settings.volumePath, std::vector<unsigned char>(count - 1, 1));
    mustFail([&] { xray::generation::loadMaterialVolume(settings, settings.volumePath); });
    writeRaw<unsigned char>(settings.volumePath, std::vector<unsigned char>(count, 2));
    mustFail([&] { xray::generation::loadMaterialVolume(settings, settings.volumePath); });
}

template <typename T>
void testInputPreparation(xray::generation::Settings settings, const std::vector<T>& pixels,
                          const std::vector<unsigned char>& expectedMaterials)
{
    writeRaw<T>(settings.volumePath, pixels);
    const auto source = xray::generation::loadMaterialVolume(settings, settings.volumePath);
    check(source->download() == expectedMaterials, "Input material values must be preserved.");
    xray::generation::validateInputs(settings);
    checkRawBytes(settings.volumePath, pixels);
    const auto directory = xray::generation::generateDataset(settings, true);
    rg::JsonDocument manifest;
    check(manifest.load(directory + L"/dataset.json"), "Dataset manifest is missing.");
    const auto root = manifest.root();
    check(root.value(L"status", L"") == L"prepared" && root.child(L"acquisitions").numChildren() == 8 &&
              root.value(L"acquisitions_completed", -1) == 0,
          "Only photon counts times views should be prepared.");
    const auto archivePath = root.value(L"volume", L"");
    checkRawBytes(archivePath, pixels);
    checkRawBytes(settings.volumePath, pixels);
    auto snapshot = xray::generation::loadSettings(root.value(L"configuration", L""));
    check(snapshot.volumeSize == settings.volumeSize && snapshot.photonCounts == settings.photonCounts &&
              snapshot.pixelType == settings.pixelType && snapshot.voxelValues == settings.voxelValues &&
              rg::FilePath::getAbsolutePath(snapshot.volumePath) == rg::FilePath::getAbsolutePath(archivePath) &&
              snapshot.executionMode == settings.executionMode,
          "Archived settings must describe the immutable input snapshot.");
    rg::JsonDocument metadata;
    check(metadata.load(root.value(L"volume_metadata", L"")) &&
              metadata.root().value(L"pixel_type", L"") == settings.pixelType,
          "Volume metadata must retain the original RAW pixel type.");
    // Changing the external input after preparation cannot change a worker's input.
    writeRaw<T>(settings.volumePath, std::vector<T>(pixels.size(), 0));
    for (const auto& node : root.child(L"acquisitions").children())
    {
        check(node.value(L"status", L"") == L"pending" && !rg::File::exists(node.value(L"result", L"")),
              "Preparation must not run Monte Carlo or mark images complete.");
        rg::JsonDocument job;
        check(job.load(node.value(L"job", L"")), "Acquisition job is missing.");
        const auto volume = xray::generation::loadMaterialVolume(snapshot, job.root().value(L"volume", L""));
        check(volume->download() == expectedMaterials && volume->Origin == source->Origin &&
                  volume->Spacing == source->Spacing,
              "Workers must use the same input materials and spatial layout for every acquisition.");
    }
    // An invalid job must fail before transport and persist a failed result.
    const auto firstJobPath = root.child(L"acquisitions").at(0).value(L"job", L"");
    rg::JsonDocument invalidJob;
    check(invalidJob.load(firstJobPath), "Cannot load job for failure-path verification.");
    invalidJob.root().set(L"random_seed", 0);
    invalidJob.save(firstJobPath);
    check(xray::generation::runWorker(snapshot, firstJobPath) == 1, "Invalid worker job must fail.");
    rg::JsonDocument failure;
    check(failure.load(root.child(L"acquisitions").at(0).value(L"result", L"")) &&
              failure.root().value(L"status", L"") == L"failed",
          "Failed worker must save its failure status.");
    mustFail([&] { xray::generation::runWorker(snapshot, firstJobPath); });
}

void testUnmodifiedInputAndPreparation()
{
    auto settings = fixture();
    settings.outputRoot += L"/uint8";
    std::vector<unsigned char> labels(512, 1);
    // Holes and multiple material values already present in the supplied RAW must survive.
    labels[0] = 0;
    labels[219] = 0;
    labels[292] = 0;
    testInputPreparation(settings, labels, labels);
    settings = fixture();
    settings.outputRoot += L"/int16";
    settings.pixelType = L"int16";
    settings.voxelValues = L"intensity";
    settings.materialRanges = {{-1024, 0, 0}, {0, 4096, 1}};
    std::vector<short> intensities(512, 1500);
    intensities[0] = intensities[219] = intensities[292] = -1000;
    testInputPreparation(settings, intensities, labels);
    // A single-material empty scene is valid; no special host material is required.
    settings = fixture();
    settings.materials = {L"Galactic"};
    const std::vector<unsigned char> vacuum(512, 0);
    writeRaw(settings.volumePath, vacuum);
    xray::generation::validateInputs(settings);
    check(xray::generation::loadMaterialVolume(settings, settings.volumePath)->download() == vacuum,
          "A valid single-material input must remain unchanged.");
}

void testGgemsAcquisitions()
{
    auto settings = fixture();
    // Two acquisitions verify that the parent launches separate single-run GGEMS processes.
    settings.photonCounts = {10000};
    settings.viewCount = 2;
    settings.outputRoot += L"/GPU smoke 테스트";
    writeRaw<unsigned char>(settings.volumePath, std::vector<unsigned char>(512, 1));
    const auto directory = xray::generation::generateDataset(settings, false);
    rg::JsonDocument manifest;
    check(manifest.load(directory + L"/dataset.json"), "GPU smoke manifest is missing.");
    const auto root = manifest.root();
    check(root.value(L"status", L"") == L"complete" && root.value(L"acquisitions_completed", -1) == 2,
          "Both process-isolated GPU acquisitions must complete.");
    for (const auto& entry : root.child(L"acquisitions").children())
    {
        rg::JsonDocument result;
        check(result.load(entry.value(L"result", L"")) && result.root().value(L"status", L"") == L"complete",
              "GPU worker did not save a complete result.");
        const auto energy = rgLoadImageT<float>(result.root().value(L"energy_image", L""))->download();
        const auto normalized = rgLoadImageT<float>(result.root().value(L"normalized_image", L""))->download();
        check(energy.size() == 256 && normalized.size() == energy.size(), "Incorrect GPU TIFF shape.");
        double sum = 0;
        for (size_t index = 0; index < energy.size(); ++index)
        {
            sum += energy[index];
            const double expected = energy[index] / 10000.0;
            check(std::abs(normalized[index] - expected) <= 1e-6 * std::max(1.0, expected),
                  "Photon normalization did not survive float32 TIFF round-trip.");
        }
        check(sum > 0, "GPU simulation returned no detector signal.");
    }
    std::cout << "Two GGEMS GPU acquisitions and float32 TIFF normalization passed.\n";
}
} // namespace

int wmain(int argc, wchar_t** argv)
{
    rg::InitOptions options;
    options.interactiveSession = false;
    options.logDirectory = xray::outputPath(L"01_data_generation", L"tests/logs").c_str();
    rgInit(options);
    int result = 0;
    try
    {
        if (argc == 3 && rg::String(argv[1]) == L"--worker")
        {
            rg::JsonDocument job;
            check(job.load(argv[2]), "Cannot read GPU smoke worker job.");
            result = xray::generation::runWorker(
                xray::generation::loadSettings(job.root().value(L"configuration", L"")), argv[2]);
        }
        else if (argc == 2 && rg::String(argv[1]) == L"--ggems")
            testGgemsAcquisitions();
        else
        {
            testConfiguration();
            testRawTypesAndMaterialAssignment();
            testUnmodifiedInputAndPreparation();
            std::cout << "Data generation tests passed. GPU Monte Carlo transport was not invoked.\n";
        }
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << error.getDescription().c_str() << L"\n";
        result = 1;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        result = 1;
    }
    rgExit();
    if (result == 0)
    {
        // Keep failure artifacts for diagnosis, but successful tests must not accumulate RAW/run fixtures.
        const auto directory =
            xray::outputPath(L"01_data_generation", rg::format(L"tests/fixture_%lu", GetCurrentProcessId()));
        std::error_code error;
        std::filesystem::remove_all(std::filesystem::path(directory.c_str()), error);
        if (error)
        {
            std::cerr << "Cannot clean data generation test fixtures: " << error.message() << '\n';
            result = 1;
        }
    }
    return result;
}
