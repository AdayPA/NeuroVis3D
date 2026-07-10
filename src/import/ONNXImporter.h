#pragma once

#include "import/Importer.h"

namespace neurovis
{
class ONNXImporter final : public Importer
{
public:
    ONNXImporter() = default;

    [[nodiscard]] Graph Import(const std::filesystem::path& path) const override;
};
}
