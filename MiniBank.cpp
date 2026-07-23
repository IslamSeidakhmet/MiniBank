#include <iostream>
#include <chrono>
#include <thread>
#include <string>
using namespace std;

double balance = 10000;
string history_balance[30];
int historyCount = 0;
void check_balance() {
	cout << "Ваш баланс: " << balance << endl;
}

void top_up_balance() {
	int sum;
	cout << "Введите сумму: ";
	cin >> sum;
	cout << "Пожалуйста подождите";
	for (int i = 0; i < 3; i++) {
		cout << ".";
		cout.flush();
		std::this_thread::sleep_for(std::chrono::milliseconds(500));
	}
	balance = balance + sum;
	cout << endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	string result = "Пополнение: +" + to_string(sum) + " тг.";
	history_balance[historyCount] = result;
	historyCount++;
	cout << result << endl;
	cout << "Доступная сумма: " << balance << " тг." << endl;
	for (int i = 0; i < 5; i++) {
		cout << "=";
		cout.flush();
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}
	cout << endl;
}

void withdraw_money() {
	int needed_money,pincode;
	const int PIN = 2006;
	for (int i = 3; i > 0; i--) {
		cout << "Идентификация личности. Пожалуйста введите PIN-код: " << endl;
		cin >> pincode;
		if (pincode == PIN) {
			cout << "Идентификация прошла успешно!" << endl;
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
			cout << "Предупреждение: Сумма должна быть кратной 500!" << endl
				<<"Какую сумму хотите снять?: ";
			cin >> needed_money;
			if (needed_money > balance) {
				cout << "У вас нет таких средств!" << endl;
				break;
			}
			else {
				if (needed_money % 500 == 0) {
					cout << "Обрабатываю сумму";
					for (int i = 0; i < 3; i++) {
						cout << ".";
						cout.flush();
						std::this_thread::sleep_for(std::chrono::milliseconds(500));
					}
					cout << endl;
					balance = balance - needed_money;
					string result = "Снятие: -" + to_string(needed_money) + " тг.";
					history_balance[historyCount] = result;
					historyCount++;
					cout << result << endl;
					cout << "Доступно: " << balance << " тг." << endl;
					for (int i = 0; i < 5; i++) {
						cout << "==";
						cout.flush();
						std::this_thread::sleep_for(std::chrono::milliseconds(1000));
					}
					cout << endl;
					return;
				}
				else {
					cout << "Сумма должна быть кратной 500!" << endl;
				}
			}
		}
		else {
			cout << "Неправильный PIN-код! Осталось попыток: " << i - 1 << endl;
		}
		if (i == 1) {
			cout << "Попытки исчерпаны. Доступ к выводу средств запрещен." << endl;
			return;
		}
	}	
}

void history_of_operations() {
	if (historyCount == 0) {
		cout << "История пуста.";
		for (int i = 0; i < 5; i++) {
			cout << "==";
			cout.flush();
			std::this_thread::sleep_for(std::chrono::milliseconds(1000));
		}
		cout << endl;
		return;
		
	}
	else {
		for (int i = 0; i < historyCount; i++) {
			cout << history_balance[i] << endl;
		}
	}

}

int main() {
	const int PIN = 2006;
	setlocale(LC_ALL, "RUS");
	cout << "Доброго времени суток, Пользователь!" << endl;
	for (int k = 3; k > 0; k--) {
		cout << "Пожалуйста введите PIN-код: ";
		int pincode;
		cin >> pincode;
		if (pincode == PIN) {
			while (true) {
				cout << "Добро пожаловать в ваш Банк!" << endl;
				std::this_thread::sleep_for(std::chrono::milliseconds(1000));
				cout << "Доступные действия:" << endl;
				cout << "1. Проверить баланс" << endl <<
					"2. Пополнить счет" << endl << "3. Снять деньги" << endl
					<< "4. История операций" << endl << "5. Exit" << endl;
				std::this_thread::sleep_for(std::chrono::milliseconds(1000));
				cout << "Выберите ваше действие: ";
				int selection;
				cin >> selection;

				switch (selection) {
				case 1:
					check_balance();
					break;
				case 2:
					top_up_balance();
					break;
				case 3:
					withdraw_money();
					break;
				case 4:
					history_of_operations();
					break;
				case 5:
					cout << "Всего хорошего!" << endl;
					return 0;
				default:
					cout << "Неизвестная команда." << endl;
					return;
				}
			}
		}
		cout << "Неверный PIN-код!" << endl;
		if (k == 1) {
			cout << "Счет заблокирован!" << endl;
			return 0;
		}
		else {
			cout << "Осталось попыток: " << k - 1 << endl;
		}
	}
}