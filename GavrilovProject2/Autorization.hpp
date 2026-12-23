#ifndef _AUTORIZATION_HPP_
#define _AUTORIZATION_HPP_

#include "ServiceFunctions.hpp"
#include "Accounts.hpp"
#include "Storage.hpp"
#include "Sellings.hpp"

#include <iostream>
#include <string>
#include <Windows.h>

typedef void (*MenuAction)();

void Start();

bool login();

bool Logout();

void SuperAdminMenu();

void AdminMenu();

void UserMenu();

#endif // !_AUTORIZATION_HPP_
