#include<iostream>
#include<time.h>
#include<Windows.h>
#include<conio.h>
#include<string>
#include<map>
#include<fstream>
using namespace std;

struct LC { LC() { setlocale(LC_ALL, "rus"); srand(time(0)); }~LC() { cin.get(); cin.get(); } }l;

enum menup { Start = 0, Info = 1, Exit = 2 };
enum keys { Enter = 13, Esc = 27, Up = 72, Down = 80, Right = 77, Left = 75 };

void SetColor(WORD wAttributes) {// функция для смена цвета
	HANDLE hOUTPUT = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hOUTPUT, wAttributes);
}
// Функция для выбора позиции
void SetPos(int x, int y) {// функция для установки позиции каретки по координатам
	COORD cd;
	cd.X = x;
	cd.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cd);
}

void MenuChoose(int active);
void Intro();
void ShowMenu(int active);
void Game();


void Intro()
{
	SetPos(25, 30);
	SetColor(0x0A);
	const char* intro = { "Card game!" };
	for (int i = 0; i < 10; i++)
	{
		cout << intro[i];
		Sleep(150);
	}
	cin.get();
}

void ShowMenu(int active) {
	system("cls");
	SetPos(27, 29);
	active == menup::Start ? SetColor(0x0A) : SetColor(0x0F);
	cout << "Старт" << endl;
	SetPos(27, 30);
	active == menup::Info ? SetColor(0x0A) : SetColor(0x0F);
	cout << "Информация" << endl;
	SetPos(27, 31);
	active == menup::Exit ? SetColor(0x0A) : SetColor(0x0F);
	cout << "Выход" << endl;
	SetColor(0x0F);
}


void MenuChoose(int active) {
	switch (active) {
	case menup::Start: Game(); break;
	case menup::Info:
	{
		system("cls");
		SetPos(20, 29);//Тут я поочередно выводил все строки информации чтобы было красиво, пришлось каждому заводить новый массив и ставить новую позицию!
		char mas[] = { "Данную игру создал Маринчук.А." };
		int size = strlen(mas);
		for (int i = 0; i < size; i++)
		{
			cout << mas[i];
			Sleep(100);
		}

		SetPos(20, 30);
		char mas3[] = { "Источники которыми пользовался автор были :" };
		int size3 = strlen(mas3);
		for (int i = 0; i < size3; i++)
		{
			cout << mas3[i];
			Sleep(100);
		}

		SetPos(20, 31);
		char mas4[] = { "Интернет, а также прошлые Дз и коды." };
		int size4 = strlen(mas4);
		for (int i = 0; i < size4; i++)
		{
			cout << mas4[i];
			Sleep(100);
		}

		SetPos(20, 32);
		char mas5[] = { "Приятной игры!" };
		int size5 = strlen(mas5);
		for (int i = 0; i < size5; i++)
		{
			cout << mas5[i];
			Sleep(100);
		}

		SetPos(17, 34);
		char mas2[] = { "Нажмите Enter чтобы вернуться в меню ..." };
		int size2 = strlen(mas2);
		for (int i = 0; i < size2; i++)
		{
			cout << mas2[i];
			Sleep(100);
		}
		cin.get();
		ShowMenu(active);
		break;
	}
	case menup::Exit: exit(0); break;
	}
}

class Card
{
	string mastname;
	int masttype;
	int cardscore;
public:
	Card() :mastname(), cardscore(), masttype() {}
	Card(const string& m, int sc, int mt) :Card()
	{
		mastname = m;
		cardscore = sc;
		masttype = mt;
	}
	string GetName()const
	{
		return mastname;
	}
	int GetMasttype()const
	{
		return masttype;
	}
	int GetCardscore()const
	{
		return cardscore;
	}
	Card(const Card& obj)
	{
		this->mastname = obj.mastname;
		this->cardscore = obj.cardscore;
		this->masttype = obj.masttype;
	}
	Card& operator=(const Card& obj)
	{
		this->mastname = obj.mastname;
		this->cardscore = obj.cardscore;
		this->masttype = obj.masttype;
		return *this;
	}

	bool operator==(Card& obj)
	{
		if (this->mastname == obj.mastname && this->cardscore == obj.cardscore && this->masttype == obj.masttype)
			return true; return false;
	}
};


void Zapolnenie(int pc_count, int botc_count, Card* player_card, Card* bot_card, int ind, Card* remix_mas, Card* field, int hod, int cnt_field, int cnt_field_copy);
void Player_attack(int pc_count, int botc_count, Card* player_card, Card* bot_card, int ind, Card* remix_mas, Card* field, int hod, int cnt_field, int cnt_field_copy);
void Process(int pc_count, int botc_count, Card* player_card, Card* bot_card, int ind, Card* remix_mas, Card* field, int hod, int cnt_field, int cnt_field_copy);
void Bot_defend(int pc_count, int botc_count, Card* player_card, Card* bot_card, int ind, Card* remix_mas, Card* field, int hod, int cnt_field, int cnt_field_copy);
void Bot_attack(int pc_count, int botc_count, Card* player_card, Card* bot_card, int ind, Card* remix_mas, Card* field, int hod, int cnt_field, int cnt_field_copy);
void Player_defend(int pc_count, int botc_count, Card* player_card, Card* bot_card, int ind, Card* remix_mas, Card* field, int hod, int cnt_field, int cnt_field_copy);
void Win();
void Loose();

int main() {
	system("mode con cols=180 lines=72");
	Intro();
	setlocale(LC_ALL, "RUS");
	int active = 0;
	int key;
	ShowMenu(active);


	while (true) {
		if (_kbhit()) {
			key = _getch();//Если пользователь стоит на старте и нажимает стрелку вверх программа перекидывает его на выход и наоборот,
			switch (key) {// в противном случае она меняет ему число и через ShowMenu меняет надпись
			case keys::Up:
				active = (active == menup::Start ? menup::Exit : active - 1);
				ShowMenu(active);
				break;
			case keys::Down:
				active = (active == menup::Exit ? menup::Start : active + 1);
				ShowMenu(active);
				break;
			case keys::Enter: MenuChoose(active); break;
			case keys::Esc: exit(0); break;
			}
		}
		else {
			Sleep(1);
		}
	}
}



void Game()
{
	system("cls");
	char massiv[36][180] = {


		"         |         |  |         |  |         |  |         |  |         |  |         |         ",
		"         |         |  |         |  |         |  |         |  |         |  |         |         ",
		"         |         |  |         |  |         |  |         |  |         |  |         |         ",
		"         |_________|  |_________|  |_________|  |_________|  |_________|  |_________|         ",
		"                                                                                              ",
		"                                                                                              ",
		"                                                                                              ",
		"          _________    _________    _________     _________   _________    _________          ",
		"         |         |  |         |  |         |   |         | |         |  |         |         ",
		"         |         |  |         |  |         |   |         | |         |  |         |                                      _________ ",
		"         |         |  |         |  |         |   |         | |         |  |         |                                     |   All   |",
		"         |---------|  |---------|  |---------|   |---------| |---------|  |---------|                                     |         |",
		"         |         |  |         |  |         |   |         | |         |  |         |                                     |         |",
		"         |         |  |         |  |         |   |         | |         |  |         |                                     |         |",
		"         |_________|  |_________|  |_________|   |_________| |_________|  |_________|                                     |         |",
		"                                                                                                                          |         |",
		"                                                                                                                          |_________|",
		"                                                                                              ",
		"                                                                                              ",
		"          _________    _________    _________    _________    _________    _________    _________    _________    _________    _________  ",
		"         |    1    |  |    2    |  |    3    |  |    4    |  |    5    |  |    6    |  |    7    |  |    8    |  |    9    |  |    10   | ",
		"         |         |  |         |  |         |  |         |  |         |  |         |  |         |  |         |  |         |  |         | ",
		"         |         |  |         |  |         |  |         |  |         |  |         |  |         |  |         |  |         |  |         | ",
		" ________|_________|__|_________|__|_________|__|_________|__|_________|__|_________|__|_________|__|_________|__|_________|__|_________|_",
		"                                                                                              ",
		"                                                                                              ",
		"                                                                                              ",
		"                                                                                              "
	};
	SetPos(20, 0);
	for (int i = 0; i < 36; i++)
	{
		cout << endl;
		for (int h = 0; h < 180; h++)
		{
			cout << massiv[i][h];
		}
	}
	cin.get();

	int ind = 36;
	Card C1("6 Ч ", 1, 6);
	Card C2("7 Ч ", 1, 7);
	Card C3("8 Ч ", 1, 8);
	Card C4("9 Ч ", 1, 9);
	Card C5("10 Ч ", 1, 10);
	Card C6("Валет Ч ", 1, 11);
	Card C7("Дама Ч ", 1, 12);
	Card C8("Король Ч ", 1, 13);
	Card C9("Туз Ч ", 1, 14);
	Card C10("6 П ", 2, 6);
	Card C11("7 П ", 2, 7);
	Card C12("8 П ", 2, 8);
	Card C13("9 П ", 2, 9);
	Card C14("10 П ", 2, 10);
	Card C15("Валет П ", 2, 11);
	Card C16("Дама П ", 2, 12);
	Card C17("Король П ", 2, 13);
	Card C18("Туз П ", 2, 14);
	Card C19("6 К ", 3, 6);
	Card C20("7 К ", 3, 7);
	Card C21("8 К ", 3, 8);
	Card C22("9 К ", 3, 9);
	Card C23("10 К ", 3, 10);
	Card C24("Валет К ", 3, 11);
	Card C25("Дама К ", 3, 12);
	Card C26("Король К ", 3, 13);
	Card C27("Туз К ", 3, 14);
	Card C28("6 Б ", 4, 6);
	Card C29("7 Б ", 4, 7);
	Card C30("8 Б ", 4, 8);
	Card C31("9 Б ", 4, 9);
	Card C32("10 Б ", 4, 10);
	Card C33("Валет Б ", 4, 11);
	Card C34("Дама Б ", 4, 12);
	Card C35("Король Б ", 4, 13);
	Card C36("Туз Б ", 4, 14);

	Card* mas = new Card[ind + 1];

	mas[1] = C1;
	mas[2] = C2;
	mas[3] = C3;
	mas[4] = C4;
	mas[5] = C5;
	mas[6] = C6;
	mas[7] = C7;
	mas[8] = C8;
	mas[9] = C9;
	mas[10] = C10;
	mas[11] = C11;
	mas[12] = C12;
	mas[13] = C13;
	mas[14] = C14;
	mas[15] = C15;
	mas[16] = C16;
	mas[17] = C17;
	mas[18] = C18;
	mas[19] = C19;
	mas[20] = C20;
	mas[21] = C21;
	mas[22] = C22;
	mas[23] = C23;
	mas[24] = C24;
	mas[25] = C25;
	mas[26] = C26;
	mas[27] = C27;
	mas[28] = C28;
	mas[29] = C29;
	mas[30] = C30;
	mas[31] = C31;
	mas[32] = C32;
	mas[33] = C33;
	mas[34] = C34;
	mas[35] = C35;
	mas[36] = C36;

	Card* remix_mas = new Card[ind + 1];
	Card time;
	for (int i = 1; i <= 36; i++)
	{
		int random = rand() % ind;
		if (random == 0) { random++; };
		time = mas[random];
		mas[random] = mas[ind];
		mas[ind] = time;
		remix_mas[i] = mas[ind];
		ind = ind - 1;
	}

	ind = 36;
	/*for (int i = 1; i <= 36; i++)
	{
	cout << remix_mas[i].GetName() << endl;
	}*/

	SetPos(126, 14);
	cout << ind << endl;
	cin.get();
	int pc_count = 1;
	int botc_count = 1;
	Card* player_card = new Card[7];
	Card* bot_card = new Card[7];
	int hod = 0;
	Card* field = new Card[6];
	int cnt_field = 0;
	int cnt_field_copy = 1;
	/*int x2 = -2;
	for (int i = 0; i <= 6; i++)
	{
	SetPos(x2, 3);
	cout << bot_card[i].GetName() << endl;
	x2 = x2 + 13;
	}*/
	Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
	//	Zapolnenie(pc_count, botc_count, player_card, bot_card, ind, remix_mas,hod);

}

void Zapolnenie(int pc_count, int botc_count, Card* player_card, Card* bot_card, int ind, Card* remix_mas, Card* field, int hod, int cnt_field, int cnt_field_copy)
{


	for (int i = pc_count; i <= 6; i++)
	{

		int pc_count_copy = pc_count;
		pc_count++;
		Card* player_card_copy = new Card[pc_count];
		for (int j = 0; j < pc_count_copy; j++)
		{
			player_card_copy[j] = player_card[j];
		}
		player_card_copy[pc_count - 1] = remix_mas[ind];
		ind--;
		delete[]player_card;
		player_card = new Card[pc_count];
		for (int j = 0; j < pc_count; j++)
		{
			player_card[j] = player_card_copy[j];
		}
	}

	for (int i = botc_count; i < 6; i++)
	{
		int botc_count_copy = botc_count;
		botc_count++;
		Card* bot_card_copy = new Card[botc_count];
		for (int j = 0; j < botc_count_copy; j++)
		{
			bot_card_copy[j] = bot_card[j];
		}
		bot_card_copy[botc_count - 1] = remix_mas[ind];
		ind--;
		delete[]bot_card;
		bot_card = new Card[botc_count];
		for (int j = 0; j < botc_count; j++)
		{
			bot_card[j] = bot_card_copy[j];
		}
	}

	if (ind >= 0)
	{
		SetPos(125, 14);
		cout << "    " << endl;
		SetPos(126, 14);
		cout << ind << endl;
	}
	else
	{
		SetPos(125, 14);
		cout << "      " << endl;
		SetPos(126, 14);
		cout << "0" << endl;
	}

	int x = -2;
	for (int i = 0; i < pc_count; i++)
	{
		SetPos(x, 22);
		cout << "          " << endl;
		SetPos(x, 22);
		cout << player_card[i].GetName() << endl;
		x = x + 13;
	}
	switch (hod)
	{
	case 0:
		Player_attack(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy); break;
	case 2:
		Bot_attack(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy); break;
	}
}



void Process(int pc_count, int botc_count, Card* player_card, Card* bot_card, int ind, Card* remix_mas, Card* field, int hod, int cnt_field, int cnt_field_copy)
{
	bool isExit = true;
	while (isExit)
	{
		switch (hod)
		{
		case 0:
			Zapolnenie(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
			Player_attack(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
		case 1:
			Bot_defend(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
		case 2:
			Zapolnenie(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
			Bot_attack(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
		case 3:
			Player_defend(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
		}
	}
}

void Player_attack
(int pc_count,
	int botc_count,
	Card* player_card,
	Card* bot_card,
	int ind,
	Card* remix_mas,
	Card* field,
	int cnt_field,
	int hod,
	int cnt_field_copy
)
{////////////////////////////////////////////////////////////////////check

	cnt_field = 0;
	field = new Card[6];
	int choose;
	char yes_no;//yes no
	bool end = true;
	Card empty("        ", 0, 0);
	while (end)
	{
		SetPos(2, 26);
		cout << "Введите номер вашей карты" << endl;
		SetPos(2, 28);
		cin >> choose;
		SetPos(2, 28);
		cout << "   " << endl;
		SetPos(2, 26);
		cout << "                                                " << endl;
		if (choose < pc_count)
		{
			end = false;
			break;
		}
		else
		{
			SetPos(2, 26);
			cout << "В вашем распоряжении такого колличества кaрт нет" << endl;
			Sleep(800);
			SetPos(2, 26);
			cout << "                                                       " << endl;
		}
	}
	field[0] = player_card[choose];
	cnt_field++;
	int x = 12;
	SetPos(x, 14);
	cout << field[0].GetName() << endl;
	int h = 1;
	for (int i = 0; i < pc_count; i++)
	{
		if (player_card[i].GetMasttype() == player_card[choose].GetMasttype())
		{
			if (player_card[i].GetName() != player_card[choose].GetName())
			{
				SetPos(2, 26);
				cout << "У вас есть еще одна схожая карта, подкидываем? Y-да N-нет" << endl;
				SetPos(2, 28);
				cin >> yes_no;
				SetPos(2, 28);
				cout << "   " << endl;
				SetPos(2, 26);
				cout << "                                                                               " << endl;
				if (yes_no == 'Y' || yes_no == 'y')
				{
					SetPos(2, 26);
					cout << "Окей, подкидываем" << endl;
					Sleep(800);
					SetPos(2, 26);
					cout << "                     " << endl;
					field[h] = player_card[i];
					cnt_field++;
					x = x + 12;
					SetPos(x, 14);
					cout << field[h].GetName();
					h = h + 1;


					swap(player_card[i], player_card[pc_count - 1]);
					player_card[pc_count - 1] = empty;

					int c = -2;
					for (int i = 0; i < pc_count; i++)
					{
						SetPos(c, 22);
						cout << "          " << endl;
						SetPos(c, 22);
						cout << player_card[i].GetName() << endl;
						c = c + 13;
					}
					pc_count--;
					Card* player_card_copy = new Card[pc_count];
					for (int j = 0; j < pc_count; j++)
					{
						player_card_copy[j] = player_card[j];
					}
					delete[]player_card;
					player_card = new Card[pc_count];
					for (int j = 0; j < pc_count; j++)
					{
						player_card[j] = player_card_copy[j];
					}
				}
				else if (yes_no == 'N' || yes_no == 'n')
				{
					SetPos(2, 26);
					cout << "Окей, не подкидываем" << endl;
					Sleep(800);
					SetPos(2, 26);
					cout << "                              " << endl;
				}
				else
				{
					SetPos(2, 26);
					cout << "Вы не туда нажали, не подкидываем" << endl;
					Sleep(800);
					SetPos(2, 26);
					cout << "                                      " << endl;
				}
			}
		}
	}

	swap(player_card[choose], player_card[pc_count - 1]);
	player_card[pc_count - 1] = empty;

	int y = -2;
	for (int i = 0; i < pc_count; i++)
	{
		SetPos(y, 22);
		cout << player_card[i].GetName() << endl;
		y = y + 13;
	}
	pc_count--;
	Card* player_card_copy = new Card[pc_count];
	for (int j = 0; j < pc_count; j++)
	{
		player_card_copy[j] = player_card[j];
	}
	delete[]player_card;
	player_card = new Card[pc_count];
	for (int j = 0; j < pc_count; j++)
	{
		player_card[j] = player_card_copy[j];
	}
	hod = 1;
	SetPos(2, 26);
	cout << "Нажмите Enter для завершения хода" << endl;
	cin.get();
	SetPos(2, 26);
	cout << "                                     " << endl;
	Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
}

////////////////////////////////////////////////////////////////////////////////// Бот отбивает
void Bot_defend
(int pc_count,
	int botc_count,
	Card* player_card,
	Card* bot_card,
	int ind,
	Card* remix_mas,
	Card* field,
	int hod,
	int cnt_field,
	int cnt_field_copy
)
{
	int defend_cnt = 0;
	int all_cnt = 1;
	Card* allout = new Card[all_cnt];
	////////////////////////////////////////////////////////////////////////////////// Механизм логики бота(он выбирает карты которыми может походить и записывает их в массив)
	for (int h = 0; h <= cnt_field; h++)
	{
		int mas = 1;
		Card* defend_card = new Card[mas];
		for (int i = 0; i < botc_count; i++)
		{
			if (field[h].GetCardscore() == bot_card[i].GetCardscore() && field[h].GetMasttype() < bot_card[i].GetMasttype())
			{
				int mas_copy = mas;
				defend_card[mas - 1] = bot_card[i];
				mas++;
				Card* temp = new Card[mas];
				for (int l = 0; l < mas_copy; l++)
				{
					temp[l] = defend_card[l];
				}
				delete[]defend_card;
				defend_card = new Card[mas];
				for (int u = 0; u < mas; u++)
				{
					defend_card[u] = temp[u];
				}
			}
		}
		////////////////////////////////////////////////////////////////////////////////// Изначально массив равен 1 и он проверяет(если массив не пустой мы выбираем рандомное значение и заполняем в массив отбивания)
		if (mas != 1)
		{
			int g = rand() % (mas - 1);
			int copy_all_cnt = all_cnt;
			//cout << "g " <<g<< endl;
			Card* temp_allout = new Card[all_cnt];
			for (int n = 0; n < all_cnt; n++)
			{
				temp_allout[n] = allout[n];
			}
			all_cnt++;
			delete[]allout;
			allout = new Card[all_cnt];
			for (int n = 0; n < copy_all_cnt; n++)
			{
				allout[n] = temp_allout[n];
			}
			allout[all_cnt - 1] = defend_card[g];
			defend_cnt++;
		}
	}
	////////////////////////////////////////////////////////////////////////////////// проверка(если.1 массив с ответами , смотреть выше,не равен картам которые нужно отбить, мы забираем)
	if (defend_cnt != cnt_field)
	{
		SetPos(2, 26);
		cout << "Бот забирает" << endl;
		Sleep(1200);
		SetPos(2, 26);
		cout << "                 " << endl;
		for (int q = 0; q <= cnt_field; q++)
		{
			int copy_bcount = botc_count;
			botc_count++;
			Card* bot_copy = new Card[botc_count];
			for (int w = 0; w < copy_bcount; w++)
			{
				bot_copy[w] = bot_card[w];
			}
			bot_copy[botc_count - 1] = field[q];
			delete[]bot_card;
			bot_card = new Card[botc_count];
			for (int w = 0; w < botc_count; w++)
			{
				bot_card[w] = bot_copy[w];
			}
		}
		////////////////////////////////////////////////////////////////////////////////// Ход нужно проверить(пострадал после проверки других функций)
		hod = 0;
		int n = 12;
		for (int k = 0; k < cnt_field; k++)
		{
			SetPos(n, 14);
			n = n + 12;
			cout << "          " << endl;
		}
		//////////////////////////////////////////////////////////////////////////////////////победа на 10
		if (botc_count > 10)
		{
			Win();
		}
		SetPos(2, 26);
		cout << "Нажмите Enter для завершения хода" << endl;
		cin.get();
		SetPos(2, 26);
		cout << "                                     " << endl;
		Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
	}
	////////////////////////////////////////////////////////////////////////////////// В другом случае бот отбивает (смотреть если.1)
	SetPos(2, 26);
	cout << "Бот Отбивает" << endl;
	Sleep(1200);
	SetPos(2, 26);
	cout << "               " << endl;
	int x = 0;
	///////////////////////////////////////////////////////////////////////////////// Вывод, который не хочет работать
	for (int k = 0; k < all_cnt; k++)
	{
		SetPos(x, 10);
		cout << allout[k].GetName() << endl;
		x = x + 12;
	}
	////////////////////////////////////////////////////////////////////////////////// Удаление карт, которыми мы ходили
	for (int i = 0; i < all_cnt; i++)
	{
		for (int j = 0; j < botc_count; j++)
		{
			if (allout[i] == bot_card[j])
			{
				if (bot_card[j] == bot_card[botc_count - 1])
				{
					int bot_count_copy = botc_count;
					botc_count--;
					Card* copy_bot_card = new Card[botc_count];
					for (int h = 0; h < botc_count; h++)
					{
						copy_bot_card[h] = bot_card[h];
					}
					delete[]bot_card;
					bot_card = new Card[botc_count];
					for (int h = 0; h < botc_count; h++)
					{
						bot_card[h] = copy_bot_card[h];
					}
				}
				else
				{
					swap(bot_card[j], bot_card[botc_count - 1]);
					int bot_count_copy = botc_count;
					botc_count--;
					Card* copy_bot_card = new Card[botc_count];
					for (int h = 0; h < botc_count; h++)
					{
						copy_bot_card[h] = bot_card[h];
					}
					delete[]bot_card;
					bot_card = new Card[botc_count];
					for (int h = 0; h < botc_count; h++)
					{
						bot_card[h] = copy_bot_card[h];
					}
				}
			}
		}
	}
	hod = 2;
	SetPos(2, 26);
	cout << "Нажмите Enter для завершения хода" << endl;
	cin.get();
	SetPos(2, 26);
	cout << "                                     " << endl;
	int otb = 12;
	for (int k = 0; k < cnt_field; k++)
	{
		SetPos(otb, 14);
		cout << "          " << endl;
		SetPos(otb, 10);
		cout << "          " << endl;
		otb = otb + 12;

	}
	Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
}


////////////////////////////////////////////////////////////////////////////////// Бот ходит
void Bot_attack
(int pc_count,
	int botc_count,
	Card* player_card,
	Card* bot_card,
	int ind,
	Card* remix_mas,
	Card* field,
	int cnt_field,
	int hod,
	int cnt_field_copy
)
{
	/*int g = 2;
	for (int i = 0; i < botc_count; i++)
	{
	SetPos(g, 3);
	cout << bot_card[i].GetName() << endl;
	g = g + 12;
	}*/
	////////////////////////////////////////////////////////////////////////////////// бот кидает рандомную карту и записывает в массив field
	delete[]field;
	cnt_field = 1;
	field = new Card[cnt_field];
	int randcard = (rand() % 5) + 1;
	////////////////////////////////////////////////////////////////////////////////// проверка на работу рандома(убрать после доработки)
	////////////////////////////////////////////////////////////////////////////////// проверка на падание кода(надо убрать после доработки)
	field[cnt_field - 1] = bot_card[randcard];
	if (bot_card[randcard] == bot_card[botc_count - 1])
	{
		Card* bc_card_copy = new Card[botc_count];
		for (int i = 0; i < botc_count; i++)
		{
			bc_card_copy[i] = bot_card[i];
		}
		botc_count--;
		delete[]bot_card;
		bot_card = new Card[botc_count];
		for (int i = 0; i < botc_count; i++)
		{
			bot_card[i] = bc_card_copy[i];
		}
	}
	else
	{
		swap(bot_card[randcard], bot_card[botc_count - 1]);
		Card* bc_card_copy = new Card[botc_count];
		for (int i = 0; i < botc_count; i++)
		{
			bc_card_copy[i] = bot_card[i];
		}
		botc_count--;
		delete[]bot_card;
		bot_card = new Card[botc_count];
		for (int i = 0; i < botc_count; i++)
		{
			bot_card[i] = bc_card_copy[i];
		}
	}
	SetPos(2, 26);
	cout << "Бот ходит" << endl;
	Sleep(1200);
	SetPos(2, 26);
	cout << "            " << endl;
	cnt_field_copy = 1;
	////////////////////////////////////////////////////////////////////////////////// Механизм на подкидывание похожей карты
	for (int podbor = 0; podbor < botc_count; podbor++)
	{
		if (field[cnt_field - cnt_field_copy].GetName() != bot_card[podbor].GetName())
		{
			if (field[cnt_field - cnt_field_copy].GetMasttype() == bot_card[podbor].GetMasttype())
			{
				Card* tofield = new Card[cnt_field];
				for (int cmon = 0; cmon < cnt_field; cmon++)
				{
					tofield[cmon] = field[cmon];
				}
				delete[]field;
				cnt_field++;
				field = new Card[cnt_field];
				for (int cmon = 0; cmon < cnt_field - 1; cmon++)
				{
					field[cmon] = tofield[cmon];
				}
				field[cnt_field - 1] = bot_card[podbor];
				cnt_field_copy++;

				if (bot_card[podbor] == bot_card[botc_count - 1])
				{
					Card* bc_card_copy = new Card[botc_count];
					for (int i = 0; i < botc_count; i++)
					{
						bc_card_copy[i] = bot_card[i];
					}
					botc_count--;
					delete[]bot_card;
					bot_card = new Card[botc_count];
					for (int i = 0; i < botc_count; i++)
					{
						bot_card[i] = bc_card_copy[i];
					}
				}
				else
				{
					swap(bot_card[podbor], bot_card[botc_count - 1]);
					Card* bc_card_copy = new Card[botc_count];
					for (int i = 0; i < botc_count; i++)
					{
						bc_card_copy[i] = bot_card[i];
					}
					botc_count--;
					delete[]bot_card;
					bot_card = new Card[botc_count];
					for (int i = 0; i < botc_count; i++)
					{
						bot_card[i] = bc_card_copy[i];
					}
				}
			}
		}
	}
	////////////////////////////////////////////////////////////////////////////////// Вывод хода бота
	int x_bot_attack = 12;
	for (int i = 0; i < cnt_field; i++)
	{
		SetPos(x_bot_attack, 10);
		cout << field[i].GetName();
		x_bot_attack = x_bot_attack + 12;
	}
	SetPos(2, 26);
	cout << "Бот сделал ход" << endl;
	Sleep(1200);
	SetPos(2, 26);
	cout << "                 " << endl;
	x_bot_attack = 0;
	//////////////////////////////////////////////////////////////////////////////////странный момент надо персмотреть
	/*
	for (x_bot_attack = 0; x_bot_attack < cnt_field; x_bot_attack++)
	{
	SetPos(x_bot_attack, 14);
	x_bot_attack = x_bot_attack + 12;
	cout << "          " << endl;
	}
	*/
	hod = 3;
	Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
}



////////////////////////////////////////////////////////////////////////////////// Игрок отбивается
void Player_defend
(int pc_count,
	int botc_count,
	Card* player_card,
	Card* bot_card,
	int ind,
	Card* remix_mas,
	Card* field,
	int cnt_field,
	int hod,
	int cnt_field_copy
)
{

	int your_card;
	int remix_cnt_field = cnt_field - cnt_field_copy;
	for (int i = 0; i < cnt_field - remix_cnt_field; i++)
	{
		////////////////////////////////////////////////////////////////////////////      Выбираем карту
		SetPos(2, 26);
		cout << "Выберите карту чтобы отбить карту номер  " << i + 1 << endl;
		SetPos(2, 28);
		cin >> your_card;
		SetPos(2, 26);
		cout << "                                                 " << endl;
		SetPos(2, 28);
		cout << "       " << endl;
		////////////////////////////////////////////////////////////////////////////////// проверка на существование 
		if (your_card >= pc_count || your_card <= 0)
		{
			SetPos(2, 26);
			cout << "Вы выбрали несуществующую карту, будем считать что вы взяли" << endl;
			Sleep(1200);
			SetPos(2, 26);
			cout << "                                                                 " << endl;
			for (int k = 0; k < cnt_field - remix_cnt_field; k++)
			{
				int copy_pc_count = pc_count;
				Card* pc_temp = new Card[pc_count];
				for (int j = 0; j < pc_count; j++)
				{
					pc_temp[j] = player_card[j];
				}
				delete[]player_card;
				pc_count++;
				player_card = new Card[pc_count];
				for (int j = 0; j < copy_pc_count; j++)
				{
					player_card[j] = pc_temp[j];
				}
				player_card[pc_count - 1] = field[k];
			}//////////////////////////////////////////////////////////////////////////////////////проигрыш на 10
			if (pc_count > 10)
			{
				Loose();
			}
			hod = 2;
			int x = -2;
			for (int i = 0; i < pc_count; i++)
			{
				SetPos(x, 22);
				cout << "          " << endl;
				SetPos(x, 22);
				cout << player_card[i].GetName() << endl;
				x = x + 13;
			}
			delete[]field;
			cnt_field = 0;
			field = new Card[cnt_field];
			x = -1;
			for (int i = 0; i < 6; i++)
			{
				SetPos(x, 10);
				cout << "           " << endl;
				x = x + 11;
			}
			Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
		}

		////////////////////////////////////////////////////////////////////////////////// проверка на масть и значимость
		if (player_card[your_card].GetCardscore() == field[i].GetCardscore())
		{
			if (player_card[your_card].GetMasttype() > field[i].GetMasttype())
			{
				SetPos(2, 26);
				cout << "Вы отбили карту номер  " << i + 1 << endl;
				Sleep(1200);
				SetPos(2, 26);
				cout << "                            " << endl;
				int x = -2;
				for (int i = 0; i < pc_count; i++)
				{
					SetPos(x, 22);
					cout << "          " << endl;
					x = x + 13;
				}
				swap(player_card[your_card], player_card[pc_count - 1]);
				pc_count--;
				x = -2;
				for (int i = 0; i < pc_count; i++)
				{
					SetPos(x, 22);
					cout << "          " << endl;
					SetPos(x, 22);
					cout << player_card[i].GetName() << endl;
					x = x + 13;
				}
			}
			else
			{
				////////////////////////////////////////////////////////////////////////////////// В другом случае берем(если не прошел обе проверки
				SetPos(2, 26);
				cout << "Вы взяли" << endl;
				Sleep(1200);
				SetPos(2, 26);
				cout << "              " << endl;
				for (int k = 0; k < cnt_field - remix_cnt_field; k++)
				{
					int copy_pc_count = pc_count;
					Card* pc_temp = new Card[pc_count];
					for (int j = 0; j < pc_count; j++)
					{
						pc_temp[j] = player_card[j];
					}
					delete[]player_card;
					pc_count++;
					player_card = new Card[pc_count];
					for (int j = 0; j < copy_pc_count; j++)
					{
						player_card[j] = pc_temp[j];
					}
					player_card[pc_count - 1] = field[k];
				}
				if (pc_count > 10)
				{
					Loose();
				}
				hod = 2;
				int x = -2;
				for (int i = 0; i < pc_count; i++)
				{
					SetPos(x, 22);
					cout << "          " << endl;
					SetPos(x, 22);
					cout << player_card[i].GetName() << endl;
					x = x + 13;
				}
				delete[]field;
				cnt_field = 0;
				field = new Card[cnt_field];
				x = -1;
				for (int i = 0; i < 6; i++)
				{
					SetPos(x, 10);
					cout << "           " << endl;
					x = x + 11;
				}
				Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
			}
		}
		////////////////////////////////////////////////////////////////////////////////// берем(если не прошел проверку на масть
		else
		{
			SetPos(2, 26);
			cout << "Вы взяли" << endl;
			Sleep(1200);
			SetPos(2, 26);
			cout << "         " << endl;
			for (int k = 0; k < cnt_field - remix_cnt_field; k++)
			{
				int copy_pc_count = pc_count;
				Card* pc_temp = new Card[pc_count];
				for (int j = 0; j < pc_count; j++)
				{
					pc_temp[j] = player_card[j];
				}
				delete[]player_card;
				pc_count++;
				player_card = new Card[pc_count];
				for (int j = 0; j < copy_pc_count; j++)
				{
					player_card[j] = pc_temp[j];
				}
				player_card[pc_count - 1] = field[k];
			}
			if (pc_count > 10)
			{
				Loose();
			}
			hod = 2;
			int x = -2;
			for (int i = 0; i < pc_count; i++)
			{
				SetPos(x, 22);
				cout << "          " << endl;
				SetPos(x, 22);
				cout << player_card[i].GetName() << endl;
				x = x + 13;
			}
			x = -1;
			for (int i = 0; i < 6; i++)
			{
				SetPos(x, 10);
				cout << "           " << endl;
				x = x + 11;
			}
			Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
		}
	}
	////////////////////////////////////////////////////////////////////////////////// Выход после цикла, если все отбил
	int x = -1;
	for (int i = 0; i < 6; i++)
	{
		SetPos(x, 10);
		cout << "           " << endl;
		x = x + 11;
	}
	delete[]field;
	cnt_field = 0;
	field = new Card[cnt_field];
	hod = 0;
	Process(pc_count, botc_count, player_card, bot_card, ind, remix_mas, field, hod, cnt_field, cnt_field_copy);
}

void Win()
{
	system("cls");
	SetPos(115, 14);
	cout << "Congratulations! Вы выйграли! У бота больше 10 карт" << endl;
	ofstream filecard("Card.txt");
	filecard << "Вы победили в прошлой игре" << endl;
	SetPos(115, 18);
	cout << "Нажмите Enter чтобы выйти..." << endl;
	cin.ignore();
	cin.get();
	exit(0);
}

void Loose()
{
	system("cls");
	SetPos(100, 14);
	cout << "К сожалению вы проиграли! у вас больше 10 карт" << endl;
	ofstream filecard("Card.txt");
	filecard << "Вы проиграли в прошлой игре" << endl;
	SetPos(100, 18);
	cout << "Нажмите Enter чтобы выйти..." << endl;
	cin.ignore();
	cin.get();
	exit(0);
}

/*
SetPos table

(2,26)-(2,47)
(126,14)-(126,25)
(2,28)-(2,49)
(x,22)-(x,43)
(x,14)-(x,25)
*/
