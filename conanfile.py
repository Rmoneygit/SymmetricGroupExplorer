from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout
import os

class SymmetricGroupExplorerConan(ConanFile):
    name = "SymmetricGroupExplorer"
    version = "1.0"
    settings = "os", "compiler", "build_type", "arch"

    # Specify dependencies here
    requires = (
        "imgui/1.91.8",
        "cpptrace/1.0.4",
        "winflexbison/2.5.25",
        "gtest/1.18.0"
    )

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()

        tc = CMakeToolchain(self)
        build_type = str(self.settings.build_type).lower()
        # Each Conan build folder is included by the same CMakeUserPresets.json.
        # Give its presets unique names so Debug and Release do not both define
        # the default `conan-default` configure preset.
        tc.presets_prefix = f"conan-{build_type}"

        # CMakeToolchain merges with an existing generated preset file. Remove
        # that file first so changing the prefix cannot leave stale build/test
        # presets that still reference the previous configure preset name.
        presets_path = os.path.join(self.generators_folder, "CMakePresets.json")
        if os.path.exists(presets_path):
            os.remove(presets_path)

        winflexbison = self.dependencies["winflexbison"]
        bin_dir = winflexbison.cpp_info.bindirs[0]

        flexJoinedPath = os.path.join(bin_dir, "win_flex.exe")
        print("Setting FLEX_EXECUTABLE=" + flexJoinedPath)
        tc.cache_variables["FLEX_EXECUTABLE"] = flexJoinedPath

        bisonJoinedPath = os.path.join(bin_dir, "win_bison.exe")
        print("Setting BISON_EXECUTABLE=" + bisonJoinedPath)
        tc.cache_variables["BISON_EXECUTABLE"] = bisonJoinedPath

        # Conan package targets contain only the configuration used for this
        # `conan install`. Visual Studio is multi-config, so provide that
        # available configuration as the fallback for the other VS configs.
        for configuration in ("DEBUG", "RELEASE", "RELWITHDEBINFO", "MINSIZEREL"):
            tc.cache_variables[f"CMAKE_MAP_IMPORTED_CONFIG_{configuration}"] = build_type.capitalize()

        tc.generate()

    def layout(self):
        cmake_layout(self)
        print("Build folder: " + self.folders.build)
        print("Generators folder: " + self.folders.generators)
