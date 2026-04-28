#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// Clears the console screen so old menu/output does not stack
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Clears bad input from cin to prevent input errors or infinite loops
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Pauses the program until the user presses Enter
void pauseProgram()
{
    cout << "\nPress Enter to continue...";
    cin.get();
}

class ExerciseEntry
{
private:
    string workoutName;
    int week;
    int sets;
    int reps;
    int weight;

public:
    // Default constructor: creates an empty workout entry
    ExerciseEntry()
    {
        workoutName = "";
        week = 0;
        sets = 0;
        reps = 0;
        weight = 0;
    }

    // Constructor: creates a workout entry with user-provided values
    ExerciseEntry(string workoutName, int week, int sets, int reps, int weight)
    {
        this->workoutName = workoutName;
        this->week = week;
        this->sets = sets;
        this->reps = reps;
        this->weight = weight;
    }

    // Gets the workout name
    string getWorkoutName() const { return workoutName; }

    // Gets the week number
    int getWeek() const { return week; }

    // Gets the number of sets
    int getSets() const { return sets; }

    // Gets the number of reps
    int getReps() const { return reps; }

    // Gets the weight used
    int getWeight() const { return weight; }

    // Changes the workout name
    void setWorkoutName(string workoutName) { this->workoutName = workoutName; }

    // Changes the week number
    void setWeek(int week) { this->week = week; }

    // Changes the number of sets
    void setSets(int sets) { this->sets = sets; }

    // Changes the number of reps
    void setReps(int reps) { this->reps = reps; }

    // Changes the weight used
    void setWeight(int weight) { this->weight = weight; }

    // Converts the workout entry into a single line for file storage
    string toFileString() const
    {
        return workoutName + "|" +
            to_string(week) + "|" +
            to_string(sets) + "|" +
            to_string(reps) + "|" +
            to_string(weight);
    }

    // Displays one workout entry in a readable format
    void display() const
    {
        cout << "Workout: " << workoutName
            << " | Week: " << week
            << " | Sets: " << sets
            << " | Reps: " << reps
            << " | Weight: " << weight << "\n";
    }
};

class UserProfile
{
private:
    string username;
    vector<ExerciseEntry> entries;

public:
    // Default constructor: creates an empty user profile
    UserProfile()
    {
        username = "";
    }

    // Constructor: creates a user profile using the entered username
    UserProfile(string username)
    {
        this->username = username;
    }

    // Returns the file name connected to this user
    string getFileName() const
    {
        return username + ".txt";
    }

    // Adds a new workout entry to the vector
    void addEntry(const ExerciseEntry& entry)
    {
        entries.push_back(entry);
    }

    // Checks if the same workout already exists for the same week
    bool duplicateExists(string workoutName, int week) const
    {
        for (size_t i = 0; i < entries.size(); i++)
        {
            if (entries[i].getWorkoutName() == workoutName &&
                entries[i].getWeek() == week)
            {
                return true;
            }
        }

        return false;
    }

    // Renames every entry that matches the old workout name
    void renameWorkoutAcrossEntries(string oldName, string newName)
    {
        for (size_t i = 0; i < entries.size(); i++)
        {
            if (entries[i].getWorkoutName() == oldName)
            {
                entries[i].setWorkoutName(newName);
            }
        }
    }

    // Finds the next week number for an existing workout
    int getNextWeekForWorkout(string workoutName) const
    {
        int maxWeek = 0;

        for (size_t i = 0; i < entries.size(); i++)
        {
            if (entries[i].getWorkoutName() == workoutName)
            {
                if (entries[i].getWeek() > maxWeek)
                {
                    maxWeek = entries[i].getWeek();
                }
            }
        }

        return maxWeek + 1;
    }

    // Loads workout entries from the user's text file
    void loadFromFile()
    {
        entries.clear();

        ifstream inputFile(getFileName());

        if (!inputFile)
        {
            ofstream createFile(getFileName());
            createFile.close();
            cout << "\nNo existing file found. New profile created.\n";
            return;
        }

        string line;

        while (getline(inputFile, line))
        {
            if (line.empty())
            {
                continue;
            }

            stringstream ss(line);
            string workoutName, weekStr, setsStr, repsStr, weightStr;

            getline(ss, workoutName, '|');
            getline(ss, weekStr, '|');
            getline(ss, setsStr, '|');
            getline(ss, repsStr, '|');
            getline(ss, weightStr, '|');

            if (workoutName.empty() || weekStr.empty() || setsStr.empty() || repsStr.empty() || weightStr.empty())
            {
                continue;
            }

            ExerciseEntry entry(
                workoutName,
                stoi(weekStr),
                stoi(setsStr),
                stoi(repsStr),
                stoi(weightStr)
            );

            entries.push_back(entry);
        }

        inputFile.close();
        cout << "\nProfile loaded successfully from " << getFileName() << ".\n";
    }

    // Saves all current workout entries into the user's text file
    void saveToFile() const
    {
        ofstream outputFile(getFileName());

        if (!outputFile)
        {
            cout << "\nError: Could not save file.\n";
            return;
        }

        for (size_t i = 0; i < entries.size(); i++)
        {
            outputFile << entries[i].toFileString() << "\n";
        }

        outputFile.close();
        cout << "\nProfile saved successfully.\n";
    }

    // Creates a sorted list of all unique week numbers
    vector<int> getAllWeeks() const
    {
        vector<int> weeks;

        for (size_t i = 0; i < entries.size(); i++)
        {
            int currentWeek = entries[i].getWeek();

            if (find(weeks.begin(), weeks.end(), currentWeek) == weeks.end())
            {
                weeks.push_back(currentWeek);
            }
        }

        sort(weeks.begin(), weeks.end());
        return weeks;
    }

    // Creates a sorted list of all unique workout names
    vector<string> getAllWorkoutNames() const
    {
        vector<string> workoutNames;

        for (size_t i = 0; i < entries.size(); i++)
        {
            string currentWorkout = entries[i].getWorkoutName();

            if (find(workoutNames.begin(), workoutNames.end(), currentWorkout) == workoutNames.end())
            {
                workoutNames.push_back(currentWorkout);
            }
        }

        sort(workoutNames.begin(), workoutNames.end());
        return workoutNames;
    }

    // Searches for one specific workout entry using workout name and week
    bool findEntry(string workoutName, int week, ExerciseEntry& foundEntry) const
    {
        for (size_t i = 0; i < entries.size(); i++)
        {
            if (entries[i].getWorkoutName() == workoutName &&
                entries[i].getWeek() == week)
            {
                foundEntry = entries[i];
                return true;
            }
        }

        return false;
    }

    // Gets the closest previous weight for the same workout
    int getPreviousWeight(string workoutName, int currentWeek) const
    {
        int previousWeight = -1;
        int closestPreviousWeek = -1;

        for (size_t i = 0; i < entries.size(); i++)
        {
            if (entries[i].getWorkoutName() == workoutName &&
                entries[i].getWeek() < currentWeek &&
                entries[i].getWeek() > closestPreviousWeek)
            {
                closestPreviousWeek = entries[i].getWeek();
                previousWeight = entries[i].getWeight();
            }
        }

        return previousWeight;
    }

    // Displays every workout entry as a numbered list
    void displayAllEntries() const
    {
        clearScreen();

        if (entries.empty())
        {
            cout << "\nNo workout entries found.\n";
            return;
        }

        cout << "\n--- All Workout Entries ---\n";

        for (size_t i = 0; i < entries.size(); i++)
        {
            cout << i + 1 << ". ";
            entries[i].display();
        }
    }

    // Displays a chart showing workouts across each week
    void displayChart() const
    {
        clearScreen();

        if (entries.empty())
        {
            cout << "\nNo data available to display chart.\n";
            return;
        }

        const int workoutColumnWidth = 30;
        const int weekColumnWidth = 22;

        vector<int> weeks = getAllWeeks();
        vector<string> workouts = getAllWorkoutNames();

        cout << "\n================ WORKOUT PROGRESS CHART ================\n\n";

        cout << left << setw(workoutColumnWidth) << "Workout";

        for (size_t i = 0; i < weeks.size(); i++)
        {
            string weekLabel = "Week " + to_string(weeks[i]);
            cout << left << setw(weekColumnWidth) << weekLabel;
        }

        cout << "\n";
        cout << string(workoutColumnWidth + (weeks.size() * weekColumnWidth), '-') << "\n";

        for (size_t i = 0; i < workouts.size(); i++)
        {
            cout << left << setw(workoutColumnWidth) << workouts[i];

            for (size_t j = 0; j < weeks.size(); j++)
            {
                ExerciseEntry entry;

                if (findEntry(workouts[i], weeks[j], entry))
                {
                    int previousWeight = getPreviousWeight(workouts[i], weeks[j]);

                    string cellText = to_string(entry.getSets()) + "x" +
                        to_string(entry.getReps()) + " @" +
                        to_string(entry.getWeight());

                    if (previousWeight != -1)
                    {
                        int difference = entry.getWeight() - previousWeight;

                        if (difference > 0)
                        {
                            cellText += " (+" + to_string(difference) + ")";
                        }
                        else if (difference < 0)
                        {
                            cellText += " (" + to_string(difference) + ")";
                        }
                        else
                        {
                            cellText += " (0)";
                        }
                    }

                    cout << left << setw(weekColumnWidth) << cellText;
                }
                else
                {
                    cout << left << setw(weekColumnWidth) << "-";
                }
            }

            cout << "\n";
        }

        cout << "\n========================================================\n";
    }

    // Allows the user to edit an existing workout entry
    void editEntry()
    {
        clearScreen();

        if (entries.empty())
        {
            cout << "\nNo entries available to edit.\n";
            return;
        }

        displayAllEntries();

        int choice;
        cout << "\nEnter the entry number you want to edit: ";
        cin >> choice;

        while (cin.fail() || choice < 1 || choice >(int)entries.size())
        {
            clearInput();
            cout << "Invalid choice. Enter a valid entry number: ";
            cin >> choice;
        }

        clearInput();

        int index = choice - 1;

        string oldWorkoutName = entries[index].getWorkoutName();
        string workoutName;
        int week, sets, reps, weight;

        cout << "\nCurrent workout name: " << oldWorkoutName << "\n";
        cout << "Enter new workout name: ";
        getline(cin, workoutName);

        if (workoutName != oldWorkoutName)
        {
            char renameAllChoice;

            cout << "\nDo you want to rename ALL entries named \""
                << oldWorkoutName << "\" to \"" << workoutName << "\"? (y/n): ";
            cin >> renameAllChoice;
            clearInput();

            if (renameAllChoice == 'y' || renameAllChoice == 'Y')
            {
                renameWorkoutAcrossEntries(oldWorkoutName, workoutName);
                cout << "\nAll matching workout names updated.\n";
            }
            else
            {
                entries[index].setWorkoutName(workoutName);
            }
        }

        cout << "Enter new week number: ";
        cin >> week;

        while (cin.fail() || week <= 0)
        {
            clearInput();
            cout << "Invalid week. Enter a positive number: ";
            cin >> week;
        }

        string finalWorkoutName = entries[index].getWorkoutName();

        if (duplicateExists(finalWorkoutName, week) &&
            !(entries[index].getWorkoutName() == finalWorkoutName &&
                entries[index].getWeek() == week))
        {
            clearInput();
            cout << "\nDuplicate prevented: That workout already exists for that week.\n";
            return;
        }

        cout << "Enter new number of sets: ";
        cin >> sets;

        while (cin.fail() || sets <= 0)
        {
            clearInput();
            cout << "Invalid sets. Enter a positive number: ";
            cin >> sets;
        }

        cout << "Enter new number of reps: ";
        cin >> reps;

        while (cin.fail() || reps <= 0)
        {
            clearInput();
            cout << "Invalid reps. Enter a positive number: ";
            cin >> reps;
        }

        cout << "Enter new weight: ";
        cin >> weight;

        while (cin.fail() || weight <= 0)
        {
            clearInput();
            cout << "Invalid weight. Enter a positive number: ";
            cin >> weight;
        }

        clearInput();

        entries[index].setWeek(week);
        entries[index].setSets(sets);
        entries[index].setReps(reps);
        entries[index].setWeight(weight);

        cout << "\nEntry updated successfully.\n";
    }

    // Removes one selected workout entry from the vector
    void removeEntry()
    {
        clearScreen();

        if (entries.empty())
        {
            cout << "\nNo entries available to remove.\n";
            return;
        }

        displayAllEntries();

        int choice;
        cout << "\nEnter the entry number you want to remove: ";
        cin >> choice;

        while (cin.fail() || choice < 1 || choice >(int)entries.size())
        {
            clearInput();
            cout << "Invalid choice. Enter a valid entry number: ";
            cin >> choice;
        }

        clearInput();

        entries.erase(entries.begin() + (choice - 1));
        cout << "\nEntry removed successfully.\n";
    }
};

// Displays the main menu options
void displayMenu()
{
    cout << "\n=========== WORKOUT TRACKER MENU ===========\n";
    cout << "1. Add workout entry\n";
    cout << "2. View all workout entries\n";
    cout << "3. View workout progress chart\n";
    cout << "4. Edit an entry\n";
    cout << "5. Remove an entry\n";
    cout << "6. Save profile\n";
    cout << "7. Exit\n";
    cout << "===========================================\n";
    cout << "Enter your choice: ";
}

// Creates a new workout entry using user input
ExerciseEntry createEntryFromUser(UserProfile& user)
{
    clearScreen();

    vector<string> workouts = user.getAllWorkoutNames();

    string workoutName;
    int week;
    int sets;
    int reps;
    int weight;

    cout << "\nAdd Workout Entry\n";
    cout << "-----------------\n";

    if (!workouts.empty())
    {
        cout << "1. Add new workout\n";
        cout << "2. Add next week for existing workout\n";
        cout << "Choice: ";

        int option;
        cin >> option;

        while (cin.fail() || option < 1 || option > 2)
        {
            clearInput();
            cout << "Invalid choice. Enter 1 or 2: ";
            cin >> option;
        }

        clearInput();

        if (option == 2)
        {
            cout << "\nExisting Workouts:\n";

            for (size_t i = 0; i < workouts.size(); i++)
            {
                cout << i + 1 << ". " << workouts[i] << "\n";
            }

            int workoutChoice;
            cout << "\nSelect workout: ";
            cin >> workoutChoice;

            while (cin.fail() || workoutChoice < 1 || workoutChoice >(int)workouts.size())
            {
                clearInput();
                cout << "Invalid choice. Select a valid workout: ";
                cin >> workoutChoice;
            }

            clearInput();

            workoutName = workouts[workoutChoice - 1];
            week = user.getNextWeekForWorkout(workoutName);

            cout << "\nWorkout selected: " << workoutName << "\n";
            cout << "Week automatically set to: " << week << "\n";
        }
        else
        {
            cout << "\nEnter workout name: ";
            getline(cin, workoutName);

            cout << "Enter week number: ";
            cin >> week;

            while (cin.fail() || week <= 0)
            {
                clearInput();
                cout << "Invalid week. Enter a positive number: ";
                cin >> week;
            }

            clearInput();
        }
    }
    else
    {
        cout << "\nNo workouts found yet. Creating your first workout.\n";

        cout << "Enter workout name: ";
        getline(cin, workoutName);

        cout << "Enter week number: ";
        cin >> week;

        while (cin.fail() || week <= 0)
        {
            clearInput();
            cout << "Invalid week. Enter a positive number: ";
            cin >> week;
        }

        clearInput();
    }

    if (user.duplicateExists(workoutName, week))
    {
        cout << "\nDuplicate prevented: " << workoutName << " already exists for Week " << week << ".\n";
        return ExerciseEntry("", -1, -1, -1, -1);
    }

    cout << "Enter number of sets: ";
    cin >> sets;

    while (cin.fail() || sets <= 0)
    {
        clearInput();
        cout << "Invalid sets. Enter a positive number: ";
        cin >> sets;
    }

    cout << "Enter number of reps: ";
    cin >> reps;

    while (cin.fail() || reps <= 0)
    {
        clearInput();
        cout << "Invalid reps. Enter a positive number: ";
        cin >> reps;
    }

    cout << "Enter weight used: ";
    cin >> weight;

    while (cin.fail() || weight <= 0)
    {
        clearInput();
        cout << "Invalid weight. Enter a positive number: ";
        cin >> weight;
    }

    clearInput();

    return ExerciseEntry(workoutName, week, sets, reps, weight);
}

// Main program loop that controls the overall flow of the workout tracker
int main()
{
    clearScreen();

    cout << "=============================================\n";
    cout << "        Welcome to the Workout Tracker       \n";
    cout << "=============================================\n";

    string username;
    cout << "Enter your username: ";
    getline(cin, username);

    UserProfile user(username);
    user.loadFromFile();

    pauseProgram();

    int choice;

    do
    {
        clearScreen();
        displayMenu();
        cin >> choice;

        while (cin.fail() || choice < 1 || choice > 7)
        {
            clearInput();
            cout << "Invalid choice. Enter a number from 1 to 7: ";
            cin >> choice;
        }

        clearInput();

        switch (choice)
        {
        case 1:
        {
            ExerciseEntry newEntry = createEntryFromUser(user);

            if (newEntry.getWeek() != -1)
            {
                user.addEntry(newEntry);
                cout << "\nWorkout entry added successfully.\n";
            }

            pauseProgram();
            break;
        }

        case 2:
            user.displayAllEntries();
            pauseProgram();
            break;

        case 3:
            user.displayChart();
            pauseProgram();
            break;

        case 4:
            user.editEntry();
            pauseProgram();
            break;

        case 5:
            user.removeEntry();
            pauseProgram();
            break;

        case 6:
            clearScreen();
            user.saveToFile();
            pauseProgram();
            break;

        case 7:
            clearScreen();
            user.saveToFile();
            cout << "\nExiting program. Goodbye!\n";
            break;
        }

    } while (choice != 7);

    return 0;
}