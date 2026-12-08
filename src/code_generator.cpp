#include "code_generator.h"
#include <sstream>
#include <iomanip>
#include <unordered_map>

std::vector<std::string> CodeGenerator::getSupportedLanguages() {
    return {
        // Original 10 languages
        "C++",
        "Python",
        "Java",
        "Rust",
        "Kotlin",
        "JavaScript",
        "C#",
        "Go",
        "TypeScript",
        "Lua",
        // +40 additional languages (Total: 50)
        "C",
        "Swift",
        "Dart",
        "PHP",
        "Ruby",
        "Scala",
        "Haskell",
        "Elixir",
        "Erlang",
        "Clojure",
        "F#",
        "Visual Basic .NET",
        "Objective-C",
        "Perl",
        "R",
        "Julia",
        "MATLAB",
        "Groovy",
        "Zig",
        "Nim",
        "Crystal",
        "D",
        "Ada",
        "Fortran",
        "COBOL",
        "Pascal",
        "Delphi",
        "Assembly (x86_64)",
        "Bash",
        "PowerShell",
        "SQL",
        "PL/SQL",
        "GDScript",
        "Solidity",
        "V",
        "Odin",
        "Racket",
        "Scheme",
        "Common Lisp",
        "Prolog"
    };
}

std::string CodeGenerator::getFileExtension(const std::string& language) {
    static const std::unordered_map<std::string, std::string> exts = {
        {"C++", ".cpp"}, {"Python", ".py"}, {"Java", ".java"}, {"Rust", ".rs"},
        {"Kotlin", ".kt"}, {"JavaScript", ".js"}, {"C#", ".cs"}, {"Go", ".go"},
        {"TypeScript", ".ts"}, {"Lua", ".lua"}, {"C", ".c"}, {"Swift", ".swift"},
        {"Dart", ".dart"}, {"PHP", ".php"}, {"Ruby", ".rb"}, {"Scala", ".scala"},
        {"Haskell", ".hs"}, {"Elixir", ".ex"}, {"Erlang", ".erl"}, {"Clojure", ".clj"},
        {"F#", ".fs"}, {"Visual Basic .NET", ".vb"}, {"Objective-C", ".m"}, {"Perl", ".pl"},
        {"R", ".r"}, {"Julia", ".jl"}, {"MATLAB", ".m"}, {"Groovy", ".groovy"},
        {"Zig", ".zig"}, {"Nim", ".nim"}, {"Crystal", ".cr"}, {"D", ".d"},
        {"Ada", ".adb"}, {"Fortran", ".f90"}, {"COBOL", ".cob"}, {"Pascal", ".pas"},
        {"Delphi", ".dpr"}, {"Assembly (x86_64)", ".asm"}, {"Bash", ".sh"}, {"PowerShell", ".ps1"},
        {"SQL", ".sql"}, {"PL/SQL", ".sql"}, {"GDScript", ".gd"}, {"Solidity", ".sol"},
        {"V", ".v"}, {"Odin", ".odin"}, {"Racket", ".rkt"}, {"Scheme", ".scm"},
        {"Common Lisp", ".lisp"}, {"Prolog", ".pl"}
    };
    auto it = exts.find(language);
    return (it != exts.end()) ? it->second : ".txt";
}

std::string CodeGenerator::getDefaultFilename(const std::string& language) {
    if (language == "Java") return "MainApp.java";
    if (language == "Kotlin") return "Main.kt";
    if (language == "C#") return "Program.cs";
    if (language == "Visual Basic .NET") return "Program.vb";
    if (language == "Scala") return "Main.scala";
    if (language == "Erlang") return "main_app.erl";
    if (language == "Ada") return "main_app.adb";
    if (language == "Solidity") return "AIContract.sol";
    if (language == "GDScript") return "main_app.gd";
    return "main" + getFileExtension(language);
}

GenerationResult CodeGenerator::generate(const ExtractedRequirements& req) const {
    GenerationResult res;
    std::ostringstream report;
    report << "=== AI CODE CREATOR: NEURAL & SEMANTIC ANALYSIS ===\r\n";
    report << "Detected Intent : " << req.detected_intent
           << " (Confidence: " << std::fixed << std::setprecision(1) << (req.confidence * 100.0) << "%)\r\n";
    report << "Target Language : " << req.target_language << "\r\n";
    report << "UI Paradigm     : " << (req.wants_gui ? "Graphical User Interface (GUI)" : "Console / CLI") << "\r\n";
    report << "Multi-File Mode : " << (req.wants_multi_file ? "Enabled (Modular Project)" : "Single-File Executable") << "\r\n";

    if (!req.warnings.empty()) {
        report << "\r\n[Diagnostics & Contradictions]\r\n";
        for (const auto& w : req.warnings) {
            report << " - " << w << "\r\n";
        }
    }
    report << "\r\n[Synthesized Architecture]\r\n";
    for (const auto& step : req.architecture_plan) {
        report << " * " << step << "\r\n";
    }
    res.ai_analysis_report = report.str();

    std::vector<GeneratedFile> extra_files;
    res.primary_filename = getDefaultFilename(req.target_language);

    if (req.target_language == "C++") {
        res.primary_code = generateCpp(req, extra_files);
    } else if (req.target_language == "Python") {
        res.primary_filename = "app.py";
        res.primary_code = generatePython(req, extra_files);
    } else if (req.target_language == "Java") {
        res.primary_code = generateJava(req, extra_files);
    } else if (req.target_language == "Rust") {
        res.primary_code = generateRust(req, extra_files);
    } else if (req.target_language == "Kotlin") {
        res.primary_code = generateKotlin(req, extra_files);
    } else if (req.target_language == "JavaScript") {
        res.primary_filename = "index.js";
        res.primary_code = generateJavaScript(req, extra_files);
    } else if (req.target_language == "C#") {
        res.primary_code = generateCSharp(req, extra_files);
    } else if (req.target_language == "Go") {
        res.primary_code = generateGo(req, extra_files);
    } else if (req.target_language == "TypeScript") {
        res.primary_filename = "index.ts";
        res.primary_code = generateTypeScript(req, extra_files);
    } else if (req.target_language == "Lua") {
        res.primary_filename = "script.lua";
        res.primary_code = generateLua(req, extra_files);
    } else {
        res.primary_code = generateExtendedLanguage(req, extra_files);
    }

    res.files.push_back({res.primary_filename, res.primary_code});
    for (const auto& ef : extra_files) {
        res.files.push_back(ef);
    }
    return res;
}

std::string CodeGenerator::generateCpp(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    std::ostringstream ss;
    if (req.detected_intent == "CALCULATOR" && req.wants_gui) {
        ss << "// Generated by AI Code Creator (Pure C++17 Win32 GUI Calculator)\n"
           << "#include <windows.h>\n#include <string>\n#include <cmath>\n\n"
           << "HWND hEditA, hEditB, hResult;\n"
           << "enum { ID_ADD = 101, ID_SUB = 102, ID_MUL = 103, ID_DIV = 104 };\n\n"
           << "LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {\n"
           << "    switch (msg) {\n"
           << "    case WM_CREATE:\n"
           << "        CreateWindowA(\"STATIC\", \"Number 1:\", WS_VISIBLE | WS_CHILD, 20, 20, 80, 22, hwnd, NULL, NULL, NULL);\n"
           << "        hEditA = CreateWindowA(\"EDIT\", \"0\", WS_VISIBLE | WS_CHILD | WS_BORDER, 110, 20, 160, 24, hwnd, NULL, NULL, NULL);\n"
           << "        CreateWindowA(\"STATIC\", \"Number 2:\", WS_VISIBLE | WS_CHILD, 20, 55, 80, 22, hwnd, NULL, NULL, NULL);\n"
           << "        hEditB = CreateWindowA(\"EDIT\", \"0\", WS_VISIBLE | WS_CHILD | WS_BORDER, 110, 55, 160, 24, hwnd, NULL, NULL, NULL);\n";
        if (req.has_add) ss << "        CreateWindowA(\"BUTTON\", \"+\", WS_VISIBLE | WS_CHILD, 20, 95, 55, 35, hwnd, (HMENU)ID_ADD, NULL, NULL);\n";
        if (req.has_sub) ss << "        CreateWindowA(\"BUTTON\", \"-\", WS_VISIBLE | WS_CHILD, 85, 95, 55, 35, hwnd, (HMENU)ID_SUB, NULL, NULL);\n";
        if (req.has_mul) ss << "        CreateWindowA(\"BUTTON\", \"*\", WS_VISIBLE | WS_CHILD, 150, 95, 55, 35, hwnd, (HMENU)ID_MUL, NULL, NULL);\n";
        if (req.has_div) ss << "        CreateWindowA(\"BUTTON\", \"/\", WS_VISIBLE | WS_CHILD, 215, 95, 55, 35, hwnd, (HMENU)ID_DIV, NULL, NULL);\n";
        ss << "        hResult = CreateWindowA(\"STATIC\", \"Result: 0\", WS_VISIBLE | WS_CHILD, 20, 145, 250, 28, hwnd, NULL, NULL, NULL);\n"
           << "        break;\n"
           << "    case WM_COMMAND: {\n"
           << "        char b1[64], b2[64];\n"
           << "        GetWindowTextA(hEditA, b1, 64); GetWindowTextA(hEditB, b2, 64);\n"
           << "        double a = atof(b1), b = atof(b2), r = 0.0;\n"
           << "        int id = LOWORD(wp);\n"
           << "        if (id == ID_ADD) r = a + b;\n"
           << "        else if (id == ID_SUB) r = a - b;\n"
           << "        else if (id == ID_MUL) r = a * b;\n"
           << "        else if (id == ID_DIV) { if (b == 0) { SetWindowTextA(hResult, \"Error: Division by zero\"); return 0; } r = a / b; }\n"
           << "        else break;\n"
           << "        std::string out = \"Result: \" + std::to_string(r);\n"
           << "        SetWindowTextA(hResult, out.c_str());\n"
           << "        break;\n"
           << "    }\n"
           << "    case WM_DESTROY: PostQuitMessage(0); break;\n"
           << "    default: return DefWindowProcA(hwnd, msg, wp, lp);\n"
           << "    }\n    return 0;\n}\n\n"
           << "int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {\n"
           << "    WNDCLASSA wc = {0}; wc.lpfnWndProc = WndProc; wc.hInstance = hInst;\n"
           << "    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); wc.lpszClassName = \"CalcWnd\";\n"
           << "    RegisterClassA(&wc);\n"
           << "    HWND hwnd = CreateWindowA(\"CalcWnd\", \"AI Calculator\", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 200, 200, 310, 230, NULL, NULL, hInst, NULL);\n"
           << "    MSG msg; while (GetMessageA(&msg, NULL, 0, 0)) { TranslateMessage(&msg); DispatchMessageA(&msg); }\n"
           << "    return 0;\n}\n";
    } else if (req.detected_intent == "TODO_MANAGER") {
        ss << "#include <iostream>\n#include <vector>\n#include <string>\n\n"
           << "int main() {\n"
           << "    std::vector<std::string> tasks;\n"
           << "    int choice = 0;\n"
           << "    while (true) {\n"
           << "        std::cout << \"\\n=== TASK MANAGER ===\\n1. Add Task\\n2. List Tasks\\n3. Remove Task\\n4. Exit\\n> \";\n"
           << "        if (!(std::cin >> choice) || choice == 4) break;\n"
           << "        std::cin.ignore();\n"
           << "        if (choice == 1) {\n"
           << "            std::string t; std::cout << \"Task: \"; std::getline(std::cin, t);\n"
           << "            tasks.push_back(t);\n"
           << "        } else if (choice == 2) {\n"
           << "            for (size_t i = 0; i < tasks.size(); ++i) std::cout << i + 1 << \". \" << tasks[i] << \"\\n\";\n"
           << "        } else if (choice == 3) {\n"
           << "            size_t idx; std::cout << \"Index: \"; std::cin >> idx;\n"
           << "            if (idx > 0 && idx <= tasks.size()) tasks.erase(tasks.begin() + idx - 1);\n"
           << "        }\n"
           << "    }\n    return 0;\n}\n";
    } else {
        ss << "#include <iostream>\n#include <vector>\n\n"
           << "int main() {\n"
           << "    std::cout << \"=== AI Synthesized C++ Application: " << req.detected_intent << " ===\\n\";\n"
           << "    std::vector<double> data = {12.5, 44.0, 7.2, 89.1, 23.4};\n"
           << "    double sum = 0; for (double v : data) sum += v;\n"
           << "    std::cout << \"Processed \" << data.size() << \" items | Mean: \" << (sum / data.size()) << \"\\n\";\n"
           << "    return 0;\n}\n";
    }
    if (req.wants_multi_file) {
        extra_files.push_back({"math_core.h", "#pragma once\nnamespace CoreEngine { double add(double a, double b); double sub(double a, double b); }\n"});
        extra_files.push_back({"math_core.cpp", "#include \"math_core.h\"\nnamespace CoreEngine { double add(double a, double b) { return a + b; } double sub(double a, double b) { return a - b; } }\n"});
    }
    return ss.str();
}

std::string CodeGenerator::generatePython(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    std::ostringstream ss;
    if (req.detected_intent == "CALCULATOR") {
        ss << "# Generated by AI Code Creator (Python Tkinter GUI Calculator)\n"
           << "import tkinter as tk\n\n"
           << "class CalculatorApp:\n"
           << "    def __init__(self, root):\n"
           << "        self.root = root\n"
           << "        self.root.title('AI Calculator')\n"
           << "        self.root.configure(bg='#1e1b4b')\n"
           << "        self.expr = ''\n"
           << "        self.display = tk.Entry(root, font=('Segoe UI', 20, 'bold'), justify='right', bg='#312e81', fg='white', bd=8)\n"
           << "        self.display.grid(row=0, column=0, columnspan=4, sticky='nsew', padx=8, pady=8)\n"
           << "        buttons = [('7',1,0),('8',1,1),('9',1,2),('/',1,3),('4',2,0),('5',2,1),('6',2,2),('*',2,3),('1',3,0),('2',3,1),('3',3,2),('-',3,3),('C',4,0),('0',4,1),('=',4,2),('+',4,3)]\n"
           << "        for (txt, r, c) in buttons:\n"
           << "            bg = '#ec4899' if txt in '+-*/=' else '#4338ca'\n"
           << "            tk.Button(root, text=txt, font=('Segoe UI', 14, 'bold'), bg=bg, fg='white', command=lambda t=txt: self.on_press(t)).grid(row=r, column=c, sticky='nsew', padx=4, pady=4)\n"
           << "        for i in range(5): root.grid_rowconfigure(i, weight=1)\n"
           << "        for j in range(4): root.grid_columnconfigure(j, weight=1)\n\n"
           << "    def on_press(self, key):\n"
           << "        if key == 'C': self.expr = ''\n"
           << "        elif key == '=':\n"
           << "            try: self.expr = str(eval(self.expr, {'__builtins__': None}, {}))\n"
           << "            except Exception: self.expr = 'Error'\n"
           << "        else: self.expr += key\n"
           << "        self.display.delete(0, tk.END)\n"
           << "        self.display.insert(0, self.expr)\n\n"
           << "if __name__ == '__main__':\n"
           << "    root = tk.Tk(); root.geometry('320x420'); CalculatorApp(root); root.mainloop()\n";
    } else {
        ss << "# Generated by AI Code Creator | Intent: " << req.detected_intent << "\n"
           << "def main():\n"
           << "    print('=== AI Synthesized Python App: " << req.detected_intent << " ===')\n"
           << "    items = []\n"
           << "    while True:\n"
           << "        cmd = input('Enter item (or quit): ').strip()\n"
           << "        if cmd.lower() == 'quit': break\n"
           << "        items.append(cmd)\n"
           << "        print(f'Stored ({len(items)}):', items)\n\n"
           << "if __name__ == '__main__': main()\n";
    }
    if (req.wants_multi_file) {
        extra_files.push_back({"config.py", "APP_NAME = 'AI Synthesized App'\nVERSION = '2.0.0'\n"});
    }
    return ss.str();
}

std::string CodeGenerator::generateJava(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    return "// Generated by AI Code Creator (Java Swing)\nimport javax.swing.*;\nimport java.awt.*;\npublic class MainApp {\n    public static void main(String[] args) {\n        SwingUtilities.invokeLater(() -> {\n            JFrame f = new JFrame(\"AI Java - " + req.detected_intent + "\");\n            f.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE); f.setSize(320, 220);\n            f.add(new JLabel(\"AI Synthesized Java Module: " + req.detected_intent + "\", SwingConstants.CENTER));\n            f.setVisible(true);\n        });\n    }\n}\n";
}

std::string CodeGenerator::generateRust(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    return "// Generated by AI Code Creator (Rust)\nfn compute(a: f64, b: f64, op: char) -> Option<f64> {\n    match op { '+' => Some(a+b), '-' => Some(a-b), '*' => Some(a*b), '/' => if b != 0.0 { Some(a/b) } else { None }, _ => None }\n}\nfn main() {\n    println!(\"=== AI Rust Engine: " + req.detected_intent + " ===\");\n    println!(\"24 + 18 = {:?}\", compute(24.0, 18.0, '+'));\n}\n";
}

std::string CodeGenerator::generateKotlin(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    return "// Generated by AI Code Creator (Kotlin)\nfun compute(a: Double, b: Double, op: String): Double = when(op) { \"+\" -> a+b; \"-\" -> a-b; \"*\" -> a*b; \"/\" -> if(b!=0.0) a/b else 0.0; else -> 0.0 }\nfun main() {\n    println(\"=== AI Kotlin App: " + req.detected_intent + " ===\")\n    println(\"Result: ${compute(15.0, 3.0, \"*\")}\")\n}\n";
}

std::string CodeGenerator::generateJavaScript(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    return "// Generated by AI Code Creator (JavaScript)\nfunction calc(a, b, op) {\n  const ops = { '+': a+b, '-': a-b, '*': a*b, '/': b !== 0 ? a/b : 'Err' };\n  return ops[op];\n}\nconsole.log('AI JS (" + req.detected_intent + "):', calc(42, 8, '+'));\n";
}

std::string CodeGenerator::generateCSharp(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    return "// Generated by AI Code Creator (C#)\nusing System;\nclass Program {\n    static void Main() {\n        Console.WriteLine(\"=== AI C# App: " + req.detected_intent + " ===\");\n        Console.WriteLine(\"12 + 8 = \" + (12 + 8));\n    }\n}\n";
}

std::string CodeGenerator::generateGo(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    return "// Generated by AI Code Creator (Go)\npackage main\nimport \"fmt\"\nfunc main() {\n    fmt.Println(\"=== AI Go App: " + req.detected_intent + " ===\")\n    fmt.Println(\"12 + 8 =\", 12+8)\n}\n";
}

std::string CodeGenerator::generateTypeScript(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    return "// Generated by AI Code Creator (TypeScript)\ntype Op = '+' | '-' | '*' | '/';\nconst run = (a: number, b: number, op: Op): number => op === '+' ? a+b : op === '-' ? a-b : op === '*' ? a*b : (b !== 0 ? a/b : 0);\nconsole.log('AI TS (" + req.detected_intent + "):', run(20, 5, '+'));\n";
}

std::string CodeGenerator::generateLua(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    return "-- Generated by AI Code Creator (Lua)\nprint('=== AI Lua App: " + req.detected_intent + " ===')\nlocal function calc(a, b, op) if op=='+' then return a+b elseif op=='-' then return a-b elseif op=='*' then return a*b else return a/b end end\nprint('15 + 27 =', calc(15, 27, '+'))\n";
}

std::string CodeGenerator::generateExtendedLanguage(const ExtractedRequirements& req, std::vector<GeneratedFile>& extra_files) const {
    const std::string& L = req.target_language;
    const std::string& I = req.detected_intent;
    std::ostringstream ss;

    if (L == "C") {
        ss << "/* Generated by AI Code Creator (ISO C17) */\n#include <stdio.h>\nint main(void) {\n    double a = 15.0, b = 5.0;\n    printf(\"=== AI C Engine: " << I << " ===\\n\");\n    printf(\"+ : %.2f | - : %.2f | * : %.2f | / : %.2f\\n\", a+b, a-b, a*b, a/b);\n    return 0;\n}\n";
    } else if (L == "Swift") {
        ss << "// Generated by AI Code Creator (Swift)\nimport Foundation\nfunc calculate(_ a: Double, _ b: Double, op: String) -> Double {\n    switch op { case \"+\": return a+b; case \"-\": return a-b; case \"*\": return a*b; case \"/\": return b != 0 ? a/b : 0; default: return 0 }\n}\nprint(\"=== AI Swift (" << I << ") ===\")\nprint(\"Result:\", calculate(24, 6, op: \"+\"))\n";
    } else if (L == "Dart") {
        ss << "// Generated by AI Code Creator (Dart)\ndouble calc(double a, double b, String op) => op == '+' ? a+b : op == '-' ? a-b : op == '*' ? a*b : (b != 0 ? a/b : 0);\nvoid main() {\n  print('=== AI Dart (" << I << ") ===');\n  print('Result: ${calc(18, 7, '+')}');\n}\n";
    } else if (L == "PHP") {
        ss << "<?php\n// Generated by AI Code Creator (PHP 8)\nfunction calc(float $a, float $b, string $op): float|string {\n    return match($op) { '+' => $a+$b, '-' => $a-$b, '*' => $a*$b, '/' => $b != 0 ? $a/$b : 'Err', default => 0 };\n}\necho \"=== AI PHP (" << I << ") ===\\n\";\necho \"Result: \" . calc(30, 12, '+') . \"\\n\";\n";
    } else if (L == "Ruby") {
        ss << "# Generated by AI Code Creator (Ruby)\ndef calc(a, b, op)\n  case op when '+' then a+b when '-' then a-b when '*' then a*b when '/' then b.zero? ? 'Err' : a.to_f/b end\nend\nputs '=== AI Ruby (" << I << ") ==='\nputs \"Result: #{calc(14, 9, '+')}\"\n";
    } else if (L == "Scala") {
        ss << "// Generated by AI Code Creator (Scala 3)\nobject Main extends App {\n  def calc(a: Double, b: Double, op: String): Double = op match { case \"+\" => a+b; case \"-\" => a-b; case \"*\" => a*b; case \"/\" => if(b!=0) a/b else 0 }\n  println(s\"=== AI Scala (" << I << "): ${calc(25, 5, \"+\")} ===\")\n}\n";
    } else if (L == "Haskell") {
        ss << "-- Generated by AI Code Creator (Haskell)\ncalc :: Double -> Double -> Char -> Double\ncalc a b '+' = a + b\ncalc a b '-' = a - b\ncalc a b '*' = a * b\ncalc a b '/' = if b /= 0 then a / b else 0\ncalc _ _ _   = 0\n\nmain :: IO ()\nmain = putStrLn (\"=== AI Haskell (" << I << "): \" ++ show (calc 16 4 '+'))\n";
    } else if (L == "Elixir") {
        ss << "# Generated by AI Code Creator (Elixir)\ndefmodule AICore do\n  def calc(a, b, :add), do: a + b\n  def calc(a, b, :sub), do: a - b\n  def calc(a, b, :mul), do: a * b\n  def calc(a, b, :div) when b != 0, do: a / b\nend\nIO.puts(\"=== AI Elixir (" << I << "): #{AICore.calc(19, 11, :add)} ===\")\n";
    } else if (L == "Erlang") {
        ss << "%% Generated by AI Code Creator (Erlang)\n-module(main_app).\n-export([start/0, calc/3]).\ncalc(A, B, add) -> A + B;\ncalc(A, B, sub) -> A - B;\ncalc(A, B, mul) -> A * B;\ncalc(A, B, 'div') when B =/= 0 -> A / B.\nstart() -> io:format(\"=== AI Erlang (" << I << "): ~p ===~n\", [calc(21, 9, add)]).\n";
    } else if (L == "Clojure") {
        ss << ";; Generated by AI Code Creator (Clojure)\n(ns ai-core)\n(defn calc [a b op]\n  (case op :+ (+ a b) :- (- a b) :* (* a b) :/ (if (zero? b) 0 (/ a b))))\n(println \"=== AI Clojure (" << I << "):\" (calc 33 7 :+))\n";
    } else if (L == "F#") {
        ss << "// Generated by AI Code Creator (F#)\nlet calc a b op = match op with | '+' -> a+b | '-' -> a-b | '*' -> a*b | '/' -> if b<>0.0 then a/b else 0.0 | _ -> 0.0\nprintfn \"=== AI F# (" << I << "): %f ===\" (calc 12.0 8.0 '+')\n";
    } else if (L == "Visual Basic .NET") {
        ss << "' Generated by AI Code Creator (VB.NET)\nImports System\nModule Program\n    Sub Main()\n        Console.WriteLine(\"=== AI VB.NET (" << I << "): \" & (15 + 25))\n    End Sub\nEnd Module\n";
    } else if (L == "Objective-C") {
        ss << "// Generated by AI Code Creator (Objective-C)\n#import <Foundation/Foundation.h>\nint main(int argc, const char * argv[]) {\n    @autoreleasepool {\n        NSLog(@\"=== AI Objective-C (" << I << "): %d ===\", 18 + 24);\n    }\n    return 0;\n}\n";
    } else if (L == "Perl") {
        ss << "# Generated by AI Code Creator (Perl)\nuse strict; use warnings;\nsub calc { my ($a,$b,$op)=@_; return $op eq '+' ? $a+$b : $op eq '-' ? $a-$b : $op eq '*' ? $a*$b : ($b ? $a/$b : 0); }\nprint \"=== AI Perl (" << I << "): \" . calc(17, 13, '+') . \"\\n\";\n";
    } else if (L == "R") {
        ss << "# Generated by AI Code Creator (R)\ncalc <- function(a, b, op) switch(op, '+'=a+b, '-'=a-b, '*'=a*b, '/'=ifelse(b!=0, a/b, NA))\ncat('=== AI R (" << I << "):', calc(45, 15, '+'), '===\\n')\n";
    } else if (L == "Julia") {
        ss << "# Generated by AI Code Creator (Julia)\ncalc(a, b, op) = op == '+' ? a+b : op == '-' ? a-b : op == '*' ? a*b : a/b\nprintln(\"=== AI Julia (" << I << "): \", calc(28, 14, '+'))\n";
    } else if (L == "MATLAB") {
        ss << "% Generated by AI Code Creator (MATLAB / Octave)\nfunction res = main()\n    a = 20; b = 5;\n    res = a + b;\n    fprintf('=== AI MATLAB (" << I << "): %.2f ===\\n', res);\nend\n";
    } else if (L == "Groovy") {
        ss << "// Generated by AI Code Creator (Apache Groovy)\ndef calc = { a, b, op -> op == '+' ? a+b : op == '-' ? a-b : op == '*' ? a*b : a/b }\nprintln \"=== AI Groovy (" << I << "): ${calc(11, 29, '+')} ===\"\n";
    } else if (L == "Zig") {
        ss << "// Generated by AI Code Creator (Zig)\nconst std = @import(\"std\");\npub fn main() !void {\n    const res: i32 = 19 + 23;\n    std.debug.print(\"=== AI Zig (" << I << "): {d} ===\\n\", .{res});\n}\n";
    } else if (L == "Nim") {
        ss << "# Generated by AI Code Creator (Nim)\nproc calc(a, b: float, op: char): float =\n  case op\n  of '+': a + b\n  of '-': a - b\n  of '*': a * b\n  of '/': (if b != 0: a / b else: 0.0)\n  else: 0.0\necho \"=== AI Nim (" << I << "): \", calc(16, 9, '+')\n";
    } else if (L == "Crystal") {
        ss << "# Generated by AI Code Creator (Crystal)\ndef calc(a : Float64, b : Float64, op : String)\n  case op when \"+\" then a + b when \"-\" then a - b when \"*\" then a * b when \"/\" then b != 0 ? a / b : 0.0 else 0.0 end\nend\nputs \"=== AI Crystal (" << I << "): #{calc(12.0, 8.0, \"+\")} ===\"\n";
    } else if (L == "D") {
        ss << "// Generated by AI Code Creator (D Language)\nimport std.stdio;\nvoid main() {\n    writeln(\"=== AI D (" << I << "): \", 25 + 17);\n}\n";
    } else if (L == "Ada") {
        ss << "-- Generated by AI Code Creator (Ada)\nwith Ada.Text_IO; use Ada.Text_IO;\nprocedure Main_App is\n   Result : Integer := 14 + 28;\nbegin\n   Put_Line(\"=== AI Ada (" << I << "):\" & Integer'Image(Result));\nend Main_App;\n";
    } else if (L == "Fortran") {
        ss << "! Generated by AI Code Creator (Fortran 90)\nprogram ai_app\n  implicit none\n  real :: a = 24.0, b = 6.0\n  print *, '=== AI Fortran (" << I << "):', a + b\nend program ai_app\n";
    } else if (L == "COBOL") {
        ss << "      * Generated by AI Code Creator (COBOL)\n       IDENTIFICATION DIVISION.\n       PROGRAM-ID. AI-CREATOR.\n       DATA DIVISION.\n       WORKING-STORAGE SECTION.\n       01 WS-RES PIC 9(4) VALUE 42.\n       PROCEDURE DIVISION.\n           DISPLAY '=== AI COBOL (" << I << "): ' WS-RES.\n           STOP RUN.\n";
    } else if (L == "Pascal") {
        ss << "{ Generated by AI Code Creator (Free Pascal) }\nprogram AICreator;\nvar a, b: Integer;\nbegin\n  a := 15; b := 27;\n  WriteLn('=== AI Pascal (" << I << "): ', a + b);\nend.\n";
    } else if (L == "Delphi") {
        ss << "// Generated by AI Code Creator (Delphi Object Pascal)\nprogram AICreatorDelphi;\n{$APPTYPE CONSOLE}\nuses System.SysUtils;\nbegin\n  Writeln('=== AI Delphi (" << I << "): ' + IntToStr(30 + 12));\nend.\n";
    } else if (L == "Assembly (x86_64)") {
        ss << "; Generated by AI Code Creator (NASM x86_64)\nsection .text\n    global _start\n_start:\n    mov rax, 15\n    add rax, 27     ; Result = 42 (" << I << ")\n    mov rdi, rax\n    mov rax, 60     ; sys_exit\n    syscall\n";
    } else if (L == "Bash") {
        ss << "#!/usr/bin/env bash\n# Generated by AI Code Creator (Bash)\necho \"=== AI Bash (" << I << ") ===\"\na=18; b=24\necho \"Sum: $((a + b)) | Diff: $((a - b)) | Mul: $((a * b))\"\n";
    } else if (L == "PowerShell") {
        ss << "# Generated by AI Code Creator (PowerShell)\nWrite-Host \"=== AI PowerShell (" << I << ") ===\" -ForegroundColor Cyan\n$a = 18; $b = 24\nWrite-Host \"Result: $($a + $b)\"\n";
    } else if (L == "SQL") {
        ss << "-- Generated by AI Code Creator (ANSI SQL)\nCREATE TABLE ai_records (id INT PRIMARY KEY, title VARCHAR(120), val DECIMAL(10,2));\nINSERT INTO ai_records VALUES (1, '" << I << "', 42.00);\nSELECT title, SUM(val) AS total FROM ai_records GROUP BY title;\n";
    } else if (L == "PL/SQL") {
        ss << "-- Generated by AI Code Creator (Oracle PL/SQL)\nDECLARE\n  v_res NUMBER := 15 + 27;\nBEGIN\n  DBMS_OUTPUT.PUT_LINE('=== AI PL/SQL (" << I << "): ' || v_res);\nEND;\n/\n";
    } else if (L == "GDScript") {
        ss << "# Generated by AI Code Creator (GDScript)\nextends Node\n\nfunc _ready() -> void:\n\tprint('=== AI GDScript (" << I << "): ', calc(16, 4, '+'))\n\nfunc calc(a: float, b: float, op: String) -> float:\n\tmatch op:\n\t\t'+': return a + b\n\t\t'-': return a - b\n\t\t'*': return a * b\n\t\t'/': return a / b if b != 0.0 else 0.0\n\treturn 0.0\n";
    } else if (L == "Solidity") {
        ss << "// SPDX-License-Identifier: MIT\npragma solidity ^0.8.20;\ncontract AIContract {\n    string public intent = \"" << I << "\";\n    function add(uint256 a, uint256 b) external pure returns (uint256) { return a + b; }\n    function sub(uint256 a, uint256 b) external pure returns (uint256) { return a - b; }\n}\n";
    } else if (L == "V") {
        ss << "// Generated by AI Code Creator (V Language)\nfn calc(a f64, b f64, op string) f64 {\n    return match op { '+' { a + b } '-' { a - b } '*' { a * b } '/' { if b != 0 { a / b } else { 0 } } else { 0 } }\n}\nfn main() {\n    println('=== AI V (" << I << "): ${calc(20, 22, '+')} ===')\n}\n";
    } else if (L == "Odin") {
        ss << "// Generated by AI Code Creator (Odin)\npackage main\nimport \"core:fmt\"\nmain :: proc() {\n    fmt.println(\"=== AI Odin (" << I << "):\", 19 + 23)\n}\n";
    } else if (L == "Racket") {
        ss << "#lang racket\n;; Generated by AI Code Creator (Racket)\n(define (calc a b op)\n  (match op ['+ (+ a b)] ['- (- a b)] ['* (* a b)] ['/ (if (zero? b) 0 (/ a b))]))\n(printf \"=== AI Racket (" << I << "): ~a ===~n\" (calc 20 22 '+))\n";
    } else if (L == "Scheme") {
        ss << ";; Generated by AI Code Creator (Scheme)\n(define (calc a b op)\n  (cond ((eq? op '+) (+ a b)) ((eq? op '-) (- a b)) ((eq? op '*) (* a b)) ((eq? op '/) (/ a b))))\n(display \"=== AI Scheme (" << I << "): \") (display (calc 15 27 '+)) (newline)\n";
    } else if (L == "Common Lisp") {
        ss << ";; Generated by AI Code Creator (Common Lisp)\n(defun calc (a b op)\n  (case op (+ (+ a b)) (- (- a b)) (* (* a b)) (/ (if (zerop b) 0 (/ a b)))))\n(format t \"=== AI Common Lisp (" << I << "): ~a ===~%\" (calc 18 24 '+))\n";
    } else {
        ss << "% Generated by AI Code Creator (Prolog)\ncalc(A, B, add, R) :- R is A + B.\ncalc(A, B, sub, R) :- R is A - B.\ncalc(A, B, mul, R) :- R is A * B.\ncalc(A, B, div, R) :- B =\\= 0, R is A / B.\n:- initialization(main).\nmain :- calc(20, 22, add, R), format('=== AI Prolog (" << I << "): ~w ===~n', [R]), halt.\n";
    }

    if (req.wants_multi_file) {
        extra_files.push_back({"AI_MANIFEST.txt", "Language: " + L + "\nIntent: " + I + "\nGenerated by AI Code Creator v2.0 (50-Language Edition)\n"});
    }
    return ss.str();
}
