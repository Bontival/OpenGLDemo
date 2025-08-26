#include "../Headers/Window.h"
#include <GLFW/glfw3.h>

void framebufferSizeCallback(GLFWwindow* window, int width, int height);

Window::Window(int wndWidth, int wndHeight)
{
    SCR_WIDTH = wndWidth;
    SCR_HEIGHT = wndHeight;
}
Window::Window()
{

}
Window::~Window()
{
    
}

bool Window::CreateWindow()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    WindowInstance = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL demo", NULL, NULL);
    
    if (WindowInstance == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(WindowInstance);
    glfwSetFramebufferSizeCallback(WindowInstance, framebufferSizeCallback);
    GLenum glew_err = glewInit();
    
    if (glew_err != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return false;
    }
    return true;
}

void framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}