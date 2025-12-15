#include <iostream>
#include <vector>
#include <ctime>
#include <fstream>

#include "Launcher/PulseLauncher.h"
#include "json.hpp"

#include <string>
#include <windows.h>
#include <filesystem>
namespace fs = std::filesystem;

int main(int argc, char** argv)
{
    PulseLauncher launcher;
    if (argc > 1)
    {

        std::string projectPath = argv[1];

        std::ifstream file(projectPath);
        nlohmann::json js;
        file >> js;

        std::string engineExe = js["enginePath"];
        std::string distPath = js["distPath"];
        std::string projectDir = js["projectDir"];

        //copy js["enginePath"]/dist to js["projectDir"]/dist
        fs::path sourceDir = fs::path(distPath) / "dist";
        fs::path targetDir = fs::path(projectDir) / "dist";

        launcher.logMessages.push_back(std::string("Copying assets from " + sourceDir.string() + " to " + targetDir.string() + "\n"));

        try
        {
            if (fs::exists(targetDir))
                fs::remove_all(targetDir); // nettoyer le dist existant
        
            fs::create_directories(targetDir);
        
            for (auto &entry : fs::recursive_directory_iterator(sourceDir))
            {
                const auto &path = entry.path();
                auto relativePath = fs::relative(path, sourceDir);
                fs::copy(path, targetDir / relativePath,
                         fs::copy_options::recursive | fs::copy_options::overwrite_existing);
            }
        
            std::cout << "Copy complete.\n";
        }
        catch (const fs::filesystem_error &e)
        {
            std::cerr << "Filesystem error: " << e.what() << "\n";
        }

        launcher.StartLaunchCountdown(
            js["enginePath"],
            js["projectDir"]
        );

    }


    // Main loop
    while (!glfwWindowShouldClose(launcher.GetWindow()))
    {
        launcher.UpdateLauncher();
        launcher.RenderLauncher();
    }

    return 0;
}


