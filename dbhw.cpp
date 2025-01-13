#include <iostream>
#include <string>
#include <fstream>
#include "functions.h"

// menu params
int menustate;
bool ismenuactive;

// some funny shit
int linecount;
bool AddingDone = false;

class StudentData {
public:
	std::string student_id;
	std::string student_name;
	std::string student_middlename;
	std::string student_surname;
	float student_averagemark;
	std::string student_job;
};

std::ostream& operator<<(std::ostream& os, const StudentData& NewStudent) {
	os << NewStudent.student_id << " " << NewStudent.student_surname << " " << NewStudent.student_name << " " << NewStudent.student_middlename << " " << NewStudent.student_averagemark << " " << NewStudent.student_job << std::endl;
	return os;
}

std::istream& operator>>(std::istream& is, StudentData& NewDataUser_Out) {
	is >> NewDataUser_Out.student_id >> NewDataUser_Out.student_surname >> NewDataUser_Out.student_name >> NewDataUser_Out.student_middlename >> NewDataUser_Out.student_averagemark >> NewDataUser_Out.student_job;
	return is;
}

void CountFileLines() {
	std::ifstream in("DataBase.txt");
	std::string line;

	std::ifstream inFile("file");
	linecount = std::count(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>(), '\n');
}

int mainmenuui() {

	std::cout << "Data Base of ITMO Students" << std::endl;
	std::cout << "1. Show all data in base" << std::endl;
	std::cout << "2. Add new Student" << std::endl;
	std::cout << "3. Delete Student" << std::endl;
	std::cout << "4. Exit" << std::endl;

	std::cout << "Choose action: ";
	std::cin >> menustate;

	return menustate;
}

void mainmenulogic() {
	ismenuactive = true;
	menustate = 0;

	if (ismenuactive) {
		mainmenuui();
	}

	do
	{
		if (menustate != 0)
		{
			ismenuactive = false;
			switch (menustate)
			{
			case 1:
				system("cls");
				ShowDataBase();
				break;
			case 2:
				system("cls");
				AddNewDataUser();
				break;
			case 3:
				system("cls");
				DeleteStudent();
				break;
			case 4:
				exit(true);
			default:
				std::cout << "Wrong! Pick another menu option from available" << std::endl;
				system("pause");
				system("cls");
				menustate = 0;
				mainmenuui();
			}
		}
	} while (true);
}

void BackToMainMenu() {
	system("cls");
	menustate = 0;
	mainmenulogic();
}

void DeleteStudent() {
	int userchoice;
	std::string idword;
	bool UserChoosedID = false;

	CountFileLines();

	if (linecount == 0) {
		std::cout << "No data to delete, please add some Students." << std::endl;
		system("pause");
	}
	if (linecount != 0) {
		DeleteID();
	}

	std::cout << "Do you want return to menu (0/1): ";
	std::cin >> userchoice;

	switch (userchoice) {
	case 0:
		system("cls");
		DeleteStudent();
		break;
	default:
		BackToMainMenu();
	}
}

int DeleteID() {
	std::string idword;
	std::fstream inpfile;
	std::ofstream tempfile("tempfile.txt");
	std::string line;
	int UserChoosedID = 0;
	int NotRandomDEEnter = 0;
	int IDChoosedConfirmed = 0;

	std::cout << "Data Base of ITMO Students" << std::endl;
	std::cout << "Are you really want to delete student? (0/1) ";
	std::cin >> NotRandomDEEnter;

	if (NotRandomDEEnter == 0) {
		system("cls");
		menustate = 0;
		mainmenulogic();
	}
	if (NotRandomDEEnter == 1) {
		system("cls");
		std::cout << "Data Base of ITMO Students" << std::endl;
		std::cout << "Write an ID of student you want to delete from DB: ";
		std::cin >> idword;

		inpfile.open("DataBase.txt", std::fstream::in);
		if (inpfile.is_open()) {
			while (std::getline(inpfile, line)) {
				if (line.substr(0, 3) == idword) {
					IDChoosedConfirmed++;
				}
			}
			inpfile.close();
		}
		if (IDChoosedConfirmed == 0) {
			std::cout << "Wrong ID. Returning to menu." << std::endl;
			system("pause");
			system("cls");
			DeleteStudent();
		}

		if (IDChoosedConfirmed >= 1) {
			inpfile.open("DataBase.txt", std::fstream::app | std::fstream::in);
			if (inpfile.is_open()) {
				while (std::getline(inpfile, line)) {
					if (line.substr(0, 3) != idword) {
						tempfile << line << std::endl;
					}
				}
				inpfile.close();
				tempfile.close();

				std::remove("DataBase.txt");
				std::rename("tempfile.txt", "DataBase.txt");
				IDChoosedConfirmed = 0;
				UserChoosedID++;
			}
		}
		if (UserChoosedID == 1) {
			std::cout << "You successfully deleted ID " << idword << std::endl;
			std::cout << "" << std::endl;
		}
		return idword, UserChoosedID;
	}
}

float AverageMarkCalculator() {
	std::cout << "\n";
	std::cout << "Average Mark Calculator\n";

	float averagemark = 0;
	float marks = 0;
	float summark = 0;
	int inputmark = 1;
	while (inputmark != 0) {
		std::cout << "Entered marks: " << marks << std::endl;
		std::cout << "Enter your mark (to end enter 0): ";
		std::cin >> inputmark;
		if (inputmark < 0 or inputmark > 5) {
			break;
		}
		if (inputmark == 0) {
			std::cout << "" << std::endl;
			break;
		}
		marks++;
		summark = summark + inputmark;
		averagemark = summark / marks;
		std::cout << "" << std::endl;
	}

	return averagemark;
}

void ShowDataBase() {
	int userchoice;

	std::cout << "Data Base of ITMO Students" << std::endl;
	std::cout << "1. Show all DB" << std::endl;
	std::cout << "2. Choose parametr to show" << std::endl;
	std::cout << "3. Back to menu" << std::endl;
	std::cout << "Choose one: ";
	std::cin >> userchoice;

	switch (userchoice) {
	case 1:
		ShowDB();
		break;
	case 2:
		ShowDBbyParametr();
		break;
	case 3:
		BackToMainMenu();
		break;
	default:
		std::cout << "SHOWDB Parametr ERROR! Pick another menu option from available" << std::endl;
		system("pause");
		system("cls");
		ShowDataBase();
		break;
	}
	
	int userchoice_after;
	std::cout << "Do you want return to menu (0/1): ";
	std::cin >> userchoice_after;

	switch (userchoice_after) {
	case 0:
		system("cls");
		ShowDataBase();
		break;
	case 1:
		BackToMainMenu();
		break;
	default:
		BackToMainMenu();
		break;
	}
}

void ShowDBbyParametr() {
	std::string UserChoiceID;
	std::string UserChoiceSurname;
	std::string UserChoiceAVGMark;
	std::string UserChoiceJob;

	std::string line;
	std::fstream inpfile;

	int IDChecked = 0;
	int LineChecked = 0;
	int userchoiceSDBP = 0;

	int student_checked = 0;

	CountFileLines();
	system("cls");

	if (linecount == 0) {
		std::cout << "DB is empty, please add some Data." << std::endl;
		system("pause");
	}
	else {
		std::cout << "Data Base of ITMO Students" << std::endl;
		std::cout << "Parametrs for DB" << std::endl;
		std::cout << "1. ID" << std::endl;
		std::cout << "2. Surname" << std::endl;
		std::cout << "3. AVG Mark" << std::endl;
		std::cout << "4. Job" << std::endl;

		std::cout << "Choose one: ";
		std::cin >> userchoiceSDBP;
		system("cls");

		switch (userchoiceSDBP) {
		case 1:
			while (IDChecked == 0) {
				std::cout << "Data Base of ITMO Students" << std::endl;
				std::cout << "Write ID: ";
				std::cin >> UserChoiceID;
				CountFileLines();

				inpfile.open("DataBase.txt", std::fstream::in);
				if (inpfile.is_open()) {
					while (std::getline(inpfile, line)) {
						if (line.find(UserChoiceID) != std::string::npos) {
							if (line.substr(0, 2) != UserChoiceID) {
								std::cout << line << std::endl;
								system("pause");
								IDChecked++;
								break;
							}
						}
						else {
							LineChecked++;
							if (LineChecked == linecount) {
								std::cout << "There is no ID " << UserChoiceID << ". Try another ID." << std::endl;
								system("pause");
								system("cls");
								break;
							}
						}
					}
					break;
				}
				inpfile.close();
				IDChecked--;
			}
			break;
		case 2:
			std::cout << "Data Base of ITMO Students" << std::endl;
			std::cout << "Write Surname: ";
			std::cin >> UserChoiceSurname;

			inpfile.open("DataBase.txt", std::fstream::in);
			if (inpfile.is_open()) {
				while (std::getline(inpfile, line)) {
					if (line.find(UserChoiceSurname) != std::string::npos) {
						if (UserChoiceSurname == (line.substr(4, UserChoiceSurname.length()))) {
							std::cout << line << std::endl;
							student_checked++;
						}
						if (student_checked == 0) {
							std::cout << "Wrong Surname. Returning to menu." << std::endl;
							system("pause");
							system("cls");
							ShowDataBase();
						}
					}
				}
				inpfile.close();
				system("pause");
			}
			break;
		case 3:
			std::cout << "Data Base of ITMO Students" << std::endl;
			std::cout << "Write AVG Mark: ";
			std::cin >> UserChoiceAVGMark;
			int UserChoiceAVGMarkLength;

			UserChoiceAVGMarkLength = UserChoiceAVGMark.length();

			inpfile.open("DataBase.txt", std::fstream::in);
			if (inpfile.is_open()) {
				while (std::getline(inpfile, line)) {
					if (line.find(UserChoiceAVGMark) != std::string::npos) {
						std::cout << line << std::endl;
						student_checked++;
					}
				}
				if (student_checked == 0) {
					std::cout << "There is no student with " << UserChoiceAVGMark << " avg mark. Returning to menu." << std::endl;
					system("pause");
					system("cls");
					ShowDataBase();
				}

				inpfile.close();
				system("pause");
			}
			break;
		case 4:
			std::cout << "Data Base of ITMO Students" << std::endl;
			std::cout << "Write Job: ";
			std::cin >> UserChoiceJob;
			int UserChoiceJobLength;

			UserChoiceJobLength = UserChoiceJob.length();

			inpfile.open("DataBase.txt", std::fstream::in);
			if (inpfile.is_open()) {
				while (std::getline(inpfile, line)) {
					if (line.find(UserChoiceJob) != std::string::npos) {
						std::cout << line << std::endl;
						student_checked++;
					}
				}
				if (student_checked == 0) {
					std::cout << "Wrong Job. Returning to menu." << std::endl;
					system("pause");
					system("cls");
					ShowDataBase();
				}

				inpfile.close();
				system("pause");
			}
			break;
		default:
			std::cout << "Wrong! Pick another menu option from available" << std::endl;
			system("pause");
			system("cls");
			ShowDataBase();
		}
	}
}

void AddNewDataUser() {
	std::fstream inpfile;
	std::string line;
	int UserChoiceANDU = 0;
	StudentData NewStudent;

	CountFileLines();

	if (!AddingDone) {
		std::cout << "Data Base of ITMO Students" << std::endl;
		std::cout << "1. Add new Student" << std::endl;
		std::cout << "2. Back to menu" << std::endl;
		std::cout << "Choose one: ";
		std::cin >> UserChoiceANDU;

		switch (UserChoiceANDU) {
		case 1:
			AddNewStudentInDB();
			break;
		default:
			BackToMainMenu();
			break;
		}
	}
	if (AddingDone) {
		std::cout << "Adding Done" << std::endl;
		system("pause");
		AddingDone = false;
	}

	system("cls");
	std::cout << "Data Base of ITMO Students" << std::endl;
	std::cout << "Do you want return to menu (0/1): ";
	std::cin >> UserChoiceANDU;
	if (UserChoiceANDU == 1) {
		BackToMainMenu();
	}
	if (UserChoiceANDU == 0) {
		system("cls");
		AddNewDataUser();
	}
	else {
		BackToMainMenu();
	}

	switch (UserChoiceANDU) {
	case 0:
		system("cls");
		AddNewDataUser();
		break;
	default:
		BackToMainMenu();
	}
}

int AddNewStudentInDB() {
	std::fstream inpfile;
	std::string line;

	std::string NewStudentID;
	std::string NewStudentName;
	std::string NewStudentMiddleName;
	std::string NewStudentSurname;
	std::string NewStudentJob;

	bool InfoWasEntered = false;
	bool NewIDConfirmed = false;
	bool SpaceFound = false;

	int IDFounded = 0;
	int IDLength;
	int PNLength;

	StudentData NewStudent;

	system("cls");
	std::cout << "Data Base of ITMO Students" << std::endl;
	if (!InfoWasEntered) {
		std::cout << "Enter ID (Example: 000): ";
		std::cin >> NewStudentID;
		IDLength = NewStudentID.length();
		while (IDLength != 3) {
			std::cout << "Incorrect ID. Please write allowed ID: ";
			std::cin >> NewStudentID;
			IDLength = NewStudentID.length();
			if (IDLength == 3) {
				break;
			}
		}

		if (IDLength == 3) {
			while ((!NewIDConfirmed || linecount != 0)) {
				IDFounded = 0;
				inpfile.open("DataBase.txt", std::fstream::app | std::fstream::in);
				if (inpfile.is_open()) {
					while (std::getline(inpfile, line)) {
						if (line.find(NewStudentID) != std::string::npos && NewStudentID == line.substr(0, 2)) {
							IDFounded += 1;
							break;
						}
					}
					inpfile.close();
				}
				if (IDFounded >= 1) {
					std::cout << "This ID was taken, please enter another: ";
					std::cin >> NewStudentID;
				}

				if (IDFounded == 0) {
					NewIDConfirmed = true;
					break;
				}
			}
		}
		NewStudent.student_id = NewStudentID;

		std::cout << "Enter Surname: ";
		std::cin >> NewStudentSurname;
		NewStudent.student_surname = NewStudentSurname;

		std::cout << "Enter Name: ";
		std::cin >> NewStudentName;
		NewStudent.student_name = NewStudentName;

		std::cout << "Enter Middle Name: ";
		std::cin >> NewStudentMiddleName;
		NewStudent.student_middlename = NewStudentMiddleName;

		NewStudent.student_averagemark = AverageMarkCalculator();

		std::cout << "\nEnter Job (if your job have multiple words, write it like GameDesigner): ";
		std::cin >> NewStudentJob;
		if (not NewStudentJob.find(' ')) {
			NewStudentJob.clear();
			SpaceFound = true;
			std::cout << "You entered a wrong job name. Returning to menu." << std::endl;
			system("pause");
			system("cls");
			mainmenulogic();
		}
		else {
			NewStudent.student_job = NewStudentJob;
		}
		InfoWasEntered++;
		system("cls");
	}
	if (InfoWasEntered) {
		inpfile.open("DataBase.txt", std::fstream::app | std::fstream::out);
		if (inpfile.is_open()) {
			inpfile << NewStudent;
		}

		if (!inpfile) {
			std::cout << "Error opening file" << std::endl;
		}
		inpfile.close();

		std::cout << "Data has been written, continue?" << std::endl;
		AddingDone = true;

		return AddingDone;

		system("pause");
	}
}

void ShowDB() {
	system("cls");
	std::fstream inpfile;
	std::string line;
	CountFileLines();

	std::cout << "Data Base of ITMO Students" << std::endl;
	if (linecount != 0) {
		inpfile.open("DataBase.txt", std::fstream::in);
		if (inpfile.is_open()) {
			while (true) {
				StudentData NewDataUser_Out;
				inpfile >> NewDataUser_Out;
				if (inpfile.eof()) {
					break;
				}
				std::cout << NewDataUser_Out;
			}
		}
		inpfile.close();
	}
	if (linecount == 0) {
		std::cout << "DB is empty, please add some Data." << std::endl;
		system("pause");
	}
}

int main() {
	mainmenulogic();
}