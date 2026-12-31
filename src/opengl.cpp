#include "../include/opengl.hpp"

// OpenGL
static void glfw_error_callback(int error, const char* description) {
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}
GLFWwindow* opengl_init(int screen_width, int screen_height) {
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
        return NULL;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window =
        glfwCreateWindow(screen_width, screen_height, "LearnOpenGL", NULL, NULL);
    if (window == NULL) {
        std::fprintf(stderr, "Failed to create window\n");
        glfwTerminate();
        return NULL;
    }
    glfwMakeContextCurrent(window);
#ifndef __EMSCRIPTEN__
    if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        std::fprintf(stderr, "Failed to initialize GLAD\n");
        return NULL;
    }
#endif
    glViewport(0, 0, screen_width, screen_height);
    return window;
}
void imgui_init(GLFWwindow* window, int width, int height) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    style.FrameRounding = 3.0f;
    style.GrabRounding  = 3.0f;

    // Setup scaling
    float main_scale = 1.0;          //(float)width / height;
    style.ScaleAllSizes(main_scale); // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    style.FontScaleDpi = main_scale; // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
#ifndef __EMSCRIPTEN__
    ImGui_ImplOpenGL3_Init("#version 330 core");
#else
    ImGui_ImplOpenGL3_Init("#version 300 es");
#endif
}
unsigned int shader_gen(const std::string& vertex_path,
                        const std::string& fragment_path) {
    unsigned int vertexShader;
    vertexShader                   = glCreateShader(GL_VERTEX_SHADER);
    std::string vertexCode         = read_file(vertex_path);
    const char* vertexShaderSource = vertexCode.c_str();
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader;
    fragmentShader                   = glCreateShader(GL_FRAGMENT_SHADER);
    std::string fragmentCode         = read_file(fragment_path);
    const char* fragmentShaderSource = fragmentCode.c_str();
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}
