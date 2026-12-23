#include "Autorization.hpp"

#include <ctime>
#include <cstdlib>

void Start()
{
	srand(static_cast<unsigned int>(time(NULL)));
	while (true)
	{
		if (login())
		{
			if (currentStatus == L"SuperAdmin")
			{
				ChooseStorage();
				SuperAdminMenu();
			}
			else if (currentStatus == L"Admin")
			{
				CreateStorage();
				AdminMenu();
			}
			else if (currentStatus == L"User")
			{
				CreateStorage();
				UserMenu();
			}
			else
			{
				std::wcerr << L"\n\n_CURRENT_STATUS_LOGIN_ERROR_\n\n";
			}
		}
		else
		{
			std::wcout << L"Всего доброго\n";
			Sleep(1500);
			break;
		}
	}
}

bool login()
{
	std::wstring login, pass;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\n\t\t\tДобро пожаловать!\n\n\n";
		std::wcout << L"Введите логин или \"exit\" для выхода: ";
		Getline(login);
		if (login == L"exit" || login == L"Exit")
		{
			return false;
		}
		else
		{
			std::wcout << L"Введите пароль: ";
			Getline(pass);
			for (size_t i = 0; i < userSize; i++)
			{
				if (login == loginArr[i] && pass == passArr[i])
				{
					std::wcout << L"Добро пожаловать, " << loginArr[i] << L"\n";
					std::wcout << L"Ваш уровень доступа: " << StatusArr[i] << L"\n";
					currentId = userId[i];
					currentStatus = StatusArr[i];
					Sleep(1500);
					return true;
				}
			}
			std::wcout << L"Неверный логин или пароль, повторите попытку\n\n";
			Sleep(1500);
		}
	}

	return false;
}

bool Logout()
{
	std::wstring choose;
	while (true)
	{
		system("cls");
		std::wcout << L"Для подтверждения выхода введите свой пароль или \"exit\" для возврата в меню: ";
		Getline(choose);
		if (choose == L"exit" || choose == L"Exit")
		{
			return false;
		}
		else if (choose == passArr[currentId] || choose == passArr[0])
		{
			return true;
		}
		else
		{
			Err();
		}
	}
}

static void ShowStorageAction()
{
	ShowStorage();
	system("pause");
}

static void SellingAction() { if (sizeSt > 0) { Selling(); } else { Err(); } }
static void AddProductAction() { if (sizeSt > 0) { AddProduct(); } else { Err(); } }
static void RemoveProductAction() { if (sizeSt > 0) { RemoveProduct(); } else { Err(); } }
static void ChangePriceAction() { if (sizeSt > 0) { ChangePrice(); } else { Err(); } }

static void RunMenu(const std::wstring* titles, const MenuAction* actions, size_t count)
{
	std::wstring choose;
	while (true)
	{
		system("cls");

		for (size_t i = 0; i < count; i++)
		{
			std::wcout << i + 1 << L". " << titles[i] << L"\n";
		}
		std::wcout << L"0. Выход\n\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"0")
		{
			if (Logout())
			{
				return;
			}
		}
		else if (choose.size() == 1 && choose[0] >= L'1' && static_cast<size_t>(choose[0] - L'0') <= count)
		{
			size_t index = static_cast<size_t>(choose[0] - L'0') - 1;
			actions[index]();
		}
		else
		{
			Err();
		}
	}
}

void SuperAdminMenu()
{
	const std::wstring titles[] =
	{
		L"Начать продажи",
		L"Посмотреть склад",
		L"Пополнить склад",
		L"Списать товары",
		L"Изменить цены",
		L"Редактировать склад",
		L"Редактировать сотрудников",
		L"Отчёт о прибыли"
	};

	const MenuAction actions[] =
	{
		SellingAction,
		ShowStorageAction,
		AddProductAction,
		RemoveProductAction,
		ChangePriceAction,
		ChangeStorage,
		ChangeAccounts,
		ShowIncome
	};

	static_assert(sizeof(titles) / sizeof(titles[0]) == sizeof(actions) / sizeof(actions[0]),
		"Количество названий и функций в меню должно совпадать");

	RunMenu(titles, actions, sizeof(actions) / sizeof(actions[0]));
}

void AdminMenu()
{
	const std::wstring titles[] =
	{
		L"Начать продажи",
		L"Посмотреть склад",
		L"Пополнить склад",
		L"Списать товары",
		L"Редактировать сотрудников",
		L"Отчёт о прибыли"
	};

	const MenuAction actions[] =
	{
		SellingAction,
		ShowStorageAction,
		AddProductAction,
		RemoveProductAction,
		ChangeAccounts,
		ShowIncome
	};

	static_assert(sizeof(titles) / sizeof(titles[0]) == sizeof(actions) / sizeof(actions[0]),
		"Количество названий и функций в меню должно совпадать");

	RunMenu(titles, actions, sizeof(actions) / sizeof(actions[0]));
}

void UserMenu()
{
	const std::wstring titles[] =
	{
		L"Начать продажи",
		L"Посмотреть склад",
		L"Отчёт о прибыли"
	};

	const MenuAction actions[] =
	{
		SellingAction,
		ShowStorageAction,
		ShowIncome
	};

	static_assert(sizeof(titles) / sizeof(titles[0]) == sizeof(actions) / sizeof(actions[0]),
		"Количество названий и функций в меню должно совпадать");

	RunMenu(titles, actions, sizeof(actions) / sizeof(actions[0]));
}
