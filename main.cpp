#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

string formatPhoneNumber(string phone) {
    // Удаляем все лишние символы из номера (оставляем только цифры)
    string cleanNumber;
    for (char c : phone) {
        if (isdigit(c)) {
            cleanNumber += c;
        }
    }

    // Проверяем, что номер не пустой
    if (cleanNumber.empty()) {
        return "Ошибка: номер не может быть пустым";
    }

    // Если номер начинается с 8 или 7, заменяем на +7
    string result = "+7";

    // Определяем, с какого индекса брать остальные цифры
    int startIndex = 0;
    if (cleanNumber[0] == '8' || cleanNumber[0] == '7') {
        startIndex = 1;
    }

    // Формируем остальную часть номера
    string restNumber;
    for (int i = startIndex; i < cleanNumber.length(); i++) {
        restNumber += cleanNumber[i];
    }

    // Проверяем длину оставшейся части (должно быть 10 цифр для полного номера)
    if (restNumber.length() != 10) {
        return "Ошибка: номер должен содержать 11 цифр (включая 8 или 7)";
    }

    // Форматируем: +7 XXX XXX XX XX
    // После +7 ставим пробел? По вашему примеру: +7 999 555 11 22
    result += " ";
    result += restNumber.substr(0, 3);    // код оператора (3 цифры)
    result += "-";
    result += restNumber.substr(3, 3);    // следующие 3 цифры
    result += "-";
    result += restNumber.substr(6, 2);    // следующие 2 цифры
    result += "-";
    result += restNumber.substr(8, 2);    // последние 2 цифры

    return result;
}

int main() {
    string phoneNumber;

    cout << "Введите номер телефона: ";
    getline(cin, phoneNumber);

    string formatted = formatPhoneNumber(phoneNumber);
    cout << "Отформатированный номер: " << formatted << endl;

    return 0;
}