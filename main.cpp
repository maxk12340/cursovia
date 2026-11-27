#include <iostream>
#include <windows.h>
#include <random>
#include <ctime>

using namespace std;

struct PasswordSetting {
    int length;
    bool use_special;
    bool use_digits;
};

int GeneratePassword(PasswordSetting my_setting){

     int length = my_setting.length;
    bool special = my_setting.use_special;
    bool digits = my_setting.use_digits;

    random_device rd;
    mt19937 gen(rd());

    string charset;

    if (special && digits){
        charset = "abcdefghijklmnopqrstuvwxyz0123456789!#$%&()*+,-./:;<=>?@[^_`{|}~";
    }
    else if (special && (!(digits))){
        charset = "abcdefghijklmnopqrstuvwxyz!#$%&()*+,-./:;<=>?@[^_`{|}~";
    }
    else if (!(special) && digits){
        charset = "abcdefghijklmnopqrstuvwxyz0123456789";
    }
    else {
        charset = "abcdefghijklmnopqrstuvwxyz";
    }

    string password = "";

    uniform_int_distribution<int> ind(0,charset.length()-1);

    for (int i = 0; i < length; ++i){
        int random_index = ind(gen);
        password += charset[random_index];
    }

    cout << "Ваш пароль: " << password << endl;

    return 0;
}

int Entering_values(){

    PasswordSetting setting;

    cout << "ГЕНЕРАТОР ПАРОЛЕЙ v1.1" << endl;

    cout << "Введите длину пароля: ";
    if (!(cin >> setting.length)|| setting.length <= 0){
        cout << "Ошибка, введено не число или число меньше 0!";
        return 1;
    }

    char special;
    cout << "Использовать в пароле спец.символы? y/n: ";
    cin >>  special;
    switch (special){
        case 'y':
            setting.use_special = true;
            break;
        case 'n':
            setting.use_special = false;
            break;
        default:
            cout << "Введены неверные символы!";
            return 1;
    }

    char digits;
    cout << "Использовать в пароле цифры? y/n: ";
    cin >> digits;
    switch(digits){
        case 'y':
            setting.use_digits = true;
            break;
        case 'n':
            setting.use_digits = false;
            break;
        default:
            cout << "Введены неверные символы!";
            return 1;
    }
    GeneratePassword(setting);
    return 0;
}

int main (){

    SetConsoleOutputCP(CP_UTF8);

    Entering_values();

    return 0;
}