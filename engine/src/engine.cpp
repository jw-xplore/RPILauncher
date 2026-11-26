#include "engine.h"
#include <iostream>
#include <filesystem>
#include <unistd.h>
#include <cstdlib>
#include <cstdio>

void Engine::init()
{
    // ImGui init
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(glfwGetCurrentContext(), true);
    ImGui_ImplOpenGL3_Init("#version 300 es");

    // Setup
    setupFolder();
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
        ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(400, 400));

        ImGui::Begin("Debug");

        // Content
        showFolder();

        // End
        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        window.swap();
    }
}

void Engine::setupFolder()
{
    if (!std::filesystem::exists(path))
    {
        // Setup folder
        std::filesystem::create_directory(path);
    }

    // Go into folder content
    for (const auto& entry : std::filesystem::directory_iterator(path))
    {
        std::string subpath = entry.path().string();

        for (const auto& subentry : std::filesystem::directory_iterator(subpath))
        {
            // Ignore folders
            if (!subentry.is_regular_file())
            {
                continue;
            }

            // Ignore .ini
            if (subentry.path().extension() == ".ini")
            {
                continue;
            }

            // Find executable
            if (access(subentry.path().c_str(), X_OK) == 0)
            {
                std::string target = subentry.path().string();
                ExecutableTarget executable;
                executable.workingDir = std::filesystem::absolute(entry.path()).lexically_normal().string();
                executable.executablePath = std::filesystem::absolute(subentry.path()).lexically_normal().string();
                executable.executableName = subentry.path().filename().string();

                std::cout << "Adding dir: " << executable.workingDir << "\n";
                std::cout << "Adding exe: " << executable.executablePath << "\n";

                executables.push_back(executable);
            }
        }
    }
}

void Engine::showFolder()
{
    for (ExecutableTarget& executable : executables)
    {
        // Create button 
        const char* text = executable.executableName.c_str();

        if (ImGui::Button(text))
        {
            run(executable);
        }
    }
}

void Engine::run(ExecutableTarget target)
{
    const char* dir = target.workingDir.c_str();
    const char* exe = target.executablePath.c_str();

    std::cout << "Working directory requested: [" << dir << "]\n";
    std::cout << "Exists: " << std::filesystem::exists(dir) << '\n';
    std::cout << "Is directory: " << std::filesystem::is_directory(dir) << '\n';

    pid_t pid = fork();

    if (pid == 0) {
        // Child: change directory, then start the program.
        if (chdir(dir) != 0) {
            perror("chdir");
            _exit(1);
        }

        execl(exe, exe, static_cast<char*>(nullptr));
        perror("execl"); // Reached only if execl fails.
        _exit(1);
    }
}