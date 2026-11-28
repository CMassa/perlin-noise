#include "../include/glfw_utilities.h"
#include "../include/settings.h"
#include "../include/vertex.h"
#include "../include/mesh.h"
#include "../include/opengl_utilities.h"
#include "../include/shader_utilities.h"
#include "../include/perlin.h"
using namespace std;


const int GRID_SIZE_X = 50, GRID_SIZE_Y = 50;
const float SCALE = 0.15f;
const float POINT_SIZE = 64.0f;

std::vector<Vertex> buildPerlinGrid() {
    Perlin perlin;
    std::vector<Vertex> vertices;
    vertices.reserve(GRID_SIZE_X * GRID_SIZE_Y);

    for (int y = 0; y < GRID_SIZE_Y; ++y) {
        for (int x = 0; x < GRID_SIZE_X; ++x) {
            // Compute Perlin noise value
            float noise = (float) perlin.octave(x * SCALE, y * SCALE, 0.5, 5, 0.5);

            // Map noise value [-1, 1] to [0, 1] for color intensity
            float intensity = (noise + 1.0f) * 0.5f;

            // Map cell centre to OpenGL's normalized device coordinates [-1, 1]
            float normalizedX = (x + 0.5f) / GRID_SIZE_X * 2.0f - 1.0f;
            float normalizedY = (y + 0.5f) / GRID_SIZE_Y * 2.0f - 1.0f;

            vertices.emplace_back(
                glm::vec3(normalizedX, normalizedY, 0.0f),
                glm::vec3(intensity),
                glm::vec2(0.0f)
            );
        }
    }
    return vertices;
}


int main(int argc, char** argv) {
    initGlfw();
    GLFWwindow* window = createWindow(WINDOW_TITLE, WIDTH, HEIGHT);

    // Create and activate shader program
    int shaderProgramId = createShaderProgram("shaders/vertex.glsl", "shaders/fragment.glsl");
    glUseProgram(shaderProgramId);

    // Upload the grid to the GPU once
    const std::vector<Vertex> vertices = buildPerlinGrid();
    std::vector<GLuint> indexes(vertices.size());
    for (GLuint i = 0; i < indexes.size(); ++i) indexes[i] = i;
    Mesh mesh = loadMesh(vertices, indexes);

    glPointSize(POINT_SIZE);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(mesh.vao);
        glDrawArrays(GL_POINTS, 0, (GLsizei) vertices.size());
        glBindVertexArray(0);

        // Swap buffers and poll IO events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    // Cleanup
    unloadMesh(mesh);
    glDeleteProgram(shaderProgramId);
    destroyWindow(window);
}
