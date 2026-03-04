#include <iostream>
#include <istream>
#include <ostream>
#include <fstream>

#include <string>
#include <map>

#include <dlfcn.h>  // Для dlopen, dlsym, dlclose

//#include "utils.h"
#include "menu.h"
#include "fileio.h"

//#include "vernam_cipher.h"
//#include "table_cipher.h"
//#include "simple_replacement.h"


using namespace std;

using CipherFunc = void(*)(const string&, const string&, const string&, int);

// Проверка существования файла
static bool fileExists(const string &path) {
	ifstream f(path);
	return f.is_open(); }

void runMenu() {
	try {
		while (true) {
			map<string, pair<string, string>> libs = {
			{"1",{ "Простая замена", "./libsimple_replacement.so"}},
			{"2", {"Шифр Вернама", "./libvernam_cipher.so"}},
			{"3", {"Табличная шифровка", "./libtable_cipher.so"}}
			};

			cout << "===== Главное меню =====\n";
			for (const auto& lib : libs) {
				cout << lib.first << ". " << lib.second.first;
				if (!fileExists(lib.second.second))
					cout << " (файл отсутствует)";
				cout << "\n";
			}
      cout << "0. Выйти \n";

			int choice;
			cout << "Ваш выбор: ";
			cin >> choice;
			cin.ignore();

			string vib, vibFunk;
			switch (choice) {
			case 1:{
				vib = "./libsimple_replacement.so";
        vibFunk = "simple_replacement";
				break;
        }
			case 2:{
				vib = "./libvernam_cipher.so";
        vibFunk = "vernam_shifr";
				break;
        }
			case 3:{
				vib = "./libtable_cipher.so";
        vibFunk = "table_cipher";
				break;
        }
      case 0:{
				exit(0);
				break;
        }
			default:
				//throw runtime_error("Неверный номер!");
				cout << "Ошибка: неверный выбор шифра (введите 1, 2 или 3).\n\n";
        continue;
			}

			if (vib.empty() || !fileExists(vib)) {
				throw runtime_error("Библиотека не найдена. Вы ввели: " + vib);
			}

			cout << "Выбранная библиотека: " << vib << endl;

			// Загружаем библиотеку
			void* handle = dlopen(vib.c_str(), RTLD_LAZY);
			if (!handle)
				throw runtime_error("Ошибка загрузки DLL");


			CipherFunc cipher = (CipherFunc)dlsym(handle, vibFunk.c_str());

			if (!cipher)
				throw runtime_error("Ошибка импорта функции " + vibFunk);
      
      string keyFile;
			cout << "Введите имя файла с ключом (или оставьте пустым для создания нового): ";
			getline(cin, keyFile);
			if (keyFile.empty()) {
				keyFile = "key.bin";
				generateKeyFile(keyFile);
			}

			int enMode;
			while (true) {
				cout << "Режим (1 — шифровать, 2 — дешифровать): ";
				cin >> enMode;
				if (enMode == 1 or enMode == 2) break;
				else cout << "Ошибка: Введите 1 или 2.\n\n";
			}
      
      
			while (true) {
			  cout << "Ввод из файла или консоли?\n1 - файл\n2 - консоль\n0 - выход\n";
        if (enMode == 2)
          cout << "Предупреждение: Расшифровка возможна только из файла.\n";
          
			  cout << "Ваш выбор: ";
			  cin >> choice;
			  cin.ignore();
        
        if (choice == 0)
            break;
        
				if (choice != 1 and choice != 2){
            cout << "Ошибка: Введите 1 или 2.\n\n";
            continue;
            }
      
        if (enMode == 2 and choice == 2){
            cout << "Расшифровка возможна только из файла. Повторите ввод... \n";
            continue;
            }
        else
            break;
      }
      
			switch (choice)
			{
			case 1: {
				string inputFile, outputFile;
				cout << "Введите имя входного файла: ";
				getline(cin, inputFile);


				cout << "Введите имя выходного файла: ";
				getline(cin, outputFile);

				cipher(inputFile, outputFile, keyFile, enMode);
				break;
			}
			case 2: {
				string text;
				cout << "Введите текст: ";
				getline(cin, text);

				string inputFile = "temp_input.bin";
        string outputFile = "output.bin";

        // сохраняем текст в бинарный файл
        ofstream fout(inputFile, ios::binary);
        fout.write(text.data(), text.size()); // записываем все байты
        fout.close();

        // вызываем шифрование/дешифрование
        cipher(inputFile, outputFile, keyFile, enMode);

        // читаем результат обратно
        ifstream fin(outputFile, ios::binary);
        vector<char> buffer((istreambuf_iterator<char>(fin)), {});
        fin.close();

        // преобразуем в строку
        string result(buffer.begin(), buffer.end());
        cout << "Результат:\n" << result << endl;
        cout << "Записан в файл: " << outputFile << endl;

        // удаляем временные файлы
        remove(inputFile.c_str());
        //remove(outputFile.c_str());
        break;
			}
			case 0: 
				cout << "Выход..." << endl << endl;
				break;
			}

			dlclose(handle);
		}
	}
	catch (const runtime_error& e) {
		cerr << "Ошибка выполнения: " << e.what() << endl;
	}
	catch (...) {
		cerr << "Неизвестная ошибка!" << endl;
	}

}