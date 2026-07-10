#include "import/PyTorchImporter.h"

namespace neurovis
{
Graph PyTorchImporter::Import(const std::filesystem::path& path) const
{
    (void)path;
    return Graph{};
}
}
