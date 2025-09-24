#include "vendor/imgui/imgui.h"
#include "vendor/imgui/backends/imgui_impl_glfw.h"
#include "vendor/imgui/backends/imgui_impl_opengl3.h"
#include "vendor/glad/glad/glad/glad.h"
#include "vendor/glfw/include/GLFW/glfw3.h"
#include <vector>
#include <algorithm>
#include <random>
#include <thread>
#include <atomic>
#include <mutex>

static void BirthdayRandom(int n, std::vector<int>& birthdays, std::mt19937& gen) {
    std::uniform_int_distribution<> dis(1, 365);
    birthdays.clear();
    for (int i = 0; i < n; ++i) {
        birthdays.push_back(dis(gen));
    }
    std::sort(birthdays.begin(), birthdays.end());
}

double RunBirthdaySimulation(int n, int trials, std::atomic<float>* progress = nullptr) {
    int count = 0;
    std::vector<int> birthdays;
    std::random_device rd;
    std::mt19937 gen(rd());

    for (int i = 0; i < trials; ++i) {
        BirthdayRandom(n, birthdays, gen);
        bool hasDup = std::adjacent_find(birthdays.begin(), birthdays.end()) != birthdays.end();
        if (hasDup) count++;

        if (progress) {
            progress->store(static_cast<float>(i + 1) / trials);
        }
    }
    return count / static_cast<double>(trials);
}

int main() {
    // Initialize GLFW
    if (!glfwInit()) return -1;

    // 设置OpenGL版本
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Birthday Paradox Simulation", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // 初始化GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glfwSwapInterval(1); // vsync

    // Setup Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    int people = 50;
    int trials = 1000;
    std::atomic<bool> running(false);
    double finalProb = 0.0;
    std::atomic<float> progress(0.0f);
    std::thread simThread;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Birthday Paradox Simulation");

        ImGui::InputInt("Number of People", &people);
        ImGui::InputInt("Number of Trials", &trials);

        people = std::max(2, std::min(365, people));
        trials = std::max(1, trials);

        if (ImGui::Button("Start Simulation") && !running.load()) {
            running.store(true);
            progress.store(0.0f);

            // 确保之前的线程已经结束
            if (simThread.joinable()) {
                simThread.join();
            }

            simThread = std::thread([&]() {
                finalProb = RunBirthdaySimulation(people, trials, &progress);
                running.store(false);
                });
        }

        float currentProgress = progress.load();
        if (running.load()) {
            ImGui::ProgressBar(currentProgress, ImVec2(0.0f, 0.0f));
            ImGui::Text("Progress: %.1f%%", currentProgress * 100.0f);
        }
        else if (currentProgress >= 1.0f) {
            ImGui::Text("Final Probability: %.5f", finalProb);

            // 添加理论值比较
            double theoretical = 1.0;
            for (int i = 0; i < people; ++i) {
                theoretical *= (365.0 - i) / 365.0;
            }
            theoretical = 1.0 - theoretical;
            ImGui::Text("Theoretical Probability: %.5f", theoretical);
            ImGui::Text("Difference: %.5f", std::abs(finalProb - theoretical));
        }

        ImGui::End();

        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // 确保线程完成后再清理
    if (simThread.joinable()) {
        simThread.join();
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}