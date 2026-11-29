#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include <spdlog/async.h>
#include <spdlog/cfg/env.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <glm/ext/vector_float4.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Mesh.hpp"
#include "Shader.hpp"
#include "Texture.hpp"
#include "Window.hpp"

using learn_opengl::Mesh;
using learn_opengl::ShaderProgram;
using learn_opengl::Texture;
using learn_opengl::VertexAttribute;
using learn_opengl::Window;

#ifdef NDEBUG
constexpr std::size_t asyncLoggerMessageQueueSize = 8192;
constexpr std::size_t asyncLoggerThreadPoolSize = 1;
#endif

struct LoggingGuard {
    ~LoggingGuard() { spdlog::shutdown(); }
};

int main() {
    LoggingGuard loggingGuard;
    // constexpr std::array<float, 32> planeVertices{
    //     // positions          // colors           // texture coords
    //     0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,  // top right
    //     0.5f,  -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // bottom right
    //     -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,  // bottom left
    //     -0.5f, 0.5f,  0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f   // top left
    // };
    // constexpr std::array<std::uint32_t, 6> planeIndices{0, 1, 3, 1, 2, 3};
    // constexpr std::array<VertexAttribute, 3> planeLayout{
    //     VertexAttribute{0, 3, 0}, VertexAttribute{1, 3, 3 * sizeof(float)},
    //     VertexAttribute{2, 2, 6 * sizeof(float)}};

    // 36 vertices (6 faces * 2 triangles * 3 vertices), drawn without indices.
    // clang-format off
    constexpr std::array<float, 180> cubeVertices{
        // positions          // texture coords
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    };
    // clang-format on
    constexpr std::array<VertexAttribute, 2> cubeLayout{VertexAttribute{0, 3, 0},
                                                        VertexAttribute{2, 2, 3 * sizeof(float)}};

    glm::vec3 cubePositions[] = {glm::vec3(0.0f, 0.0f, 0.0f),    glm::vec3(2.0f, 5.0f, -15.0f),
                                 glm::vec3(-1.5f, -2.2f, -2.5f), glm::vec3(-3.8f, -2.0f, -12.3f),
                                 glm::vec3(2.4f, -0.4f, -3.5f),  glm::vec3(-1.7f, 3.0f, -7.5f),
                                 glm::vec3(1.3f, -2.0f, -2.5f),  glm::vec3(1.5f, 2.0f, -2.5f),
                                 glm::vec3(1.5f, 0.2f, -1.5f),   glm::vec3(-1.3f, 1.0f, -1.5f)};

#ifdef NDEBUG
    spdlog::init_thread_pool(asyncLoggerMessageQueueSize, asyncLoggerThreadPoolSize);
    auto logger = spdlog::create_async_nb<spdlog::sinks::stderr_color_sink_mt>("console");
#else
    auto logger = spdlog::stderr_color_mt("console");
#endif
    // set spdlog to use stdout
    spdlog::set_default_logger(logger);
    spdlog::set_pattern("[%H:%M:%S.%e] [%^%l%$] [%s:%#] %v");
    spdlog::cfg::load_env_levels();

#ifdef NDEBUG
    SPDLOG_INFO("Setting logger to async with MQSZ: {}, TPSZ: {}", asyncLoggerMessageQueueSize,
                asyncLoggerThreadPoolSize);
#else
    SPDLOG_INFO("Setting logger to sync");
#endif

    auto window = Window::create(800, 600, "LearnOpenGL");
    if (!window) {
        SPDLOG_CRITICAL("{}", window.error());
        return EXIT_FAILURE;
    }

    auto shader = ShaderProgram::fromFiles("shaders/texture.vert", "shaders/texture.frag");
    if (!shader) {
        SPDLOG_CRITICAL("{}", shader.error());
        return EXIT_FAILURE;
    }
    const ShaderProgram& program = *shader;

    auto containerTexture = Texture::fromFile("resources/container.jpg");
    auto awesomefaceTexture = Texture::fromFile("resources/awesomeface.png");
    if (!containerTexture) {
        SPDLOG_CRITICAL("{}", containerTexture.error());
        return EXIT_FAILURE;
    }
    if (!awesomefaceTexture) {
        SPDLOG_CRITICAL("{}", awesomefaceTexture.error());
        return EXIT_FAILURE;
    }
    const Texture& loadedContainerTexture = *containerTexture;
    const Texture& loadedAwesomefaceTexture = *awesomefaceTexture;

    // const Mesh texturedSquare{planeVertices, planeIndices, planeLayout, 8 * sizeof(float)};
    const Mesh cube{cubeVertices, {}, cubeLayout, 5 * sizeof(float)};

    loadedContainerTexture.bind(0);
    loadedAwesomefaceTexture.bind(1);

    glEnable(GL_DEPTH_TEST);

    while (window->isOpen()) {
        window->processInput();

        const float angle = static_cast<float>(glfwGetTime()) * glm::radians(50.0f);
        // const float moveAwaySpeed = static_cast<float>(glfwGetTime()) * 0.5f;
        glm::mat4 toViewFromWorld = glm::mat4(1.0f);
        toViewFromWorld = glm::translate(toViewFromWorld, glm::vec3(0.0f, 0.0f, -3.0f));

        glm::mat4 toClipFromView =
            glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        program.use();
        program.setUniform("texture1", 0);
        program.setUniform("texture2", 1);
        program.setUniform("toViewFromWorld", toViewFromWorld);
        program.setUniform("toClipFromView", toClipFromView);

        // Same mesh drawn once per position, each with its own model matrix.
        for (const auto& cubePosition : cubePositions) {
            glm::mat4 toWorldFromModel = glm::mat4(1.0f);
            toWorldFromModel = glm::translate(toWorldFromModel, cubePosition);
            toWorldFromModel = glm::rotate(toWorldFromModel, angle, glm::vec3(1.0f, 0.3f, 0.5f));
            program.setUniform("toWorldFromModel", toWorldFromModel);
            cube.draw();
        }

        window->swapAndPoll();
    }

    return EXIT_SUCCESS;
}
