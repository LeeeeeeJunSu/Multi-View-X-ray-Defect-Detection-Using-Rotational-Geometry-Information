#include "TrainingEngine.h"
#include <Windows.h>
#include <winhttp.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgJson.h>

namespace xray
{
namespace
{
using Clock = std::chrono::steady_clock;
constexpr std::size_t MAX_HTTP_BODY = 32U * 1024U * 1024U;
constexpr int HTTP_TIMEOUT_MS = 30000;

struct InternetHandle
{
    explicit InternetHandle(HINTERNET handle = nullptr) : value(handle)
    {
    }
    ~InternetHandle()
    {
        if (value)
            WinHttpCloseHandle(value);
    }
    InternetHandle(const InternetHandle&) = delete;
    InternetHandle& operator=(const InternetHandle&) = delete;
    HINTERNET value;
};

rg::String utcNow()
{
    SYSTEMTIME time{};
    GetSystemTime(&time);
    return rg::format(L"%04u-%02u-%02uT%02u:%02u:%02u.%03uZ", time.wYear, time.wMonth, time.wDay, time.wHour,
                      time.wMinute, time.wSecond, time.wMilliseconds);
}

rg::String windowsError(const wchar_t* operation)
{
    return rg::format(L"Neuro-T HTTP %ls failed (Windows error %lu).", operation, GetLastError());
}

std::string toUtf8(const rg::String& text)
{
    if (text.empty())
        return {};
    if (text.length() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw rg::Exception(L"Neuro-T request text is too large.");
    const int length = static_cast<int>(text.length());
    const int size =
        WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.c_str(), length, nullptr, 0, nullptr, nullptr);
    if (size <= 0)
        throw rg::Exception(L"Cannot encode Neuro-T request as UTF-8.");
    std::string result(static_cast<std::size_t>(size), '\0');
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.c_str(), length, result.data(), size, nullptr,
                             nullptr))
        throw rg::Exception(L"Cannot encode Neuro-T request as UTF-8.");
    return result;
}

rg::String fromUtf8(const std::string& bytes)
{
    if (bytes.empty())
        return L"";
    const int size =
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(), static_cast<int>(bytes.size()), nullptr, 0);
    if (size <= 0)
        throw rg::Exception(L"Neuro-T response is not valid UTF-8.");
    std::wstring result(static_cast<std::size_t>(size), L'\0');
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(), static_cast<int>(bytes.size()), result.data(),
                             size))
        throw rg::Exception(L"Cannot decode Neuro-T UTF-8 response.");
    return rg::String(result);
}

void saveBytes(const rg::String& path, const std::string& bytes)
{
    std::ofstream file(std::filesystem::path(path.c_str()), std::ios::binary | std::ios::trunc);
    if (!file || !file.write(bytes.data(), static_cast<std::streamsize>(bytes.size())))
        throw rg::Exception(rg::String(L"Cannot archive Neuro-T response: ") + path);
    file.close();
    if (!file)
        throw rg::Exception(rg::String(L"Cannot finish Neuro-T response archive: ") + path);
}

void saveReportAtomically(const rg::JsonDocument& document, const rg::String& path)
{
    const auto temporary = path + L".tmp";
    document.save(temporary);
    if (!MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        throw rg::Exception(rg::String(L"Cannot persist Neuro-T training report: ") + path);
}

struct HttpResponse
{
    DWORD status = 0;
    std::string body;
};

class EngineHttp
{
  public:
    EngineHttp(const rg::String& host, int port)
        : m_session(WinHttpOpen(L"MultiViewXray/1.0", WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME,
                                WINHTTP_NO_PROXY_BYPASS, 0)),
          m_connection(m_session.value
                           ? WinHttpConnect(m_session.value, host.c_str(), static_cast<INTERNET_PORT>(port), 0)
                           : nullptr)
    {
        if (!m_session.value || !m_connection.value)
            throw rg::Exception(windowsError(L"initialization"));
    }

    HttpResponse request(const wchar_t* verb, const rg::String& path, const std::string& body = {},
                         int timeoutMs = HTTP_TIMEOUT_MS)
    {
        if (body.size() > MAX_HTTP_BODY)
            throw rg::Exception(L"Neuro-T request body exceeds 32 MiB.");
        InternetHandle request(WinHttpOpenRequest(m_connection.value, verb, path.c_str(), nullptr, WINHTTP_NO_REFERER,
                                                  WINHTTP_DEFAULT_ACCEPT_TYPES, 0));
        if (!request.value)
            throw rg::Exception(windowsError(L"request creation"));
        if (!WinHttpSetTimeouts(request.value, timeoutMs, timeoutMs, timeoutMs, timeoutMs))
            throw rg::Exception(windowsError(L"timeout setup"));
        DWORD disableRedirects = WINHTTP_DISABLE_REDIRECTS;
        if (!WinHttpSetOption(request.value, WINHTTP_OPTION_DISABLE_FEATURE, &disableRedirects,
                              sizeof(disableRedirects)))
            throw rg::Exception(windowsError(L"redirect setup"));
        const wchar_t* headers = L"Content-Type: application/json; charset=utf-8\r\nAccept: application/json\r\n";
        const DWORD bodySize = static_cast<DWORD>(body.size());
        if (!WinHttpSendRequest(request.value, headers, static_cast<DWORD>(-1L),
                                body.empty() ? WINHTTP_NO_REQUEST_DATA : const_cast<char*>(body.data()), bodySize,
                                bodySize, 0) ||
            !WinHttpReceiveResponse(request.value, nullptr))
            throw rg::Exception(windowsError(L"transfer"));
        HttpResponse response;
        DWORD statusSize = sizeof(response.status);
        if (!WinHttpQueryHeaders(request.value, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                 WINHTTP_HEADER_NAME_BY_INDEX, &response.status, &statusSize, WINHTTP_NO_HEADER_INDEX))
            throw rg::Exception(windowsError(L"status read"));
        while (true)
        {
            DWORD available = 0;
            if (!WinHttpQueryDataAvailable(request.value, &available))
                throw rg::Exception(windowsError(L"body query"));
            if (available == 0)
                break;
            if (static_cast<std::size_t>(available) > MAX_HTTP_BODY - response.body.size())
                throw rg::Exception(L"Neuro-T response body exceeds 32 MiB.");
            const auto offset = response.body.size();
            response.body.resize(offset + available);
            DWORD read = 0;
            if (!WinHttpReadData(request.value, response.body.data() + offset, available, &read))
                throw rg::Exception(windowsError(L"body read"));
            response.body.resize(offset + read);
            if (read == 0)
                break;
        }
        return response;
    }

  private:
    InternetHandle m_session;
    InternetHandle m_connection;
};

rg::JsonDocument parseResponse(const HttpResponse& response, const wchar_t* operation)
{
    if (response.status < 200 || response.status >= 300)
    {
        const std::wstring decoded = fromUtf8(response.body);
        const rg::String detail(decoded.substr(0, 2048));
        throw rg::Exception(
            rg::format(L"Neuro-T %ls returned HTTP %lu: %ls", operation, response.status, detail.c_str()));
    }
    rg::JsonDocument document;
    if (!document.parse(fromUtf8(response.body)))
        throw rg::Exception(rg::String(L"Neuro-T returned invalid JSON during ") + operation + L".");
    return document;
}

rg::JsonNode resolveSchema(const rg::JsonNode& api, rg::JsonNode schema)
{
    const std::wstring prefix = L"#/components/schemas/";
    for (int depth = 0; depth < 12; ++depth)
    {
        const std::wstring reference = schema.value(L"$ref", L"");
        if (reference.compare(0, prefix.size(), prefix) != 0)
            return schema;
        schema = api.child(L"components").child(L"schemas").child(rg::String(reference.substr(prefix.size())));
    }
    throw rg::Exception(L"Neuro-T OpenAPI contains recursive schema references.");
}

// Returns -1 for an unconstrained/unknown string schema, 0 for rejection, and 1 for explicit support.
int acceptsString(const rg::JsonNode& api, const rg::JsonNode& input, const rg::String& value, int depth = 0)
{
    if (depth > 12)
        return 0;
    const auto schema = resolveSchema(api, input);
    const auto values = schema.child(L"enum");
    if (values.isArray())
    {
        for (const auto& item : values.children())
            if (item.as(L"") == value)
                return 1;
        return 0;
    }
    if (schema.has(L"const"))
        return schema.value(L"const", L"") == value ? 1 : 0;
    for (const auto* key : {L"anyOf", L"oneOf"})
    {
        const auto alternatives = schema.child(key);
        if (!alternatives.isArray())
            continue;
        bool unknown = false;
        for (const auto& item : alternatives.children())
        {
            const int accepted = acceptsString(api, item, value, depth + 1);
            if (accepted == 1)
                return 1;
            unknown |= accepted < 0;
        }
        return unknown ? -1 : 0;
    }
    if (schema.value(L"type", L"") == L"null")
        return 0;
    return -1;
}

bool containsString(const rg::JsonNode& array, const rg::String& value)
{
    for (const auto& item : array.children())
        if (item.as(L"") == value)
            return true;
    return false;
}

rg::String requestEndpoint(const rg::JsonNode& api)
{
    const auto paths = api.child(L"paths");
    for (const auto* endpoint : {L"/task/train/quick", L"/task/quick"})
        if (paths.child(endpoint).child(L"post").isObject())
            return endpoint;
    throw rg::Exception(L"Neuro-T Engine does not expose a Quick Learning endpoint.");
}

rg::JsonDocument trainingRequest(const Config& config, Method method, const rg::String& taskDirectory,
                                 const rg::String& engineDirectory, const rg::JsonNode& api, const rg::String& endpoint)
{
    auto body = resolveSchema(api, api.child(L"paths")
                                       .child(endpoint)
                                       .child(L"post")
                                       .child(L"requestBody")
                                       .child(L"content")
                                       .child(L"application/json")
                                       .child(L"schema"));
    const auto schema = resolveSchema(api, body.child(L"properties").child(L"params"));
    const auto fields = schema.child(L"properties");
    const auto required = schema.child(L"required");
    if (!fields.isObject())
        throw rg::Exception(L"Neuro-T Quick Learning request has no compatible params schema.");

    const rg::String taskType = method == Method::Anomaly ? L"ANC" : L"SEG";
    const auto supports = [&](const wchar_t* key, const rg::String& value) {
        return fields.has(key) && acceptsString(api, fields.child(key), value) == 1;
    };
    rg::String taskField;
    rg::String networkField;
    if (supports(L"network_type", config.training.networkType))
    {
        networkField = L"network_type";
        if (supports(L"model_type", taskType))
            taskField = L"model_type";
        else if (supports(L"task_type", taskType))
            taskField = L"task_type";
    }
    else if (supports(L"model_type", config.training.networkType) && supports(L"task_type", taskType))
    {
        networkField = L"model_type";
        taskField = L"task_type";
    }
    if (taskField.empty() || networkField.empty())
        throw rg::Exception(L"Neuro-T OpenAPI does not explicitly support the requested task and network types.");
    for (const auto* key : {L"task_directory", L"output_directory", L"input_size", L"epochs", L"no_augmentation"})
        if (!fields.has(key))
            throw rg::Exception(rg::String(L"Neuro-T OpenAPI does not support configured training field: ") + key);

    rg::JsonDocument request;
    auto params = request.root().touch(L"params");
    params.set(taskField, taskType);
    params.set(networkField, config.training.networkType);
    params.set(L"task_directory", taskDirectory);
    params.set(L"output_directory", engineDirectory);
    params.set(L"epochs", config.training.epochs);
    params.set(L"no_augmentation", config.training.noAugmentation);
    for (const int dimension : config.training.inputSize)
        params.touch(L"input_size").append().assign(dimension);
    if (fields.has(L"resize_method") && acceptsString(api, fields.child(L"resize_method"), L"bilinear") != 0)
        params.set(L"resize_method", L"bilinear");
    if (fields.has(L"use_all_gpus"))
        params.set(L"use_all_gpus", false);
    if (fields.has(L"patch_mode"))
        params.set(L"patch_mode", false);
    if (fields.has(L"type"))
    {
        const auto type = fields.child(L"type").value(L"default", L"");
        if (!type.empty() && acceptsString(api, fields.child(L"type"), type) != 0)
            params.set(L"type", type);
    }
    for (const auto& field : required.children())
        if (!params.has(field.as(L"")))
            throw rg::Exception(rg::String(L"Neuro-T Quick Learning requires an unsupported field: ") + field.as(L""));
    for (const auto& field : body.child(L"required").children())
        if (!request.root().has(field.as(L"")))
            throw rg::Exception(rg::String(L"Neuro-T request requires an unsupported body field: ") + field.as(L""));
    return request;
}

rg::JsonNode findTask(const rg::JsonNode& root, const rg::String& taskId, int depth = 0)
{
    if (depth > 32)
        return {};
    if (root.isObject() && root.value(L"task_id", L"") == taskId && root.has(L"status"))
        return root;
    for (const auto& child : root.children())
    {
        const auto task = findTask(child, taskId, depth + 1);
        if (task.valid())
            return task;
    }
    return {};
}

bool nonemptyFile(const rg::String& path)
{
    WIN32_FILE_ATTRIBUTE_DATA file{};
    return GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &file) &&
           (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0 &&
           (file.nFileSizeHigh != 0 || file.nFileSizeLow != 0);
}

bool artifactsReady(const rg::String& modelPath, const rg::String& metricsPath)
{
    if (!nonemptyFile(modelPath) || !nonemptyFile(metricsPath))
        return false;
    rg::JsonDocument metrics;
    return metrics.load(metricsPath) && metrics.root().isObject();
}

bool resolveCompletedArtifacts(const rg::String& engineDirectory, rg::JsonNode artifacts, rg::String& modelPath)
{
    // Neuro-T 5 writes learned artifacts below result; older engines use the output root.
    for (const auto& directory : {rg::String(rg::FilePath::join(engineDirectory, L"result")), engineDirectory})
    {
        const auto model = rg::String(rg::FilePath::join(directory, L"model.net"));
        const auto metrics = rg::String(rg::FilePath::join(directory, L"metrics.json"));
        if (!artifactsReady(model, metrics))
            continue;
        modelPath = model;
        artifacts.set(L"model", model);
        artifacts.set(L"metrics", metrics);
        artifacts.set(L"predict_result", rg::FilePath::join(directory, L"predict_result.json"));
        return true;
    }
    return false;
}

rg::String pathSegment(const rg::String& value)
{
    const auto bytes = toUtf8(value);
    constexpr wchar_t digits[] = L"0123456789ABCDEF";
    std::wstring result;
    for (const unsigned char character : bytes)
    {
        if ((character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') ||
            (character >= '0' && character <= '9') || character == '-' || character == '_' || character == '.' ||
            character == '~')
            result.push_back(static_cast<wchar_t>(character));
        else
        {
            result.push_back(L'%');
            result.push_back(digits[character >> 4]);
            result.push_back(digits[character & 15]);
        }
    }
    return rg::String(result);
}

void cancelTimedOutTask(EngineHttp& http, const rg::String& taskId, const rg::String& directory, rg::JsonNode report,
                        bool& mayBeRunning)
{
    report.set(L"cancellation_requested", true);
    try
    {
        const auto response =
            http.request(L"PATCH", rg::String(L"/task/") + pathSegment(taskId) + L"/cancel", {}, 5000);
        saveBytes(rg::FilePath::join(directory, L"cancel_response.json"), response.body);
        report.set(L"cancellation_http_status", static_cast<INT32>(response.status));
        if (response.status < 200 || response.status >= 300)
            return;
        for (int attempt = 0; attempt < 3; ++attempt)
        {
            const auto statusResponse = http.request(L"GET", L"/task/all", {}, 5000);
            saveBytes(rg::FilePath::join(directory, L"train_status.json"), statusResponse.body);
            auto statusDocument = parseResponse(statusResponse, L"cancellation status");
            const auto task = findTask(statusDocument.root(), taskId);
            const auto status = task.value(L"status", L"");
            if (status == L"CANCELED" || status == L"FAILED" || status == L"COMPLETED")
            {
                mayBeRunning = false;
                report.set(L"engine_status", status);
                report.set(L"cancellation_confirmed", status == L"CANCELED");
                return;
            }
            if (attempt < 2)
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
    catch (const rg::Exception& error)
    {
        report.set(L"cancellation_error", error.getDescription());
    }
    catch (const std::exception&)
    {
        report.set(L"cancellation_error", L"Cancellation could not be confirmed.");
    }
}
} // namespace

rg::String trainModel(const Config& config, Method method, const rg::String& taskDirectory,
                      const rg::String& trainingDirectory)
{
    if (!rg::Directory::ensureExists(trainingDirectory))
        throw rg::Exception(L"Cannot create the training result directory.");
    const auto engineDirectory = rg::String(rg::FilePath::join(trainingDirectory, L"engine"));
    const auto resultDirectory = rg::String(rg::FilePath::join(engineDirectory, L"result"));
    auto modelPath = rg::String(rg::FilePath::join(resultDirectory, L"model.net"));
    const auto metricsPath = rg::String(rg::FilePath::join(resultDirectory, L"metrics.json"));
    const auto reportPath = rg::String(rg::FilePath::join(trainingDirectory, L"training.json"));
    const auto started = Clock::now();
    rg::JsonDocument reportDocument;
    auto report = reportDocument.root();
    report.set(L"status", L"connecting");
    report.set(L"started_at", utcNow());
    report.set(L"engine_host", config.training.engineHost);
    report.set(L"engine_port", config.training.enginePort);
    report.set(L"task_directory", taskDirectory);
    report.set(L"engine_directory", engineDirectory);
    report.set(L"model_type", method == Method::Anomaly ? L"ANC" : L"SEG");
    report.set(L"task_id", L"");
    report.set(L"task_may_be_running", false);
    auto artifacts = report.touch(L"artifacts");
    artifacts.set(L"model", modelPath);
    artifacts.set(L"metrics", metricsPath);
    artifacts.set(L"recipe", rg::FilePath::join(engineDirectory, L"recipe.json"));
    artifacts.set(L"predict_result", rg::FilePath::join(resultDirectory, L"predict_result.json"));
    artifacts.set(L"schema", rg::FilePath::join(trainingDirectory, L"openapi.json"));
    artifacts.set(L"request", rg::FilePath::join(trainingDirectory, L"train_request.json"));
    artifacts.set(L"submission", rg::FilePath::join(trainingDirectory, L"train_submit.json"));
    artifacts.set(L"status", rg::FilePath::join(trainingDirectory, L"train_status.json"));
    saveReportAtomically(reportDocument, reportPath);
    bool mayBeRunning = false;
    rg::String taskId;
    const auto saveReport = [&]() {
        report.set(L"task_id", taskId);
        report.set(L"task_may_be_running", mayBeRunning);
        report.set(L"updated_at", utcNow());
        report.set(L"elapsed_seconds", std::chrono::duration<double>(Clock::now() - started).count());
        saveReportAtomically(reportDocument, reportPath);
    };
    try
    {
        if (rg::Directory::exists(engineDirectory))
            throw rg::Exception(L"Neuro-T engine output directory must be a new path; use a new training run.");
        if (!rg::Directory::exists(taskDirectory))
            throw rg::Exception(L"Neuro-T task directory does not exist.");
        if (config.training.engineHost.empty() || config.training.enginePort < 1 ||
            config.training.enginePort > 65535 || config.training.epochs < 1 || config.training.inputSize[0] < 1 ||
            config.training.inputSize[1] < 1 || config.training.timeoutSeconds < 1 ||
            config.training.pollIntervalMs < 1)
            throw rg::Exception(L"Invalid Neuro-T Engine connection or training settings.");

        EngineHttp http(config.training.engineHost, config.training.enginePort);
        const auto schemaResponse = http.request(L"GET", L"/openapi.json");
        saveBytes(rg::FilePath::join(trainingDirectory, L"openapi.json"), schemaResponse.body);
        auto schemaDocument = parseResponse(schemaResponse, L"OpenAPI discovery");
        const auto endpoint = requestEndpoint(schemaDocument.root());
        report.set(L"training_endpoint", endpoint);
        auto request = trainingRequest(config, method, taskDirectory, engineDirectory, schemaDocument.root(), endpoint);
        const auto requestBody = toUtf8(request.toString());
        saveBytes(rg::FilePath::join(trainingDirectory, L"train_request.json"), requestBody);
        report.set(L"status", L"submitting");
        // Persist uncertainty before the sole POST: a lost response can still leave a running task.
        mayBeRunning = true;
        saveReport();
        const auto submitResponse = http.request(L"POST", endpoint, requestBody);
        saveBytes(rg::FilePath::join(trainingDirectory, L"train_submit.json"), submitResponse.body);
        report.set(L"submission_http_status", static_cast<INT32>(submitResponse.status));
        if (submitResponse.status >= 400 && submitResponse.status < 500)
            mayBeRunning = false;
        auto submit = parseResponse(submitResponse, L"training submission");
        taskId = submit.root().value(L"task_id", L"");
        if (taskId.empty())
            throw rg::Exception(L"Neuro-T accepted training without a task_id; check the engine task list.");
        report.set(L"status", L"training");
        saveReport();
        std::wcout << L"Neuro-T " << (method == Method::Anomaly ? L"ANC" : L"SEG") << L" task: " << taskId.c_str()
                   << L"\n";
        const auto deadline = started + std::chrono::seconds(config.training.timeoutSeconds);
        rg::String previousStatus;
        int previousPercent = -1;
        int failures = 0;
        bool completed = false;
        while (Clock::now() < deadline)
        {
            const auto remainingMs =
                std::chrono::duration_cast<std::chrono::milliseconds>(deadline - Clock::now()).count();
            if (remainingMs <= 0)
                break;
            // Completion is already correlated to this task. Give filesystem writes time to settle
            // without depending on the engine retaining a completed task in its in-memory queue.
            if (completed)
            {
                if (resolveCompletedArtifacts(engineDirectory, artifacts, modelPath))
                {
                    report.set(L"status", L"complete");
                    report.set(L"finished_at", utcNow());
                    saveReport();
                    return modelPath;
                }
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(std::min<long long>(config.training.pollIntervalMs, remainingMs)));
                continue;
            }
            HttpResponse statusResponse;
            try
            {
                statusResponse = http.request(L"GET", L"/task/all", {},
                                              static_cast<int>(std::min<long long>(HTTP_TIMEOUT_MS, remainingMs)));
                saveBytes(rg::FilePath::join(trainingDirectory, L"train_status.json"), statusResponse.body);
                auto statusDocument = parseResponse(statusResponse, L"training status");
                const auto task = findTask(statusDocument.root(), taskId);
                if (!task.valid())
                    throw rg::Exception(
                        L"Neuro-T task_id is missing from the task list; training completion is unconfirmed.");
                failures = 0;
                const auto status = task.value(L"status", L"");
                report.set(L"engine_status", status);
                const double progress = task.value(L"progress", -1.0);
                const double remaining = task.value(L"estimated_remaining_min", -1.0);
                if (std::isfinite(progress) && progress >= 0 && progress <= 1)
                    report.set(L"progress", progress);
                if (std::isfinite(remaining) && remaining >= 0)
                    report.set(L"estimated_remaining_min", remaining);
                if (status == L"FAILED" || status == L"CANCELED")
                {
                    mayBeRunning = false;
                    report.set(L"error_code", task.value(L"error_code", L""));
                    report.set(L"error_detail", task.value(L"error_detail", L""));
                    throw rg::Exception(rg::String(L"Neuro-T training ") + status + L": " +
                                        task.value(L"error_code", L"") + L" " + task.value(L"error_detail", L""));
                }
                completed = status == L"COMPLETED";
                if (completed)
                    mayBeRunning = false;
                const int percent = std::isfinite(progress) && progress >= 0 && progress <= 1
                                        ? static_cast<int>(std::round(progress * 100))
                                        : -1;
                if (status != previousStatus || (percent >= 0 && percent / 10 != previousPercent / 10))
                {
                    std::wcout << L"Neuro-T " << status.c_str();
                    if (percent >= 0)
                        std::wcout << L" " << percent << L"%";
                    std::wcout << L"\n";
                    previousStatus = status;
                    previousPercent = percent;
                }
                saveReport();
            }
            catch (const rg::Exception& error)
            {
                // Terminal engine failures are not transient connection failures.
                if (!mayBeRunning)
                    throw;
                report.set(L"last_status_error", error.getDescription());
                report.set(L"status_read_failures", ++failures);
                saveReport();
                if (failures >= 3)
                    throw rg::Exception(rg::String(L"Neuro-T status could not be confirmed after three reads: ") +
                                        error.getDescription());
            }
            if (completed && resolveCompletedArtifacts(engineDirectory, artifacts, modelPath))
            {
                report.set(L"status", L"complete");
                report.set(L"finished_at", utcNow());
                saveReport();
                return modelPath;
            }
            const auto waitMs = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - Clock::now()).count();
            if (waitMs > 0)
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(std::min<long long>(config.training.pollIntervalMs, waitMs)));
        }
        report.set(L"timed_out", true);
        if (mayBeRunning)
            cancelTimedOutTask(http, taskId, trainingDirectory, report, mayBeRunning);
        throw rg::Exception(completed
                                ? L"Neuro-T completed, but a nonempty model.net and valid metrics.json were not "
                                  L"produced before timeout."
                                : L"Neuro-T training exceeded the configured timeout; cancellation was requested.");
    }
    catch (const rg::Exception& error)
    {
        report.set(L"status", L"failed");
        report.set(L"error", error.getDescription());
        report.set(L"finished_at", utcNow());
        saveReport();
        throw;
    }
    catch (const std::exception& error)
    {
        report.set(L"status", L"failed");
        report.set(L"error", rg::String(error.what()));
        report.set(L"finished_at", utcNow());
        saveReport();
        throw;
    }
}
} // namespace xray
