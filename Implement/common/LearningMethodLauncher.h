#pragma once
#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <process.h>
#include <string>
#include <vector>

namespace xray
{
inline std::wstring quoteLearningArgument(const std::wstring& argument)
{
    // MSVC spawn joins argv with spaces; quote using the Windows CRT parsing rules.
    std::wstring quoted = L"\"";
    size_t backslashes = 0;
    for (const auto character : argument)
    {
        if (character == L'\\')
        {
            ++backslashes;
            continue;
        }
        quoted.append(character == L'"' ? backslashes * 2 + 1 : backslashes, L'\\');
        quoted += character;
        backslashes = 0;
    }
    quoted.append(backslashes * 2, L'\\');
    quoted += L'"';
    return quoted;
}

// Keep the PyTorch detectors separate from Neuro-T's ANC/SEG model contract.
inline int runLearningMethod(int argc, wchar_t** argv, int method)
{
    std::wstring interpreter;
    wchar_t* configuredInterpreter = nullptr;
    size_t length = 0;
    if (_wdupenv_s(&configuredInterpreter, &length, L"XRAY_PYTHON") == 0 && configuredInterpreter)
        interpreter = configuredInterpreter;
    std::free(configuredInterpreter);
    if (interpreter.empty())
        interpreter = std::filesystem::u8path(XRAY_PYTHON_EXECUTABLE).wstring();
    const auto source = std::filesystem::u8path(XRAY_SOURCE_DIR);
    std::vector<std::wstring> arguments{interpreter, (source / L"Tools" / L"run-learning-method.py").wstring(),
                                        L"--method", std::to_wstring(method)};
    for (int index = 1; index < argc; ++index)
        arguments.emplace_back(argv[index]);
    for (auto& argument : arguments)
        argument = quoteLearningArgument(argument);
    std::vector<const wchar_t*> pointers;
    for (const auto& argument : arguments)
        pointers.push_back(argument.c_str());
    pointers.push_back(nullptr);
    const auto status = _wspawnvp(_P_WAIT, interpreter.c_str(), pointers.data());
    if (status == -1)
    {
        std::wcerr << L"Cannot launch Python detector backend: " << interpreter << L" (errno " << errno
                   << L"). Set XRAY_PYTHON to a Python executable with the detection dependencies installed.\n";
        return 1;
    }
    return static_cast<int>(status);
}
} // namespace xray
