#pragma once
#include "ai_engine.h"
#include <string>
#include <vector>

struct GeneratedFile {
    std::string filename;
    std::string content;
};

struct GenerationResult {
    std::string primary_filename;
    std::string primary_code;
    std::vector<GeneratedFile> files;
    std::string ai_analysis_report;
};

class CodeGenerator {
public:
    static std::vector<std::string> getSupportedLanguages();
    static std::string getFileExtension(const std::string& language);
    static std::string getDefaultFilename(const std::string& language);
    GenerationResult generate(const ExtractedRequirements& req) const;

private:
    std::string generateCpp(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generatePython(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateJava(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateRust(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateKotlin(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateJavaScript(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateCSharp(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateGo(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateTypeScript(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateLua(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
    std::string generateExtendedLanguage(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const;
};
