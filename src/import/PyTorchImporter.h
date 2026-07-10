#pragma once

#include "import/Importer.h"

namespace neurovis
{
class PyTorchImporter final : public Importer
{
public:
    PyTorchImporter() = default;

    [[nodiscard]] Graph Import(const std::filesystem::path& path) const override;
};
}
