#include "ai_engine.h"
#include <algorithm>
#include <cctype>

AIEngine::AIEngine() {
    if (!nn_.loadModel("models/intent_mlp.model")) {
        nn_.trainDefaultCorpus(200, 0.08);
    }
}

std::string AIEngine::toLowerASCII(const std::string& s) {
    std::string out = s;
    for (char& c : out) {
        if (static_cast<unsigned char>(c) < 0x80) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return out;
}

bool AIEngine::containsAny(const std::string& text, const std::vector<std::string>& keywords) {
    for (const auto& kw : keywords) {
        if (text.find(kw) != std::string::npos) return true;
    }
    return false;
}

ExtractedRequirements AIEngine::analyzePrompt(const std::string& prompt, const std::string& language) const {
    ExtractedRequirements req;
    req.raw_prompt = prompt;
    req.target_language = language;

    std::string lower = toLowerASCII(prompt);

    auto preds = nn_.predict(prompt);
    if (!preds.empty()) {
        req.detected_intent = preds[0].intent_name;
        req.confidence = preds[0].confidence;
    } else {
        req.detected_intent = "CALCULATOR";
        req.confidence = 0.5;
    }

    if (prompt.size() < 12) {
        req.warnings.push_back("WARNING: Prompt is very short/incomplete. Defaulting missing functional specs to standard architecture.");
    }

    req.wants_gui = containsAny(lower, {
        "інтерфейс", "кнопк", "вікн", "графіч", "красивим", "дизайн", "gui", "window", "button", "ui", "visual"
    });
    bool wants_console = containsAny(lower, {
        "консол", "термінал", "cli", "console", "terminal"
    });

    if (req.wants_gui && wants_console) {
        req.warnings.push_back("CONTRADICTION DETECTED: Both GUI and Console requested. Prioritizing GUI with console fallback.");
    }

    req.wants_file_persistence = containsAny(lower, {
        "файл", "зберег", "запис", "баз", "save", "file", "json", "txt", "storage"
    });
    req.wants_history = containsAny(lower, {
        "історі", "журнал", "лог", "history", "log"
    });
    req.wants_multi_file = containsAny(lower, {
        "багато файлів", "модул", "проєкт", "проект", "архітектур", "класи", "multi", "project", "modules"
    }) || prompt.size() > 95;

    if (req.detected_intent == "CALCULATOR") {
        bool explicit_ops = containsAny(lower, {
            "додаван", "відніман", "множен", "ділен", "плюс", "мінус", "add", "sub", "mul", "div", "+", "-", "*", "/"
        });
        if (explicit_ops) {
            req.has_add = containsAny(lower, {"додаван", "плюс", "add", "+"});
            req.has_sub = containsAny(lower, {"відніман", "мінус", "sub", "-"});
            req.has_mul = containsAny(lower, {"множен", "помнож", "mul", "*"});
            req.has_div = containsAny(lower, {"ділен", "поділ", "div", "/"});
        }
        req.has_power_sqrt = containsAny(lower, {"степін", "корін", "квадрат", "pow", "sqrt", "інженер"});
        if (!req.has_div && containsAny(lower, {"ділення на нуль", "zero"})) {
            req.warnings.push_back("CONTRADICTION DETECTED: Zero-division check mentioned while division operation was omitted. Enabling division safely.");
            req.has_div = true;
        }
    }

    req.architecture_plan.push_back("1. Core Domain Module: " + req.detected_intent + " (" + language + ")");
    req.architecture_plan.push_back(req.wants_gui
        ? "2. Presentation Layer: Native/Standard GUI Window & Event Loop"
        : "2. Presentation Layer: Interactive Command-Line Interface");
    if (req.wants_history || req.wants_file_persistence) {
        req.architecture_plan.push_back("3. Persistence & Logging Subsystem");
    }
    if (req.wants_multi_file) {
        req.architecture_plan.push_back("4. Multi-file Modular Separation (Engine + UI + Entry Point)");
    }

    return req;
}
