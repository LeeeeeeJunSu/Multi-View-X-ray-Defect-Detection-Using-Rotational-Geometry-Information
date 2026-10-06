#include "DatasetPaths.h"
#include <atomic>
#include <Windows.h>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgJson.h>
#include <RigelCore/RgTime.h>

namespace xray
{
namespace
{
rg::String canonicalDirectory(const rg::String& path)
{
    auto absolute = rg::FilePath::getAbsolutePath(path);
    for (auto& character : absolute)
        if (character == L'/')
            character = L'\\';
    while (absolute.size() > 3 && absolute.back() == L'\\')
        absolute.pop_back();
    return absolute;
}
} // namespace

rg::String resolveRunDirectory(const rg::String& path)
{
    if (path.empty())
        throw rg::Exception(L"An input result directory is required.");
    const auto directory = canonicalDirectory(path);
    if (rg::File::exists(rg::FilePath::join(directory, L"dataset.json")))
        return directory;
    rg::JsonDocument latest;
    if (!latest.load(rg::FilePath::join(directory, L"latest.json")) || !latest.root().isObject() ||
        latest.root().value(L"status", L"") != L"complete")
        throw rg::Exception(L"Input directory must contain dataset.json or a completed latest.json pointer.");
    const auto datasetPath = latest.root().value(L"dataset_path", L"");
    if (datasetPath.empty())
        throw rg::Exception(L"latest.json requires a dataset_path.");
    const auto absolute = rg::FilePath::getAbsolutePath(
        rg::FilePath::isAbsolute(datasetPath) ? datasetPath : rg::String(rg::FilePath::join(directory, datasetPath)));
    if (rg::makeLower(rg::FilePath::getFileName(absolute)) != L"dataset.json" || !rg::File::exists(absolute))
        throw rg::Exception(L"The latest completed result dataset is missing.");
    return canonicalDirectory(rg::FilePath::getEnclosingDirectory(absolute));
}

rg::String createRunDirectory(const rg::String& outputRoot)
{
    if (outputRoot.empty())
        throw rg::Exception(L"Cannot create the result output directory.");
    const auto root = canonicalDirectory(outputRoot);
    if (!rg::Directory::ensureExists(root))
        throw rg::Exception(L"Cannot create the result output directory.");
    static std::atomic<unsigned int> sequence{0};
    const auto time = rg::Time::getCurrentTime();
    for (unsigned int attempt = 0; attempt < 1000; ++attempt)
    {
        const auto name =
            rg::format(L"run_%04d%02d%02d_%02d%02d%02d_%lu_%04u", time.getYear(), time.getMonth(), time.getDay(),
                       time.getHour(), time.getMinute(), time.getSecond(), GetCurrentProcessId(), sequence++);
        const auto directory = canonicalDirectory(rg::FilePath::join(root, name));
        if (rg::Directory::exists(directory))
            continue;
        if (!rg::Directory::ensureExists(directory))
            throw rg::Exception(L"Cannot create a result run directory.");
        return directory;
    }
    throw rg::Exception(L"Cannot allocate a unique result run directory.");
}

void publishLatestRun(const rg::String& outputRoot, const rg::String& runDirectory)
{
    const auto root = canonicalDirectory(outputRoot);
    const auto directory = canonicalDirectory(runDirectory);
    rg::JsonDocument dataset;
    if (!dataset.load(rg::FilePath::join(directory, L"dataset.json")) ||
        dataset.root().value(L"status", L"") != L"complete")
        throw rg::Exception(L"Only completed runs can be published in latest.json.");
    if (rg::makeLower(canonicalDirectory(rg::FilePath::getEnclosingDirectory(directory))) != rg::makeLower(root))
        throw rg::Exception(L"Published run must belong to its output root.");
    rg::JsonDocument latest;
    latest.root().set(L"status", L"complete");
    latest.root().set(L"dataset_path", rg::FilePath::getFileName(directory) + L"/dataset.json");
    const auto temporary = rg::FilePath::join(root, rg::FilePath::getFileName(directory) + L".latest.tmp");
    latest.save(temporary);
    // The SDK has no atomic replace operation for an already published file.
    if (!MoveFileExW(temporary.c_str(), rg::FilePath::join(root, L"latest.json").c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        rg::File::remove(temporary);
        throw rg::Exception(L"Cannot publish the completed result run.");
    }
}
} // namespace xray
