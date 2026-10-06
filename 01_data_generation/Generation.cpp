#include "DataGeneration.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <Windows.h>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>
#include <RigelCore/RgTime.h>

namespace xray::generation
{
namespace
{
rg::String join(const rg::String& parent, const rg::String& name)
{
    return parent + L"/" + name;
}

template <typename T, size_t N> void writeArray(rg::JsonNode node, const std::array<T, N>& values)
{
    for (auto value : values)
        node.append().assign(static_cast<double>(value));
}

void writeSettings(const Settings& settings, const rg::String& path)
{
    rg::JsonDocument document;
    document.parse(L"{\"volume\":{\"material_ranges\":[]}}");
    auto root = document.root();
    root.set(L"input_volume_path", settings.volumePath);
    root.set(L"execution_mode", settings.executionMode);
    root.set(L"output_directory", settings.outputRoot);
    auto volume = root.touch(L"volume");
    writeArray(volume.touch(L"size"), settings.volumeSize);
    writeArray(volume.touch(L"spacing_mm"), settings.voxelSpacingMm);
    volume.set(L"pixel_type", settings.pixelType);
    volume.set(L"byte_order", L"little");
    volume.set(L"voxel_values", settings.voxelValues);
    for (const auto& material : settings.materials)
        volume.touch(L"materials").append().assign(material);
    auto ranges = volume.touch(L"material_ranges");
    for (const auto& range : settings.materialRanges)
    {
        auto entry = ranges.append();
        entry.set(L"min", range.minimum);
        entry.set(L"max_exclusive", range.maximumExclusive);
        entry.set(L"material_index", static_cast<INT32>(range.materialIndex));
    }
    auto acquisition = root.touch(L"acquisition");
    acquisition.set(L"view_count", static_cast<INT32>(settings.viewCount));
    acquisition.set(L"start_angle_deg", settings.startAngleDeg);
    acquisition.set(L"angle_span_deg", settings.angleSpanDeg);
    acquisition.set(L"random_seed", static_cast<INT32>(settings.baseSeed));
    for (auto count : settings.photonCounts)
        acquisition.touch(L"photon_counts").append().assign(static_cast<INT64>(count));
    auto geometry = root.touch(L"geometry");
    geometry.set(L"sod_mm", settings.sodMm);
    geometry.set(L"sdd_mm", settings.sddMm);
    auto detector = root.touch(L"detector");
    writeArray(detector.touch(L"size"), settings.detectorSize);
    writeArray(detector.touch(L"pixel_pitch_mm"), settings.detectorPitchMm);
    auto source = root.touch(L"source");
    source.set(L"energy_keV", settings.monochromaticEnergyKeV);
    source.set(L"focal_spot_mm", settings.focalSpotMm);
    source.set(L"spectrum_file", settings.spectrumPath);
    document.save(path);
}

void writeVolumeMetadata(rg::JsonNode node, RgImage3bPtr volume, const Settings& settings)
{
    node.set(L"pixel_type", settings.pixelType);
    node.set(L"byte_order", L"little");
    node.set(L"voxel_values", settings.voxelValues);
    node.set(L"layout", L"X fastest, then Y, then Z; headerless input RAW");
    node.set(L"simulation_pixel_type", L"uint8 material indices");
    writeArray(node.touch(L"size"), settings.volumeSize);
    writeArray(node.touch(L"spacing_mm"), settings.voxelSpacingMm);
    for (int axis = 0; axis < 3; ++axis)
    {
        node.touch(L"origin_mm").append().assign(volume->Origin[axis]);
        auto direction = node.touch(L"direction_vectors").append();
        const auto vector = volume->getDirectionVector(axis);
        for (int component = 0; component < 3; ++component)
            direction.append().assign(vector[component]);
    }
    for (const auto& material : settings.materials)
        node.touch(L"materials").append().assign(material);
}

void configureSimulation(XrayImageSimulation& simulation, const Settings& settings, RgImage3bPtr volume, long seed)
{
    // Deliberately require GPU Monte Carlo. SDK initialization errors propagate.
    simulation.setEngine(XrayImageSimulation::Engine::GGEMS);
    simulation.setRandomSeed(seed);
    XraySourceConfig source;
    // The bundled GGEMS DLL explicitly requires the RigelSim world-Y beam axis.
    source.setPosition(rg::double3(0, -settings.sodMm, 0));
    source.setMeanDirection(rg::double3(0, 1, 0));
    source.setFocalSpotSize_mm(settings.focalSpotMm);
    source.setPencilBeam(false);
    source.setMonochromatic(settings.spectrumPath.empty());
    source.setMonochromaticEnergy_keV(settings.monochromaticEnergyKeV);
    if (!settings.spectrumPath.empty())
        source.setSpectrum(rg::rad::loadSpectrumData(settings.spectrumPath));
    XrayDetectorConfig detector;
    detector.setPosition(rg::double3(0, settings.sddMm - settings.sodMm, 0));
    detector.setNormalDirection(rg::double3(0, -1, 0));
    detector.setUpDirection(rg::double3(0, 0, 1));
    detector.setNumOfPixels(rgSize2u(settings.detectorSize[0], settings.detectorSize[1]));
    detector.setPixelPitch_mm(rg::double2(settings.detectorPitchMm[0], settings.detectorPitchMm[1]));
    detector.setMaterial(L"Galactic");
    detector.setThickness_mm(1.0);
    detector.setBlurModel(DetectorBlurModel::None);
    simulation.setXraySourceConfig(source);
    simulation.setDetectorConfig(detector);
    simulation.setVolumeData(volume, settings.materials);
}

void saveChannel(const rg::String& outputDirectory, const wchar_t* filename, RgImage2fPtr image,
                 const Settings& settings)
{
    if (!image || image->Size[0] != settings.detectorSize[0] || image->Size[1] != settings.detectorSize[1])
        throw rg::Exception(L"RigelSim returned an empty or incorrectly sized detector channel.");
    for (auto value : image->download())
        if (!std::isfinite(value) || value < 0)
            throw rg::Exception(L"RigelSim returned invalid detector energy values.");
    rgSaveImage(join(outputDirectory, filename), image);
}

int spawnWorker(const rg::String& jobPath)
{
    // Process isolation is required by the SDK's process-global GGEMS single-run guard.
    const rg::String executable = rg::FilePath::getCurrentExePath();
    if (executable.empty())
        throw rg::Exception(L"Cannot resolve the data generation executable path.");
    struct Handles
    {
        HANDLE job = nullptr;
        PROCESS_INFORMATION process{};
        ~Handles()
        {
            if (process.hThread)
                CloseHandle(process.hThread);
            if (process.hProcess)
                CloseHandle(process.hProcess);
            if (job)
                CloseHandle(job);
        }
    } handles;
    handles.job = CreateJobObjectW(nullptr, nullptr);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
    limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (!handles.job ||
        !SetInformationJobObject(handles.job, JobObjectExtendedLimitInformation, &limits, sizeof(limits)))
        throw rg::Exception(L"Cannot create the acquisition process lifetime guard.");
    // CreateProcess requires a mutable command line. Paths cannot contain embedded quotes.
    std::wstring command = rg::format(L"\"%ls\" --worker \"%ls\"", executable.c_str(), jobPath.c_str());
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startup.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    startup.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    if (!CreateProcessW(executable.c_str(), command.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW | CREATE_SUSPENDED,
                        nullptr, nullptr, &startup, &handles.process))
        throw rg::Exception(rg::format(L"Cannot launch the acquisition worker (Windows error=%lu).", GetLastError()));
    if (!AssignProcessToJobObject(handles.job, handles.process.hProcess))
    {
        TerminateProcess(handles.process.hProcess, 1);
        throw rg::Exception(L"Cannot attach the acquisition worker to its lifetime guard.");
    }
    if (ResumeThread(handles.process.hThread) == static_cast<DWORD>(-1) ||
        WaitForSingleObject(handles.process.hProcess, INFINITE) != WAIT_OBJECT_0)
        throw rg::Exception(L"Cannot wait for the acquisition worker.");
    DWORD code = 1;
    if (!GetExitCodeProcess(handles.process.hProcess, &code))
        throw rg::Exception(L"Cannot read the acquisition worker exit code.");
    return code == 0 ? 0 : 1;
}

rg::String createRunDirectory(const rg::String& root)
{
    const auto time = rg::Time::getCurrentTime();
    const auto name = rg::format(L"run_%04d%02d%02d_%02d%02d%02d_%lu", time.getYear(), time.getMonth(), time.getDay(),
                                 time.getHour(), time.getMinute(), time.getSecond(), GetCurrentProcessId());
    const auto directory = rg::FilePath::getAbsolutePath(join(root, name));
    if (rg::Directory::exists(directory) || !rg::Directory::ensureExists(directory))
        throw rg::Exception(L"Cannot create a new dataset directory without overwriting an existing run.");
    return directory;
}
} // namespace

rg::String generateDataset(const Settings& inputSettings, bool prepareOnly)
{
    validateInputs(inputSettings);
    auto settings = inputSettings;
    const auto directory = createRunDirectory(settings.outputRoot);
    const auto manifestPath = join(directory, L"dataset.json");
    rg::JsonDocument manifest;
    auto root = manifest.root();
    root.set(L"status", L"preparing");
    root.set(L"engine", L"RigelSim.GGEMS");
    root.set(L"transport", L"GPU Monte Carlo (OpenCL)");
    root.set(L"input_volume", settings.volumePath);
    root.set(L"acquisitions_expected", static_cast<INT64>(acquisitionCount(settings)));
    root.set(L"acquisitions_completed", static_cast<INT64>(0));
    root.set(L"geometry_convention", L"RigelSim canonical axial scene; angles passed directly to run(photons, angle)");
    writeArray(root.touch(L"rotation_center_mm"), std::array<double, 3>{0, 0, 0});
    writeArray(root.touch(L"initial_source_position_mm"), std::array<double, 3>{0, -settings.sodMm, 0});
    writeArray(root.touch(L"initial_detector_position_mm"),
               std::array<double, 3>{0, settings.sddMm - settings.sodMm, 0});
    writeArray(root.touch(L"initial_detector_normal"), std::array<double, 3>{0, -1, 0});
    writeArray(root.touch(L"initial_detector_up"), std::array<double, 3>{0, 0, 1});
    manifest.save(manifestPath);
    int activeAcquisition = -1;
    try
    {
        if (!settings.spectrumPath.empty())
        {
            const auto spectrumCopy =
                join(directory, rg::String(L"spectrum_") + rg::FilePath::getFileName(settings.spectrumPath));
            if (!rg::File::copy(settings.spectrumPath, spectrumCopy, false, false))
                throw rg::Exception(L"Cannot archive the input spectrum.");
            settings.spectrumPath = spectrumCopy;
        }
        const auto inputArchive = join(directory, L"input_volume.raw");
        if (!rg::File::copy(settings.volumePath, inputArchive, false, false))
            throw rg::Exception(L"Cannot archive the input RAW without modifying it.");
        settings.volumePath = inputArchive;
        const auto volume = loadMaterialVolume(settings, inputArchive);
        rg::JsonDocument volumeMetadata;
        writeVolumeMetadata(volumeMetadata.root(), volume, settings);
        const auto metadataPath = join(directory, L"volume.json");
        volumeMetadata.save(metadataPath);
        root.set(L"volume", inputArchive);
        root.set(L"volume_metadata", metadataPath);
        const auto configurationPath = join(directory, L"configuration.json");
        writeSettings(settings, configurationPath);
        root.set(L"configuration", configurationPath);
        size_t acquisitionIndex = 0;
        for (auto photons : settings.photonCounts)
            for (unsigned int view = 0; view < settings.viewCount; ++view, ++acquisitionIndex)
            {
                const auto outputDirectory = join(directory, rg::format(L"photons_%zu/view_%04u", photons, view));
                rg::JsonDocument job;
                auto entry = job.root();
                entry.set(L"configuration", configurationPath);
                entry.set(L"volume", inputArchive);
                entry.set(L"output_directory", outputDirectory);
                entry.set(L"acquisition_index", static_cast<INT64>(acquisitionIndex));
                entry.set(L"view_index", static_cast<INT32>(view));
                entry.set(L"gantry_angle_deg", viewAngle(settings, view));
                entry.set(L"photons", static_cast<INT64>(photons));
                entry.set(L"random_seed", static_cast<INT32>(acquisitionSeed(settings, acquisitionIndex)));
                const auto jobPath = join(outputDirectory, L"job.json");
                job.save(jobPath);
                auto acquisition = root.touch(L"acquisitions").append();
                acquisition.set(L"job", jobPath);
                acquisition.set(L"status", L"pending");
                acquisition.set(L"result", join(outputDirectory, L"result.json"));
            }
        root.set(L"status", prepareOnly ? L"prepared" : L"running");
        manifest.save(manifestPath);
        std::wcout << L"Dataset: " << directory.c_str() << L"\nAcquisitions: " << acquisitionCount(settings) << L"\n";
        if (prepareOnly)
            return directory;
        for (int index = 0; index < root.child(L"acquisitions").numChildren(); ++index)
        {
            auto acquisition = root.child(L"acquisitions").at(index);
            activeAcquisition = index;
            acquisition.set(L"status", L"running");
            manifest.save(manifestPath);
            std::wcout << L"Acquisition " << (index + 1) << L"/" << acquisitionCount(settings) << L"\n" << std::flush;
            if (spawnWorker(acquisition.value(L"job", L"")) != 0)
            {
                acquisition.set(L"status", L"failed");
                throw rg::Exception(L"GPU Monte Carlo worker failed. See its result.json; no CPU fallback is used.");
            }
            acquisition.set(L"status", L"complete");
            root.set(L"acquisitions_completed", static_cast<INT64>(index + 1));
            manifest.save(manifestPath);
            activeAcquisition = -1;
        }
        root.set(L"status", L"complete");
        manifest.save(manifestPath);
        return directory;
    }
    catch (const rg::Exception& error)
    {
        if (activeAcquisition >= 0)
            root.child(L"acquisitions").at(activeAcquisition).set(L"status", L"failed");
        root.set(L"status", L"failed");
        root.set(L"error", error.getDescription());
        manifest.save(manifestPath);
        throw;
    }
    catch (const std::exception& error)
    {
        if (activeAcquisition >= 0)
            root.child(L"acquisitions").at(activeAcquisition).set(L"status", L"failed");
        root.set(L"status", L"failed");
        root.set(L"error", rg::String(error.what()));
        manifest.save(manifestPath);
        throw;
    }
}

int runWorker(const Settings& settings, const rg::String& jobPath)
{
    rg::JsonDocument job;
    if (!job.load(jobPath))
        throw rg::Exception(L"Cannot read the acquisition job.");
    auto root = job.root();
    // Always write beside job.json, independent of slash spelling or a changed job output field.
    const rg::String outputDirectory = rg::FilePath::getEnclosingDirectory(rg::FilePath::getAbsolutePath(jobPath));
    root.set(L"output_directory", outputDirectory);
    const auto resultPath = join(outputDirectory, L"result.json");
    if (rg::File::exists(resultPath))
        throw rg::Exception(L"This acquisition already has a result; create a new dataset run.");
    root.set(L"status", L"running");
    root.set(L"engine", L"RigelSim.GGEMS");
    job.save(resultPath);
    try
    {
        const auto photons = root.value(L"photons", static_cast<INT64>(0));
        const auto seed = root.value(L"random_seed", static_cast<INT32>(0));
        const auto angle = root.value(L"gantry_angle_deg", std::numeric_limits<float>::quiet_NaN());
        const auto acquisitionIndex = root.value(L"acquisition_index", static_cast<INT64>(-1));
        const auto view = root.value(L"view_index", static_cast<INT32>(-1));
        if (photons <= 0 ||
            std::find(settings.photonCounts.begin(), settings.photonCounts.end(), static_cast<size_t>(photons)) ==
                settings.photonCounts.end() ||
            acquisitionIndex < 0 || static_cast<size_t>(acquisitionIndex) >= acquisitionCount(settings) || view < 0 ||
            static_cast<unsigned int>(view) >= settings.viewCount || !std::isfinite(angle) ||
            angle != viewAngle(settings, static_cast<unsigned int>(view)) ||
            seed != acquisitionSeed(settings, static_cast<size_t>(acquisitionIndex)))
            throw rg::Exception(L"Invalid acquisition job parameters.");
        const auto volume = loadMaterialVolume(settings, root.value(L"volume", L""));
        rgInitSim();
        XrayImageSimulation simulation;
        configureSimulation(simulation, settings, volume, seed);
        simulation.initialize();
        const auto result = simulation.run(static_cast<size_t>(photons), angle);
        if (!result || result->getNumOfPhotons() != static_cast<size_t>(photons))
            throw rg::Exception(L"RigelSim did not finish the requested photon acquisition.");
        saveChannel(outputDirectory, L"primary.tiff", result->getPrimaryImage(), settings);
        saveChannel(outputDirectory, L"compton.tiff", result->getComptonScatteredImage(), settings);
        saveChannel(outputDirectory, L"rayleigh.tiff", result->getRayleighScatteredImage(), settings);
        saveChannel(outputDirectory, L"pair_production.tiff", result->getPairProductionImage(), settings);
        saveChannel(outputDirectory, L"secondary_emission.tiff", result->getSecondaryEmissionImage(), settings);
        auto total = result->getEnergyIntegrationImage();
        saveChannel(outputDirectory, L"energy_integration.tiff", total, settings);
        auto normalized = total->createNew();
        auto pixels = total->download();
        for (auto& value : pixels)
            value = static_cast<float>(value / static_cast<double>(photons));
        normalized->upload(pixels.data());
        saveChannel(outputDirectory, L"energy_per_photon.tiff", normalized, settings);
        root.set(L"simulation_elapsed_sec", result->getElapsedTimeForSimulationSec());
        root.set(L"actual_photons", static_cast<INT64>(result->getNumOfPhotons()));
        root.set(L"energy_image", join(outputDirectory, L"energy_integration.tiff"));
        root.set(L"normalized_image", join(outputDirectory, L"energy_per_photon.tiff"));
        root.set(L"pixel_type", L"float32");
        root.set(L"energy_unit", L"keV per detector pixel; normalized image = keV per emitted photon per pixel");
        root.set(L"normalization", L"divide by photon count; no per-image contrast stretching or added noise");
        writeArray(root.touch(L"detector_size"), settings.detectorSize);
        writeArray(root.touch(L"pixel_pitch_mm"), settings.detectorPitchMm);
        simulation.cleanUp();
        root.set(L"status", L"complete");
        job.save(resultPath);
        return 0;
    }
    catch (const rg::Exception& error)
    {
        root.set(L"status", L"failed");
        root.set(L"error", error.getDescription());
        job.save(resultPath);
        std::wcerr << L"GGEMS acquisition failed: " << error.getDescription().c_str() << L"\n";
        return 1;
    }
    catch (const std::exception& error)
    {
        root.set(L"status", L"failed");
        root.set(L"error", rg::String(error.what()));
        job.save(resultPath);
        std::cerr << "GGEMS acquisition failed: " << error.what() << '\n';
        return 1;
    }
}
} // namespace xray::generation
