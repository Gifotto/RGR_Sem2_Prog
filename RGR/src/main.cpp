#include "menu.h"

#include <iostream>
#include <locale>
#include <string>
//#include <iOS::binary>

using namespace std;

int main() {
	locale::global(locale("")); // Поддержка UTF-8

	const string PASSWORD = "meow123MEOW";
	string input;
  
  int c_pass = 1;
	cout << "Введите пароль для доступа: ";
  
  while(true){
	getline(cin, input);
	  if (c_pass != 3 and input != PASSWORD) {
		  cerr << "Неверный пароль. Осталось попыток ввода: " << 3 - c_pass << endl;
		  c_pass++;
	  }
    else if (input != PASSWORD) {
		  cerr << "Неверный пароль. Осталось попыток ввода: " << 3 - c_pass
       << endl <<" Выход...\n";
       exit(0);
	  }
    else {
      cout << "Доступ разрешён..." << endl << endl;
      break;
      }
   }

	try {
		runMenu();
	}
	catch (const exception& e) {
		cerr << "Ошибка: " << e.what() << endl;
	}

	return 0;
}