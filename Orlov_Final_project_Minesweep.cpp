#include <iostream>
#include <windows.h>
#include <vector>
#include <ctime>
#include <chrono>

class Minesweep_funcs {
public:
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	int height, width, mine_count;
	std::vector<std::vector<int>> mine_pos;
	std::vector<std::vector<int>> cursor_pos;
	int cursor_cords[2]{ 0, 0 };
	bool game_over, victory, first_move;
	std::time_t timer;
	//std::time_t dynoTimer;

	//Обработка введенных параметров и подготовка игры.
	void set_up(int y, int x, int m) {
		height = y;
		width = x;
		mine_count = m;
		game_over = 0;
		victory = 0;
		first_move = 1;
		timer = time(0);
		mine_pos.resize(height);
		cursor_pos.resize(height);
		for (int i = 0; i < height; i++)
		{
			mine_pos.at(i).resize(width);
			cursor_pos.at(i).resize(width);
		}
		for (int i = 0; i < height; i++)
		{
			for (int j = 0; j < width; j++)
			{
				cursor_pos.at(i).at(j) = 0;
			}
		}
		for (int i = 0; i < height; i++) {
			for (int j = 0; j < width; j++) {
				mine_pos.at(i).at(j) = NULL;
			}
		}
		cursor_pos.at(cursor_cords[0]).at(cursor_cords[1]) = 1;
	}
	//Генерация мин
	void mine_gen() {
		int x, y;
		for (int i = 0; i < mine_count; )
		{
			y = rand() % height;
			x = rand() % width;
			if (mine_pos.at(y).at(x) == NULL)
			{
				mine_pos.at(y).at(x) = -1;
				i++;
			}
		}
		for (int i = 0; i < height; i++) {
			for (int j = 0, proxy = 0; j < width; j++) {
				if (mine_pos.at(i).at(j) == NULL || mine_pos.at(i).at(j) == -2) {
					for (int k = -1; k <= 1; k++) {
						for (int l = -1; l <= 1; l++) {
							if (i + k > -1 && i + k < height && j + l > -1 && j + l < width) {
								if (mine_pos.at(i + k).at(j + l) == -1) { proxy++; }
							}
						}
					}
					mine_pos.at(i).at(j) = proxy;
					proxy = 0;
				}
			}
		}
	}
	//Заранее сделал функцию вывода флажков в консоль. Управления пока нет.
	void choose_symbol(int i, int j) {
		if (cursor_pos.at(i).at(j) > 1) std::cout << '^';
		else if (cursor_pos.at(i).at(j) > -1) std::cout << '#';
		else
		{
			if (mine_pos.at(i).at(j) > -1) {
				std::cout << mine_pos.at(i).at(j);
			}
			else std::cout << '*';
		}
	}
	//Вывод игрового поля
	void display_field() {
		if (game_over) {
			display_unlocked();
			std::cout << "\nВы проиграли! Время: ";
			time_output();
		}
		else {
			for (int i = 0; i < height; i++)
			{
				for (int j = 0; j < width; j++)
				{

					if ((4 - cursor_pos.at(i).at(j)) % 2 == 1) {
						SetConsoleTextAttribute(hConsole, 3);
						choose_symbol(i, j);
						SetConsoleTextAttribute(hConsole, 7);
					}
					else choose_symbol(i, j);
				}
				std::cout << std::endl;
			}
			if (victory) {
				std::cout << "\nВы победили! Время: ";
				time_output();
			}
		}
	}
	//Передвижение
	void movement(int direction) {
		cursor_pos.at(cursor_cords[0]).at(cursor_cords[1])--;
		switch (direction)
		{
		case (8):
			if (cursor_cords[0] > 0) {
				cursor_cords[0]--;
			}
			break;
		case (4):
			if (cursor_cords[1] > 0) {
				cursor_cords[1]--;
			}
			break;
		case (6):
			if (cursor_cords[1] < width) {
				cursor_cords[1]++;
			}
			break;
		case (2):
			if (cursor_cords[0] < height) {
				cursor_cords[0]++;
			}
			break;
		default:
			break;
		}
		cursor_pos.at(cursor_cords[0]).at(cursor_cords[1])++;
	}
	//Установка флажков и копание
	void action(int a) {
		switch (a)
		{
		//Копание
		case (5):
			//Не дает копать флажки
			if (cursor_pos.at(cursor_cords[0]).at(cursor_cords[1]) == 1) {
				//Генерация мин после первого хода
				if (first_move)
				{
					first_move = 0;
					mine_pos.at(cursor_cords[0]).at(cursor_cords[1]) = -2;
					cursor_pos.at(cursor_cords[0]).at(cursor_cords[1]) -= 2;
					mine_gen();
				}
				//Наткнулся на число.
				if (mine_pos.at(cursor_cords[0]).at(cursor_cords[1]) > -1) {
					cursor_pos.at(cursor_cords[0]).at(cursor_cords[1]) -= 2;
					//Наткнулся на 0.
					if (mine_pos.at(cursor_cords[0]).at(cursor_cords[1]) == 0)
						found_zero(cursor_cords[0], cursor_cords[1]);
				}
				//Наткнулся на мину.
				else
				{
					game_over = 1;
					
				}
				victory_check();
			}
			break;
		//Поставить флажок
		case (0):
			cursor_pos.at(cursor_cords[0]).at(cursor_cords[1]) += 2;
			break;
		default:
			break;
		}
	}
	//Функция автоматического открывания клеток возле нулей
	void found_zero(int y, int x) {
		for (int k = -1; k <= 1; k++) {
			for (int l = -1; l <= 1; l++) {
				if (y + k > -1 && y + k < height &&
					x + l > -1 && x + l < width &&
					cursor_pos.at(y + k).at(x + l) > -1)
				{
					if (mine_pos.at(y + k).at(x + l) == 0) {
						cursor_pos.at(y + k).at(x + l) -= 2;
						found_zero(y + k, x + l);
					}
					else
					{
						cursor_pos.at(y + k).at(x + l) -= 2;
					}
				}
			}
		}
	}
	//Проверка выкопаны ли все позиции
	void victory_check() {
		int  count = 0;
		for (int i = 0; i < height; i++)
		{
			for (int j = 0; j < width; j++)
			{
				if ((mine_pos.at(i).at(j)) > -1 && cursor_pos.at(i).at(j) < 0) {
					count++;
				}
			}
		}
		if (height * width - mine_count == count) {
			victory = 1;
		}
	}
	//Вывод всех позиций мин.
	void display_unlocked() {
		for (int i = 0; i < height; i++)
		{
			for (int j = 0; j < width; j++)
			{

				if (mine_pos.at(i).at(j) == -1)
				{
					std::cout << '*';
				}
				else std::cout << mine_pos.at(i).at(j);
			}
			std::cout << std::endl;
		}
	}
	//Вывод времени
	void time_output() {
		int time_passed = time(0) - timer;
		if (time_passed / 60 < 10) std::cout << 0;
		std::cout << time_passed / 60 << ':';
		if (time_passed % 60 < 10) std::cout << 0;
		std::cout << time_passed % 60 << std::endl;
		system("pause");
	}
};

int main() {
	srand(int(time(0)));
	system("chcp 1251");
	Minesweep_funcs minesweep_funcs;
	int custom_height, custom_width, custom_mine_count;
	bool isActive = 1, isPlaying, invalid = 1;
	int input;

	std::cout <<
		"Управление:\n" <<
			"\tNumpad:\n" <<
				"\t\t8, 2, 4, 6 - Передвижение курсора\n" <<
				"\t\t5 - Копать\n" <<
				"\t\t0 - Флажок\n" <<
				"\t\t3 - Посмотреть прошедшее время\n" <<
				"\t\t7 - Начать новую игру\n" <<
				"\t\t9 - Закрыть программу\n";
	system("pause");

	//Меню
	///*
	while (isActive) {
		isPlaying = 1;
		system("cls");
		std::cout <<
			"Выберите режим:\n" <<
				"\t1. Легкий\n" <<
				"\t2. Средний\n" <<
				"\t3. Сложный\n" <<
				"\t4. Настраиваемый\n";
		std::cin >> input;
		switch (input)
		{
		case(1):
			minesweep_funcs.set_up(9, 9, 10);
			break;
		case(2):
			minesweep_funcs.set_up(16, 16, 40);
			break;
		case(3):
			minesweep_funcs.set_up(16, 30, 99);
			break;
		case(4):
			invalid = 1;
			while (invalid)
			{
				system("cls");
				std::cout << "Введите высоту:"; std::cin >> custom_height;
				std::cout << "Введите ширину:"; std::cin >> custom_width;
				std::cout << "Введите количество мин:"; std::cin >> custom_mine_count;
				if (custom_height * custom_width > custom_mine_count && custom_height > 0 && custom_width > 0 && custom_mine_count > 0) {
					invalid = 0;
					minesweep_funcs.set_up(custom_height, custom_width, custom_mine_count);
				}
				else
				{
					std::cout << "Неверные параметры!\n";
					system("pause");
				}
			}
			break;
		default:
			if (input == 9)
			{
				isActive = 0;
				isPlaying = 0;
			}
			else
			{
				std::cout << "INVALID_INPUT";
				isPlaying = 0;
				system("pause");
			}
			break;
		}
		system("cls");
		while (isPlaying)
		{
			minesweep_funcs.display_field();
			std::cin >> input;
			if (input == 9)
			{
				isActive = 0;
				isPlaying = 0;
			}
			if (input == 7)
			{
				isPlaying = 0;
			}
			if (input == 3)
			{
				std::cout << "Прошедшее время:";
				minesweep_funcs.time_output();
			}
			if (input == 8 || input == 4 || input == 6 || input == 2) {
				minesweep_funcs.movement(input);
			}
			if (input == 5 || input == 0) {
				minesweep_funcs.action(input);
			}
			system("cls");
			if (minesweep_funcs.game_over || minesweep_funcs.victory)
			{
				minesweep_funcs.display_field();
				isPlaying = 0;
			}
		}
	}
	//*/

	return 0;
}
	//Тест
	/*
	minesweep_funcs.set_up(9, 9, 10);
	while (isActive)
	{
		minesweep_funcs.display_field();
		std::cin >> input;
		if (input == 1)
		{
			isActive = 0;
		}
		if (input == 8 || input == 4 || input == 6 || input == 2) {
			minesweep_funcs.movement(input);
		}
		if (input == 5 || input == 0) {
			minesweep_funcs.action(input);
		}
		system("cls");
		if (minesweep_funcs.game_over || minesweep_funcs.victory)
		{
			minesweep_funcs.display_field();
			isActive = 0;
		}
	}
	*/

	//Кнопки управления:

	//	Numpad:
	//		8, 2, 4, 6 - Передвижение "курсора"
	//		5 - Копать
	//		0 - Флажок
	//		9 - Закрыть программу
	//		7 - Начать новую игру

	//Режимы сложности:

	//Легкий - поле 9 на 9, 10 штук мин 
	//Средний - поле 16 на 16, 40 штук мин
	//Сложный - поле 16 на 30, 99 штук мин

	//Символы

	//^
	//#
	//*
	//0
	//1
	//2
	//3
	//4
	//5
	//6
	//7
	//8
	//9
	//0

	//Свалка старого кода:

	//int height = 10, width = 10, mine_count = 10;
	//std::vector<std::vector<int>> mine_pos(height);
	//std::vector<std::vector<int>> cursor_pos(height);
	//for (int i = 0; i < height; i++)
	//{
	//	mine_pos.at(i).resize(width);
	//	cursor_pos.at(i).resize(width);
	//}
	//for (int i = 0; i < height; i++)
	//{
	//	for (int j = 0; j < width; j++)
	//	{
	//		cursor_pos.at(i).at(j) = 0;
	//	}
	//}
	//cursor_pos.at(0).at(0) = 1;

	//Генерация мин:

	//int x, y;
	//for (int i = 0; i < mine_count; )
	//{
	//	y = rand() % height;
	//	x = rand() % width;
	//	if (mine_pos.at(y).at(x) == NULL)
	//	{
	//		mine_pos.at(y).at(x) = -1;
	//		i++;
	//	}
	//}

	//Генерация чисел:

	//for (int i = 0; i < height; i++) {
	//	for (int j = 0, proxy = 0; j < width; j++) {
	//		if (mine_pos.at(i).at(j) == NULL) {
	//			for (int k = -1; k <= 1; k++) {
	//				for (int l = -1; l <= 1; l++) {
	//					if (i + k > -1 && i + k < height && j + l > -1 && j + l < width) {
	//						if (mine_pos.at(i + k).at(j + l) == -1) {proxy++;}
	//					}
	//				}
	//			}
	//			mine_pos.at(i).at(j) = proxy;
	//			proxy = 0;
	//		}
	//	}
	//}

	//Визуализация генерации:

	//for (int i = 0; i < height; i++)
	//{
	//	for (int j = 0; j < width; j++)
	//	{
	//
	//		if (mine_pos.at(i).at(j) == -1)
	//		{
	//			std::cout << '*';
	//		}
	//		else std::cout << mine_pos.at(i).at(j);
	//	}
	//	std::cout << std::endl;
	//}

	//Игровое поле:

	//for (int i = 0; i < height; i++)
	//{
	//	for (int j = 0; j < width; j++)
	//	{
	//		//Заранее сделал функцию вывода флажков в консоль. Управления пока нет.
	//		if (cursor_pos.at(i).at(j) % 2 == 1) {
	//			SetConsoleTextAttribute(hConsole, 3);
	//			if (cursor_pos.at(i).at(j) > 1) std::cout << '^';
	//			else std::cout << '#';
	//			SetConsoleTextAttribute(hConsole, 7);
	//		}
	//		else {
	//			if (cursor_pos.at(i).at(j) > 1) std::cout << '^';
	//			else std::cout << '#';
	//		}
	//	}
	//	std::cout << std::endl;
	//}

	//std::cout << "\nASCII:\n";
	//for (int i = 0; i < 256; i++)
	//{
	//	std::cout << i << '\t' << static_cast<char>(i) << std::endl;
	//}