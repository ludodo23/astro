import os
from pathlib import Path
from conan import ConanFile
from conan.tools.cmake import cmake_layout, CMake, CMakeToolchain, CMakeDeps
from conan.tools.files import copy


class AstroConan(ConanFile):
    name = "astro"
    version = "0.1.0"
    settings = "os", "arch", "compiler", "build_type"
    exports_sources = "CMakeLists.txt", "VERSION", "include/*", "src/*", "tests/*"
    package_type = "library"
    options = {
        "shared": [True, False],
        "asan":     [True, False],
        "coverage": [True, False],
        "perf":     [True, False],
    }
    default_options = {
        "shared":     False,
        "asan":       False,
        "coverage":   False,
        "perf":       False,
    }

    def requirements(self):
        # Core mathematical / orbital / frames dependencies (all header-only or conan-center)
        self.requires("eigen/3.4.0")
        self.requires("orbit/0.1.0")
        self.requires("times/0.1.0")
        self.requires("frames/0.1.0")
        # mp-units provides the quantity/unit framework used by astro::core::units
        self.requires("mp-units/2.4.0")
        # calceph provides planetary ephemeris access (calceph.h)
        self.requires("calceph/3.5.5")

    def build_requirements(self):
        self.test_requires("catch2/3.4.0")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.variables["ENABLE_ASAN"]     = self.options.asan
        tc.variables["ENABLE_COVERAGE"] = self.options.coverage
        tc.variables["ENABLE_PERF"]     = self.options.perf
        tc.generate()
        CMakeDeps(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
        # Run ctest only when not perf build and not explicitly skipped
        if not self.conf.get("tools.build:skip_test", default=False):
            if not self.options.perf:
                cmake.ctest(cli_args=["--output-on-failure"])

    def package(self):
        # Copy headers
        copy(self, "*.hpp", self.source_folder, self.package_folder, keep_path=True)
        # Copy built library
        copy(self, "*.lib", self.source_folder, self.package_folder)
        copy(self, "*.a",   self.source_folder, self.package_folder)
        # Copy binaries if shared
        if self.options.shared:
            copy(self, "*.dll", self.source_folder, self.package_folder)
            copy(self, "*.so",  self.source_folder, self.package_folder)
            copy(self, "*.dylib", self.source_folder, self.package_folder)

    def package_info(self):
        self.cpp_info.libdirs = ["lib"]
        self.cpp_info.bindirs = ["bin"]
        self.cpp_info.libs = ["astro"]
        if self.options.shared:
            self.cpp_info.defines = ["ASTRO_SHARED"]