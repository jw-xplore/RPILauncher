#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "window.h"
#include <string>
#include <vector>

#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_glfw.h"
#include "../imgui/imgui_impl_opengl3.h"

struct ExecutableTarget
{
	std::string workingDir = "";
	std::string executablePath = "";
	std::string executableName = "";
};

class Engine
{
public:
	const std::string path = "games";
	std::vector<ExecutableTarget> executables;

	void init();
	void update();

	void setupFolder();
	void showFolder();
	void run(ExecutableTarget target);
};