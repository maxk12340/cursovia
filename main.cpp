#include <iostream>
#include <windows.h>
#include <random>
#include <ctime>

using namespace std;

int main(){

    SetConsoleOutputCP(CP_UTF8);

    random_device rd;
    mt19937 gen(rd());

    string charset = "abcdefghijklmnopqrstuvwxyz0123456789";
    int length;

    cout << "ГЕНЕРАТОР ПАРОЛЕЙ v1.0" << endl;
    cout << "Введите длину пароля: ";

    if (!(cin >> length)|| length <= 0){
        cout << "Ошибка, введено не число или число меньше 0!";
        return 1;
    }

    string password = "";

    uniform_int_distribution <int> numb(0, charset.length() - 1);

    for (int i; i < length; ++i){
        int random_index = numb(gen);
        password += charset[random_index];
    }

    cout << "Ваш пароль: " << password << endl;

    return 0;
}