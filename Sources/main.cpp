#include "../Headers/Window.h"
#include "../Headers/Renderer.h"
void processInput(GLFWwindow *window);

int main()
{
    Window mainWindow;
    if(!mainWindow.CreateWindow())
    {
        std::cout << "Window couldn't be created\n";
        return 0;
    }
    Renderer mainRenderer(mainWindow.WindowInstance);
    if(!mainRenderer.BuildShaders())
    {
        std::cout << "Failed to build shaders\n";
        return 0;
    }
    mainRenderer.BuildGeometry();
    mainRenderer.BuildBuffers();
    mainRenderer.BuildGameObjects();
    mainRenderer.RenderLoop();
    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}



// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}