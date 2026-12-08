#pragma once
#include "neural_network.h"
#include <string>
#include <vector>

struct ExtractedRequirements {
    std::string raw_prompt;
    std::string target_language;
    std::string detected_intent;
    double confidence = 0.0;

    bool wants_gui = false;
    bool wants_file_persistence = false;
    bool wants_history = false;
    bool wants_multi_file = false;
    bool has_add = true;
    bool has_sub = true;
    bool has_mul = true;
    bool has_div = true;
    bool has_power_sqrt = false;
    int password_length = 16;

    std::vector<std::string> warnings;
    std::vector<std::string> architecture_plan;
};

class AIEngine {
public:
    AIEngine();
    ExtractedRequirements analyzePrompt(const std::string& prompt, const std::string& language) const;
    const LocalNeuralNetwork& getNeuralNet() const { return nn_; }

private:
    LocalNeuralNetwork nn_;
    static std::string toLowerASCII(const std::string& s);
    static bool containsAny(const std::string& text, const std::vector<std::string>& keywords);
};
