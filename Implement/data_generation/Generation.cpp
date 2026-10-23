#include "DataGeneration.h"
#include "DefectProjection.h"
#include "DatasetPaths.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <set>
#include <string>
#include <Windows.h>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>
#include <RigelImageProcessing/RigelImageProcessing.h>
#include <RigelImageProcessing/RgImageGaussianBlur.h>
#include <RigelSim/RigelSim.h>
#include <RigelSim/GgemsMaterialBridge.h>

namespace xray::generation
{
namespace
{
template <typename T, size_t N> void writeArray(rg::JsonNode node, const std::array<T, N>& values)
{
    for (auto value : values)
        node.append().assign(static_cast<double>(value));
}

void writeSettings(const Settings& settings, const rg::String& path)
{
    auto document = settings.configuration;
    auto root = document.root();
    root.removeChild(L"volumes");
    root.removeChild(L"volumes_manifest");
    root.set(L"execution_mode", settings.executionMode);
    root.set(L"output_directory", settings.outputRoot);
    auto volume = root.touch(L"volumes").append();
    volume.set(L"id", settings.id);
    volume.set(L"volume_path", settings.volumePath);
    volume.set(L"metadata_path", settings.metadataPath);
    if (settings.hasDefectAnnotations)
        volume.set(L"defects_path", settings.defectsPath);
    auto acquisition = root.touch(L"acquisition");
    acquisition.set(L"view_count", static_cast<INT32>(settings.viewCount));
    acquisition.set(L"start_angle_deg", settings.startAngleDeg);
    acquisition.set(L"angle_span_deg", settings.angleSpanDeg);
    acquisition.set(L"rotation_axis", settings.rotationAxis);
    acquisition.set(L"random_seed", static_cast<INT32>(settings.baseSeed));
    acquisition.removeChild(L"z_scan");
    auto scan = acquisition.touch(L"z_scan");
    scan.set(L"mode", L"manual");
    scan.set(L"avoid_background_air", settings.avoidBackgroundAir || settings.automaticZPositionCount > 0);
    scan.set(L"air_margin_mm", settings.airMarginMm);
    scan.set(L"axial_context_margin_mm", settings.axialContextMarginMm);
    for (auto z : scanZPositions(settings))
        scan.touch(L"positions_mm").append().assign(z);
    acquisition.removeChild(L"photon_counts");
    for (auto count : settings.photonCounts)
        acquisition.touch(L"photon_counts").append().assign(static_cast<INT64>(count));
    auto geometry = root.touch(L"geometry");
    geometry.set(L"sdo_mm", settings.sodMm);
    geometry.set(L"sdd_mm", settings.sddMm);
    auto detector = root.touch(L"detector");
    detector.removeChild(L"size");
    detector.removeChild(L"pixel_pitch_mm");
    writeArray(detector.touch(L"size"), settings.detectorSize);
    writeArray(detector.touch(L"pixel_pitch_mm"), settings.detectorPitchMm);
    detector.set(L"material", settings.detectorMaterial);
    detector.set(L"thickness_mm", settings.detectorThicknessMm);
    auto blur = detector.touch(L"blur");
    blur.set(L"model", settings.detectorBlurModel);
    blur.set(L"gaussian_sigma_mm", settings.detectorGaussianSigmaMm);
    blur.removeChild(L"frequency_lp_mm");
    blur.removeChild(L"mtf");
    for (auto frequency : settings.detectorMtfFrequencyLpMm)
        blur.touch(L"frequency_lp_mm").append().assign(frequency);
    for (auto value : settings.detectorMtfValues)
        blur.touch(L"mtf").append().assign(value);
    blur.set(L"includes_pixel_aperture", settings.detectorMtfIncludesPixelAperture);
    blur.set(L"measurement_pitch_mm", settings.detectorMtfMeasurementPitchMm);
    auto source = root.touch(L"source");
    source.set(L"energy_keV", settings.monochromaticEnergyKeV);
    source.set(L"focal_spot_mm", settings.focalSpotMm);
    source.removeChild(L"focal_spot_uv_mm");
    if (settings.hasFocalSpotUv)
        writeArray(source.touch(L"focal_spot_uv_mm"), settings.focalSpotUvMm);
    source.set(L"pencil_beam", settings.pencilBeam);
    source.set(L"spectrum_file", settings.spectrumPath);
    document.save(path);
}

void writeVolumeMetadata(rg::JsonNode node, RgImage3bPtr volume, const Settings& settings)
{
    // Preserve object descriptions and future metadata extensions while refreshing the
    // fields that describe the archived RAW and its actual Rigel simulation geometry.
    for (const auto* key : {L"size", L"spacing_mm", L"physical_size_mm", L"origin_mm", L"direction_vectors",
                            L"materials", L"material_ranges"})
        node.removeChild(key);
    node.set(L"pixel_type", settings.pixelType);
    node.set(L"byte_order", L"little");
    node.set(L"voxel_values", settings.voxelValues);
    node.set(L"layout", L"X fastest, then Y, then Z; headerless input RAW");
    node.set(L"simulation_pixel_type", L"uint8 material indices");
    writeArray(node.touch(L"size"), settings.volumeSize);
    writeArray(node.touch(L"spacing_mm"), settings.voxelSpacingMm);
    for (int axis = 0; axis < 3; ++axis)
        node.touch(L"physical_size_mm")
            .append()
            .assign(settings.volumeSize[axis] * static_cast<double>(settings.voxelSpacingMm[axis]));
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
    for (const auto& range : settings.materialRanges)
    {
        auto entry = node.touch(L"material_ranges").append();
        entry.set(L"min", range.minimum);
        entry.set(L"max_exclusive", range.maximumExclusive);
        entry.set(L"material_index", static_cast<INT32>(range.materialIndex));
    }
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
    if (settings.hasFocalSpotUv)
        source.setFocalSpotSize_mm(settings.focalSpotUvMm[0], settings.focalSpotUvMm[1]);
    else
        source.setFocalSpotSize_mm(settings.focalSpotMm);
    source.setPencilBeam(settings.pencilBeam);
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
    detector.setMaterial(settings.detectorMaterial);
    detector.setThickness_mm(settings.detectorThicknessMm);
    // Gaussian is applied once with a normalized spatial kernel below. The SDK's
    // frequency filter produces negative sparse-channel energies at subpixel sigma.
    detector.setBlurModel(settings.detectorBlurModel == L"mtf_curve" ? DetectorBlurModel::MtfCurve
                                                                     : DetectorBlurModel::None);
    detector.setGaussianSigma_mm(settings.detectorGaussianSigmaMm);
    detector.setMtfCurve(settings.detectorMtfFrequencyLpMm, settings.detectorMtfValues);
    detector.setMtfIncludesPixelAperture(settings.detectorMtfIncludesPixelAperture,
                                         settings.detectorMtfMeasurementPitchMm);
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
    rgSaveImage(rg::FilePath::join(outputDirectory, filename), image);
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
    if (code != 0)
    {
        rg::JsonDocument result;
        const auto path = rg::FilePath::join(rg::FilePath::getEnclosingDirectory(jobPath), L"result.json");
        if (result.load(path))
        {
            result.root().set(L"worker_exit_code", static_cast<INT64>(code));
            if (result.root().value(L"status", L"") == L"running")
            {
                result.root().set(L"status", L"failed");
                result.root().set(L"error", L"Worker terminated before reporting completion; inspect its crash dump.");
            }
            result.save(path);
        }
    }
    return code == 0 ? 0 : 1;
}

} // namespace

RgImage2fPtr applyDetectorBlur(RgImage2fPtr image, const Settings& settings)
{
    if (settings.detectorBlurModel != L"gaussian" || settings.detectorGaussianSigmaMm == 0)
        return image;
    if (!image || settings.detectorMaterial != L"Galactic")
        throw rg::Exception(L"Spatial Gaussian detector response requires an ideal energy image.");
    rg::Vector<float, 2> sigma;
    for (unsigned int axis = 0; axis < 2; ++axis)
        sigma[axis] = static_cast<float>(settings.detectorGaussianSigmaMm / settings.detectorPitchMm[axis]);
    return rgImageGaussianBlur<float, 2>(image.get(), sigma);
}

void validateSimulationMaterials(const Settings& settings)
{
    rgInitSim();
    std::set<std::wstring> checked;
    std::wstring failures;
    for (size_t index = 0; index < volumeCount(settings); ++index)
    {
        const auto selected = selectVolume(settings, index);
        for (const auto& material : selected.materials)
        {
            if (!checked.insert(material.c_str()).second)
                continue;
            try
            {
                buildGgemsMaterialsText({material});
            }
            catch (const rg::Exception& error)
            {
                failures += L"\n  " + std::wstring(material.c_str()) + L": " + error.getDescription().c_str();
            }
        }
    }
    if (!failures.empty())
        throw rg::Exception(rg::String((L"Simulation material lookup failed. No acquisitions were started. "
                                        L"Use supported material names or define the intended composition/density." +
                                        failures)
                                           .c_str()));
}

rg::String generateDataset(const Settings& inputSettings, bool prepareOnly)
{
    if (!prepareOnly)
        validateSimulationMaterials(inputSettings);
    validateInputs(inputSettings);
    const auto directory = xray::createRunDirectory(inputSettings.outputRoot);
    const auto manifestPath = rg::FilePath::join(directory, L"dataset.json");
    const auto projectionsPath = rg::FilePath::join(directory, L"projections.json");
    rg::JsonDocument manifest;
    manifest.parse(L"{\"volumes\":[],\"acquisitions\":[]}");
    auto root = manifest.root();
    root.set(L"status", L"preparing");
    root.set(L"engine", L"RigelSim.GGEMS");
    root.set(L"transport", L"GPU Monte Carlo (OpenCL)");
    root.set(L"acquisitions_expected", static_cast<INT64>(acquisitionCount(inputSettings)));
    root.set(L"acquisitions_completed", static_cast<INT64>(0));
    root.set(L"projections_manifest", projectionsPath);
    root.set(L"geometry_convention", L"world-Y beam; application resamples phantom Rz(-view angle); SDK gantry angle = 0");
    root.set(L"sdk_gantry_angle_deg", 0.0);
    root.set(L"volume_rotation_method", L"application_nearest_neighbor");
    root.set(L"motion_model", L"fixed_source_detector_rotating_phantom");
    root.set(L"rotation_axis", inputSettings.rotationAxis);
    root.set(L"simulation_coordinate_mapping", L"engine XYZ = volume XYZ - (0,0,scan_z_mm); fixed axial cone window "
                                               L"plus scatter context; distant scatter omitted");
    writeArray(root.touch(L"rotation_center_mm"), std::array<double, 3>{0, 0, 0});
    writeArray(root.touch(L"initial_source_position_mm"), std::array<double, 3>{0, -inputSettings.sodMm, 0});
    writeArray(root.touch(L"initial_detector_position_mm"),
               std::array<double, 3>{0, inputSettings.sddMm - inputSettings.sodMm, 0});
    writeArray(root.touch(L"initial_detector_normal"), std::array<double, 3>{0, -1, 0});
    writeArray(root.touch(L"initial_detector_up"), std::array<double, 3>{0, 0, 1});
    rg::JsonDocument projections;
    projections.parse(L"{\"status\":\"preparing\",\"projections\":[]}");
    projections.root().set(L"rotation_axis", inputSettings.rotationAxis);
    manifest.save(manifestPath);
    projections.save(projectionsPath);
    int activeAcquisition = -1;
    try
    {
        auto spectrumPath = inputSettings.spectrumPath;
        if (!spectrumPath.empty())
        {
            const auto spectrumCopy =
                rg::FilePath::join(directory, rg::String(L"spectrum_") + rg::FilePath::getFileName(spectrumPath));
            if (!rg::File::copy(spectrumPath, spectrumCopy, false, false))
                throw rg::Exception(L"Cannot archive the input spectrum.");
            spectrumPath = spectrumCopy;
        }
        size_t globalIndex = 0;
        for (size_t volumeIndex = 0; volumeIndex < volumeCount(inputSettings); ++volumeIndex)
        {
            auto settings = selectVolume(inputSettings, volumeIndex);
            settings.baseSeed = inputSettings.baseSeed + static_cast<long>(globalIndex);
            settings.spectrumPath = spectrumPath;
            const auto volumeDirectory = rg::FilePath::join(directory, rg::format(L"volume_%04zu", volumeIndex));
            rg::Directory::ensureExists(volumeDirectory);
            auto volumeEntry = root.child(L"volumes").append();
            volumeEntry.set(L"id", settings.id);
            volumeEntry.set(L"source_volume", settings.volumePath);
            volumeEntry.set(L"source_metadata", settings.metadataPath);
            volumeEntry.set(L"source_defects", settings.defectsPath);
            volumeEntry.set(L"view_count", static_cast<INT32>(projectionViewCount(settings)));
            volumeEntry.set(L"angles_per_z_position", static_cast<INT32>(settings.viewCount));
            for (auto z : scanZPositions(settings))
                volumeEntry.touch(L"z_positions_mm").append().assign(z);
            volumeEntry.set(L"has_defect_annotations", settings.hasDefectAnnotations);
            const auto inputArchive = rg::FilePath::join(volumeDirectory, L"input_volume.raw");
            if (!rg::File::copy(settings.volumePath, inputArchive, false, false))
                throw rg::Exception(L"Cannot archive the input RAW without modifying it.");
            settings.volumePath = inputArchive;
            const auto volume = loadMaterialVolume(settings, inputArchive);
            rg::JsonDocument metadata;
            if (!settings.metadataPath.empty() &&
                (!metadata.load(settings.metadataPath) || !metadata.root().isObject()))
                throw rg::Exception(L"Cannot preserve the source volume metadata in the simulation archive.");
            writeVolumeMetadata(metadata.root(), volume, settings);
            settings.metadataPath = rg::FilePath::join(volumeDirectory, L"volume.json");
            metadata.save(settings.metadataPath);
            if (settings.hasDefectAnnotations)
            {
                const auto defectsArchive = rg::FilePath::join(volumeDirectory, L"defects.json");
                if (!settings.defectsPath.empty())
                {
                    if (!rg::File::copy(settings.defectsPath, defectsArchive, false, false))
                        throw rg::Exception(L"Cannot archive volume defect annotations.");
                }
                else
                {
                    rg::JsonDocument defects;
                    defects.parse(L"{\"coordinate_system\":\"volume_centered_mm\",\"defects\":[]}");
                    for (const auto& defect : settings.defects)
                    {
                        auto node = defects.root().child(L"defects").append();
                        node.set(L"id", defect.id);
                        node.set(L"shape", defect.shape);
                        if (!defect.type.empty())
                        {
                            node.set(L"type", defect.type);
                            node.set(L"material_index", static_cast<INT32>(defect.materialIndex));
                        }
                        if (defect.shape == L"cylindrical_sector")
                        {
                            node.set(L"interface", defect.interfaceName);
                            node.set(L"interface_radius_mm", defect.interfaceRadiusMm);
                            node.set(L"inner_radius_mm", defect.innerRadiusMm);
                            node.set(L"outer_radius_mm", defect.outerRadiusMm);
                            node.set(L"angle_deg", defect.angleDeg);
                            node.set(L"angular_span_deg", defect.angularSpanDeg);
                            node.set(L"length_mm", defect.lengthMm);
                            node.set(L"arc_length_mm", defect.arcLengthMm);
                        }
                        writeArray(node.touch(L"center_mm"), defect.centerMm);
                        node.set(L"diameter_mm", defect.diameterMm);
                        writeArray(node.touch(L"axis_diameters_mm"), xray::defectAxisDiameters(defect));
                        writeArray(node.touch(L"rotation_deg"), defect.rotationDeg);
                        node.set(L"rotation_convention", L"extrinsic_xyz_RzRyRx");
                        node.set(L"voxel_count", static_cast<INT64>(defect.voxelCount));
                    }
                    defects.save(defectsArchive);
                }
                settings.defectsPath = defectsArchive;
            }
            const auto configurationPath = rg::FilePath::join(volumeDirectory, L"configuration.json");
            writeSettings(settings, configurationPath);
            volumeEntry.set(L"volume_path", inputArchive);
            volumeEntry.set(L"metadata_path", settings.metadataPath);
            volumeEntry.set(L"configuration", configurationPath);
            if (settings.hasDefectAnnotations)
                volumeEntry.set(L"defects_path", settings.defectsPath);
            size_t localIndex = 0;
            ProjectionGeometry geometry{settings.sodMm,
                                        settings.sddMm,
                                        settings.detectorSize,
                                        settings.detectorPitchMm,
                                        settings.detectorThicknessMm,
                                        settings.rotationAxis};
            for (auto photons : settings.photonCounts)
                for (unsigned int view = 0; view < projectionViewCount(settings); ++view, ++localIndex, ++globalIndex)
                {
                    geometry.scanZMm = viewZPosition(settings, view);
                    const auto outputDirectory =
                        rg::FilePath::join(volumeDirectory, rg::format(L"photons_%zu/view_%04u", photons, view));
                    const auto angle = viewAngle(settings, view);
                    rg::JsonDocument job;
                    auto entry = job.root();
                    entry.set(L"configuration", configurationPath);
                    entry.set(L"volume", inputArchive);
                    entry.set(L"volume_id", settings.id);
                    entry.set(L"volume_index", static_cast<INT64>(volumeIndex));
                    entry.set(L"output_directory", outputDirectory);
                    entry.set(L"acquisition_index", static_cast<INT64>(localIndex));
                    entry.set(L"dataset_acquisition_index", static_cast<INT64>(globalIndex));
                    entry.set(L"view_index", static_cast<INT32>(view));
                    entry.set(L"angle_index", static_cast<INT32>(view % settings.viewCount));
                    entry.set(L"z_position_index", static_cast<INT32>(view / settings.viewCount));
                    entry.set(L"scan_z_mm", geometry.scanZMm);
                    entry.set(L"gantry_angle_deg", angle);
                    entry.set(L"rotation_axis", settings.rotationAxis);
                    entry.set(L"photons", static_cast<INT64>(photons));
                    entry.set(L"random_seed", static_cast<INT32>(acquisitionSeed(settings, localIndex)));
                    entry.set(L"has_defect_annotations", settings.hasDefectAnnotations);
                    const auto defects2dPath = rg::FilePath::join(outputDirectory, L"defects_2d.json");
                    if (settings.hasDefectAnnotations)
                    {
                        writeDefectProjection(defects2dPath, settings.defects, geometry, angle);
                        entry.set(L"defects_2d", defects2dPath);
                    }
                    const auto jobPath = rg::FilePath::join(outputDirectory, L"job.json");
                    job.save(jobPath);
                    auto acquisition = root.child(L"acquisitions").append();
                    acquisition.set(L"volume_id", settings.id);
                    acquisition.set(L"job", jobPath);
                    acquisition.set(L"status", L"pending");
                    acquisition.set(L"result", rg::FilePath::join(outputDirectory, L"result.json"));
                    auto projection = projections.root().child(L"projections").append();
                    projection.set(L"volume_id", settings.id);
                    projection.set(L"volume_index", static_cast<INT64>(volumeIndex));
                    projection.set(L"view_index", static_cast<INT32>(view));
                    projection.set(L"angle_index", static_cast<INT32>(view % settings.viewCount));
                    projection.set(L"z_position_index", static_cast<INT32>(view / settings.viewCount));
                    projection.set(L"scan_z_mm", geometry.scanZMm);
                    projection.set(L"gantry_angle_deg", angle);
                    projection.set(L"rotation_axis", settings.rotationAxis);
                    projection.set(L"photons", static_cast<INT64>(photons));
                    projection.set(L"random_seed", static_cast<INT32>(acquisitionSeed(settings, localIndex)));
                    projection.set(L"job", jobPath);
                    projection.set(L"result", rg::FilePath::join(outputDirectory, L"result.json"));
                    projection.set(L"image_path", rg::FilePath::join(outputDirectory, L"energy_integration.tiff"));
                    projection.set(L"normalized_image_path",
                                   rg::FilePath::join(outputDirectory, L"energy_per_photon.tiff"));
                    projection.set(L"has_defect_annotations", settings.hasDefectAnnotations);
                    if (settings.hasDefectAnnotations)
                        projection.set(L"defects_path", defects2dPath);
                    projection.set(L"status", L"pending");
                }
        }
        root.set(L"status", prepareOnly ? L"prepared" : L"running");
        projections.root().set(L"status", prepareOnly ? L"prepared" : L"running");
        manifest.save(manifestPath);
        projections.save(projectionsPath);
        std::wcout << L"Dataset: " << directory.c_str() << L"\nVolumes: " << volumeCount(inputSettings)
                   << L"\nAcquisitions: " << acquisitionCount(inputSettings) << L"\n";
        if (prepareOnly)
            return directory;
        for (int index = 0; index < root.child(L"acquisitions").numChildren(); ++index)
        {
            auto acquisition = root.child(L"acquisitions").at(index);
            auto projection = projections.root().child(L"projections").at(index);
            activeAcquisition = index;
            acquisition.set(L"status", L"running");
            projection.set(L"status", L"running");
            manifest.save(manifestPath);
            projections.save(projectionsPath);
            std::wcout << L"Acquisition " << (index + 1) << L"/" << acquisitionCount(inputSettings) << L"\n"
                       << std::flush;
            if (spawnWorker(acquisition.value(L"job", L"")) != 0)
                throw rg::Exception(L"GPU Monte Carlo worker failed. See result.json.");
            rg::JsonDocument result;
            if (!result.load(acquisition.value(L"result", L"")) || result.root().value(L"status", L"") != L"complete")
                throw rg::Exception(L"Worker did not write a complete projection result.");
            acquisition.set(L"status", L"complete");
            projection.set(L"status", L"complete");
            root.set(L"acquisitions_completed", static_cast<INT64>(index + 1));
            manifest.save(manifestPath);
            projections.save(projectionsPath);
            activeAcquisition = -1;
        }
        root.set(L"status", L"complete");
        projections.root().set(L"status", L"complete");
        manifest.save(manifestPath);
        projections.save(projectionsPath);
        xray::publishLatestRun(inputSettings.outputRoot, directory);
        return directory;
    }
    catch (const rg::Exception& error)
    {
        if (activeAcquisition >= 0)
        {
            root.child(L"acquisitions").at(activeAcquisition).set(L"status", L"failed");
            projections.root().child(L"projections").at(activeAcquisition).set(L"status", L"failed");
        }
        root.set(L"status", L"failed");
        root.set(L"error", error.getDescription());
        projections.root().set(L"status", L"failed");
        projections.root().set(L"error", error.getDescription());
        manifest.save(manifestPath);
        projections.save(projectionsPath);
        throw;
    }
    catch (const std::exception& error)
    {
        if (activeAcquisition >= 0)
        {
            root.child(L"acquisitions").at(activeAcquisition).set(L"status", L"failed");
            projections.root().child(L"projections").at(activeAcquisition).set(L"status", L"failed");
        }
        root.set(L"status", L"failed");
        root.set(L"error", rg::String(error.what()));
        projections.root().set(L"status", L"failed");
        projections.root().set(L"error", rg::String(error.what()));
        manifest.save(manifestPath);
        projections.save(projectionsPath);
        throw;
    }
}
int runWorker(const Settings& inputSettings, const rg::String& jobPath)
{
    rg::JsonDocument job;
    if (!job.load(jobPath))
        throw rg::Exception(L"Cannot read the acquisition job.");
    auto root = job.root();
    // Always write beside job.json, independent of slash spelling or a changed job output field.
    const rg::String outputDirectory = rg::FilePath::getEnclosingDirectory(rg::FilePath::getAbsolutePath(jobPath));
    root.set(L"output_directory", outputDirectory);
    const auto resultPath = rg::FilePath::join(outputDirectory, L"result.json");
    if (rg::File::exists(resultPath))
        throw rg::Exception(L"This acquisition already has a result; create a new dataset run.");
    root.set(L"status", L"running");
    root.set(L"engine", L"RigelSim.GGEMS");
    job.save(resultPath);
    try
    {
        if (volumeCount(inputSettings) != 1)
            throw rg::Exception(L"An acquisition worker requires exactly one volume.");
        const auto settings = selectVolume(inputSettings, 0);
        validateSettings(settings);
        if (root.value(L"rotation_axis", L"z") != settings.rotationAxis)
            throw rg::Exception(L"Acquisition job rotation axis differs from its archived configuration.");
        const auto photons = root.value(L"photons", static_cast<INT64>(0));
        const auto seed = root.value(L"random_seed", static_cast<INT32>(0));
        const auto angle = root.value(L"gantry_angle_deg", std::numeric_limits<float>::quiet_NaN());
        const auto acquisitionIndex = root.value(L"acquisition_index", static_cast<INT64>(-1));
        const auto view = root.value(L"view_index", static_cast<INT32>(-1));
        if (photons <= 0 ||
            std::find(settings.photonCounts.begin(), settings.photonCounts.end(), static_cast<size_t>(photons)) ==
                settings.photonCounts.end() ||
            acquisitionIndex < 0 || static_cast<size_t>(acquisitionIndex) >= acquisitionCount(settings) || view < 0 ||
            static_cast<unsigned int>(view) >= projectionViewCount(settings) || !std::isfinite(angle) ||
            angle != viewAngle(settings, static_cast<unsigned int>(view)) ||
            seed != acquisitionSeed(settings, static_cast<size_t>(acquisitionIndex)))
            throw rg::Exception(L"Invalid acquisition job parameters.");
        const auto localIndex = static_cast<size_t>(acquisitionIndex);
        if (static_cast<unsigned int>(view) != localIndex % projectionViewCount(settings) ||
            static_cast<size_t>(photons) != settings.photonCounts[localIndex / projectionViewCount(settings)] ||
            rg::FilePath::getAbsolutePath(root.value(L"volume", L"")) !=
                rg::FilePath::getAbsolutePath(settings.volumePath))
            throw rg::Exception(L"Acquisition job does not match its archived volume and view schedule.");
        const double scanZ = viewZPosition(settings, static_cast<unsigned int>(view));
        if (root.value(L"scan_z_mm", 0.0) != scanZ)
            throw rg::Exception(L"Acquisition job Z position differs from its archived schedule.");
        const auto volume = loadMaterialVolume(settings, root.value(L"volume", L""));
        if (settings.hasDefectAnnotations)
        {
            const auto annotationsPath = rg::FilePath::join(outputDirectory, L"defects_2d.json");
            writeDefectProjection(annotationsPath, settings.defects,
                                  {settings.sodMm, settings.sddMm, settings.detectorSize, settings.detectorPitchMm,
                                   settings.detectorThicknessMm, settings.rotationAxis, scanZ},
                                  angle);
            root.set(L"defects_2d", annotationsPath);
        }
        rgInitSim();
        XrayImageSimulation simulation;
        const auto simulationVolume = rotateMaterialVolume(settings, positionMaterialVolume(settings, volume, scanZ), angle);
        root.set(L"sdk_gantry_angle_deg", 0.0);
        root.set(L"volume_rotation_deg", -static_cast<double>(angle));
        root.set(L"volume_rotation_method", L"application_nearest_neighbor");
        writeArray(root.touch(L"simulation_volume_size"),
                   std::array<unsigned int, 3>{simulationVolume->Size[0], simulationVolume->Size[1],
                                               simulationVolume->Size[2]});
        root.set(L"axial_context_margin_mm", settings.axialContextMarginMm);
        root.set(L"distant_axial_scatter_omitted", true);
        job.save(resultPath);
        configureSimulation(simulation, settings, simulationVolume, seed);
        simulation.initialize();
        const auto result = simulation.run(static_cast<size_t>(photons), 0.0f);
        if (!result || result->getNumOfPhotons() != static_cast<size_t>(photons))
            throw rg::Exception(L"RigelSim did not finish the requested photon acquisition.");
        saveChannel(outputDirectory, L"primary.tiff", applyDetectorBlur(result->getPrimaryImage(), settings), settings);
        saveChannel(outputDirectory, L"compton.tiff", applyDetectorBlur(result->getComptonScatteredImage(), settings),
                    settings);
        saveChannel(outputDirectory, L"rayleigh.tiff", applyDetectorBlur(result->getRayleighScatteredImage(), settings),
                    settings);
        saveChannel(outputDirectory, L"pair_production.tiff",
                    applyDetectorBlur(result->getPairProductionImage(), settings), settings);
        saveChannel(outputDirectory, L"secondary_emission.tiff",
                    applyDetectorBlur(result->getSecondaryEmissionImage(), settings), settings);
        auto total = applyDetectorBlur(result->getEnergyIntegrationImage(), settings);
        saveChannel(outputDirectory, L"energy_integration.tiff", total, settings);
        auto normalized = total->createNew();
        auto pixels = total->download();
        for (auto& value : pixels)
            value = static_cast<float>(value / static_cast<double>(photons));
        normalized->upload(pixels.data());
        saveChannel(outputDirectory, L"energy_per_photon.tiff", normalized, settings);
        root.set(L"simulation_elapsed_sec", result->getElapsedTimeForSimulationSec());
        root.set(L"actual_photons", static_cast<INT64>(result->getNumOfPhotons()));
        root.set(L"energy_image", rg::FilePath::join(outputDirectory, L"energy_integration.tiff"));
        root.set(L"normalized_image", rg::FilePath::join(outputDirectory, L"energy_per_photon.tiff"));
        root.set(L"pixel_type", L"float32");
        root.set(L"detector_response_model", settings.detectorBlurModel == L"gaussian"
                                                 ? L"ideal_energy_scoring_with_normalized_spatial_gaussian"
                                                 : settings.detectorBlurModel.c_str());
        root.set(L"detector_gaussian_sigma_mm", settings.detectorGaussianSigmaMm);
        root.set(L"detector_adc_quantization_applied", false);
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
