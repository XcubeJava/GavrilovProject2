#ifndef _SELLINGS_HPP_
#define _SELLINGS_HPP_

#include "Storage.hpp"

extern size_t checkSize;
extern size_t* idArrCheck;
extern std::wstring* nameArrCheck;
extern size_t* countArrCheck;
extern double* priceArrCheck;
extern double* totalPriceArrCheck;

extern double cashIncome;
extern double nonCashIncome;
extern double cashBox;

void Selling();
void PrintCheck(const double& totalSum);
void CheckArrDeleter();
void ShowIncome();

double VolumeDiscountPercent(double sum);
double ApplyDiscounts(double sum);
void PrintDiscounts(double sum);

#endif // !_SELLINGS_HPP_
