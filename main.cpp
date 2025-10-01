#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fstream>
#include <sstream>
#include <mutex>
#include  <string>
using namespace std;

//Prototypes
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void ProcessInput(GLFWwindow *window);
string CompileShaders(string vertex_src, string frag_src);

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    GLFWwindow* window = glfwCreateWindow(640, 480, "Hello World", nullptr, nullptr);
    if (window == nullptr) {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);//you need this. Only diffrence from pythonopengl

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    //triangle
    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
     0.0f,  0.5f, 0.0f
    };
    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    //render loop
    while (!glfwWindowShouldClose(window)) {
        ProcessInput(window);

        //render here!
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(.2f, .3f, .3f, 1.0f);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwTerminate();
    return 0;
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}
void ProcessInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
struct ShaderSources {
    string vertexShaderSource;
    string fragmentShaderSource;
};

ShaderSources OpenShaders(const string& vertex_src, const string& frag_src) {
    string vertex_data;
    string frag_data;

    try {
        ifstream v_src(vertex_src);
        if (!v_src.is_open()) {
            cerr << "failed to open vertex source file" << endl;
            throw runtime_error("failed to open vertex source file");
        }
        stringstream vbuffer;
        vbuffer << v_src.rdbuf();
        vertex_data = vbuffer.str();
    }
    catch (const runtime_error& e) {
        cerr << e.what() << endl;
    }

    try {
        ifstream f_src(frag_src);
        if (!f_src.is_open()) {
            cerr << "failed to open fragment file" << endl;
            throw runtime_error("failed to open fragment file");
        }
        stringstream fbuffer;
        fbuffer << f_src.rdbuf();
        frag_data = fbuffer.str();
    }
    catch (const runtime_error& e) {
        cerr << e.what() << endl;
    }

    // Return both shader sources wrapped in the struct
    return { vertex_data, frag_data };
}

