
#include <jni.h>
#include "imgui.h"

static bool initialized = false;

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_example_apollon_MainActivity_nativeInit(
    JNIEnv*, jobject) {

    if (!initialized) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::StyleColorsDark();

        ImGuiStyle& style = ImGui::GetStyle();

        style.WindowRounding = 8.0f;
        style.FrameRounding = 5.0f;

        style.Colors[ImGuiCol_WindowBg] =
            ImVec4(0.055f, 0.055f, 0.085f, 0.97f);

        style.Colors[ImGuiCol_Button] =
            ImVec4(0.35f, 0.12f, 0.65f, 1.0f);

        initialized = true;
    }

    return JNI_TRUE;
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_apollon_MainActivity_nativeBuildFrame(
    JNIEnv*, jobject, jfloat width, jfloat height,
    jfloat deltaTime) {

    if (!initialized) return;

    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(width, height);
    io.DeltaTime = deltaTime > 0 ? deltaTime : 1.0f / 60.0f;

    ImGui::NewFrame();

    ImGui::Begin("APOLLON CLIENT");

    ImGui::Text("MCPE 1.14.60.5");
    ImGui::Separator();

    if (ImGui::BeginTabBar("Tabs")) {

        if (ImGui::BeginTabItem("Player")) {
            static bool enabled = false;
            ImGui::Checkbox("Example setting", &enabled);
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Visual")) {
            ImGui::Text("Visual configuration");
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Combat")) {
            ImGui::Text("Combat UI settings");
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("World")) {
            ImGui::Text("World UI settings");
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Misc")) {
            ImGui::Text("Miscellaneous settings");
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Settings")) {
            ImGui::Text("ARMv7 / 32-bit");
            ImGui::Text("Apollon theme");
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::End();
    ImGui::Render();
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_apollon_MainActivity_nativeShutdown(
    JNIEnv*, jobject) {

    if (initialized) {
        ImGui::DestroyContext();
        initialized = false;
    }
}
