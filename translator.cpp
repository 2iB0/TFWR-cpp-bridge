#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <Windows.h>
#include <fcntl.h>
#include <io.h>
using namespace std;

// ---------- 工具 ----------
string trimStr(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

wstring utf8ToWide(const string& s) {
    if (s.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    if (len <= 0) return L"";
    wstring w(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], len);
    return w;
}

// ---------- 配置 ----------
struct Config {
    wstring saveName = L"Save1";
    wstring fileName = L"草.py";
};

Config loadConfig() {
    Config cfg;
    ifstream fin("config.txt");
    if (!fin) return cfg;
    string line;
    while (getline(fin, line)) {
        size_t hash = line.find('#');
        if (hash != string::npos) line = line.substr(0, hash);
        size_t eq = line.find('=');
        if (eq == string::npos) continue;
        string key = trimStr(line.substr(0, eq));
        string val = trimStr(line.substr(eq + 1));
        if (key == "save") cfg.saveName = utf8ToWide(val);
        else if (key == "file") cfg.fileName = utf8ToWide(val);
    }
    return cfg;
}

wstring buildTargetPath() {
    Config cfg = loadConfig();
    wchar_t profile[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"USERPROFILE", profile, MAX_PATH);
    wstring base = (n > 0 && n < MAX_PATH) ? wstring(profile) : L"C:\\Users\\Default";
    return base +
        L"\\AppData\\LocalLow\\TheFarmerWasReplaced\\TheFarmerWasReplaced\\Saves\\" +
        cfg.saveName + L"\\" + cfg.fileName;
}

// ---------- 翻译 ----------
string cleanLine(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    string r = s.substr(a, b - a + 1);
    if (!r.empty() && r.back() == ';') r.pop_back();
    return r;
}

string translateFile(const vector<string>& lines) {
    string out = "clear()\n";
    int indent = 0;
    for (auto& raw : lines) {
        string s = cleanLine(raw);
        if (s.empty()) continue;
        if (s == "}") { if (indent > 0) indent--; continue; }

        bool incIndent = false;
        if (!s.empty() && s.back() == '{') {
            s.pop_back();
            s = cleanLine(s);
            incIndent = true;
        }

        string pad(indent * 4, ' ');
        string t;

        if (s.find("while") == 0) {
            string cond = s.substr(s.find('(') + 1);
            if (!cond.empty() && cond.back() == ')') cond.pop_back();
            cond = cleanLine(cond);
            if (cond == "true" || cond == "1") cond = "True";
            t = pad + "while " + cond + ":";
        }
        else if (s.find("if") == 0) {
            string cond = s.substr(s.find('(') + 1);
            if (!cond.empty() && cond.back() == ')') cond.pop_back();
            t = pad + "if " + cleanLine(cond) + ":";
        }
        else if (s.find("for") == 0) {
            string ins = s.substr(s.find('(') + 1);
            if (!ins.empty() && ins.back() == ')') ins.pop_back();
            size_t p1 = ins.find(';');
            size_t p2 = ins.find(';', p1 + 1);
            string decl = ins.substr(0, p1);
            string cond = ins.substr(p1 + 1, p2 - p1 - 1);
            size_t sp = decl.find(' ');
            string var = cleanLine(decl.substr(sp + 1));
            if (var.find('=') != string::npos) var = cleanLine(var.substr(0, var.find('=')));
            string upper;
            size_t lt = cond.find('<');
            if (lt != string::npos) {
                upper = cleanLine(cond.substr(lt + 1));
                if (!upper.empty() && upper[0] == '=') upper = cleanLine(upper.substr(1));
            } else upper = "10";
            t = pad + "for " + var + " in range(" + upper + "):";
        }
        else {
            t = pad + s;
        }

        out += t + "\n";
        if (incIndent) indent++;
    }
    out += "# translated from C++ by translator\n";
    return out;
}

// ---------- 主函数 ----------
int main() {
    ifstream fin("logic.cpp");
    if (!fin) { cout << "Cannot open logic.cpp" << endl; return 1; }
    vector<string> lines;
    string l;
    while (getline(fin, l)) lines.push_back(l);
    fin.close();

    string out = translateFile(lines);
    wstring target = buildTargetPath();

    int fd = _wopen(target.c_str(), _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY);
    if (fd == -1) {
        char buf[MAX_PATH * 3] = {0};
        WideCharToMultiByte(CP_ACP, 0, target.c_str(), -1, buf, sizeof(buf), nullptr, nullptr);
        cout << "Write failed! Error code: " << GetLastError() << endl;
        cout << "Target: " << buf << endl;
        return 1;
    }
    _write(fd, out.c_str(), (unsigned int)out.size());
    _close(fd);

    cout << "OK! C++ translated and written to game file." << endl;
    return 0;
}