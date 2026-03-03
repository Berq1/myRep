#include <iostream>
#include <fstream>
#include <map>
#include <deque>
#include <set>
#include <algorithm>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

// перевод в нижний регистр
string to_lower(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

class PatientRegistry {
private:
    
    map<string, deque<pair<string, string>>> data;

    // деление строки по указанному делителю
    vector<string> split(const string& s, char delim) {
        vector<string> result;
        stringstream ss(s);
        string token;

        while (getline(ss, token, delim)) {
            result.push_back(token);
        }

        return result;
    }

    // поиск без учета регистра
    auto find_patient(string name) {
        string low_name = to_lower(name);
        for (auto it = data.begin(); it != data.end(); it++) {
            if (to_lower(it->first) == low_name) {
                return it;
            }
        }
        return data.end();
    }

public:
    bool read_data() {
        ifstream file("DATA.TXT");
        if (!file) {
            cout << "Ошибка: файл DATA.TXT не найден" << endl;
            return false;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            vector<string> parts = split(line, ';');
            if (parts.size() != 3) continue; 

            string patient = parts[0];
            string doctor = parts[1];
            string date = parts[2];

            data[patient].push_back({ doctor, date });
        }

        file.close();
        return true;
    }

    void process_queries() {
        ifstream file("QUERY.TXT");
        if (!file) {
            cout << "Ошибка: файл QUERY.TXT не найден" << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            cout << "Запрос: " << line << endl;

            if (line.size() >= 2 && line[0] == '1' && line[1] == ':') {
                // запрос 1: пациент
                string patient = line.substr(2);
                query1(patient);
            }
            else if (line.size() >= 2 && line[0] == '2' && line[1] == ':') {
                // запрос 2: дата_визита
                string date = line.substr(2);
                query2(date);
            }
            else if (line == "3:") {
                // запрос 3:
                query3();
            }

            cout << endl; 
        }

        file.close();
    }

private:
    // 1: вывести всю информацию о пациенте
    void query1(string patient) {
        auto it = find_patient(patient);

        if (it == data.end()) {
            cout << "Пациент не найден" << endl;
            return;
        }
        cout << "===Вся информация о пациенте===" << endl;
        cout << "Пациент: " << it->first << endl;

        cout << "Запись: ";
        for (auto visit : it->second) {
            cout << visit.first << " " << visit.second << endl;
        }
    }

    // 2: количество пациентов в указанную дату
    void query2(string date) {
        string low_date = to_lower(date);
        set<string> patients; 
        for (auto patient : data) {
            auto& visits = patient.second;
            auto found = find_if(visits.begin(), visits.end(),
                [low_date](pair<string, string> v) {
                    return to_lower(v.second) == low_date;
                });

            if (found != visits.end()) {
                patients.insert(patient.first);
            }
        }
        cout << "===Количество пациентов в укзанную дату===" << endl;
        if (patients.size() != 0) {
            cout << patients.size() << endl;
        }
        else {
            cout << "В указанную дату пациентов нет" << endl;
        }
    }

    // 3: все различные пары < врач, пациент >
    void query3() {
        set<pair<string, string>> pairs;

        for (auto patient : data) {
            string patient_name = patient.first;
            for (auto visit : patient.second) {
                string doctor_name = visit.first;
                pairs.insert({ doctor_name, patient_name });
            }
        }
        
        cout << "===Все различные пары <врач, пациент>===" << endl;
        for (auto p : pairs) {
            cout << p.first << " " << p.second << endl;
        }
    }
};

int main() {
    setlocale(LC_ALL, "rus");
    PatientRegistry reg;
    if (!reg.read_data()) {
        return 1;
    }
    reg.process_queries();

    return 0;
}