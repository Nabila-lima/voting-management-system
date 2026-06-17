#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>
#define Max_Year 9999
#define Min_Year 1900
#define Max_NID_number 20
#define Max_Username 20
#define Max_Password 20
#define File_Name "Candidates.bin"
#define Max_occupation_or_post 50
#define Max_Name 50
#define Area_or_logo 50
#define File_Header_Size sizeof(s_Candidateinfo)
COORD coord = {0, 0};
typedef struct // structure to store date
{
    int year;
    int month;
    int date;
} Date;
typedef struct // to call in program
{
    char Post[Max_occupation_or_post]; // declare the character data type
    char CandidateName[Max_Name];      // declare the character data type
    char CandidateLogo[Area_or_logo];  // declare the character data type
    unsigned int CandicateSerial;
    int VoteCount; // declare the integer data type
} s_Candidateinfo;
typedef struct
{
    char Name[Max_Name];
    Date DateOfBirth;
    long long int VoterNID;
    char Area[Area_or_logo];
    char Occupation[Max_occupation_or_post];
    int VoteCount;
} VoterInfo;

int ValidName(const char *name)
{
    int validName = 1;
    int len = 0;
    int i = 0;
    len = strlen(name);
    for (i = 0; i < len; ++i)
    {
        if (!(isalpha(name[i])) && (name[i] != '\n') && (name[i] != ' '))
        {
            validName = 0;
            break;
        }
    }
    return validName;
}

int LeapYear(int year)
{
    return (((year % 4 == 0) &&
             (year % 100 != 0)) ||
            (year % 400 == 0));
}

int ValidDate(Date *validDate)
{
    // check range of year,month and day
    if (validDate->year > Max_Year ||
        validDate->year < Min_Year)
        return 0;
    if (validDate->month < 1 || validDate->month > 12)
        return 0;
    if (validDate->date < 1 || validDate->date > 31)
        return 0;
    // Handle feb days in leap year
    if (validDate->month == 2)
    {
        if (LeapYear(validDate->year))
            return (validDate->date <= 29);
        else
            return (validDate->date <= 28);
    }
    // handle months which has only 30 days
    if (validDate->month == 4 || validDate->month == 6 ||
        validDate->month == 9 || validDate->month == 11)
        return (validDate->date <= 30);
    return 1;
}

void PrintMessageCenter(const char *message)
{
    int len = 0;
    int pos = 0;
    // calculate how many space need to print
    len = (78 - strlen(message)) / 2;
    printf("\t\t\t");
    for (pos = 0; pos < len; pos++)
    {
        // print space
        printf(" ");
    }
    // print message
    printf("%s", message);
}
void gotoxy(int x, int y)
{
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void HeadMessage(const char *message)
{
    system("cls");
    gotoxy(40, 2);
    printf("*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*");
    gotoxy(40, 3);
    printf("*.*.*.*.*.*.                                                   .*.*.*.*.*.*");
    gotoxy(40, 4);
    printf("*.*.*.*.*.*.         Mini Voting System Project in C           .*.*.*.*.*.*");
    gotoxy(40, 5);
    printf("*.*.*.*.*.*.                                                   .*.*.*.*.*.*");
    gotoxy(40, 6);
    printf("*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*");
    gotoxy(40, 7);
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    gotoxy(20, 8);
    PrintMessageCenter(message);
    gotoxy(40, 9);
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    gotoxy(40, 10);
}
void WelcomeMessage()

{
    gotoxy(50, 10);
    HeadMessage("Developed By- Nabila Akter Lima ");
    printf("*.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.*\n");
    printf("\t\t\t\t\t............................................................................\n");
    printf("\t\t\t\t\t             _   _                                 _     _            \n");
    printf("\t\t\t\t\t /\\   /\\___ | |_(_)_ __   __ _     /\\/\\   __ _  ___| |__ (_)_ __   ___ \n");
    printf("\t\t\t\t\t \\ \\ / / _ \\| __| | '_ \\ / _` |   /    \\ / _` |/ __| '_ \\| | '_ \\ / _ \\ \n");
    printf("\t\t\t\t\t  \\ V / (_) | |_| | | | | (_| |  / /\\/\\ \\ (_| | (__| | | | | | | |  __/ \n");
    printf("\t\t\t\t\t   \\_/ \\___/ \\__|_|_| |_|\\__, |  \\/    \\/\\__,_|\\___|_| |_|_|_| |_|\\___| \n");
    printf("\t\t\t\t\t                         |___/                                         \n");
    printf("\t\t\t\t\t............................................................................\n");
    printf("\t\t\t\t\t*.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.**.*\n");
    printf("\t\t\t\t\t\t\t\tEnter any key to continue.....");
    getch();

    return 0;
}

void checkVoterInfoFile()
{
    FILE *file;
    char filename[] = "voterinfo.bin";

    // Open the file in read mode
    file = fopen(filename, "rb");

    if (file == NULL)
    {
        // File doesn't exist, create an empty file
        file = fopen(filename, "wb");
        if (file != NULL)
        {
            printf("Voter Info file created successfully.\n");
        }
        else
        {
            printf("Error creating Voter Info file.\n");
            exit(1);
        }
    }
    else
    {
        // File exists, close it
        fclose(file);
    }
}

void general_login()
{
    checkVoterInfoFile();
    FILE *file;
    VoterInfo voter;
    int status = 0;
    char filename[] = "voterinfo.bin"; // Define the filename directly

    file = fopen(filename, "rb");
    if (file == NULL)
    {
        printf("\n\t\t\t\t\tError opening the file.\n");
        exit(1);
    }

    HeadMessage("GENERAL LOGIN");

    printf("\n\t\t\t\t\tPlease enter your NID and Name:\n");

    printf("\n\t\t\t\t\tVoter NID: ");
    fflush(stdin);
    scanf("%lli", &voter.VoterNID); // Use the address-of operator to pass the pointer to scanf

    printf("\n\t\t\t\t\tEnter your name: ");
    fflush(stdin);
    fgets(voter.Name, Max_Name, stdin);
    voter.Name[strcspn(voter.Name, "\n")] = '\0';

    // Check if the name and NID contain valid characters
    if (!ValidName(voter.Name))
    {
        printf("\n\t\t\t\t\tInvalid name. Only alphabetic characters, spaces, and newlines are allowed.\n");
        fclose(file);
        return;
    }

    // Search for the entered NID and Name in the file
    int found = 0;
    while (fread(&voter, sizeof(VoterInfo), 1, file))
    {
        if (voter.VoterNID == voter.VoterNID && strcmp(voter.Name, voter.Name) == 0) // Fix the comparison logic
        {
            found = 1;
            break;
        }
    }

    if (found)
    {
        printf("\n\t\t\t\t\tLogin Successful!\n");
        general_menu();
        // Perform the desired actions for a successful login
        // For example, you can display a menu and allow the user to vote
    }
    else
    {
        printf("\n\t\t\t\t\tLogin Failed! Invalid NID or Name.\n");
        login();
    }
    fclose(file);
    printf("\n\t\t\t\t\tPress any key to continue.\n");
    getch();
    system("cls");
}

void registration()
{
    FILE *file;
    VoterInfo voter;
    int status = 0;
    char filename[] = "voterinfo.bin"; // Define the filename directly

    file = fopen(filename, "ab");
    if (file == NULL)
    {
        printf("\n\t\t\t\t\tError opening the file.\n");
        exit(1);
        return;
    }

    HeadMessage("REGISTRATION MENU");

    printf("\n\t\t\t\t\tPlease enter the following details:\n");

    printf("\n\t\t\t\t\tVoter NID  = ");
    fflush(stdin);
    scanf("%lli", &voter.VoterNID);
    do
    {
        printf("\n\t\t\t\t\tVoter Name  = ");
        fflush(stdin);
        fgets(voter.Name, Max_Name, stdin);
        status = ValidName(voter.Name);
        if (!status)
        {
            printf("\n\n\t\t\t\t\tName contain invalid character. Please enter again.");
        }
    } while (!status);
    do
    {
        // get date year,month and day from user
        printf("\n\t\t\t\t\tEnter date in format (day/month/year): ");
        scanf("%d/%d/%d", &voter.DateOfBirth.date, &voter.DateOfBirth.month, &voter.DateOfBirth.year);
        // check date validity
        status = ValidDate(&voter.DateOfBirth);
        if (!status)
        {
            printf("\n\t\t\t\t\tPlease enter a valid date.\n");
        }
    } while (!status);

    do
    {
        printf("\n\t\t\t\t\tVoter Area  = ");
        fflush(stdin);
        fgets(voter.Area, Area_or_logo, stdin);
        status = ValidName(voter.Area);
        if (!status)
        {
            printf("\n\t\t\t\t\tContain invalid character. Please enter again.");
        }
    } while (!status);
    do
    {
        printf("\n\t\t\t\t\t Occupation  = ");
        fflush(stdin);
        fgets(voter.Occupation, Max_occupation_or_post, stdin);
        status = ValidName(voter.Occupation);
        if (!status)
        {
            printf("\n\t\t\t\t\tContain invalid character. Please enter again.");
        }
    } while (!status);

    fwrite(&voter, sizeof(VoterInfo), 1, file);
    fclose(file);

    printf("\nRegistration successful. Voter information saved to file.\n");
    system("cls");
    login();
}
void adminLogin()
{
    system("cls");
    char username[Max_Username];
    char password[Max_Password];
    int i = 0, c, L = 0;
    HeadMessage("Admin Login");
    do
    {
        gotoxy(55, 12);
        printf("Username : ");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = '\0'; // Remove the newline character

        gotoxy(55, 15);
        printf("Password : ");
        i = 0;
        while (i < Max_Password)
        {
            c = getch();
            if (c == 13) // Enter key
                break;
            else if (c == 8) // Backspace key
            {
                if (i > 0)
                {
                    i--;
                    printf("\b \b");
                }
            }
            else
            {
                password[i] = c;
                printf("*");
                i++;
            }
        }
        password[i] = '\0';

        if (!strcmp(username, "admin") && !strcmp(password, "admin"))
        {
            gotoxy(45, 18);
            printf("***********************   Login Successful   ***********************");
            gotoxy(45, 20);
            printf("LOADING PLEASE WAIT..........");
            for (i = 0; i < 5; i++)
            {
                printf(".");
                Sleep(500);
            }
            // Code for admin functionality or menu
            break;
        }
        else
        {
            gotoxy(55, 23);
            printf("Login Failed!! Enter Username & Password Again.");
            L++;
        }
    } while (L <= 3);
    if (L > 3)
    {
        HeadMessage("Login Failed");
        gotoxy(70, 12);
        printf("Sorry, Unknown User.");
        getch();
        system("cls");
    }
    system("cls");
    menu();
}

void login()
{
    FILE *fp;
    char new;
    int choice = 0;

    while (1)
    {
        system("cls");

        HeadMessage("Login Options");

        printf("\n");

        gotoxy(50, 12);
        printf("1. General Login\n");
        gotoxy(50, 14);
        printf("2. Voter Registration\n");
        gotoxy(50, 16);
        printf("3. Admin Login\n");
        gotoxy(50, 18);
        printf("0. Exit\n");
        printf("\n");
        gotoxy(50, 20);
        printf("Enter your choice: ");
        fflush(stdin);
        choice = getche();
        // Consume the newline character

        switch (choice)
        {
        case '1':
            general_login();
            system("cls");
            break;
        case '2':
            registration();
            system("cls");
            break;
        case '3':
            adminLogin();
            system("cls");
            break;
        case '0':
            system("cls");
            gotoxy(40, 2);
            printf("*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*");
            gotoxy(40, 3);
            printf("*.*.*.*.*.*.                                                   .*.*.*.*.*.*");
            gotoxy(40, 4);
            printf("*.*.*.*.*.*.                 Thank You!!!                      .*.*.*.*.*.*");
            gotoxy(40, 5);
            printf("*.*.*.*.*.*.                                                   .*.*.*.*.*.*");
            gotoxy(40, 6);
            printf("*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*");
            exit(1);
            break;
        default:
            printf("\n\n\t\t\t\t\tINVALID INPUT!!! Try again.....");
        }
    };
}
void CandicateDatabase()
{
    s_Candidateinfo CandicateDatabase = {0};
    FILE *fp = NULL;
    int status = 0;
    fp = fopen(File_Name, "ab+");
    if (fp == NULL)
    {
        printf("\n\t\t\t\t\tFile is not opened\n");
        exit(1);
    }
    HeadMessage("ADD NEW Candicates");
    gotoxy(40, 11);
    printf("ENTER YOUR DETAILS BELOW:");
    gotoxy(40, 12);
    printf("----------------------------------------------------------------");
    gotoxy(40, 15);
    printf("Candidate ID  = ");
    fflush(stdin);
    scanf("%u", &CandicateDatabase.CandicateSerial);

    do
    {
        printf("\n\t\t\t\t Candidate Name  = ");
        fflush(stdin);
        fgets(CandicateDatabase.CandidateName, Max_Name, stdin);
        status = ValidName(CandicateDatabase.CandidateName);
        if (!status)
        {
            printf("\n\n\t\t\t\t\tName contain invalid character. Please enter again.");
        }
    } while (!status);

    do
    {
        printf("\n\t\t\t\t\tPost Name  = ");
        fflush(stdin);
        fgets(CandicateDatabase.Post, Max_occupation_or_post, stdin);
        status = ValidName(CandicateDatabase.Post);
        if (!status)
        {
            printf("\n\t\t\t\t\tPost Name contain invalid character. Please enter again.");
        }
    } while (!status);
}

void SearchCandidate()
{
    int found = 0;
    int candicateid = 0;
    s_Candidateinfo CandicateDatabase = {0};
    FILE *fp = NULL;
    fp = fopen(File_Name, "rb");
    if (fp == NULL)
    {
        printf("\n\t\t\t\t\tFile is not opened\n");
        exit(1);
    }
    HeadMessage("SEARCH Candidate");
    // put the control on Candidate detail
    if (fseek(fp, File_Header_Size, SEEK_SET) != 0)
    {
        fclose(fp);
        printf("\n\t\t\t\t\tFacing issue while reading file\n");
        exit(1);
    }
    gotoxy(40, 11);
    printf("Enter Candidate ID NO to search : ");
    fflush(stdin);
    scanf("%u", &candicateid);
    while (fread(&CandicateDatabase, sizeof(CandicateDatabase), 1, fp))
    {
        if (CandicateDatabase.CandicateSerial == candicateid)
        {
            found = 1;
            break;
        }
    }
    if (found)
    {
        gotoxy(40, 14);
        printf("Candidate id = %d\n", CandicateDatabase.CandicateSerial);
        gotoxy(40, 16);
        printf("Candidate name = %s", CandicateDatabase.CandidateName);
        gotoxy(40, 18);
        printf("Post Name = %s", CandicateDatabase.Post);
    }
    else
    {
        printf("\n\t\t\t\t\tNo Record");
    }
    fclose(fp);
    printf("\n\n\n\t\t\t\t\tPress any key to go to main menu.....");
    fflush(stdin);
    getchar();
}

void ViewCandidateInfo()
{
    int found = 0;
    s_Candidateinfo CandicateDatabase = {0};
    FILE *fp = NULL;
    unsigned int countCandicate = 1;
    HeadMessage("VIEW Candidate DETAILS");
    fp = fopen(File_Name, "rb");
    if (fp == NULL)
    {
        printf("\n\t\t\t\t\tFile is not opened\n");
        exit(1);
    }
    if (fseek(fp, File_Header_Size, SEEK_SET) != 0)
    {
        fclose(fp);
        printf("\n\t\t\t\t\tFacing issue while reading file\n");
        exit(1);
    }
    // Print Candidate count

    while (fread(&CandicateDatabase, sizeof(CandicateDatabase), 1, fp))
    {

        printf("\n\t\t\t\t Candidate %d\n\n", countCandicate);
        printf("\n\t\t\t\t Candidate id = %u\n", CandicateDatabase.CandicateSerial);
        printf("\n\t\t\t\t Candidate Name = %s", CandicateDatabase.CandidateName);
        printf("\n\t\t\t\t\tPost Name = %s", CandicateDatabase.Post);

        found = 1;
        countCandicate++;
    }
    fclose(fp);
    if (!found)
    {
        printf("\n\t\t\t\t\tNo Record");
    }
    printf("\n\t\t\t\t\tPress any key to go to main menu.....");
    fflush(stdin);
    getchar();
}

void DeleteCandidateInfo()
{
    int found = 0;
    int CandidateDelete = 0;
    s_Candidateinfo CandicateDatabase = {0};
    FILE *fp = NULL;
    FILE *tmpFp = NULL;
    HeadMessage("Delete Candidate Details");
    fp = fopen(File_Name, "rb");
    if (fp == NULL)
    {
        printf("\n\t\t\t\t\tFile is not opened\n");
        exit(1);
    }
    tmpFp = fopen("tmp.bin", "wb");
    if (tmpFp == NULL)
    {
        fclose(fp);
        printf("\n\t\t\t\t\tFile is not opened\n");
        exit(1);
    }
    fread(&CandicateDatabase, File_Header_Size, 1, fp);
    fwrite(&CandicateDatabase, File_Header_Size, 1, tmpFp);
    printf("\n\t\t\t\t\tEnter Candidate ID NO. for delete:");
    scanf("%d", &CandidateDelete);
    while (fread(&CandicateDatabase, sizeof(CandicateDatabase), 1, fp))
    {
        if (CandicateDatabase.CandicateSerial != CandidateDelete)
        {
            fwrite(&CandicateDatabase, sizeof(CandicateDatabase), 1, tmpFp);
        }
        else
        {
            found = 1;
        }
    }
    (found) ? printf("\n\t\t\t\t\tRecord deleted successfully.....") : printf("\n\t\t\t\t\tRecord not found");
    fclose(fp);
    fclose(tmpFp);
    remove(File_Name);
    rename("tmp.bin", File_Name);
}
void UpdateInfo()
{
    int found = 0;
    unsigned int empModi = 0;
    s_Candidateinfo CandicateDatabase = {0};
    FILE *fp = NULL;
    FILE *tmpFp = NULL;
    HeadMessage("Modify Candidate Details");
    fp = fopen(File_Name, "rb");
    if (fp == NULL)
    {
        printf("\n\t\t\t\t\tFile is not opened\n");
        exit(1);
    }
    tmpFp = fopen("tmp.bin", "wb");
    if (tmpFp == NULL)
    {
        fclose(fp);
        printf("\n\t\t\t\t\tFile is not opened\n");
        exit(1);
    }
    fread(&CandicateDatabase, File_Header_Size, 1, fp);
    fwrite(&CandicateDatabase, File_Header_Size, 1, tmpFp);
    printf("\n\t\t\t\t\tEnter employee ID NO. for Modification:");
    scanf("%u", &empModi);
    while (fread(&CandicateDatabase, sizeof(CandicateDatabase), 1, fp))
    {
        if (CandicateDatabase.CandicateSerial != empModi)
        {
            fwrite(&CandicateDatabase, sizeof(CandicateDatabase), 1, tmpFp);
        }
        else
        {
            found = 1;
        }
    }
    fclose(fp);
    fclose(tmpFp);
    remove(File_Name);
    rename("tmp.bin", File_Name);
    int status = 0;
    fp = fopen(File_Name, "ab+");
    if (fp == NULL)
    {
        printf("File is not opened\n");
        exit(1);
    }
    gotoxy(40, 11);
    printf("ENTER YOUR NEW DETAILS BELOW ");
    gotoxy(40, 12);
    printf("----------------------------------------------------------------");
    gotoxy(40, 15);
    printf("New Employee ID  = ");
    fflush(stdin);
    scanf("%u", &CandicateDatabase.CandicateSerial);

    do
    {
        printf("\n\t\t\t\t\tNew Employee Name  = ");
        fflush(stdin);
        fgets(CandicateDatabase.CandidateName, Max_Name, stdin);
        status = ValidName(CandicateDatabase.CandidateName);
        if (!status)
        {
            printf("\n\n\t\t\t\t\tName contain invalid character. Please enter again.");
        }
    } while (!status);

    do
    {
        printf("\n\t\t\t\t\tNew Post Name  = ");
        fflush(stdin);
        fgets(CandicateDatabase.Post, Max_occupation_or_post, stdin);
        status = ValidName(CandicateDatabase.Post);
        if (!status)
        {
            printf("\n\t\t\t\t\tPost Name contain invalid character. Please enter again.");
        }
    } while (!status);

    fwrite(&CandicateDatabase, sizeof(CandicateDatabase), 1, fp);
    fclose(fp);
}
void voteCandidates()
{
    char candidate_name[Max_Name];
    int status = 0;
    HeadMessage("Voting");
    printf("Enter candidate name: ");
    fgets(candidate_name, sizeof(candidate_name), stdin);
    candidate_name[strcspn(candidate_name, "\n")] = '\0'; // Remove trailing newline

    do
    {
        printf("\n\t\t\t\t Candidate Name  = ");
        fflush(stdin);
        fgets(candidate_name, sizeof(candidate_name), stdin);
        candidate_name[strcspn(candidate_name, "\n")] = '\0';
        if (!status)
        {
            printf("\n\n\t\t\t\t\tName contain invalid character. Please enter again.");
        }
    } while (!status);

    FILE *file = fopen("candidates.bin", "rb+");

    if (file == NULL)
    {
        printf("Error: Failed to open candidates file.\n");
        return;
    }

    s_Candidateinfo candidate;

    while (fread(&candidate, sizeof(s_Candidateinfo), 1, file))
    {
        if (strcmp(candidate.CandidateName, candidate_name) == 0)
        {
            candidate.VoteCount++;
            fseek(file, -sizeof(s_Candidateinfo), SEEK_CUR);
            fwrite(&candidate, sizeof(s_Candidateinfo), 1, file);
            fclose(file);
            printf("Voting successful!\n");
            return;
        }
    }

    fclose(file);
    printf("Invalid candidate name. Voting failed.\n");
}

void remove_vote()
{
    char candidate_name[50];
    HeadMessage("Voting");

    printf("\n\t\t\t\t\tEnter candidate name: ");
    fgets(candidate_name, sizeof(candidate_name), stdin);
    candidate_name[strcspn(candidate_name, "\n")] = '\0'; // Remove trailing newline

    FILE *file = fopen("candidates.bin", "rb+");

    if (file == NULL)
    {
        printf("\n\t\t\t\t\tError: Failed to open candidates file.\n");
        return;
    }

    s_Candidateinfo candidate;

    while (fread(&candidate, sizeof(s_Candidateinfo), 1, file))
    {
        if (strcmp(candidate.CandidateName, candidate_name) == 0)
        {
            if (candidate.VoteCount > 0)
            {
                candidate.VoteCount--;
                fseek(file, -sizeof(s_Candidateinfo), SEEK_CUR);
                fwrite(&candidate, sizeof(s_Candidateinfo), 1, file);
                fclose(file);
                printf("\n\t\t\t\t\tVote removed successfully!\n");
                return;
            }
            else
            {
                fclose(file);
                printf("\n\t\t\t\t\tCandidate has no votes. Removal failed.\n");
                return;
            }
        }
    }

    fclose(file);
    printf("\n\t\t\t\t\tInvalid candidate name. Removal failed.\n");
}
void calculate_results()
{
    FILE *file = fopen("candidates.bin", "rb");

    if (file == NULL)
    {
        printf("\n\t\t\t\t\tError: Failed to open candidates file.\n");
        return;
    }

    s_Candidateinfo candidates[100];
    int num_candidates = 0;

    while (fread(&candidates[num_candidates], sizeof(s_Candidateinfo), 1, file))
    {
        num_candidates++;
    }

    fclose(file);

    // Sort candidates based on votes (using bubble sort)
    for (int i = 0; i < num_candidates - 1; i++)
    {
        for (int j = 0; j < num_candidates - i - 1; j++)
        {
            if (candidates[j].VoteCount < candidates[j + 1].VoteCount)
            {
                s_Candidateinfo temp = candidates[j];
                candidates[j] = candidates[j + 1];
                candidates[j + 1] = temp;
            }
        }
    }

    printf("\n\t\t\t\t\tElection Results:\n");

    for (int i = 0; i < num_candidates; i++)
    {
        printf("Rank %d: %s, Votes: %d\n", i + 1, candidates[i].CandidateName, candidates[i].VoteCount);
    }
}

void general_menu()
{
    FILE *fp;
    char new;
    int choice = 0;
    long int recsize = sizeof(s_Candidateinfo);

    while (1)
    {

        system("cls");

        HeadMessage("General MENU");

        gotoxy(50, 14);
        printf("1.List of Candidates");
        gotoxy(50, 16);
        printf("2.Vote Candidate");
        gotoxy(50, 18);
        printf("3.Delete Vote");
        gotoxy(50, 20);
        printf("0.Exit");
        gotoxy(50, 22);
        printf("Enter choice => ");
        fflush(stdin);
        choice = getche();

        switch (choice)
        {
        case '1':
            system("cls");
            ViewCandidateInfo();
            break;
        case '2':
            system("cls");
            voteCandidates();
            break;
        case '3':
            system("cls");
            remove_vote();
            break;
        case '0':
            system("cls");
            gotoxy(40, 2);
            printf("*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*");
            gotoxy(40, 3);
            printf("*.*.*.*.*.*.                                                   .*.*.*.*.*.*");
            gotoxy(40, 4);
            printf("*.*.*.*.*.*.                 Thank You!!!                      .*.*.*.*.*.*");
            gotoxy(40, 5);
            printf("*.*.*.*.*.*.                                                   .*.*.*.*.*.*");
            gotoxy(40, 6);
            printf("*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*");
            exit(1);
            break;
        default:
            printf("\n\n\t\t\t\t\tINVALID INPUT!!! Try again.....");
        } // Switch Ended
    }     // Loop Ended
}

void menu()
{
    FILE *fp;
    char new;
    int choice = 0;
    long int recsize = sizeof(s_Candidateinfo);

    while (1)
    {

        system("cls");

        HeadMessage("MAIN MENU");

        gotoxy(50, 12);
        printf("1.Add Candidate");
        gotoxy(50, 14);
        printf("2.Search Candidate");
        gotoxy(50, 16);
        printf("3.View Candidate");
        gotoxy(50, 18);
        printf("4.Delete Candidate");
        gotoxy(50, 20);
        printf("5.Update Candidate Info");
        gotoxy(50, 22);
        printf("6.Voting Result");
        gotoxy(50, 24);
        printf("0.Exit");
        gotoxy(50, 26);
        printf("Enter choice => ");
        fflush(stdin);
        choice = getche();

        switch (choice)
        {
        case '1':
            system("cls");
            fseek(fp, 0, SEEK_END);
            new = 'y';
            while (new == 'y')
            {
                CandicateDatabase();
                fwrite(&CandicateDatabase, recsize, 1, fp);
                printf("\n\n\t\t\t\t Candidate ADDED SUCCESFULLY");
                printf("\n\n\t\t\t\t\t***************** ADD ANOTHER RECORD(y/n) *****************");
                fflush(stdin);
                new = getche();
            }

            break;
        case '2':
            system("cls");
            SearchCandidate();
            break;
        case '3':
            system("cls");
            ViewCandidateInfo();
            break;
        case '4':
            system("cls");

            DeleteCandidateInfo();

            break;
        case '5':
            system("cls");
            UpdateInfo();

            break;
        case '6':
            system("cls");
            calculate_results();
            break;
        case '0':
            system("cls");
            gotoxy(40, 2);
            printf("*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*");
            gotoxy(40, 3);
            printf("*.*.*.*.*.*.                                                   .*.*.*.*.*.*");
            gotoxy(40, 4);
            printf("*.*.*.*.*.*.                 Thank You!!!                      .*.*.*.*.*.*");
            gotoxy(40, 5);
            printf("*.*.*.*.*.*.                                                   .*.*.*.*.*.*");
            gotoxy(40, 6);
            printf("*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*");
            exit(1);
            break;
        default:
            printf("\n\n\t\t\t\t\tINVALID INPUT!!! Try again.....");
        } // Switch Ended
    }     // Loop Ended
}

int main()
{
    WelcomeMessage();
    login();
    return 0;
}
