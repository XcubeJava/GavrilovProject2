#include "ServiceFunctions.hpp"

void Getline(std::wstring& str)
{
	std::getline(std::wcin, str, L'\n');
}

bool IsNumber(const std::wstring& str)
{
	if (str.size() <= 0 || str.size() >= 10)
	{
		std::wcout << L"Ошибка длины. Максимум 9 значное число\n\n";
		Sleep(1500);
		return false;
	}
	for (size_t i = 0; i < str.size(); i++)
	{
		if (str[i] < L'0' || str[i] > L'9')
		{
			std::wcout << L"Введённые данные не являются числом\n\n";
			Sleep(1500);
			return false;
		}
	}
	return true;
}

bool IsNotSame(const std::wstring& chooseName, std::wstring* NameArr, size_t NameArrSize)
{
	for (size_t i = 0; i < NameArrSize; i++)
	{
		if (chooseName == NameArr[i])
		{
			return false;
		}
	}
	return true;
}

int IsNotSame(const int& id, size_t* idArrCheck, size_t idArrCheckSize)
{
	for (size_t i = 0; i < idArrCheckSize; i++)
	{
		if (id == static_cast<int>(idArrCheck[i]) - 1)
		{
			return static_cast<int>(i);
		}
	}
	return -1;
}

