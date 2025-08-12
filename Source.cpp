#include<iostream>
#include "Sha-1.h"
#include "Ring.h"
#include "BTree.h"
#ifdef _WIN32
#include <cstdlib>
#define CLEAR_SCREEN "cls"
#else
#include <cstdlib>
#define CLEAR_SCREEN "clear"
#endif
using namespace std;

void menu(Ring &outerRing)
{	
	bool running = true;
	char choice;
	do {
		system(CLEAR_SCREEN);
		cout << endl << endl;
		cout << "                       Welcome to the                               \n";
		cout << "  ___ _____ ____  ____    ______   ______ _____ _____ __  __ \n"
			 << " |_ _|  ___|  _ \\/ ___|  / ___\\ \\ / / ___|_   _| ____|  \\/  |\n"
			 << "  | || |_  | |_) \\___ \\  \\___ \\\\ V /\\___ \\ | | |  _| | |\\/| |\n"
			 << "  | ||  _| |  __/ ___) |  ___) || |  ___) || | | |___| |  | |\n"
			 << " |___|_|   |_|   |____/  |____/ |_| |____/ |_| |_____|_|  |_|\n";
                                                             
		cout << "\nWhat would you like to do?\n";
		cout << "\n1. Add new machine\n"
			<< "\n2. Delete existing machine\n"
			<< "\n3. Print Routing Table of machine\n"
			<< "\n4. Add file to system\n"
			<< "\n5. Delete file from system\n"
			<< "\n6. Print B-Tree of machine\n"
			<< "\n7. Exit\n";
		cin >> choice;

		if (choice == '1')
		{
			cin.ignore();
			outerRing.addMachine();

			cin.ignore();
			cout << "Press Enter to continue...";
			// Wait for the user to press Enter
			cin.ignore(INT64_MAX, '\n');
		}
		else if (choice == '2')
		{
			cin.ignore();
			int k;
			cout << "\nEnter ID of machine to delete:\n";
			cin >> k;
			outerRing.deleteMachine(k);

			cin.ignore();
			cout << "Press Enter to continue...";
			// Wait for the user to press Enter
			cin.ignore(INT64_MAX, '\n');
		}
		else if (choice == '3')
		{
			cin.ignore();
			outerRing.displayRoutingTables();

			cin.ignore();
			cout << "Press Enter to continue...";
			// Wait for the user to press Enter
			cin.ignore(INT64_MAX, '\n');
		}
		else if (choice == '4')
		{
			cin.ignore();
			string filename;
			cout << "\nEnter file name:\n";
			cin >> filename;
			unsigned long long int k;
			cout << "\nEnter starting machine ID:\n";
			cin >> k;
			outerRing.addFile(filename, k);

			cin.ignore();
			cout << "Press Enter to continue...";
			// Wait for the user to press Enter
			cin.ignore(INT64_MAX, '\n');
		}
		else if (choice == '5')
		{
			cin.ignore();
			string filename;
			cout << "\nEnter name of file you wish to delete:\n";
			cin >> filename;
			unsigned long long int k;
			cout << "\nEnter starting machine ID:\n";
			cin >> k;
			outerRing.deleteFile(filename, k);

			cin.ignore();
			cout << "Press Enter to continue...";
			// Wait for the user to press Enter
			cin.ignore(INT64_MAX, '\n');
		}
		else if (choice == '6')
		{
			cin.ignore();
			unsigned long long int k;
			cout << "\nEnter ID of machine: ";
			cin >> k;
			outerRing.displayTree(k);

			cin.ignore();
			cout << "Press Enter to continue...";
			// Wait for the user to press Enter
			cin.ignore(INT64_MAX, '\n');
		}
		else if (choice == '7')
		{
			cout << "\nClosing System....\n\n";
			running = false;
		}
		else
			cout << "\nInvalid Option!\n";

	} while (running);
}

void initialiseSpace(Ring& outerRing)
{
	cout << "\nInitialising IFPS System.....\n\n";
	int b;
	do
	{
		cout << "Enter number of bits for identifier space: \n";
		cin >> b;
		if (b > 160)
			cout << "\nError! Sorry, we can only handle a maximum of 160 bits!\n";
		else if (b <= 0)
			cout << "\nError! Invalid number of bits!\n";
	} while (b > 160 || b <= 0);

	outerRing.setBits(b);

	unsigned long long int m;
	cout << "Enter order of B-Trees for machines: \n";
	cin >> m;
	outerRing.setTreeSize(m);

	do
	{
		cout << "Enter number of machines to add: \n";
		cin >> m;
		if (m > pow(2, b))
			cout << "\nError! Too many machines. For a " << b << " bit system, you can add a maximum of " << pow(2, b) << " machines.\n";
	} while (m > pow(2, b));

	for (int i = 0; i < m; ++i)
		outerRing.addMachine();

	cout << "\nSystem Initialised!\nMoving to Main Menu\n";
}

int main()
{
	Ring outerRing;
	initialiseSpace(outerRing);
	menu(outerRing);

	return 0;
}