#include "neural_network.h"
#include <cmath>
#include <random>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cctype>

LocalNeuralNetwork::LocalNeuralNetwork() {
    classes_ = {
        "CALCULATOR",
        "TODO_MANAGER",
        "GAME_2D_ARCADE",
        "PASSWORD_GEN",
        "FILE_ORGANIZER",
        "WEB_SERVER_API",
        "CHAT_BOT_CLI",
        "DATA_ANALYZER"
    };
    output_size_ = static_cast<int>(classes_.size());
}

std::vector<std::string> LocalNeuralNetwork::tokenize(const std::string& text) const {
    std::vector<std::string> tokens;
    std::string current;
    for (unsigned char c : text) {
        if (std::isalnum(c) || c >= 0x80) {
            if (c < 0x80) {
                current.push_back(static_cast<char>(std::tolower(c)));
            } else {
                current.push_back(static_cast<char>(c));
            }
        } else {
            if (!current.empty()) {
                tokens.push_back(current);
                if (current.size() >= 6) {
                    tokens.push_back("stem:" + current.substr(0, 6));
                }
                current.clear();
            }
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
        if (current.size() >= 6) {
            tokens.push_back("stem:" + current.substr(0, 6));
        }
    }
    return tokens;
}

void LocalNeuralNetwork::initWeights() {
    std::mt19937 rng(42);
    double std1 = std::sqrt(2.0 / std::max(1, input_size_));
    double std2 = std::sqrt(2.0 / std::max(1, hidden_size_));
    std::normal_distribution<double> dist1(0.0, std1);
    std::normal_distribution<double> dist2(0.0, std2);

    W1_.assign(hidden_size_, std::vector<double>(input_size_, 0.0));
    b1_.assign(hidden_size_, 0.0);
    for (int i = 0; i < hidden_size_; ++i) {
        for (int j = 0; j < input_size_; ++j) {
            W1_[i][j] = dist1(rng);
        }
    }

    W2_.assign(output_size_, std::vector<double>(hidden_size_, 0.0));
    b2_.assign(output_size_, 0.0);
    for (int i = 0; i < output_size_; ++i) {
        for (int j = 0; j < hidden_size_; ++j) {
            W2_[i][j] = dist2(rng);
        }
    }
}

std::vector<double> LocalNeuralNetwork::extractFeatures(const std::string& text) const {
    std::vector<double> x(input_size_, 0.0);
    auto tokens = tokenize(text);
    double norm = 0.0;
    for (const auto& t : tokens) {
        auto it = word_to_idx_.find(t);
        if (it != word_to_idx_.end()) {
            x[it->second] += 1.0;
        }
    }
    for (double v : x) norm += v * v;
    norm = std::sqrt(norm);
    if (norm > 1e-9) {
        for (double& v : x) v /= norm;
    }
    return x;
}

void LocalNeuralNetwork::trainDefaultCorpus(int epochs, double learning_rate) {
    struct Sample { std::string text; int label; };
    std::vector<Sample> dataset = {
        {"Створи калькулятор із красивим інтерфейсом кнопками додавання віднімання множення та ділення", 0},
        {"калькулятор для обчислення чисел плюс мінус помножити поділити", 0},
        {"зроби програму калькулятор з кнопками та історією обчислень", 0},
        {"create calculator app with add subtract multiply divide buttons gui", 0},
        {"math calculator arithmetic expression solver", 0},
        {"обчислити суму різницю добуток частку калькулятор", 0},

        {"список справ нотатки завдання додати видалити зберегти у файл", 1},
        {"менеджер задач планер на день відмітити виконані завдання", 1},
        {"todo list task manager add remove complete save tasks", 1},
        {"програма для запису справ та нагадувань зі збереженням", 1},
        {"notes organizer checklist daily tasks", 1},

        {"створи гру змійка аркада рахунок гравець рух клавішами", 2},
        {"2d гра з фізикою стрибки перешкоди вороги очки", 2},
        {"гра вгадай число або тетріс або арканоід з рахунком", 2},
        {"create 2d arcade game snake player score movement collision", 2},
        {"simple game loop with player health enemies and level", 2},

        {"генератор надійних паролів з цифрами символами великими літерами", 3},
        {"створи програму яка генерує складні паролі заданої довжини", 3},
        {"secure password generator random characters symbols length", 3},
        {"згенерувати пароль безпека шифрування ключ", 3},

        {"сортування файлів у папці за розширенням фото документи відео", 4},
        {"програма для автоматичного розкладання файлів по папках", 4},
        {"file organizer sort directory by extension backup cleaner", 4},
        {"пошук та перейменування файлів у директорії", 4},

        {"веб сервер http запити rest api json відповідь порт", 5},
        {"створи локальний сервер для сайту обробка get post запитів", 5},
        {"http web server routing json api endpoint listener", 5},
        {"серверна програма для прийому повідомлень по мережі", 5},

        {"розумний чат бот помічник який відповідає на питання користувача", 6},
        {"консольний асистент діалог команди розмова з ботом", 6},
        {"interactive chatbot assistant responder dialogue engine", 6},
        {"бот для спілкування та відповідей на запитання", 6},

        {"аналіз таблиці csv статистика середнє значення мінімум максимум звіт", 7},
        {"програма для обробки чисел графік статистика даних", 7},
        {"data analyzer csv parser statistics average min max report", 7},
        {"підрахунок статистики та аналіз великого списку чисел", 7}
    };

    vocab_.clear();
    word_to_idx_.clear();
    for (const auto& s : dataset) {
        for (const auto& tok : tokenize(s.text)) {
            if (word_to_idx_.find(tok) == word_to_idx_.end()) {
                word_to_idx_[tok] = static_cast<int>(vocab_.size());
                vocab_.push_back(tok);
            }
        }
    }
    input_size_ = static_cast<int>(vocab_.size());
    initWeights();

    for (int ep = 0; ep < epochs; ++ep) {
        for (const auto& s : dataset) {
            std::vector<double> x = extractFeatures(s.text);

            std::vector<double> z1(hidden_size_, 0.0);
            std::vector<double> a1(hidden_size_, 0.0);
            for (int i = 0; i < hidden_size_; ++i) {
                double sum = b1_[i];
                for (int j = 0; j < input_size_; ++j) {
                    sum += W1_[i][j] * x[j];
                }
                z1[i] = sum;
                a1[i] = (sum > 0.0) ? sum : 0.0;
            }

            std::vector<double> z2(output_size_, 0.0);
            double max_z = -1e9;
            for (int i = 0; i < output_size_; ++i) {
                double sum = b2_[i];
                for (int j = 0; j < hidden_size_; ++j) {
                    sum += W2_[i][j] * a1[j];
                }
                z2[i] = sum;
                if (sum > max_z) max_z = sum;
            }

            std::vector<double> probs(output_size_, 0.0);
            double exp_sum = 0.0;
            for (int i = 0; i < output_size_; ++i) {
                probs[i] = std::exp(z2[i] - max_z);
                exp_sum += probs[i];
            }
            for (int i = 0; i < output_size_; ++i) {
                probs[i] /= exp_sum;
            }

            std::vector<double> dz2 = probs;
            dz2[s.label] -= 1.0;

            std::vector<double> da1(hidden_size_, 0.0);
            for (int i = 0; i < output_size_; ++i) {
                for (int j = 0; j < hidden_size_; ++j) {
                    da1[j] += W2_[i][j] * dz2[i];
                    W2_[i][j] -= learning_rate * dz2[i] * a1[j];
                }
                b2_[i] -= learning_rate * dz2[i];
            }

            for (int j = 0; j < hidden_size_; ++j) {
                double dz1 = (z1[j] > 0.0) ? da1[j] : 0.0;
                for (int k = 0; k < input_size_; ++k) {
                    if (x[k] != 0.0) {
                        W1_[j][k] -= learning_rate * dz1 * x[k];
                    }
                }
                b1_[j] -= learning_rate * dz1;
            }
        }
    }
}

std::vector<IntentPrediction> LocalNeuralNetwork::predict(const std::string& text) const {
    std::vector<IntentPrediction> results;
    if (input_size_ == 0) return results;

    std::vector<double> x = extractFeatures(text);
    std::vector<double> a1(hidden_size_, 0.0);
    for (int i = 0; i < hidden_size_; ++i) {
        double sum = b1_[i];
        for (int j = 0; j < input_size_; ++j) {
            sum += W1_[i][j] * x[j];
        }
        a1[i] = (sum > 0.0) ? sum : 0.0;
    }

    std::vector<double> z2(output_size_, 0.0);
    double max_z = -1e9;
    for (int i = 0; i < output_size_; ++i) {
        double sum = b2_[i];
        for (int j = 0; j < hidden_size_; ++j) {
            sum += W2_[i][j] * a1[j];
        }
        z2[i] = sum;
        if (sum > max_z) max_z = sum;
    }

    double exp_sum = 0.0;
    std::vector<double> probs(output_size_, 0.0);
    for (int i = 0; i < output_size_; ++i) {
        probs[i] = std::exp(z2[i] - max_z);
        exp_sum += probs[i];
    }
    for (int i = 0; i < output_size_; ++i) {
        probs[i] /= exp_sum;
        results.push_back({classes_[i], probs[i]});
    }

    std::sort(results.begin(), results.end(), [](const IntentPrediction& a, const IntentPrediction& b) {
        return a.confidence > b.confidence;
    });
    return results;
}

bool LocalNeuralNetwork::saveModel(const std::string& filepath) const {
    std::ofstream out(filepath);
    if (!out.is_open()) return false;
    out << input_size_ << " " << hidden_size_ << " " << output_size_ << "\n";
    for (const auto& w : vocab_) out << w << "\n";
    for (int i = 0; i < hidden_size_; ++i) {
        out << b1_[i];
        for (int j = 0; j < input_size_; ++j) out << " " << W1_[i][j];
        out << "\n";
    }
    for (int i = 0; i < output_size_; ++i) {
        out << b2_[i];
        for (int j = 0; j < hidden_size_; ++j) out << " " << W2_[i][j];
        out << "\n";
    }
    return true;
}

bool LocalNeuralNetwork::loadModel(const std::string& filepath) {
    std::ifstream in(filepath);
    if (!in.is_open()) return false;
    int in_s, hid_s, out_s;
    if (!(in >> in_s >> hid_s >> out_s)) return false;
    std::string dummy;
    std::getline(in, dummy);
    vocab_.resize(in_s);
    word_to_idx_.clear();
    for (int i = 0; i < in_s; ++i) {
        std::getline(in, vocab_[i]);
        word_to_idx_[vocab_[i]] = i;
    }
    input_size_ = in_s;
    hidden_size_ = hid_s;
    output_size_ = out_s;
    W1_.assign(hidden_size_, std::vector<double>(input_size_));
    b1_.resize(hidden_size_);
    for (int i = 0; i < hidden_size_; ++i) {
        in >> b1_[i];
        for (int j = 0; j < input_size_; ++j) in >> W1_[i][j];
    }
    W2_.assign(output_size_, std::vector<double>(hidden_size_));
    b2_.resize(output_size_);
    for (int i = 0; i < output_size_; ++i) {
        in >> b2_[i];
        for (int j = 0; j < hidden_size_; ++j) in >> W2_[i][j];
    }
    return true;
}
