from conan import ConanFile
from conan.tools.cmake import cmake_layout


class LearnOpenglConan(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"

    def configure(self):
        self.options["glad"].spec = "gl"
        self.options["glad"].gl_profile = "core"
        self.options["glad"].gl_version = "4.5"
        # Build both backends; glfwInit() picks one at runtime from the session.
        if self.settings.os == "Linux":
            self.options["glfw"].with_wayland = True
            self.options["glfw"].with_x11 = True

    def requirements(self):
        self.requires("glfw/3.4")
        self.requires("glad/0.1.36")
        self.requires("spdlog/1.17.0")
        self.requires("stb/cci.20261021")
        self.requires("glm/1.0.3")

    def layout(self):
        cmake_layout(self)
