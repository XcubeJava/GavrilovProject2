#ifndef _SERVICEFUNCTIONS_HPP_
#define _SERVICEFUNCTIONS_HPP_
#include <string>
#include <iostream>
#include <iomanip>
#include <Windows.h>
#include <cwctype>
#include <utility>

void Getline(std::wstring& str);

template<typename Arrtype>
void FillArray(Arrtype* dynamiArr, Arrtype* staticArr, size_t commonSize)
{
	for (size_t i = 0; i < commonSize; i++)
	{
		dynamiArr[i] = staticArr[i];
	}
}

inline void Err()
{
	std::wcout << L"Некорректный ввод\n\n";
	Sleep(1500);
}

bool IsNumber(const std::wstring& str);
bool IsNotSame(const std::wstring& chooseName, std::wstring* NameArr, size_t NameArrSize);
int IsNotSame(const int& id, size_t* idArrCheck, size_t idArrCheckSize);

template <class ArrType>
void ArrPushBack(ArrType*& arr, size_t size)
{
	size++;
	ArrType* temp = new ArrType[size];
	for (size_t i = 0; i < size - 1; i++)
	{
		temp[i] = arr[i];
	}
	std::swap(temp, arr);
	delete[]temp;
}
template <class ArrType>
void ArrDeleteByIndex(ArrType*& arr, size_t size, size_t index)
{
	size--;
	ArrType* temp = new ArrType[size];

	for (size_t i = 0, j = 0; i < size; i++, j++)
	{
		if (j == index)
		{
			j++;
		}
		temp[i] = arr[j];
	}
	std::swap(temp, arr);
	delete[]temp;
}

#endif // !_SERVICEFUNCTIONS_HPP_
