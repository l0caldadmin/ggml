#pragma once

#include <cstdlib>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>

static inline std::optional<std::string> ggml_getenv(const char * name) {
#ifdef _WIN32
    char * raw = nullptr;
    size_t size = 0;
    if (_dupenv_s(&raw, &size, name) != 0) {
        throw std::runtime_error(std::string("failed to read environment variable: ") + name);
    }
    std::unique_ptr<char, decltype(&std::free)> value(raw, &std::free);
    if (!value) {
        return std::nullopt;
    }
    return std::string(value.get());
#else
    const char * value = std::getenv(name);
    return value ? std::optional<std::string>(value) : std::nullopt;
#endif
}
