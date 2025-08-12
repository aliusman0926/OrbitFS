#pragma once
#include<iostream>
#include<cmath>
#include<string>
#include "Sha-1.h"
#include "DoublyList.h"
#include "BTree.h"
using namespace std;

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/stat.h>
#endif
//Function to create folder using windows.h library
bool createDirectory(const std::wstring& folderName) {
#ifdef _WIN32
	if (CreateDirectory(folderName.c_str(), NULL) || ERROR_ALREADY_EXISTS == GetLastError()) {
		return true;
	}
#else
	if (mkdir(folderName.c_str(), 0777) == 0) {
		return true;
	}
#endif
	return false;
}
//Function to delete folder using windows.h library
bool deleteDirectory(const std::wstring& folderName) {
#ifdef _WIN32
	if (RemoveDirectoryW(folderName.c_str())) {
		return true;
	}
	else
	{
		cout << "\nError! Directory could not be deleted at the moment!\n";
	}
#endif
	return false;
}
//Function to remove a substring from a given string
void removeSubstring(string& mainString, const string& substring) 
{
	int pos = mainString.find(substring);
	while (pos != string::npos) {
		mainString.erase(pos, substring.length());
		pos = mainString.find(substring);
	}
}
//Function to create copy of a file
void copyFile(const string& sourceFilename, const string& destinationFilename) 
{
	ifstream sourceFile(sourceFilename, ios::binary);
	if (!sourceFile.is_open()) {
		std::cerr << "Error opening source file: " << sourceFilename << endl;
		return;
	}

	ofstream destinationFile(destinationFilename, ios::binary);
	if (!destinationFile.is_open()) {
		std::cerr << "Error opening source file: " << destinationFilename << endl;
		return;
	}

	destinationFile << sourceFile.rdbuf();

	sourceFile.close();
	destinationFile.close();
}

class Machine
{
public:
	unsigned long long int ID;
	BTree tree = BTree(1);
	int tableSize;
	Machine* next;
	DoublyList<Machine*> RouteTable;

	Machine(int treeSize)
	{
		tree = BTree(treeSize);
		ID = -1;
		tableSize = 0;
		next = NULL;
	}
};

class Ring
{
public:
	Machine* head;
	Machine* tail;
	int treeSize;
	int bits;
	unsigned long long int curr_machines;
	unsigned long long int maxSpace;

	Ring()
	{
		treeSize = 1;
		head = NULL;
		tail = NULL;
		curr_machines = 0;
		maxSpace = 0;
		bits = 0;
	}

	void setBits(int b)
	{
		bits = b;
		maxSpace = pow(2, b);
	}

	void setTreeSize(int m)
	{
		treeSize = m;
	}

	bool isEmpty()
	{
		if (head == NULL)
		{
			return true;
		}
		return false;
	}

	bool isFull()
	{
		if (curr_machines == maxSpace)
			return true;
		return false;
	}

	string extractLastNBits(int n, const string& inputString)
	{
		int length = inputString.length();

		// Extract the last n bits from the string
		string result;
		for (int i = length - 1; i >= 0; --i) {
			char currentChar = inputString[i];

			// Use bit-shifting to extract the last n bits
			for (int j = 0; j < 8 && n > 0; ++j) 
			{
				result.push_back((currentChar & (1 << j)) ? '1' : '0');
				--n;
			}
		}
		return result;
	}

	int binaryStringToInt(const string& binaryString)
	{
		int result = 0;
		// Iterate through each character in the string
		for (char bit : binaryString)
		{
			// Convert character to integer and update the result using bitwise left shift
			result = (result << 1) | (bit - 48);
		}
		return result;
	}
	//Successor function
	Machine* succ(unsigned long long int k)
	{
		if (isEmpty())
			return NULL;

		if (tail->ID < k%maxSpace)
			return head;

		//Start at head and find successor
		Machine* temp = head;
		while (temp->next != head)
		{
			if ((temp->ID < k%maxSpace) && (temp->next->ID >= k%maxSpace))
				return temp->next;
			temp = temp->next;
		}
		if ((temp->ID < k % maxSpace) && (temp->next->ID >= k % maxSpace))
			return temp->next;
		
		return head;
	}
	//Check if machine exists
	bool searchMachine(unsigned long long int k)
	{
		if (isEmpty())
		{
			return false;
		}

		Machine* temp = head;
		while (temp->next != head)
		{
			if (temp->ID == k)
				return true;
			temp = temp->next;
		}
		if (temp->ID == k)
			return true;
		return false;
	}

	void addMachine()
	{
		if (isFull())
		{
			cout << "\nSystem is Full. No machines can be added at the moment.\n";
			return;
		}
		unsigned long long int k;
		char choice;
		//Take Input
		do
		{
			cout << "\nDo you wish to enter ID directly or enter name of machine and automatically generate ID?\n"
				<< "1. Enter ID\n"
				<< "2. Enter Name\n";
			cin >> choice;
			if (choice == '1')
			{
				do
				{
					cout << "\nEnter ID: \n";
					cin >> k;
					if (k < 0 || k >= maxSpace)
						cout << "\nInvalid ID, this is a " << bits << " bit system, so please enter a number between 0 and " << maxSpace - 1 << ".\n";
					else if (searchMachine(k))
						cout << "\nThis ID already exists, please enter new ID.\n";
				} while (k < 0 || k >= maxSpace || searchMachine(k));
			}
			else if (choice == '2')
			{
				do
				{
					string name;
					cout << "\nEnter Name: \n";
					cin.ignore();
					getline(cin, name);
					SHA1 checksum;
					checksum.update(name);
					string hash = checksum.final();
					string reduced_hash = extractLastNBits(bits, hash);
					k = binaryStringToInt(reduced_hash);
					k = k % maxSpace;
					while (searchMachine(k))
					{
						k += 1;
					}
				} while (k < 0 || k >= maxSpace || searchMachine(k));
			}
			else
				cout << "\nInvalid choice!\n";
		} while (choice != '1' && choice != '2');

		wstring folderName = to_wstring(k);

		//Create folder for machine to store files
		if (createDirectory(folderName)) {
			wcout << "Folder for machine created successfully: " << folderName << endl;
		}
		else {
			cerr << "Error creating folder for this machine" << endl;
		}

		Machine* new_machine = new Machine(treeSize);
		new_machine->ID = k;
		new_machine->next = NULL;
		new_machine->tableSize = bits;
		//Insert at head
		if (head == NULL)
		{
			head = new_machine;
			tail = new_machine;
			tail->next = head;
		}
		//Insert according to value
		else
		{
			if (new_machine->ID < head->ID)
			{
				tail->next = new_machine;
				new_machine->next = head;
				head = new_machine;
			}
			else if (new_machine->ID > tail->ID)
			{
				new_machine->next = head;
				tail->next = new_machine;
				tail = new_machine;
			}
			else
			{
				Machine* temp = head;
				while ((temp->next != head) && (temp->next->ID < new_machine->ID))
					temp = temp->next;
				new_machine->next = temp->next;
				temp->next = new_machine;
			}
		}
		//Update routing tables to cater for new machine
		createRoutingTables();
		//Distribute tasks between successor and new machine
		Queue<string> q;
		Machine* distribute = new_machine->next;
		//Add all tasks of successor to a queue
		distribute->tree.addQueue(q);
		while (!q.empty())
		{
			SHA1 checksum;
			const string hash = checksum.from_file(q.front());
			string reduced_hash = extractLastNBits(bits, hash);
			unsigned long long int k = binaryStringToInt(reduced_hash);
			k = k % maxSpace;
			//Re-add tasks to trees of new machine and successor
			distribute->tree.deletion(k);
			addHelper(q.front(), new_machine->ID, distribute->ID);

			q.pop();
		}
		cout << "\nMachine with ID " << k << " successfully added!\n";
		curr_machines += 1;
	}

	void deleteMachine(unsigned long long int k)
	{
		if (isEmpty())
		{
			cout << "\nRing is currently empty!\n";
			return;
		}
		if (!searchMachine(k))
		{
			cout << "\nMachine with ID " << k << " does not exist!\n";
			return;
		}
		Machine* temp = head;
		//Delete at Head
		if (temp->ID == k)
		{
			Queue<string> q;
			Machine* remove = temp;
			tail->next = remove->next;
			head = remove->next;
			//Update tables
			createRoutingTables();
			//Add all files to queue
			remove->tree.addQueue(q);
			while (!q.empty())
			{
				//Add files from queue to successor
				deleteHelper(q.front(), succ(remove->ID)->ID, remove->ID);
				q.pop();
			}
			wstring x = to_wstring(remove->ID);
			//Remove machine folder
			deleteDirectory(x);
			delete remove;
			cout << "\nMachine with ID " << k << " successfully deleted!\n";
			curr_machines += -1;
			return;
		}
		//Find Machine first where found, delete
		while (temp->next != head)
		{
			if (temp->next->ID == k)
			{
				Queue<string> q;
				Machine* remove = temp->next;
				temp->next = temp->next->next;
				if (remove == head)
					head = remove->next;
				else if (remove == tail)
					tail = temp;
				//Update routing tables
				createRoutingTables();
				//Add all files into queue
				remove->tree.addQueue(q);
				while (!q.empty())
				{
					//Add files from queue to successor
					deleteHelper(q.front(), remove->next->ID, remove->ID);
					q.pop();
				}
				wstring x = to_wstring(remove->ID);
				//Delete folder
				deleteDirectory(x);
				delete remove;
				cout << "\nMachine with ID " << k << " successfully deleted!\n";
				curr_machines += -1;
				return;
			}
			temp = temp->next;
		}

	}

	void createRoutingTables()
	{
		if (isEmpty())
			return;

		Machine* temp = head;
		while (temp->next != head)
		{
			//Clear list
			temp->RouteTable.clear();
			for (int i = 0; i < bits; ++i)
			{
				//Add Machines in table
				temp->RouteTable.insert(succ(temp->ID + pow(2, i)));
			}
			temp = temp->next;
		}
		//Clear list
		temp->RouteTable.clear();
		for (int i = 0; i < bits; ++i)
		{
			//Add machines in table
			temp->RouteTable.insert(succ(temp->ID + pow(2, i)));
		}
	}

	void displayRoutingTables()
	{
		int k;
		cout << "\nEnter ID of the machine whose routing table you wish to see: \n";
		cin >> k;
		
		if (!searchMachine(k))
		{
			cout << "\nMachine with that ID does not exist.\n";
			return;
		}
		//Find machine
		Machine* temp = head;
		while (temp->next != head)
		{
			if (temp->ID == k)
				break;
			temp = temp->next;
		}
		cout << "\nShowing Routing Table of Machine ID " << temp->ID << ":\n";
		int i = 0;
		//Display values from Routing table
		Node<Machine*>* temp_head = temp->RouteTable.head;
		while (temp_head)
		{
			cout << "Entry " << i + 1 << ": " << temp_head->data->ID << endl;
			temp_head = temp_head->next;
			i++;
		}
	}
	//Display RingDHT
	void displayMachines()
	{
		if (isEmpty())
			return;

		cout << "HEAD: " << head->ID << endl << "TAIL:" << tail->ID << endl;
		cout << endl;
		Machine* temp = head;
		while (temp->next != head)
		{
			cout << temp->ID << " -> ";
			temp = temp->next;
		}
		cout << temp->ID;
		cout << endl;
	}

	void displayTree(unsigned long long int k)
	{
		//Find Machine
		Machine* start = head;
		while (start->ID != k)
			start = start->next;
		
		cout << "\nB-Tree of machine with ID " << start->ID << ":\n";
		//Display Tree
		start->tree.traverse();
		cout << endl;
	}
	//Helper function to copy files from machine into another while deleting
	void deleteHelper(string filename, int start_ID, int remove_node)
	{
		SHA1 checksum;
		const string hash = checksum.from_file(filename);
		string reduced_hash = extractLastNBits(bits, hash);
		unsigned long long int k = binaryStringToInt(reduced_hash);
		k = k % maxSpace;

		Machine* start = head;
		while (start->ID != start_ID)
			start = start->next;

		const string temp_string = filename;
		string substr = to_string(remove_node);
		substr += "/";
		removeSubstring(filename, substr);

		string copy_file = to_string(start->ID);
		copy_file += "/";
		copy_file += filename;
		copyFile(temp_string, copy_file);
		start->tree.insert(k, copy_file);
		if (remove(temp_string.c_str()))
		{
			cout << "Error deleting file";
		}
		return;

	}
	//Helper to distribute files to correct places when new machine is added
	void addHelper(string filename, int start_ID, int remove_node)
	{
		SHA1 checksum;
		const string hash = checksum.from_file(filename);
		string reduced_hash = extractLastNBits(bits, hash);
		unsigned long long int k = binaryStringToInt(reduced_hash);
		k = k % maxSpace;

		Machine* start = head;
		while (start->ID != start_ID)
			start = start->next;

		const string temp_string = filename;
		string substr = to_string(remove_node);
		substr += "/";
		removeSubstring(filename, substr);

		if (k > tail->ID)
		{
			string copy_file = to_string(head->ID);
			copy_file += "/";
			copy_file += filename;
			copyFile(temp_string, copy_file);
			if (remove(temp_string.c_str()))
			{
				cout << "Error deleting file";
			}
			head->tree.insert(k, copy_file);
			return;
		}

		while (true)
		{
			if (start->ID == k)
			{
				string copy_file = to_string(start->ID);
				copy_file += "/";
				copy_file += filename;
				copyFile(temp_string, copy_file);
				if (remove(temp_string.c_str()))
				{
					cout << "Error deleting file";
				}
				start->tree.insert(k, copy_file);
				return;
			}
			else if (start->ID < k && k <= start->RouteTable.head->data->ID)
			{
				start = start->RouteTable.head->data;
				string copy_file = to_string(start->ID);
				copy_file += "/";
				copy_file += filename;
				start->tree.insert(k, copy_file);
				copyFile(temp_string, copy_file);
				if (remove(temp_string.c_str()))
				{
					cout << "Error deleting file";
				}
				return;
			}
			else if (start == tail && k <= start->RouteTable.head->data->ID)
			{
				start = start->RouteTable.head->data;
				string copy_file = to_string(start->ID);
				copy_file += "/";
				copy_file += filename;
				copyFile(temp_string, copy_file);
				if (remove(temp_string.c_str()))
				{
					cout << "Error deleting file";
				}
				start->tree.insert(k, copy_file);
				return;
			}
			else
			{
				Node<Machine*>* temp = start->RouteTable.head;
				temp = temp->next;
				start = temp->data;
			}
		}

	}
	//Function to add file
	void addFile(string filename, int start_ID)
	{
		if (!searchMachine(start_ID))
		{
			cout << "\nMachine with that ID does not exist!\n";
			return;
		}

		fstream file;
		file.open(filename, ios::in);
		
		if (!file.is_open())
		{
			cout << "\nError opening file! Please recheck if file exists.\n";
			return;
		}
		file.close();

		//Hashing file
		SHA1 checksum;
		const string hash = checksum.from_file(filename);
		//Extracting N bits from hash according to system
		string reduced_hash = extractLastNBits(bits, hash);
		//Converting extracted binary value to decimal
		unsigned long long int k = binaryStringToInt(reduced_hash);
		//Modding with maximum number of machines to find final hash value
		k = k % maxSpace;

		cout << "\nKey of file: " << k << endl;

		Machine* start = head;
		while (start->ID != start_ID)
			start = start->next;

		while (true)
		{
			//Same steps just for different cases
			if (start->ID == k)
			{
				//Add folder path behind filename
				string copy_file = to_string(start->ID);
				copy_file += "/";
				copy_file += filename;
				//Create copy of file in the folder
				copyFile(filename, copy_file);
				//Insert path of copy into B-Tree
				start->tree.insert(k, copy_file);
				cout << "\nFile inserted successfully at Machine ID: " << start->ID << endl;
				return;
			}
			else if (start->ID < k && k <= start->RouteTable.head->data->ID)
			{
				start = start->RouteTable.head->data;
				cout << "\nKEY not found on this Machine, routing to Machine with ID " << start->ID << ".\n";
				string copy_file = to_string(start->ID);
				copy_file += "/";
				copy_file += filename;
				start->tree.insert(k, copy_file);
				copyFile(filename, copy_file);
				cout << "\nFile inserted successfully at Machine ID: " << start->ID << endl;
				return;
			}
			else if (start == tail && k <= start->RouteTable.head->data->ID)
			{
				start = start->RouteTable.head->data;
				cout << "\nKEY not found on this Machine, routing to Machine with ID " << start->ID << ".\n";
				string copy_file = to_string(start->ID);
				copy_file += "/";
				copy_file += filename;
				copyFile(filename, copy_file);
				start->tree.insert(k, copy_file);
				cout << "\nFile inserted successfully at Machine ID: " << start->ID << endl;
				return;
			}
			else if (start == tail && k > start->ID)
			{
				cout << "\nKEY not found on this Machine, routing to Machine with ID " << head->ID << ".\n";
				string copy_file = to_string(head->ID);
				copy_file += "/";
				copy_file += filename;
				copyFile(filename, copy_file);
				head->tree.insert(k, copy_file);
				cout << "\nFile inserted successfully at Machine ID: " << head->ID << endl;
				return;
			}
			else
			{
				Node<Machine*>* temp = start->RouteTable.head;
				temp = temp->next;
				start = temp->data;
				cout << "\nKEY not found on this Machine, routing to Machine with ID " << start->ID << ".\n";
			}
		}
	}
	//Function to delete file
	void deleteFile(string filename, int start_ID)
	{
		if (!searchMachine(start_ID))
		{
			cout << "\nMachine with that ID does not exist!\n";
			return;
		}

		fstream file;
		file.open(filename, ios::in);

		if (!file.is_open())
		{
			cout << "\nError opening file! Please recheck if file exists.\n";
			return;
		}
		file.close();

		//Hashing file
		SHA1 checksum;
		const string hash = checksum.from_file(filename);
		//Extracting last N bits according to system
		string reduced_hash = extractLastNBits(bits, hash);
		//Converting extracted bits from binary to decimal
		unsigned long long int k = binaryStringToInt(reduced_hash);
		//Mod with maximum number of machines to find final hash value
		k = k % maxSpace;

		cout << "\nKey of file: " << k << endl;

		Machine* start = head;
		while (start->ID != start_ID)
			start = start->next;

		while (true)
		{
			//Same logic as addFile function
			if (start->ID == k)
			{
				string del_file = to_string(start->ID);
				del_file += "/";
				del_file += filename;
				//Delete from B-Tree
				start->tree.deletion(k);
				//Delete actual file
				if (remove(del_file.c_str()))
				{
					cout << "Error deleting file";
				}
				cout << "\nFile deleted successfully at Machine ID: " << start->ID << endl;
				cout << "\nUpdated Tree at Machine ID: " << start->ID << endl;
				//Print updated B-Tree
				start->tree.traverse();
				return;
			}
			else if (start->ID < k && k <= start->RouteTable.head->data->ID)
			{
				start = start->RouteTable.head->data;
				cout << "\nKEY not found on this Machine, routing to Machine with ID " << start->ID << ".\n";
				start->tree.deletion(k);
				string del_file = to_string(start->ID);
				del_file += "/";
				del_file += filename;
				if (remove(del_file.c_str()))
				{
					cout << "Error deleting file";
				}
				cout << "\nFile deleted successfully at Machine ID: " << start->ID << endl;
				cout << "\nUpdated Tree at Machine ID: " << start->ID << endl;
				start->tree.traverse();
				return;
			}
			else if (start == tail && k <= start->RouteTable.head->data->ID)
			{
				start = start->RouteTable.head->data;
				cout << "\nKEY not found on this Machine, routing to Machine with ID " << start->ID << ".\n";
				start->tree.deletion(k);
				string del_file = to_string(start->ID);
				del_file += "/";
				del_file += filename;
				if (remove(del_file.c_str()))
				{
					cout << "Error deleting file";
				}
				cout << "\nFile deleted successfully at Machine ID: " << start->ID << endl;
				cout << "\nUpdated Tree at Machine ID: " << start->ID << endl;
				start->tree.traverse();
				return;
			}
			else if (start == tail && k > start->ID)
			{
				cout << "\nKEY not found on this Machine, routing to Machine with ID " << head->ID << ".\n";
				head->tree.deletion(k);
				string del_file = to_string(head->ID);
				del_file += "/";
				del_file += filename;
				if (remove(del_file.c_str()))
				{
					cout << "Error deleting file";
				}
				cout << "\nFile deleted successfully at Machine ID: " << head->ID << endl;
				cout << "\nUpdated Tree at Machine ID: " << head->ID << endl;
				head->tree.traverse();
				return;
			}
			else
			{
				Node<Machine*>* temp = start->RouteTable.head;
				temp = temp->next;
				start = temp->data;
				cout << "\nKEY not found on this Machine, routing to Machine with ID " << start->ID << ".\n";
			}
		}
	}
};