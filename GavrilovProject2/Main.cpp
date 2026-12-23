#define NOMINMAX
#include "Storage.hpp"
#include "Autorization.hpp"
#include "Sellings.hpp"
#include <io.h>
#include <fcntl.h>

int main()
{
	_setmode(_fileno(stdin), _O_U16TEXT);
	_setmode(_fileno(stdout), _O_U16TEXT);
	Start();

	delete[] userId;
	delete[] loginArr;
	delete[] passArr;
	delete[] StatusArr;
	delete[] salesArr;
	delete[] fineArr;

	if (IsStorageCreated)
	{
		delete[] idArr;
		delete[] nameArr;
		delete[] countArr;
		delete[] priceArr;
	}

	CheckArrDeleter();

	return 0;
}
