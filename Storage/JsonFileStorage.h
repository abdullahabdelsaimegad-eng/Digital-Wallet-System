
#pragma once

#include <string>
#include <fstream>
#include <filesystem>
#include <system_error>
#include <utility>

#include <nlohmann/json.hpp>

class JsonFileStorage {
public:

    // Check whether a regular file exists.
    bool fileExists(const std::string& path) const {
        std::error_code error;

        bool exists = std::filesystem::is_regular_file(
            std::filesystem::path(path),
            error
        );

        return exists && !error;
    }

    // Read JSON from a file.
    bool readJson(
        const std::string& path,
        nlohmann::json& output
    ) const {
        std::ifstream input(path, std::ios::binary);

        if (!input.is_open()) {
            return false;
        }

        try {
            nlohmann::json parsed;

            input >> parsed;

            if (input.bad()) {
                return false;
            }

            output = std::move(parsed);

            return true;
        }
        catch (const nlohmann::json::exception&) {
            return false;
        }
        catch (...) {
            return false;
        }
    }

    // Write JSON safely using a temporary file and backup.
    bool writeJson(
        const std::string& path,
        const nlohmann::json& data
    ) const {
        namespace fs = std::filesystem;

        const fs::path destination(path);
        const fs::path temporary(path + ".tmp");
        const fs::path backup(path + ".bak");

        std::error_code error;

        try {
            // Create parent directory if necessary.
            if (destination.has_parent_path()) {
                fs::create_directories(
                    destination.parent_path(),
                    error
                );

                if (error) {
                    return false;
                }
            }

            // Write to a temporary file first.
            {
                std::ofstream output(
                    temporary,
                    std::ios::binary | std::ios::trunc
                );

                if (!output.is_open()) {
                    return false;
                }

                output << data.dump(4) << '\n';
                output.flush();

                if (!output.good()) {
                    output.close();

                    std::error_code cleanupError;
                    fs::remove(temporary, cleanupError);

                    return false;
                }
            }

            // Check whether the destination already exists.
            error.clear();

            bool originalExists = fs::exists(
                destination,
                error
            );

            if (error) {
                std::error_code cleanupError;
                fs::remove(temporary, cleanupError);

                return false;
            }

            // Remove an old backup.
            error.clear();
            fs::remove(backup, error);

            if (error) {
                std::error_code cleanupError;
                fs::remove(temporary, cleanupError);

                return false;
            }

            // Preserve the original before replacing it.
            if (originalExists) {
                error.clear();

                fs::rename(
                    destination,
                    backup,
                    error
                );

                if (error) {
                    std::error_code cleanupError;
                    fs::remove(temporary, cleanupError);

                    return false;
                }
            }

            // Move the temporary file into its final location.
            error.clear();

            fs::rename(
                temporary,
                destination,
                error
            );

            if (error) {
                // Restore the previous file if replacement fails.
                if (originalExists) {
                    std::error_code restoreError;

                    fs::rename(
                        backup,
                        destination,
                        restoreError
                    );
                }

                std::error_code cleanupError;
                fs::remove(temporary, cleanupError);

                return false;
            }

            // Delete backup after successful replacement.
            if (originalExists) {
                std::error_code cleanupError;
                fs::remove(backup, cleanupError);
            }

            return true;
        }
        catch (...) {
            std::error_code cleanupError;
            fs::remove(temporary, cleanupError);

            return false;
        }
    }
};
