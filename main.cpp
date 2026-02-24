#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <map>
#include <set>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <fstream>
#include <string>
#include <iterator>
#include <ctime>
#include <cstdlib>

using namespace std;

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    cout << "========================================\n";
    cout << "1. МАССИВ (double)\n";
    cout << "========================================\n";

    // Динамический массив из 10 элементов
    double* arr = new double[10];

    // Заполнение значениями i*10
    for (int i = 0; i < 10; i++) {
        arr[i] = i * 10.0;
    }

    // Вывод всех значений
    cout << "Элементы массива: ";
    for (int i = 0; i < 10; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";

    // Среднее арифметическое
    double sum = 0;
    for (int i = 0; i < 10; i++) {
        sum += arr[i];
    }
    double avg = sum / 10;
    cout << "Среднее арифметическое: " << avg << "\n";

    delete[] arr;

    cout << "\n========================================\n";
    cout << "2. ВЕКТОР (int)\n";
    cout << "========================================\n";

    // Вектор из 15 элементов
    vector<int> vec(15);

    // Заполнение случайными значениями 0-5 (пример 3.3, round)
    for (size_t i = 0; i < vec.size(); i++) {
        vec[i] = static_cast<int>(round((double)rand() / RAND_MAX * 5));
    }

    cout << "Элементы вектора: ";
    for (int x : vec) {
        cout << x << " ";
    }
    cout << "\n";

    cout << "\n--- Алгоритмы для вектора (пример 3.9) ---\n";

    // max_element
    auto max_it = max_element(vec.begin(), vec.end());
    cout << "Максимальный элемент: " << *max_it << "\n";

    // accumulate
    int total = accumulate(vec.begin(), vec.end(), 0);
    cout << "Сумма всех элементов: " << total << "\n";

    // remove + resize (удаление нулей)
    vec.resize(remove(vec.begin(), vec.end(), 0) - vec.begin());

    // sort по возрастанию
    sort(vec.begin(), vec.end());

    // unique + resize (удаление дубликатов)
    vec.resize(unique(vec.begin(), vec.end()) - vec.begin());

    cout << "После удаления 0, сортировки и unique: ";
    for (int x : vec) {
        cout << x << " ";
    }
    cout << "\n";

    cout << "\n========================================\n";
    cout << "3. СПИСОК (double)\n";
    cout << "========================================\n";

    list<double> lst;
    char choice;

    do {
        double val;
        cout << "Введите число: ";
        cin >> val;
        lst.push_back(val);
        cout << "Продолжить ввод? (y/n): ";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');

    cout << "Элементы списка: ";
    for (double x : lst) {
        cout << x << " ";
    }
    cout << "\n";

    if (!lst.empty()) {
        auto max_abs_it = max_element(lst.begin(), lst.end(),
            [](double a, double b) { return fabs(a) < fabs(b); });
        cout << "Наибольший по модулю элемент: " << *max_abs_it << "\n";
    }

    cout << "\n========================================\n";
    cout << "4. АССОЦИАТИВНЫЙ МАССИВ MAP (string, double)\n";
    cout << "========================================\n";

    map<string, double> glasses;
    ifstream fin("glasses.txt");
    if (fin.is_open()) {
        string name;
        double n;
        while (fin >> name >> n) {
            glasses[name] = n;
        }
        fin.close();
    } else {
        cout << "Ошибка открытия glasses.txt. Создайте файл с данными о стеклах.\n";
    }

    cout << "Список стекол (марка -> показатель преломления):\n";
    for (const auto& [name, n] : glasses) {
        cout << "  " << name << ": " << n << "\n";
    }

    if (!glasses.empty()) {
        auto min_it = min_element(glasses.begin(), glasses.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
        auto max_it_map = max_element(glasses.begin(), glasses.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
        cout << "Минимальный показатель: " << min_it->first << " = " << min_it->second << "\n";
        cout << "Максимальный показатель: " << max_it_map->first << " = " << max_it_map->second << "\n";
    }

    cout << "\n========================================\n";
    cout << "5. DEQUE + SET (int)\n";
    cout << "========================================\n";

    deque<int> dq(15);
    for (size_t i = 0; i < dq.size(); i++) {
        dq[i] = static_cast<int>(round((double)rand() / RAND_MAX * 5));
    }

    cout << "Элементы deque: ";
    for (int x : dq) {
        cout << x << " ";
    }
    cout << "\n";

    set<int> s(dq.begin(), dq.end());
    cout << "Элементы set (уникальные, отсортированные): ";
    for (int x : s) {
        cout << x << " ";
    }
    cout << "\n";

    return 0;
}
