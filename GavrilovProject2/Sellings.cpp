#include "Sellings.hpp"
#include <cmath>
#include <cstdlib>

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck = nullptr;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonCashIncome = 0.0;
double cashBox = rand() % 6000 + 5000;

void Selling()
{
	int id = 0, cardChance = 0, sleepTimer = 0;
	std::wstring chooseId, chooseCount, choose, chooseMoney;
	bool isSellingBegin = false;
	size_t count = 0;
	double totalSum = 0.0, payable = 0.0, money = 0.0;

	while (true)
	{
		ShowStorage();
		std::wcout << L"Введите ID товара для покупки или \"exit\" для выхода: ";
		Getline(chooseId);

		if ((chooseId == L"exit" || chooseId == L"Exit") && !isSellingBegin)
		{
			std::wcout << L"Выход без покупок\n\n";
			Sleep(1500);
			return;
		}
		else if (chooseId == L"exit" || chooseId == L"Exit")
		{
			while (true)
			{
				payable = ApplyDiscounts(totalSum);
				system("cls");
				PrintCheck(totalSum);
				std::wcout << L"Подтвердить покупку?\n1 - Да\n2 - Добавить ещё товары\n3 - Отмена покупки\n\n";
				Getline(choose);
				if (choose == L"1")
				{
					while (true)
					{
						system("cls");
						PrintCheck(totalSum);
						std::wcout << L"Выберите способ оплаты\n1 - Наличными\n2 - Картой\n3 - Вернуться назад\n\nВвод: ";
						Getline(choose);
						if (choose == L"1")
						{
							std::wcout << L"\nВведите кол-во наличных: ";
							Getline(chooseMoney);
							if (IsNumber(chooseMoney))
							{
								money = std::stod(chooseMoney);
								if (money < payable)
								{
									std::wcout << L"Недостаточно средств!\n";
									Sleep(1000);
								}
								else if (money - payable > cashBox)
								{
									std::wcout << L"Нет возможности выдать сдачу. Повторите попытку\n";
									Sleep(1000);
								}
								else
								{
									std::wcout << L"Принято: " << money << L"\n";
									Sleep(400);
									std::wcout << L"Оплата прошла успешно. Сдача " << money - payable << L" рублей\n\n";
									system("pause");
									cashBox += payable;
									cashIncome += payable;
									salesArr[currentId] += payable;
									for (size_t i = 0; i < checkSize; i++)
									{
										currentStorageSize -= countArrCheck[i];
									}
									CheckArrDeleter();
									return;
								}
							}
						}
						else if (choose == L"2")
						{
							cardChance = rand() % 100 + 1;
							sleepTimer = 100;
							std::wcout << L"Приложите карту\n\n";
							system("pause");

							if (cardChance <= 15)
							{
								for (size_t i = 5; i > 0; i--)
								{
									Beep(static_cast<DWORD>(i * 160), 500);
									std::wcout << i << L" ";
									Sleep(static_cast<DWORD>(sleepTimer));
									sleepTimer -= 20;
								}
								std::wcout << L"\n\nСоединение не установлено. Повторите попытку\n\n";
								Sleep(1400);
							}
							else
							{
								for (size_t i = 5; i > 0; i--)
								{
									Beep(static_cast<DWORD>(i * 800), 500);
									std::wcout << i << L" ";
									Sleep(static_cast<DWORD>(sleepTimer));
									sleepTimer -= 20;
								}
								std::wcout << L"\n\nОплата прошла успешно\n\n";
								Sleep(1400);
								nonCashIncome += payable;
								salesArr[currentId] += payable;
								for (size_t i = 0; i < checkSize; i++)
								{
									currentStorageSize -= countArrCheck[i];
								}
								CheckArrDeleter();
								return;
							}
						}
						else if (choose == L"3")
						{
							break;
						}
						else if ((choose == L"Ratatosk" || choose == L"ratatosk") &&
							(currentStatus == L"SuperAdmin" || currentStatus == L"Admin"))
						{
							std::wcout << L"Чек оплачен\n";
							Sleep(1000);
							for (size_t i = 0; i < checkSize; i++)
							{
								currentStorageSize -= countArrCheck[i];
							}
							CheckArrDeleter();
							return;
						}
						else
						{
							Err();
						}
					}
				}
				else if (choose == L"2")
				{
					break;
				}
				else if (choose == L"3")
				{
					for (size_t i = 0; i < checkSize; i++)
					{
						countArr[idArrCheck[i] - 1] += countArrCheck[i];
					}
					CheckArrDeleter();
					std::wcout << L"Отмена покупки\n";
					Sleep(600);
					return;
				}
				else
				{
					Err();
				}
			}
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
				std::wcout << L"Введите кол-во товара для покупки: ";
				Getline(chooseCount);
				if (IsNumber(chooseCount))
				{
					count = std::stoul(chooseCount);
					if (count < 1 || count > countArr[id])
					{
						std::wcout << L"Ошибка кол-во. Осталось на складе: " << countArr[id] << L"\n";
						Sleep(1300);
					}
					else
					{
						int checkId = IsNotSame(id, idArrCheck, checkSize);
						if (checkId < 0)
						{
							ArrPushBack(idArrCheck, checkSize);
							ArrPushBack(nameArrCheck, checkSize);
							ArrPushBack(priceArrCheck, checkSize);
							ArrPushBack(countArrCheck, checkSize);
							ArrPushBack(totalPriceArrCheck, checkSize);

							checkSize++;

							idArrCheck[checkSize - 1] = idArr[id];
							nameArrCheck[checkSize - 1] = nameArr[id];
							countArrCheck[checkSize - 1] = count;
							priceArrCheck[checkSize - 1] = priceArr[id];
							totalPriceArrCheck[checkSize - 1] = count * priceArr[id];
							countArr[id] -= count;
							totalSum += count * priceArr[id];
						}
						else
						{
							countArrCheck[checkId] += count;
							totalPriceArrCheck[checkId] += count * priceArr[id];
							countArr[id] -= count;
							totalSum += count * priceArr[id];
						}

						std::wcout << L"Товар добавлен в чек\n";
						Sleep(700);
						if (!isSellingBegin)
						{
							isSellingBegin = true;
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

void PrintCheck(const double& totalSum)
{
	std::wcout << L"№ ID\t" << std::left << std::setw(40) << L"Название товара\t\t" <<
		L"Цена за ед. \t" << L"Кол-во\t\t" << L"Итого\n\n";

	for (size_t i = 0; i < checkSize; i++)
	{
		std::wcout << i + 1 << L"  " << idArrCheck[i] << L"\t" << std::left << std::setw(40) << nameArrCheck[i]
			<< L"\t" << std::fixed << std::setprecision(2) << priceArrCheck[i] << L"\t\t"
			<< countArrCheck[i] << L"\t\t" << totalPriceArrCheck[i] << L"\n";
	}
	std::wcout << std::fixed << std::setprecision(2);
	std::wcout << L"\n\nСумма: " << totalSum << L"\n";
	PrintDiscounts(totalSum);
	std::wcout << L"Итого к оплате: " << ApplyDiscounts(totalSum) << L"\n\n";
}

void CheckArrDeleter()
{
	delete[] idArrCheck;
	delete[] nameArrCheck;
	delete[] countArrCheck;
	delete[] priceArrCheck;
	delete[] totalPriceArrCheck;

	idArrCheck = nullptr;
	nameArrCheck = nullptr;
	countArrCheck = nullptr;
	priceArrCheck = nullptr;
	totalPriceArrCheck = nullptr;
	checkSize = 0;
}

void ShowIncome()
{
	system("cls");
	std::wcout << std::fixed << std::setprecision(2);
	std::wcout << L"Наличные в кассе: " << cashBox << L"\n";
	std::wcout << L"Доход за безналичный расчёт: " << nonCashIncome << L"\n";
	std::wcout << L"Доход за наличный расчёт: " << cashIncome << L"\n\n";
	std::wcout << L"Ваши продажи: " << salesArr[currentId] << L"\n";
	std::wcout << L"Ваша премия: " << salesArr[currentId] * 0.00000001 << L"\n";
	std::wcout << L"Ваши штрафы: " << fineArr[currentId] << L"\n\n";
	std::wcout << L"Общий доход смены: " << cashIncome + nonCashIncome << L"\n\n";
	system("pause");
}

double VolumeDiscountPercent(double sum)
{
	if (sum >= 15000)
	{
		return 10.0;
	}
	if (sum >= 5000)
	{
		return 5.0;
	}
	return 0.0;
}

double ApplyDiscounts(double sum)
{
	double percent = VolumeDiscountPercent(sum);
	double result = sum - sum * percent / 100.0;
	return std::round(result * 100.0) / 100.0;
}

void PrintDiscounts(double sum)
{
	double volumePercent = VolumeDiscountPercent(sum);

	if (volumePercent > 0)
	{
		std::wcout << L"Скидка за объём покупки (" << static_cast<int>(volumePercent) << L"%): -"
			<< sum * volumePercent / 100.0 << L"\n";
	}
}
