#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_glfw.h"
#include "../imgui/imgui_impl_opengl3.h"

#include "engine.h"

int main()
{
    std::cout << "hej" << "\n";
    Engine engine; 
    engine.update();
}