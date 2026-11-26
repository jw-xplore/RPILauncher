#include "engine.h"
#include <iostream>


void Engine::init()
{
    // ImGui init
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(glfwGetCurrentContext(), true);
    ImGui_ImplOpenGL3_Init("#version 300 es");
}

void Engine::update()
{
    Window window;
    float lastTime = 0;

    if (!window.create(1280, 720, "App"))
        return;

    init();

    // Game loop
    while (!window.shouldClose())
    {
        window.poll();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Window
        ImGui::Begin("Debug");

        if (ImGui::Button("Click"))
        {

        }

        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        window.swap();
    }

}