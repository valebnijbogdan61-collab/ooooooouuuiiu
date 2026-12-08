#pragma once
#include <vector>
#include <string>
#include <unordered_map>

struct IntentPrediction {
    std::string intent_name;
    double confidence;
};

class LocalNeuralNetwork {
public:
    LocalNeuralNetwork();

    void trainDefaultCorpus(int epochs = 180, double learning_rate = 0.08);
    bool saveModel(const std::string& filepath) const;
    bool loadModel(const std::string& filepath);

    std::vector<IntentPrediction> predict(const std::string& text) const;
    std::vector<double> extractFeatures(const std::string& text) const;

    const std::vector<std::string>& getClasses() const { return classes_; }
    size_t getVocabularySize() const { return vocab_.size(); }

private:
    std::vector<std::string> vocab_;
    std::unordered_map<std::string, int> word_to_idx_;
    std::vector<std::string> classes_;

    int input_size_ = 0;
    int hidden_size_ = 32;
    int output_size_ = 0;

    std::vector<std::vector<double>> W1_;
    std::vector<double> b1_;
    std::vector<std::vector<double>> W2_;
    std::vector<double> b2_;

    void initWeights();
    std::vector<std::string> tokenize(const std::string& text) const;
};
