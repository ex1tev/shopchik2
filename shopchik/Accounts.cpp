#include "Accounts.hpp"

size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;

std::wstring* loginArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
std::wstring* passArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin", L"Admin", L"User" };
size_t* userIdArr = new size_t[userSize]{ 0, 1, 2 };
double* awardArr = new double[userSize] {};
double* fineArr = new double [userSize] {};

std::size_t maxLogin = 12;
std::size_t minLogin = 5;
std::size_t maxPass = 16;
std::size_t minPass = 6;

bool isSetCreated = false;

std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;

void ShowUsers(int mode)
{
	if (mode == 0)
	{
		system("cls");
		std::wcout << L"ID\t" << L"Логин\t" << std::left << std::setw(maxLogin) << L"\tПароль"
			<< std::setw(maxPass) << L"\t\tРоль" << L"\tПродажи" << L"\tШтрафы" << L"\n\n";
		for (size_t i = 0; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t"
				<< std::setw(maxPass) << passArr[i] << L"\t" << std::setw(12) << statusArr[i] << L"\t"
				<< awardArr[i] << std::fixed << std::setprecision(2) << L"\t\t" << fineArr[i] << L"\n";
		}

	}


	if (mode == 1)
	{
		system("cls");

		std::wcout << L"ID\t" << L"Логин" << std::left << std::setw(maxLogin) << L"\t\t\tПароль" << L"\t\tРоль" << L"\t\tПродажи" << L"\t\tШтрафы" << L"\n\n";
		for (size_t i = 0; i < userSize; i++)
		{
			if (statusArr[i] == L"SuperAdmin")
			{
				std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t\t"
					<< passArr[i] << L"\t\t\t" << statusArr[i] << L"\t" << awardArr[i] << L"\t\t" << fineArr[i] << L"\n";
			}

			else
			{
				std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t\t"
					<< passArr[i] << L"\t\t\t" << statusArr[i] << L"\t\t" << awardArr[i] << L"\t\t" << fineArr[i] << L"\n";
			}
		}
	}
}


void ChangeAccounts()
{
	std::wstring choose;

	if (!isSetCreated)
	{
		CreateSet();
	}

	while (true)
	{
		system("cls");

		std::wcout << L"\n\n\t\t\tРедактор учётных записей\n\n";
		std::wcout << L"1 - Создать новый аккаунт\n";
		std::wcout << L"2 - Показать всех сотрудников\n";
		std::wcout << L"3 - Изменить пароль\n";
		std::wcout << L"4 - Изменить уровни доступа\n";
		std::wcout << L"5 - Редактировать пермии и штрафы\n";
		std::wcout << L"6 - Удалить аккаунт\n";
		std::wcout << L"0 - Выход\n\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateNewAccount();
		}
		else if (choose == L"2")
		{
			ShowUsers();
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

		}
		else if (choose == L"6")
		{
			DeleteAccount();
		}
		else if (choose == L"0")
		{
			std::wcout << L"\nВыход из редактора склада\n\n";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}

	}
}

void CreateNewAccount()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;
	while (true)
	{
		system("cls");
		std::wcout << L"Введите логин новго пользователя или \"exit\" для выхода: ";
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
		else
		{
			Err();
		}
	}

	while (true)
	{
		system("cls");
		std::wcout << L"Введите пароль новго пользователя или \"exit\" для выхода: ";
		Getline(choosePass);
		if (choosePass == L"exit" || choosePass == L"Exit")
		{
			std::wcout << L"Отмена создания учётной записи\n\n";
			Sleep(1500);
			return;
		}

		if (CheckLogin(choosePass))
		{
			break;
		}
		else
		{
			Err();
		}
	}

	while (true)
	{
		system("cls");
		std::wcout << L"Введите роль нового пользователя или \"exit\" для выхода: ";
		std::wcout << L"1 - Сотрудник\n";
		std::wcout << L"2 - Администратор\n";
		std::wcout << L"Ввод: ";
		Getline(choose);
		if (choose == L"exit" || choose == L"Exit")
		{
			std::wcout << L"Отмена создания учётной записи\n\n";
			Sleep(1500);
			return;
		}
		else if (choose == L"1")
		{
			chooseStatus = L"User";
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
		std::wcout << L"Роль: " << chooseStatus << L"\n";
		std::wcout << L"Подтвердить?\n1 - Да\n2- Отмена\n\nВвод: ";
		Getline(choose);
		if (choose == L"1")
		{
			std::wcout << L"";
			for (size_t i = 0; i < 5; i++)
			{
				Sleep(1500);
				std::wcout << L" .";
			}
			Sleep(500);

			ArrPushBack(userIdArr, userSize);
			ArrPushBack(loginArr, userSize);
			ArrPushBack(passArr, userSize);
			ArrPushBack(statusArr, userSize);
			ArrPushBack(fineArr, userSize);
			ArrPushBack(awardArr, userSize);
			userSize++;
			userIdArr[userSize - 1] = userSize - 1;
			loginArr[userSize - 1] = chooseLogin;
			passArr[userSize - 1] = choosePass;
			statusArr[userSize - 1] = chooseStatus;
			fineArr[userSize - 1] = 0.0;
			awardArr[userSize - 1] = 0.0;
			
			std::wcout << L"\n\nУчётная запись создана\n";
			Sleep(1500);
			break;
		}
		else if (choose == L"2")
		{
			std::wcout << L"Отмена создания новой учетной записи\n";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}
	}
}

void CreateSet()
{
	for (wchar_t i = L'0'; i <= L'9'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'A'; i < L'Z'; i++)
	{
		loginSymbols.insert(i);
	}for (wchar_t i = L'a'; i < L'z'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'!'; i < L'~'; i++)
	{
		passSymbols.insert(i);
	}
	isSetCreated = true;
}

bool CheckLogin(const std::wstring& login)
{
	if (login.size() < minLogin || login.size() > maxLogin)
	{
		std::wcout << L"Ошибка длины логина! Допустимо от " << minLogin
			<< L" до " << maxLogin << L" символов\n\n";
		Sleep(1500);
		return false;
	}

	if (!IsNotSame(login, loginArr, userSize))
	{
		std::wcout << L"Такой пользователь уже создан\n\n";
		Sleep(1500);
		return false;
	}

	int count = 0;
	for (size_t i = 0; i < login.size(); i++)
	{
		if (loginSymbols.count(login[i]))
		{
			std::wcout << L"Некорректные символы в логине! \nДопустимые символы: A-Z, a-z, 0-9\n\n";
			Sleep(2000);
			return false;
		}
		if (std::iswdigit(login[i]) && count <= 4)
		{
			count++;
		}
		if (count >= 4)
		{
			return true;
		}
		else
		{
			std::wcout << L"Слишком мало буквенных символов! Минимум 4 символа верхнего или нижнего регистров\n\n";
			Sleep(1500);
			return false;
		}
	}
}

bool CheckPass(const std::wstring& pass)
{
	if (pass.size() < minPass || pass.size() > maxPass)
	{
		std::wcout << L"Ошибка длины пароля! Допустимо от " << minPass
			<< L" до " << maxPass << L" символов\n\n";
		Sleep(1500);
		return false;
	}

	int symbolCount = 0, letterCount = 0, letterCapCount = 0, numberCount = 0;
	for (size_t i = 0; i < pass.size(); i++)
	{
		if (!passSymbols.count(pass[i]))
		{
			std::wcout << L"Некорректные символы в пароле! \nДопустимые символы: A-Z, a-z, 0-9 + спец.символы\n\n";
			Sleep(2000);
			return false;
		}
		if (!std::iswdigit(pass[i]) && numberCount <= 2)
		{
			numberCount++;
		}
		else if (pass[i] >= L'A' && pass[i] <= L'Z' && letterCapCount <= 1)
		{
			letterCapCount++;
		}
		else if (pass[i] >= L'a' && pass[i] <= L'z' && letterCapCount <= 3)
		{
			letterCapCount++;
		}
		else
		{
			symbolCount++;
		}
	}
	if (symbolCount > 0 && letterCount > 2 && letterCapCount > 0 && numberCount > 1)
	{
		return true;
	}
	else
	{
		std::wcout << L"Некорректный пароль! минимальные требования: \n";
		std::wcout << L"Специальные символы - 1 и более\n";
		std::wcout << L"Нижний регистр букв - 3 и более\n";
		std::wcout << L"Верхний регистр букв - 1 и более\n";
		std::wcout << L"Цифры - 2 и более\n";
		Sleep(1500);
		return false;
	}

}

void ChangePass()
{
	std::wstring chooseId, choose, currentPass, newPass, verifyPass;
	int id = 0;

	while (true)
	{
		if (currentStatus == L"SuperAdmin")
		{
			ShowUsers();
		}

		else if (currentStatus == L"Admin")
		{
			ShowUsers(1);
		}

		else
		{
			std::wcerr << L"\n\n_CHANGE_PASS_ACCESS_ERROR_\n\n";
		}

		std::wcout << L"Введите ID нового пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена изменения пароля\n\n";
			system("pause");
			return;
		}

		if (currentStatus == L"SuperAdmin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1)
			{
				Err();
				continue;
			}
		}

		else if (currentStatus == L"Admin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1)
			{
				Err();
				continue;
			}
		}

		else
		{
			continue;
		}

		system("pause");
		std::wcout << L"Введите старый пароль: ";
		Getline(currentPass);
		std::wcout << L"Введите новый пароль: ";
		Getline(newPass);
		std::wcout << L"Подтвердите новый пароль: ";
		Getline(verifyPass);

		if (currentPass == passArr[id] && CheckPass(newPass) && newPass == verifyPass)
		{
			while (true)
			{
				system("cls");
				std::wcout << passArr[id] << L" -----> " << newPass << L"\n\n";
				std::wcout << L"Подтвердить? \n1 - Да\n2 - Нет\n\nВвод: ";
				Getline(choose);

				if (choose == L"1")
				{
					std::wcout << L"Пароль успешно изменен\n\n";
					passArr[id] += newPass;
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
}

void ChangeStatus()
{
	std::wstring chooseId, choose, chooseStatus;
	int id = 0;

	while (true)
	{
		if (currentStatus != L"SuperAdmin")
		{
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1200);
			return;
		}

		ShowUsers(1);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции изменения роли\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = std::stoi(chooseId) - 1;

			if (id < 0 || id > userSize - 1)
			{
				Err();
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Введите роль нового пользователя или \"exit\" для выхода: ";
					std::wcout << L"1 - Сотрудник\n";
					std::wcout << L"2 - Администратор\n";
					std::wcout << L"Ввод: ";
					Getline(choose);
					if (choose == L"exit" || choose == L"Exit")
					{
						std::wcout << L"Отмена изменения роли\n\n";
						Sleep(1500);
						return;
					}
					else if (choose == L"1")
					{
						chooseStatus = L"User";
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
					std::wcout << passArr[id] << L" -----> " << chooseStatus << L"\n\n";
					std::wcout << L"Подтвердить? \n1 - Да\n2 - Нет\n\nВвод: ";
					Getline(choose);

					if (choose == L"1")
					{
						std::wcout << L"Роль успешно изменена\n\n";
						passArr[id] += chooseStatus;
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
	}
}

void DeleteAccount()
{
	std::wstring chooseId, choose, pass, verifyPass;
	int id = 0;
	while (true)
	{
		ShowUsers(1);

		std::wcout << L"Введите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);

		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции удаление пользователя\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			int id = std::stoi(chooseId) - 1;

			if (id < 0 || id > userSize - 1)
			{
				Err();
			}
			else if (currentStatus == L"Admin" && statusArr[id] == L"Admin")
			{
				std::wcout << L"Вы не можете удалить другого администратора\n\n";
				Sleep(1500);
			}
			else
			{
				std::wcout << L"Удалить пользователя " << loginArr[id] << L"?"
					<< L"Введите пароль или \"exit\" для выхода: ";
				Getline(pass);
				if (pass == L"exit" || pass == L"Exit")
				{
					std::wcout << L"Отмена удаления пользователя\n\n";
					system("pause");
					break;
				}

				std::wcout << L"Потвердите свой пароль: ";
				Getline(verifyPass);

				if (pass == passArr[currentId] && pass == verifyPass)
				{
					std::wcout << L"Удаление пользователя";
					for (size_t i = 0; i < 5; i++)
					{
						Sleep(500);
						std::wcout << L" .";
					}
					Sleep(500);


					ArrDeleteByIndex(userIdArr, userSize, id);
					ArrDeleteByIndex(loginArr, userSize, id);
					ArrDeleteByIndex(passArr, userSize, id);
					ArrDeleteByIndex(statusArr, userSize, id);
					ArrDeleteByIndex(awardArr, userSize, id);
					ArrDeleteByIndex(fineArr, userSize, id);
					userSize--;

				
					for (size_t i = 0; i < userSize; i++)
					{
						userIdArr[id] = i ;
					}
					if (currentId > id)
					{
						currentId--;
					}
					std::wcout << L"\n\nТовар успешно удалён\n\n";
					Sleep(1500);
					if (userSize <= 1)
					{
						return;
					}
					system("pause");
					break;
					
					continue;
				}
				else
				{
					Err();
				}
			}
		}
	}
}

