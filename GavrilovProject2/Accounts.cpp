#include "Accounts.hpp"

size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;

std::wstring* loginArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
std::wstring* passArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
std::wstring* StatusArr = new std::wstring[userSize]{ L"SuperAdmin", L"Admin", L"User" };
size_t* userId = new size_t[userSize]{ 0, 1, 2 };

size_t maxLogin = 12;
size_t minLogin = 5;
size_t maxPass = 16;
size_t minPass = 8;

double* salesArr = new double[userSize]{};
double* fineArr = new double[userSize]{};

std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;
bool isSetCreated = false;

void ShowUsers(int mode)
{
	system("cls");

	std::wcout << L"ID\t" << std::left << std::setw(maxLogin + 2) << L"Логин";
	if (mode == 0)
	{
		std::wcout << std::setw(maxPass + 2) << L"Пароль";
	}
	std::wcout << std::setw(14) << L"Роль" << std::setw(16) << L"Продажи" << L"Штрафы\n\n";

	for (size_t i = 0; i < userSize; i++)
	{
		std::wcout << userId[i] << L"\t" << std::left << std::setw(maxLogin + 2) << loginArr[i];
		if (mode == 0)
		{
			std::wcout << std::setw(maxPass + 2)
				<< (currentStatus == L"SuperAdmin" ? passArr[i] : std::wstring(L"********"));
		}
		std::wcout << std::setw(14) << StatusArr[i] << std::fixed << std::setprecision(2)
			<< std::setw(16) << salesArr[i] << fineArr[i] << L"\n";
	}

	std::wcout << L"\n\n";
}

void ChangeAccounts()
{
	if (!isSetCreated)
	{
		CreateSet();
	}

	std::wstring choose;
	while (true)
	{
		system("cls");

		std::wcout << L"Редактирование учётных записей\n";
		std::wcout << L"1 - Создать новый аккаунт\n";
		std::wcout << L"2 - Показать всех сотрудников\n";
		std::wcout << L"3 - Изменить пароль\n";
		std::wcout << L"4 - Изменить уровни доступа\n";
		std::wcout << L"5 - Редактировать штрафы сотрудников\n";
		std::wcout << L"6 - Удалить аккаунт\n";
		std::wcout << L"0 - Выход\n\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateNewAccounts();
		}
		else if (choose == L"2")
		{
			ShowUsers();
			system("pause");
		}
		else if (choose == L"3")
		{
			ChangePass();
		}
		else if (choose == L"4")
		{
			ChangeStatus();
		}
		else if (choose == L"5")
		{
			ChangeFine();
		}
		else if (choose == L"6")
		{
			DeleteAccount();
		}
		else if (choose == L"0")
		{
			std::wcout << L"\nВыход\n";
			Sleep(1500);
			return;
		}
		else
		{
			Err();
		}
	}
}

void CreateNewAccounts()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;

	while (true)
	{
		system("cls");

		std::wcout << L"Введите логин для нового пользователя или \"exit\" для выхода: ";
		Getline(chooseLogin);
		if (chooseLogin == L"exit" || chooseLogin == L"Exit")
		{
			std::wcout << L"Отмена создания учётной записи\n\n";
			Sleep(1500);
			return;
		}
		if (CheckLogin(chooseLogin))
		{
			break;
		}
	}

	while (true)
	{
		system("cls");

		std::wcout << L"Введите новый пароль или \"exit\" для выхода: ";
		Getline(choosePass);
		if (choosePass == L"exit" || choosePass == L"Exit")
		{
			std::wcout << L"Отмена создания учётной записи\n\n";
			Sleep(1500);
			return;
		}
		if (CheckPass(choosePass))
		{
			break;
		}
	}

	while (true)
	{
		system("cls");

		std::wcout << L"Выберите роль для нового пользователя или введите \"exit\" для выхода\n\n";
		std::wcout << L"1 - Сотрудник\n";
		std::wcout << L"2 - Администратор\n\n";
		std::wcout << L"Ввод: ";
		Getline(choose);
		if (choose == L"exit" || choose == L"Exit")
		{
			std::wcout << L"Отмена создания учётной записи\n\n";
			Sleep(1500);
			return;
		}
		if (choose == L"1")
		{
			chooseStatus = L"User";
			break;
		}
		else if (choose == L"2")
		{
			std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
			Getline(choose);
			if (choose == passArr[0])
			{
				chooseStatus = L"Admin";
				break;
			}
			else
			{
				Err();
			}
		}
		else
		{
			Err();
		}
	}

	while (true)
	{
		system("cls");
		std::wcout << L"Логин: " << chooseLogin << L"\n";
		std::wcout << L"Пароль: " << choosePass << L"\n";
		std::wcout << L"Роль: " << chooseStatus << L"\n\n";
		std::wcout << L"Подтвердить?\n1 - Да\n2 - Отмена\n\nВвод: ";
		Getline(choose);
		if (choose == L"1")
		{
			std::wcout << L"Создание пользователя";
			for (size_t i = 0; i < 3; i++)
			{
				Sleep(650);
				std::wcout << L" .";
			}
			Sleep(650);

			ArrPushBack(userId, userSize);
			ArrPushBack(loginArr, userSize);
			ArrPushBack(passArr, userSize);
			ArrPushBack(StatusArr, userSize);
			ArrPushBack(fineArr, userSize);
			ArrPushBack(salesArr, userSize);
			userSize++;

			userId[userSize - 1] = userSize - 1;
			loginArr[userSize - 1] = chooseLogin;
			passArr[userSize - 1] = choosePass;
			StatusArr[userSize - 1] = chooseStatus;
			fineArr[userSize - 1] = 0.0;
			salesArr[userSize - 1] = 0.0;

			std::wcout << L"\n\nУчётная запись создана\n\n";
			Sleep(1500);
			break;
		}
		else if (choose == L"2")
		{
			std::wcout << L"\nОтмена создания учётной записи\n\n";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}
	}
}

bool CheckLogin(const std::wstring& login)
{
	if (login.size() < minLogin || login.size() > maxLogin)
	{
		std::wcout << L"Ошибка длины логина! Допустимо от " << minLogin << L" до " << maxLogin << L" символов\n\n";
		Sleep(1500);
		return false;
	}
	if (!IsNotSame(login, loginArr, userSize))
	{
		std::wcout << L"Такой пользователь уже создан\n\n";
		Sleep(1500);
		return false;
	}

	int letterCount = 0;
	for (size_t i = 0; i < login.size(); i++)
	{
		if (!loginSymbols.count(login[i]))
		{
			std::wcout << L"Некорректные символы в логине\nДопустимые символы: A-Z, a-z, 0-9\n\n";
			Sleep(1400);
			return false;
		}
		if (login[i] < L'0' || login[i] > L'9')
		{
			letterCount++;
		}
	}
	if (letterCount >= 4)
	{
		return true;
	}
	else
	{
		std::wcout << L"Слишком мало букв! Минимум 4 буквы верхнего или нижнего регистра\n\n";
		Sleep(1600);
		return false;
	}
}

bool CheckPass(const std::wstring& pass)
{
	if (pass.size() < minPass || pass.size() > maxPass)
	{
		std::wcout << L"Ошибка длины пароля! Допустимо от " << minPass << L" до " << maxPass << L" символов\n\n";
		Sleep(1500);
		return false;
	}
	if (!IsNotSame(pass, passArr, userSize))
	{
		std::wcout << L"Такой пароль уже используется\n\n";
		Sleep(1500);
		return false;
	}

	int symbolCount = 0, letterCount = 0, letterCapCount = 0, numberCount = 0;

	for (size_t i = 0; i < pass.size(); i++)
	{
		if (!passSymbols.count(pass[i]))
		{
			std::wcout << L"Некорректные символы в пароле\nДопустимые символы: A-Z, a-z, 0-9 и специальные символы\n\n";
			Sleep(1400);
			return false;
		}
		if (pass[i] >= L'0' && pass[i] <= L'9')
		{
			numberCount++;
		}
		else if (pass[i] >= L'A' && pass[i] <= L'Z')
		{
			letterCapCount++;
		}
		else if (pass[i] >= L'a' && pass[i] <= L'z')
		{
			letterCount++;
		}
		else
		{
			symbolCount++;
		}
	}

	if (symbolCount > 0 && letterCount >= 4 && letterCapCount >= 1 && numberCount >= 2)
	{
		return true;
	}
	else
	{
		std::wcout << L"Некорректный пароль! Минимальные требования:\n";
		std::wcout << L"Цифры - 2 и более\n";
		std::wcout << L"Нижний регистр буквы - 4 и более\n";
		std::wcout << L"Верхний регистр букв - 1 и более\n";
		std::wcout << L"Специальные символы - 1 и более\n\n";
		Sleep(1600);
		return false;
	}
}

void CreateSet()
{
	for (wchar_t i = L'0'; i <= L'9'; i++)
	{
		loginSymbols.insert(i);
		passSymbols.insert(i);
	}
	for (wchar_t i = L'A'; i <= L'Z'; i++)
	{
		loginSymbols.insert(i);
		passSymbols.insert(i);
	}
	for (wchar_t i = L'a'; i <= L'z'; i++)
	{
		loginSymbols.insert(i);
		passSymbols.insert(i);
	}
	for (wchar_t i = L'!'; i <= L'~'; i++)
	{
		passSymbols.insert(i);
	}
	isSetCreated = true;
}

void ChangePass()
{
	std::wstring chooseId, choose, currentPass, newPass, verifyPass;
	size_t id = 0;

	if (currentStatus != L"SuperAdmin" && currentStatus != L"Admin")
	{
		std::wcout << L"У вас недостаточно полномочий\n\n";
		Sleep(1200);
		return;
	}
	const size_t minId = (currentStatus == L"SuperAdmin") ? 0 : 1;

	while (true)
	{
		ShowUsers(currentStatus == L"SuperAdmin" ? 0 : 1);

		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена смены пароля\n\n";
			Sleep(1500);
			return;
		}
		if (!IsNumber(chooseId))
		{
			continue;
		}
		id = std::stoul(chooseId);
		if (id < minId || id >= userSize)
		{
			Err();
			continue;
		}

		system("cls");
		std::wcout << L"Смена пароля пользователя: " << loginArr[id] << L"\n\n";
		std::wcout << L"Введите текущий пароль или \"exit\" для отмены: ";
		Getline(currentPass);
		if (currentPass == L"exit" || currentPass == L"Exit")
		{
			std::wcout << L"Отмена смены пароля\n\n";
			Sleep(1500);
			continue;
		}
		if (currentPass != passArr[id])
		{
			std::wcout << L"Неверный текущий пароль\n\n";
			Sleep(1500);
			continue;
		}
		std::wcout << L"Введите новый пароль: ";
		Getline(newPass);
		if (!CheckPass(newPass))
		{
			continue;
		}
		std::wcout << L"Повторите новый пароль: ";
		Getline(verifyPass);
		if (newPass != verifyPass)
		{
			std::wcout << L"Пароли не совпадают\n\n";
			Sleep(1500);
			continue;
		}

		while (true)
		{
			system("cls");
			std::wcout << passArr[id] << L" -----> " << newPass << L"\n\n";
			std::wcout << L"Подтвердите\n1 - Да\n2 - Нет\n\nВвод: ";
			Getline(choose);
			if (choose == L"1")
			{
				passArr[id] = newPass;
				std::wcout << L"Успешное изменение пароля\n\n";
				Sleep(1500);
				break;
			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена изменения пароля\n";
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}
		}
	}
}

void ChangeStatus()
{
	std::wstring chooseId, choose, chooseStatus;
	size_t id = 0;

	if (currentStatus != L"SuperAdmin")
	{
		std::wcout << L"У вас недостаточно полномочий\n\n";
		Sleep(1200);
		return;
	}

	while (true)
	{
		ShowUsers(1);
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена смены роли\n\n";
			Sleep(1500);
			return;
		}
		if (!IsNumber(chooseId))
		{
			continue;
		}
		id = std::stoul(chooseId);
		if (id < 1 || id >= userSize)
		{
			Err();
			continue;
		}

		while (true)
		{
			system("cls");

			std::wcout << L"Смена роли пользователя: " << loginArr[id] << L" (сейчас: " << StatusArr[id] << L")\n\n";
			std::wcout << L"1 - Сотрудник\n";
			std::wcout << L"2 - Администратор\n\n";
			std::wcout << L"Введите номер роли или \"exit\" для выхода: ";
			Getline(choose);
			if (choose == L"exit" || choose == L"Exit")
			{
				std::wcout << L"Отмена смены роли\n\n";
				Sleep(1500);
				return;
			}
			if (choose == L"1")
			{
				chooseStatus = L"User";
				break;
			}
			else if (choose == L"2")
			{
				std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
				Getline(choose);
				if (choose == passArr[0])
				{
					chooseStatus = L"Admin";
					break;
				}
				else
				{
					Err();
				}
			}
			else
			{
				Err();
			}
		}

		if (chooseStatus == StatusArr[id])
		{
			std::wcout << L"\nУ пользователя уже установлена эта роль\n\n";
			Sleep(1500);
			continue;
		}

		while (true)
		{
			system("cls");
			std::wcout << StatusArr[id] << L" -----> " << chooseStatus << L"\n\n";
			std::wcout << L"Подтвердите\n1 - Да\n2 - Нет\n\nВвод: ";
			Getline(choose);
			if (choose == L"1")
			{
				StatusArr[id] = chooseStatus;
				std::wcout << L"Успешное изменение роли\n\n";
				Sleep(1500);
				break;
			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена изменения роли\n";
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}
		}
	}
}

void DeleteAccount()
{
	std::wstring chooseId, verifyPass, pass;
	size_t id = 0;

	if (currentStatus != L"SuperAdmin" && currentStatus != L"Admin")
	{
		std::wcout << L"У вас недостаточно полномочий\n\n";
		Sleep(1200);
		return;
	}

	while (true)
	{
		ShowUsers(1);
		std::wcout << L"Введите ID сотрудника для удаления или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена операции удаления аккаунта\n\n";
			Sleep(1500);
			return;
		}
		if (!IsNumber(chooseId))
		{
			continue;
		}
		id = std::stoul(chooseId);
		if (id < 1 || id >= userSize)
		{
			Err();
			continue;
		}
		if (id == currentId)
		{
			std::wcout << L"Вы не можете удалить свой собственный аккаунт\n\n";
			Sleep(1500);
			continue;
		}
		if (currentStatus == L"Admin" && StatusArr[id] == L"Admin")
		{
			std::wcout << L"Вы не можете удалить другого администратора\n\n";
			Sleep(1500);
			continue;
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Удаление пользователя: " << loginArr[id]
				<< L"\nВведите свой пароль или \"exit\" для выхода: ";
			Getline(pass);
			if (pass == L"exit" || pass == L"Exit")
			{
				std::wcout << L"Отмена удаления пользователя\n\n";
				Sleep(1500);
				break;
			}
			std::wcout << L"Повторите ввод пароля: ";
			Getline(verifyPass);

			if (pass == passArr[currentId] && pass == verifyPass)
			{
				std::wcout << L"Удаление пользователя";
				for (size_t i = 0; i < 3; i++)
				{
					Sleep(650);
					std::wcout << L".";
				}
				Sleep(650);

				ArrDeleteByIndex(userId, userSize, id);
				ArrDeleteByIndex(loginArr, userSize, id);
				ArrDeleteByIndex(passArr, userSize, id);
				ArrDeleteByIndex(StatusArr, userSize, id);
				ArrDeleteByIndex(fineArr, userSize, id);
				ArrDeleteByIndex(salesArr, userSize, id);
				userSize--;

				for (size_t i = id; i < userSize; i++)
				{
					userId[i] = i;
				}
				if (id < currentId)
				{
					currentId--;
				}

				std::wcout << L"\n\nАккаунт удалён\n\n";
				Sleep(1500);
				break;
			}
			else
			{
				Err();
			}
		}
	}
}

void ChangeFine()
{
	std::wstring chooseId, chooseFine;
	size_t id = 0;
	double fine = 0.0;

	if (currentStatus != L"SuperAdmin")
	{
		std::wcout << L"У вас недостаточно полномочий\n\n";
		Sleep(1200);
		return;
	}

	while (true)
	{
		ShowUsers(1);
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена выдачи штрафа\n\n";
			Sleep(1500);
			return;
		}
		if (!IsNumber(chooseId))
		{
			continue;
		}
		id = std::stoul(chooseId);
		if (id < 1 || id >= userSize)
		{
			Err();
			continue;
		}

		std::wcout << L"Введите сумму штрафа: ";
		Getline(chooseFine);
		if (!IsNumber(chooseFine))
		{
			continue;
		}
		fine = std::stod(chooseFine);
		if (fine <= 0 || fine > 20000000 - fineArr[id])
		{
			Err();
		}
		else
		{
			fineArr[id] += fine;
			std::wcout << L"Штраф успешно выдан\n";
			Sleep(1200);
		}
	}
}
