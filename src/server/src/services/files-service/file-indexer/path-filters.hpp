#pragma once

#include <array>
#include <filesystem>
#include <string_view>

namespace file_indexer {

inline constexpr std::array<std::string_view, 2> ALWAYS_EXCLUDED_PATH_COMPONENTS = {
    "node_modules",
    ".DS_Store",
};

inline bool isAlwaysExcludedPath(const std::filesystem::path &path) {
  for (const auto &component : path) {
    const auto &nativeComponent = component.native();
    std::string_view const componentName(nativeComponent.data(), nativeComponent.size());

    for (const auto &excludedComponent : ALWAYS_EXCLUDED_PATH_COMPONENTS) {
      if (componentName == excludedComponent) { return true; }
    }
  }

  return false;
}

} // namespace file_indexer
