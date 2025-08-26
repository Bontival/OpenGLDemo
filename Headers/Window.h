#include "../Headers/Dependencies.h"
class Window
{
public:
    Window();
	Window(int wndWidth, int wndHeight = 12);
	~Window();
    GLFWwindow* WindowInstance;
	bool CreateWindow();
private:
    
    int SCR_WIDTH = 1280;
    int SCR_HEIGHT = 960;
};