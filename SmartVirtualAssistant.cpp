#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <fstream>

using namespace std;

class Feature
{
protected:
    string userName;

public:
    Feature(string name) { userName = name; }
    virtual void open() = 0;     // pure virtual
    virtual void showInfo() = 0; // pure virtual
    virtual ~Feature() {}
};

class TaskManager : public Feature
{
private:
    vector<string> tasks; // Encapsulation - private data

    void saveToFile()
    {
        ofstream fout("tasks.txt");
        for (int i = 0; i < tasks.size(); i++)
            fout << tasks[i] << endl;
        fout.close();
    }

    void loadFromFile()
    {
        tasks.clear();
        ifstream fin("tasks.txt");
        string line;
        while (getline(fin, line))
            if (line != "")
                tasks.push_back(line);
        fin.close();
    }

public:
    TaskManager(string name) : Feature(name) { loadFromFile(); }

    void showInfo()
    {
        cout << "\n--- Task Manager ---\n";
        cout << "Hey " << userName << ", manage your tasks here!\n";
        cout << "Your tasks are saved to file automatically.\n";
    }

    void open()
    {
        showInfo();
        string cmd;
        while (true)
        {
            cout << "\nType: add / view / clear / back\n";
            cout << userName << " >> ";
            cin >> cmd;

            if (cmd == "add")
            {
                cin.ignore();
                string task;
                cout << "\nTell me the task, " << userName << ": ";
                getline(cin, task);

                if (task == "")
                {
                    cout << "Hmm " << userName << ", you didn't type anything!\n";
                    cout << "Please write something to add as a task.\n";
                }
                else
                {
                    tasks.push_back(task);
                    saveToFile();
                    cout << "Got it! \"" << task << "\" has been added and saved!\n";
                }
            }
            else if (cmd == "view")
            {
                if (tasks.empty())
                {
                    cout << "\nNo tasks yet, " << userName << ". Add one!\n";
                }
                else
                {
                    cout << "\nHere are your tasks, " << userName << ":\n";
                    for (int i = 0; i < tasks.size(); i++)
                        cout << "  " << i + 1 << ". " << tasks[i] << endl;
                    cout << "Total: " << tasks.size() << " task(s).\n";
                }
            }
            else if (cmd == "clear")
            {
                tasks.clear();
                saveToFile();
                cout << "\nAll tasks cleared, " << userName << "! Fresh start.\n";
            }
            else if (cmd == "back")
            {
                cout << "\nHeading back to menu, " << userName << "!\n";
                return;
            }
            else
            {
                cout << "\nOops " << userName << ", try: add, view, clear or back.\n";
            }
        }
    }
};

class NotesManager : public Feature
{
private:
    vector<string> notes; // Encapsulation - private data

    void saveToFile()
    {
        ofstream fout("notes.txt");
        for (int i = 0; i < notes.size(); i++)
            fout << notes[i] << endl;
        fout.close();
    }

    void loadFromFile()
    {
        notes.clear();
        ifstream fin("notes.txt");
        string line;
        while (getline(fin, line))
            if (line != "")
                notes.push_back(line);
        fin.close();
    }

public:
    NotesManager(string name) : Feature(name) { loadFromFile(); }

    void showInfo()
    {
        cout << "\n--- Notes Manager ---\n";
        cout << "Welcome to your notebook, " << userName << "!\n";
        cout << "All notes are saved to file automatically.\n";
    }

    void open()
    {
        showInfo();
        string cmd;
        while (true)
        {
            cout << "\nType: add / view / clear / back\n";
            cout << userName << " >> ";
            cin >> cmd;

            if (cmd == "add")
            {
                cin.ignore();
                string note;
                cout << "\nWrite your note, " << userName << ": ";
                getline(cin, note);

                if (note == "")
                {
                    cout << "Hmm " << userName << ", you didn't type anything!\n";
                    cout << "Please write something to save as a note.\n";
                }
                else
                {
                    notes.push_back(note);
                    saveToFile();
                    cout << "Nice! Note saved successfully.\n";
                }
            }
            else if (cmd == "view")
            {
                if (notes.empty())
                {
                    cout << "\nNo notes yet, " << userName << ". Add one!\n";
                }
                else
                {
                    cout << "\nHere are your notes, " << userName << ":\n";
                    for (int i = 0; i < notes.size(); i++)
                        cout << "  " << i + 1 << ". " << notes[i] << endl;
                    cout << "Total: " << notes.size() << " note(s).\n";
                }
            }
            else if (cmd == "clear")
            {
                notes.clear();
                saveToFile();
                cout << "\nAll notes cleared, " << userName << "! Clean slate.\n";
            }
            else if (cmd == "back")
            {
                cout << "\nHeading back to menu, " << userName << "!\n";
                return;
            }
            else
            {
                cout << "\nOops " << userName << ", try: add, view, clear or back.\n";
            }
        }
    }
};

class Calculator : public Feature
{
public:
    Calculator(string name) : Feature(name) {}

    void showInfo()
    {
        cout << "\n--- Calculator ---\n";
        cout << "Ready to crunch some numbers, " << userName << "?\n";
    }

    void open()
    {
        showInfo();
        while (true)
        {
            cout << "\nType 'calc' to calculate or 'back' to return.\n";
            cout << userName << " >> ";
            string cmd;
            cin >> cmd;

            if (cmd == "back")
            {
                cout << "\nLeaving calculator, " << userName << "!\n";
                return;
            }
            if (cmd != "calc")
            {
                cout << "\nOops, try 'calc' or 'back', " << userName << ".\n";
                continue;
            }

            double a, b;
            char op;

            cout << "\nEnter first number: ";
            if (!(cin >> a))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Oops " << userName << ", that's not a valid number! Try again.\n";
                continue;
            }

            cout << "Enter operator (+ - * /): ";
            cin >> op;

            if (op != '+' && op != '-' && op != '*' && op != '/')
            {
                cin.ignore(10000, '\n');
                cout << "Hmm " << userName << ", that's not a valid operator!\n";
                cout << "Please use +, -, * or / only.\n";
                continue;
            }

            cout << "Enter second number: ";
            if (!(cin >> b))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Oops " << userName << ", that's not a valid number! Try again.\n";
                continue;
            }

            double result;
            bool valid = true;

            switch (op)
            {
            case '+':
                result = a + b;
                break;
            case '-':
                result = a - b;
                break;
            case '*':
                result = a * b;
                break;
            case '/':
                if (b == 0)
                {
                    cout << "\nOops " << userName << ", can't divide by zero!\n";
                    cout << "That's mathematically impossible. Try different numbers!\n";
                    valid = false;
                }
                else
                {
                    result = a / b;
                }
                break;
            }

            if (valid)
            {
                cout << "\nAlright " << userName << ", here you go:\n";
                cout << "  " << a << " " << op << " " << b << " = " << result << "\n";
                cout << "Need another calculation? I'm right here!\n";
            }
        }
    }
};

class AssistantBase
{
public:
    virtual void showMenu() = 0;
    virtual ~AssistantBase() {}
};

class VirtualAssistant : public AssistantBase
{
private:
    string userName;
    Feature *features[3]; // Polymorphism - base class pointers

public:
    VirtualAssistant()
    {
        userName = "";
        for (int i = 0; i < 3; i++)
            features[i] = NULL;
    }

    ~VirtualAssistant()
    {
        for (int i = 0; i < 3; i++)
            if (features[i] != NULL)
                delete features[i];
    }

    void greetUser()
    {
        cout << "============================================\n";
        cout << "   Welcome to the Smart Virtual Assistant   \n";
        cout << "============================================\n\n";

        cout << "Hello! I am your Smart Virtual Assistant.\n";
        cout << "I can help you manage tasks, notes, do calculations,\n";
        cout << "show date/time, search the web, and more!\n\n";

        cout << "Before we begin, may I know your name? ";
        getline(cin, userName);

        while (userName == "")
        {
            cout << "\nHmm, I didn't catch your name! Please type your name: ";
            getline(cin, userName);
        }

        cout << "\nNice to meet you, " << userName << "!\n";
        cout << "Type help() anytime to see all available commands.\n";
        cout << "Let me set things up for you...\n\n";

        // Polymorphism - creating derived objects via base class pointers
        features[0] = new TaskManager(userName);
        features[1] = new NotesManager(userName);
        features[2] = new Calculator(userName);

        cout << "All set! Let's go, " << userName << "!\n";
    }

    void showHelp()
    {
        cout << "\n============================================\n";
        cout << "  " << userName << ", here are all the commands:\n";
        cout << "============================================\n";
        cout << "  help()     ->  Show this help menu\n";
        cout << "  menu()     ->  Show the main menu\n";
        cout << "  tasks()    ->  Open Task Manager\n";
        cout << "  notes()    ->  Open Notes Manager\n";
        cout << "  calc()     ->  Open Calculator\n";
        cout << "  time()     ->  Show Date & Time\n";
        cout << "  weather()  ->  Show Weather\n";
        cout << "  google()   ->  Search on Google\n";
        cout << "  music()    ->  Search on YouTube\n";
        cout << "  exit()     ->  Close the assistant\n";
        cout << "============================================\n";
        cout << "You can type these commands from the menu!\n";
    }

    void showDateTime()
    {
        time_t now = time(0);
        char *dt = ctime(&now);
        cout << "\nChecking the time for you, " << userName << "...\n";
        cout << "  " << dt;
        cout << "Hope that helps!\n";
    }

    void showWeather()
    {
        cin.ignore();
        string city;

        cout << "\nWhich city's weather would you like to check, " << userName << "? ";
        getline(cin, city);

        if (city == "")
        {
            cout << "Hmm " << userName << ", you didn't type a city name!\n";
            cout << "Try again from the menu.\n";
            return;
        }

        // Replace spaces with + for the URL
        string encoded = city;
        for (int i = 0; i < encoded.length(); i++)
            if (encoded[i] == ' ')
                encoded[i] = '+';

        cout << "\nFetching real-time weather for " << city << ", " << userName << "...\n\n";

        // Using wttr.in - a free weather service (no API key needed)
        string command = "curl -s wttr.in/" + encoded + "?format=\"Location:+%l\\nWeather:+%C\\nTemperature:+%t\\nFeels+Like:+%f\\nHumidity:+%h\\nWind:+%w\\n\"";
        system(command.c_str());

        cout << "\nHope that helps, " << userName << "! Stay prepared.\n";
    }

    void googleSearch()
    {
        cin.ignore();
        string query;
        cout << "\nWhat should I search on Google, " << userName << "? ";
        getline(cin, query);

        if (query == "")
        {
            cout << "Hmm " << userName << ", you didn't type anything to search!\n";
            cout << "Try again from the menu.\n";
            return;
        }

        string encoded = query;
        for (int i = 0; i < encoded.length(); i++)
            if (encoded[i] == ' ')
                encoded[i] = '+';

        string url = "start https://www.google.com/search?q=" + encoded;
        system(url.c_str());
        cout << "Opening Google for \"" << query << "\". Happy searching!\n";
    }

    void playMusic()
    {
        cin.ignore();
        string song;
        cout << "\nWhat would you like to listen to, " << userName << "? ";
        getline(cin, song);

        if (song == "")
        {
            cout << "Hmm " << userName << ", you didn't type a song name!\n";
            cout << "Try again from the menu.\n";
            return;
        }

        string encoded = song;
        for (int i = 0; i < encoded.length(); i++)
            if (encoded[i] == ' ')
                encoded[i] = '+';

        string url = "start https://www.youtube.com/results?search_query=" + encoded;
        system(url.c_str());
        cout << "Opening YouTube for \"" << song << "\". Enjoy the music!\n";
    }

    bool handleCommand(string cmd)
    {
        if (cmd == "help()")
        {
            showHelp();
            return true;
        }
        if (cmd == "menu()")
        {
            cout << "\nSure " << userName << ", here's the menu again!\n";
            return true;
        }
        if (cmd == "tasks()")
        {
            cout << "\nOpening Task Manager, " << userName << "!\n";
            features[0]->open(); // Polymorphism
            return true;
        }
        if (cmd == "notes()")
        {
            cout << "\nOpening Notes Manager, " << userName << "!\n";
            features[1]->open(); // Polymorphism
            return true;
        }
        if (cmd == "calc()")
        {
            cout << "\nOpening Calculator, " << userName << "!\n";
            features[2]->open(); // Polymorphism
            return true;
        }
        if (cmd == "time()")
        {
            showDateTime();
            return true;
        }
        if (cmd == "google()")
        {
            googleSearch();
            return true;
        }
        if (cmd == "weather()")
        {
            showWeather();
            return true;
        }
        if (cmd == "music()")
        {
            playMusic();
            return true;
        }
        if (cmd == "exit()")
        {
            cout << "\n============================================\n";
            cout << "Goodbye " << userName << "! Your data is saved.\n";
            cout << "See you next time! Take care.\n";
            cout << "============================================\n";
            exit(0);
        }
        return false;
    }

    void showMenu()
    {
        int choice;
        while (true)
        {
            cout << "\n============================================\n";
            cout << "         SMART ASSISTANT MENU\n";
            cout << "============================================\n";
            cout << "  1. Task Manager\n";
            cout << "  2. Notes Manager\n";
            cout << "  3. Calculator\n";
            cout << "  4. Show Date & Time\n";
            cout << "  5. Weather Report\n";
            cout << "  6. Google Search\n";
            cout << "  7. Play Music (YouTube)\n";
            cout << "  8. Help\n";
            cout << "  9. Exit\n";
            cout << "============================================\n";

            cout << "\n"
                 << userName << ", what would you like to do? ";

            string input;
            cin >> input;

            // Check if user typed a command like help(), tasks() etc.
            if (handleCommand(input))
                continue;

            // Otherwise treat as menu number
            if (input == "1")
            {
                cout << "\nOpening Task Manager, " << userName << "!\n";
                features[0]->open(); // Polymorphism
            }
            else if (input == "2")
            {
                cout << "\nOpening Notes Manager, " << userName << "!\n";
                features[1]->open(); // Polymorphism
            }
            else if (input == "3")
            {
                cout << "\nOpening Calculator, " << userName << "!\n";
                features[2]->open(); // Polymorphism
            }
            else if (input == "4")
            {
                showDateTime();
            }
            else if (input == "5")
            {
                showWeather();
            }
            else if (input == "6")
            {
                googleSearch();
            }
            else if (input == "7")
            {
                playMusic();
            }
            else if (input == "8")
            {
                showHelp();
            }
            else if (input == "9")
            {
                cout << "\n============================================\n";
                cout << "Goodbye " << userName << "! Your data is saved.\n";
                cout << "See you next time! Take care.\n";
                cout << "============================================\n";
                return;
            }
            else
            {
                cout << "\nOops " << userName << ", that's not valid.\n";
                cout << "Pick a number (1-9) or type help() for commands.\n";
            }
        }
    }
};

int main()
{
    VirtualAssistant assistant;
    assistant.greetUser();
    assistant.showMenu();
    return 0;
}