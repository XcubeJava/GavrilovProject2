#include "Storage.hpp"

size_t sizeSt = 0;

size_t* idArr = nullptr;
std::wstring* nameArr = nullptr;
size_t* countArr = nullptr;
double* priceArr = nullptr;
bool IsStorageCreated = false;

size_t maxStorageSize = 2000;
size_t currentStorageSize = 0;

double maxPrice = 9999999;

void CreateStorage(int mode)
{
	if (mode == 0 && !IsStorageCreated)
	{
		const size_t staticSize = 6;

		size_t idArrStatic[staticSize]{ 1, 2, 3, 4, 5, 6 };
		std::wstring nameArrStatic[staticSize]
		{
			L"Промпт-инжиниринг: искусство управления ИИ",
			L"Нейросети для контент-мейкеров и SMM",
			L"ИИ для селлеров маркетплейсов (WB и Ozon)",
			L"Генерация видео для YouTube и TikTok",
			L"ИИ-автоматизация рутины в Make и n8n",
			L"ИИ для личной эффективности и работы с документами"
		};
		size_t countArrStatic[staticSize]{ 99, 99, 99, 99, 99, 99 };
		double priceArrStatic[staticSize]{ 3900, 4990, 6990, 5990, 8990, 2990 };

		sizeSt = staticSize;
		idArr = new size_t[sizeSt];
		nameArr = new std::wstring[sizeSt];
		countArr = new size_t[sizeSt];
		priceArr = new double[sizeSt];

		FillArray(idArr, idArrStatic, sizeSt);
		FillArray(nameArr, nameArrStatic, sizeSt);
		FillArray(countArr, countArrStatic, sizeSt);
		FillArray(priceArr, priceArrStatic, sizeSt);

		for (size_t i = 0; i < sizeSt; i++)
		{
			currentStorageSize += countArrStatic[i];
		}

		IsStorageCreated = true;
	}
	else if (mode == 0)
	{
		std::wcout << L"Склад уже создан\n\n";
	}
}

void ShowStorage(int mode)
{
	if (mode == 0)
	{
		system("cls");
		std::wcout << L"ID\t" << L"Название товара\t\t\t" << L"Кол-во\t" << L"Цена\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << std::fixed << std::left << std::setw(40) << nameArr[i]
				<< L"\t\t" << countArr[i] << L"\t" << std::setprecision(2) << priceArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}
	else if (mode == 1)
	{
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t\t\t"
			<< L"Кол-во\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(40) << nameArr[i]
				<< L"\t\t" << countArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
		std::wcout << L"Заполненность склада: " << currentStorageSize << L" из "
			<< maxStorageSize << L"\n\n";
	}
	else if (mode == 2)
	{
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t\t\t"
			<< L"Кол-во\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << std::left << std::setw(40) << nameArr[i]
				<< L"\t\t" << countArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
		std::wcout << L"Заполненность склада: " << currentStorageSize << L" из "
			<< maxStorageSize << L"\n\n";
	}
	else if (mode == 3)
	{
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t\t\t"
			<< L"Цена\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << std::fixed << std::left << std::setw(40) << nameArr[i]
				<< L"\t" << std::setprecision(2) << priceArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}
	else if (mode == 4)
	{
		system("cls");

		std::wcout << L"ID\t" << std::left << std::setw(40) << L"Название товара\t\t\t"
			<< L"Кол-во\t" << L"Цена\n\n";
		for (size_t i = 0; i < sizeSt; i++)
		{
			std::wcout << idArr[i] << L"\t" << std::fixed << std::left << std::setw(40) << nameArr[i]
				<< L"\t\t" << countArr[i] << L"\t" << std::setprecision(2) << priceArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
		system("pause");
	}
	else
	{
		std::wcerr << L"_STORAGE_MODE_NOT_FOUND_\n\n";
		Sleep(1500);
	}
}

void AddProduct()
{
	std::wstring chooseId, chooseCount, choose;
	int id = 0;
	size_t count = 0;
	while (true)
	{
		ShowStorage(1);
		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции пополнения товара\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > static_cast<int>(sizeSt) - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара для пополнения: ";
				Getline(chooseCount);
				if (IsNumber(chooseCount))
				{
					count = std::stoul(chooseCount);
					if (count > maxStorageSize - currentStorageSize)
					{
						std::wcout << L"Некорректное кол-во! На складе осталось "
							<< maxStorageSize - currentStorageSize << L" свободных мест\n\n";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							std::wcout << nameArr[id] << L"\t" << countArr[id] << L" -----> "
								<< countArr[id] + count << L"\n\n";
							std::wcout << L"Подтвердите\n1 - Да\n2 - Нет\n\nВвод: ";
							Getline(choose);
							if (choose == L"1")
							{
								std::wcout << L"Товар успешно пополнен\n\n";
								countArr[id] += count;
								currentStorageSize += count;
								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << L"Отмена пополнения " << nameArr[id] << L"\n";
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
			}
		}
		else
		{
			Err();
		}
	}
}

void RemoveProduct()
{
	std::wstring chooseId, chooseCount, choose;
	int id = 0;
	size_t count = 0;
	while (true)
	{
		ShowStorage(2);
		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции списания товара\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > static_cast<int>(sizeSt) - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите кол-во товара для списания: ";
				Getline(chooseCount);
				if (IsNumber(chooseCount))
				{
					count = std::stoul(chooseCount);
					if (count > countArr[id])
					{
						std::wcout << L"Некорректное кол-во! На складе осталось "
							<< countArr[id] << L" выбранного товара\n\n";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							std::wcout << nameArr[id] << L"\t" << countArr[id] << L" -----> "
								<< countArr[id] - count << L"\n\n";
							std::wcout << L"Подтвердите\n1 - Да\n2 - Нет\n\nВвод: ";
							Getline(choose);
							if (choose == L"1")
							{
								std::wcout << L"Товар успешно списан\n\n";
								countArr[id] -= count;
								currentStorageSize -= count;
								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << L"Отмена списания " << nameArr[id] << L"\n";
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
			}
		}
		else
		{
			Err();
		}
	}
}

void ChangePrice()
{
	std::wstring chooseId, choosePrice, choose;
	int id = 0;
	double price = 0;
	while (true)
	{
		ShowStorage(3);
		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции изменения цены\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > static_cast<int>(sizeSt) - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите новую стоимость товара: ";
				Getline(choosePrice);
				if (IsNumber(choosePrice))
				{
					price = static_cast<double>(std::stoul(choosePrice));
					if (price < 0 || price > maxPrice)
					{
						std::wcout << L"Некорректная цена! Максимально возможная цена: "
							<< maxPrice << L" рублей\n\n";
						Sleep(2000);
					}
					else
					{
						while (true)
						{
							std::wcout << nameArr[id] << L"\t" << priceArr[id] << L" -----> "
								<< price << L"\n\n";
							std::wcout << L"Подтвердите\n1 - Да\n2 - Нет\n\nВвод: ";
							Getline(choose);
							if (choose == L"1")
							{
								std::wcout << L"Успешное изменение цены\n\n";
								priceArr[id] = price;
								Sleep(1500);
								break;
							}
							else if (choose == L"2")
							{
								std::wcout << L"Отмена изменения цены " << nameArr[id] << L"\n";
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
			}
		}
		else
		{
			Err();
		}
	}
}

void ChangeStorage()
{
	std::wstring choose;
	while (true)
	{
		system("cls");

		std::wcout << L"Редактирование склада\n";
		std::wcout << L"1 - Добавление нового товара\n";
		std::wcout << L"2 - Изменить название товара\n";
		std::wcout << L"3 - Удаление товара\n";
		std::wcout << L"4 - Изменить лимиты склада\n";
		std::wcout << L"0 - Выход\n\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			AddNewProduct();
		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ChangeProductName();
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			DeleteProduct();
		}
		else if (choose == L"4")
		{
			ChangeStorageLimits();
		}
		else if (choose == L"0")
		{
			break;
		}
		else
		{
			if (sizeSt == 0)
			{
				std::wcout << L"\nСклад пуст\n\n";
			}

			Err();
		}
	}
}

void AddNewProduct()
{
	std::wstring chooseName, chooseCount, choosePrice, choose;
	size_t count = 0;
	double price = 0;
	while (true)
	{
		while (true)
		{
			system("cls");

			std::wcout << L"Введите название нового товара или \"exit\" для выхода: ";
			Getline(chooseName);
			if (chooseName == L"exit" || chooseName == L"Exit")
			{
				std::wcout << L"Отмена добавления нового товара\n\n";
				Sleep(1500);
				return;
			}
			if (chooseName.size() < 3 || chooseName.size() > 40)
			{
				std::wcout << L"Ошибка длины названия товара\n";
				std::wcout << L"Допустимое значение от 3 до 40 символов\n";
				std::wcout << L"Кол-во символов в названии вашего нового товара: "
					<< chooseName.size() << L"\n\n";
				Sleep(1600);
				continue;
			}
			if (IsNotSame(chooseName, nameArr, sizeSt))
			{
				break;
			}
			else
			{
				std::wcout << L"Данный товар уже есть на складе\n\n";
				Sleep(1500);
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << L"Заполненность склада: " << currentStorageSize << L" из "
				<< maxStorageSize << L"\n\n";
			std::wcout << L"Введите количество нового товара или \"exit\" для выхода: ";
			Getline(chooseCount);
			if (chooseCount == L"exit" || chooseCount == L"Exit")
			{
				std::wcout << L"Отмена добавления нового товара\n\n";
				Sleep(1500);
				return;
			}

			if (IsNumber(chooseCount))
			{
				count = std::stoul(chooseCount);
				if (count > maxStorageSize - currentStorageSize)
				{
					std::wcout << L"Некорректное кол-во! На складе осталось "
						<< maxStorageSize - currentStorageSize << L" свободных мест\n\n";
					Sleep(2000);
				}
				else
				{
					break;
				}
			}
		}

		while (true)
		{
			system("cls");

			std::wcout << L"Введите стоимость нового товара или \"exit\" для выхода: ";
			Getline(choosePrice);
			if (choosePrice == L"exit" || choosePrice == L"Exit")
			{
				std::wcout << L"Отмена добавления нового товара\n\n";
				Sleep(1500);
				return;
			}
			if (IsNumber(choosePrice))
			{
				price = static_cast<double>(std::stoul(choosePrice));
				if (price < 0 || price > maxPrice)
				{
					std::wcout << L"Некорректная цена! Максимально возможная цена: "
						<< maxPrice << L" рублей\n\n";
					Sleep(2000);
				}
				else
				{
					break;
				}
			}
		}

		while (true)
		{
			system("cls");
			std::wcout << std::fixed << std::setprecision(2);
			std::wcout << L"Новый товар: " << chooseName << L"\n";
			std::wcout << L"Кол-во: " << count << L"\n";
			std::wcout << L"Цена: " << price << L"\n";
			std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
			Getline(choose);

			if (choose == L"1")
			{
				std::wcout << L"Загрузка новых данных в базу данных";
				for (size_t i = 0; i < 3; i++)
				{
					Sleep(650);
					std::wcout << L".";
				}
				ArrPushBack(idArr, sizeSt);
				ArrPushBack(nameArr, sizeSt);
				ArrPushBack(countArr, sizeSt);
				ArrPushBack(priceArr, sizeSt);

				sizeSt++;
				idArr[sizeSt - 1] = sizeSt;
				nameArr[sizeSt - 1] = chooseName;
				countArr[sizeSt - 1] = count;
				priceArr[sizeSt - 1] = price;
				currentStorageSize += count;
				std::wcout << L"\n\nНовый товар успешно добавлен\n\n";
				Sleep(1500);
				break;
			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена\n\n";
				Sleep(1400);
				break;
			}
			else
			{
				Err();
			}
		}
	}
}

void ChangeProductName()
{
	std::wstring chooseName, chooseID, choose;
	int id = 0;
	while (true)
	{
		ShowStorage(4);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseID);
		if (chooseID == L"exit" || chooseID == L"Exit")
		{
			std::wcout << L"Отмена изменения названия товара\n\n";
			Sleep(1500);
			return;
		}

		if (IsNumber(chooseID))
		{
			id = std::stoi(chooseID) - 1;
			if (id < 0 || id > static_cast<int>(sizeSt) - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите новое название для товара\n";
				Getline(chooseName);
				if (chooseName.size() < 3 || chooseName.size() > 40)
				{
					std::wcout << L"Ошибка длины названия товара\n";
					std::wcout << L"Допустимое значение от 3 до 40 символов\n";
					std::wcout << L"Кол-во символов в названии вашего нового товара: "
						<< chooseName.size() << L"\n\n";
					Sleep(1600);
					continue;
				}
				if (!IsNotSame(chooseName, nameArr, sizeSt))
				{
					std::wcout << L"Данный товар уже есть на складе\n\n";
					Sleep(1500);
				}
				else
				{
					while (true)
					{
						std::wcout << nameArr[id] << L" -----> " << chooseName << L"\n\n";
						std::wcout << L"Подтвердите\n1 - Да\n2 - Нет\n\nВвод: ";
						Getline(choose);
						if (choose == L"1")
						{
							std::wcout << L"Успешное изменение названия товара\n\n";
							nameArr[id] = chooseName;
							Sleep(1500);
							break;
						}
						else if (choose == L"2")
						{
							std::wcout << L"Отмена изменения названия " << nameArr[id] << L"\n";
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
		}
		else
		{
			Err();
		}
	}
}

void DeleteProduct()
{
	std::wstring chooseId, pass;
	int id = 0;

	while (true)
	{
		ShowStorage(4);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции удаления товара\n\n";
			Sleep(1500);
			return;
		}
		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id < 0 || id > static_cast<int>(sizeSt) - 1)
			{
				Err();
			}
			else
			{
				std::wcout << L"Подтвердите удаление товара: " << nameArr[id]
					<< L"\nВведите пароль Супер Администратора: ";
				Getline(pass);
				if (pass == passArr[0])
				{
					std::wcout << L"Удаление товара";
					for (size_t i = 0; i < 3; i++)
					{
						Sleep(650);
						std::wcout << L".";
					}
					Sleep(650);

					currentStorageSize -= countArr[id];
					ArrDeleteByIndex(idArr, sizeSt, id);
					ArrDeleteByIndex(nameArr, sizeSt, id);
					ArrDeleteByIndex(countArr, sizeSt, id);
					ArrDeleteByIndex(priceArr, sizeSt, id);
					sizeSt--;
					for (size_t i = 0; i < sizeSt; i++)
					{
						idArr[i] = i + 1;
					}

					std::wcout << L"\n\nТовар успешно удалён\n\n";
					Sleep(1500);
					continue;
				}
				else
				{
					Err();
				}
			}
		}
		else
		{
			Err();
		}
	}
}

void ChangeStorageLimits()
{
	std::wstring choose, chooseSize;
	size_t size = 0;
	while (true)
	{
		system("cls");
		if (currentStatus != L"SuperAdmin")
		{
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1200);
			return;
		}
		std::wcout << L"Текущий размер склада: " << maxStorageSize << L"\n\n";
		std::wcout << L"Введите новый размер склада или \"exit\" для выхода: ";
		Getline(chooseSize);
		if (chooseSize == L"exit" || chooseSize == L"Exit")
		{
			std::wcout << L"Отмена изменения размера склада\n\n";
			Sleep(1500);
			return;
		}
		if (IsNumber(chooseSize) && chooseSize.size() <= 6)
		{
			size = std::stoul(chooseSize);
			if (size < currentStorageSize || size > 100000)
			{
				Err();
			}
			else
			{
				std::wcout << L"Введите пароль SuperAdmin для подтверждения: ";
				Getline(choose);
				if (choose == passArr[0])
				{
					maxStorageSize = size;
					std::wcout << L"Успешно\n";
					Sleep(1200);
				}
				else
				{
					Err();
				}
			}
		}
	}
}

void CreateNewStorage()
{
	delete[] idArr;
	delete[] nameArr;
	delete[] countArr;
	delete[] priceArr;
	idArr = nullptr;
	nameArr = nullptr;
	countArr = nullptr;
	priceArr = nullptr;
	sizeSt = 0;
	currentStorageSize = 0;
	IsStorageCreated = true;

	system("cls");
	std::wcout << L"Создание нового склада\n\n";
	std::wcout << L"Добавляйте товары по одному.\n";
	std::wcout << L"Чтобы закончить создание склада, введите \"exit\".\n\n";
	system("pause");

	AddNewProduct();

	system("cls");
	if (sizeSt == 0)
	{
		std::wcout << L"Склад создан пустым\n";
		std::wcout << L"Товары можно добавить позже в меню \"Редактировать склад\"\n\n";
	}
	else
	{
		std::wcout << L"Склад создан\n";
		std::wcout << L"Товаров: " << sizeSt << L"\n";
		std::wcout << L"Заполненность склада: " << currentStorageSize << L" из "
			<< maxStorageSize << L"\n\n";
	}
	Sleep(2500);
}

void ChooseStorage()
{
	if (IsStorageCreated)
	{
		return;
	}

	std::wstring choose;
	while (true)
	{
		system("cls");

		std::wcout << L"Выбор склада\n\n";
		std::wcout << L"1 - Использовать готовый склад\n";
		std::wcout << L"2 - Создать новый пустой склад\n\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateStorage();
			return;
		}
		else if (choose == L"2")
		{
			CreateNewStorage();
			return;
		}
		else
		{
			Err();
		}
	}
}
