#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include <string>
#include <chrono>
#include <thread>
#include <mutex>
#include <queue>
#include <windows.h>
#include <iostream>
#include <deque>

class PulseLauncher
{
public:
    PulseLauncher();
    ~PulseLauncher();

    void UpdateLauncher();
    void RenderLauncher();
    void LoadingWindow(int w, int h);
    void CleanupLauncher();
    GLFWwindow* GetWindow() const;

    void StartLaunchCountdown(const std::string& engineExe, const std::string& projectDir);

    std::deque<std::string> logMessages;      // store all engine messages
private:
    GLFWwindow* window = nullptr;
    int win_x = 0, win_y = 0;

    bool launching = false;
    float progressValue = 0.0f;
    std::string statusText = "Starting...";
    
    HANDLE hReadPipe = nullptr;
    HANDLE hWritePipe = nullptr;
    PROCESS_INFORMATION pi{};
    std::mutex mtx;
    std::queue<std::string> messages;
    bool autoScroll = true;                   // scroll to bottom automatically

    void LaunchEngine(const std::string& engineExe, const std::string& projectDir);
    void PollEngineMessages();
};
