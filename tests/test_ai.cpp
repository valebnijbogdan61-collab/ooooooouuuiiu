#include "../src/ai_engine.h"
#include "../src/code_generator.h"
#include <cassert>
#include <iostream>

int main() {
    AIEngine engine;
    CodeGenerator gen;

    assert(engine.getNeuralNet().saveModel("models/intent_mlp.model"));

    auto langs = CodeGenerator::getSupportedLanguages();
    assert(langs.size() == 50);

    for (const auto& lang : langs) {
        auto r = engine.analyzePrompt("Створи калькулятор із красивим інтерфейсом, кнопками додавання, віднімання, множення та ділення", lang);
        auto out = gen.generate(r);
        assert(!out.primary_code.empty());
        assert(!out.primary_filename.empty());
    }

    std::cout << "ALL 50 LANGUAGES & NEURAL AI TESTS PASSED! (" << langs.size() << " languages)\n";
    return 0;
}
