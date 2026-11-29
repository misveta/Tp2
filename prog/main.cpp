#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <windows.h>
#include "NOTE.h"
#include "Noteli.h"
#include <limits>
using namespace std;



bool isVowel(char c) {
    c = static_cast<char>(
        tolower(static_cast<unsigned char>(c))
        );

    return c == 'a' || c == 'e' || c == 'i' ||
        c == 'o' || c == 'u';
}


void processFile() {
    ifstream file("text.txt");
    if (!file.is_open()) {
        throw runtime_error(
            "Не удалось открыть файл text.txt"
        );
    }
    ostringstream buffer;
    buffer << file.rdbuf();
    file.close();
    string text = buffer.str();
    stringstream stream(text);
    char c;
    bool wordStarted = false;

    cout << "\nТекст после обработки:\n\n";


    while (stream.get(c)) {
        unsigned char symbol = static_cast<unsigned char>(c);
        if (isalpha(symbol)) {
            if (!wordStarted) {
                if (isVowel(c)) {
                    c = static_cast<char>(toupper(symbol));
                }
                wordStarted = true;
            }
        }
        else {
            wordStarted = false;
        }
        cout << c;
    }
    cout << "\n";
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    NoteList list;

    while (true) {
        cout << "\nМеню\n";
        cout << "1. Добавить запись\n";
        cout << "2. Показать все записи\n";
        cout << "3. Отсортировать записи по алфавиту\n";
        cout << "4. Найти людей по месяцу рождения\n";
        cout << "5. Редактировать запись\n";
        cout << "6. Удалить запись\n";
        cout << "7. Задание с файловыми и строковыми потоками\n";
        cout << "0. Выход\n";

        int choice;

        cout << "Выберите действие: ";
        cin >> choice;
        try {
            switch (choice) {

            case 1: {
                cout << "\nДобавление записи\n";

                cin.ignore((numeric_limits<streamsize>::max)(), '\n');

                NOTE note;
                cin >> note;
                int position;

                cout << "\nСейчас в списке " << list.getCount() << " записей.\n";
                cout << "Введите позицию, на которую хотите вставить запись (от 1 до "
                    << list.getCount() + 1 << "): ";

                cin >> position;

                list.insertAt(position - 1, note);

                cout << "Запись успешно добавлена.\n";
                list.printAll();

                break;
            }

            case 2: {
                cout << "\nСписок записей:\n";
                list.printAll();
                break;
            }

            case 3: {
                list.sortAlphabetically();

                cout << "Записи отсортированы по алфавиту.\n";
                list.printAll();
                break;
            }

            case 4: {
                cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                int month;
                cout << "Введите номер месяца (1-12): ";
                cin >> month;

                list.findByMonth(month);
                break;
            }


            case 5: {
                if (list.getCount() == 0) {
                    cout << "Список пуст.\n";
                    break;
                }

                list.printAll();

                int position;
                cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                cout << "Введите номер редактируемой записи: ";
                cin >> position;
                cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                NOTE note;
                cin >> note;

                list.editAt(position - 1, note);

                cout << "Запись изменена.\n";
                break;
            }

            case 6: {
                if (list.getCount() == 0) {
                    cout << "Список пуст.\n";
                    break;
                }

                list.printAll();

                int position;
                cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                cout << "Введите номер удаляемой записи: ";
                cin >> position;


                list.removeAt(position - 1);

                cout << "Запись удалена.\n";
                break;
            }

            case 7: {
                processFile();
                break;
            }

            case 0: {
                cout << "Завершение программы.\n";
                return 0;
            }

            default: {
                cout << "Такого пункта меню нет.\n";
                break;
            }
            }
        }
        catch (const exception& e) {
            cout << "\nОшибка: " << e.what() << "\n";
        }
    }

    return 0;
}