#pragma once

#include "graph/Graph.h"

#include <filesystem>

namespace neurovis
{
class Importer
{
public:
    virtual ~Importer();

    Importer(const Importer&) = delete;
    Importer& operator=(const Importer&) = delete;
    Importer(Importer&&) = delete;
    Importer& operator=(Importer&&) = delete;

    [[nodiscard]] virtual Graph Import(const std::filesystem::path& path) const = 0;

protected:
    Importer() = default;
};
}
