/*
    COLD CHAIN - Vaccine Depot Management System
    Quetta Divisional Vaccine Cold Store
    FCP (C++) Lab - Semester Project, Fall 2026

    Group members:
        1. ______________________   Modules: ______________________
        2. ______________________   Modules: ______________________

    The six input files must be in the same folder as the program.
*/
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cctype>
using namespace std;

// ============================ CONSTANTS ============================

// files
const string USERS_FILE    = "users.txt";
const string STOCK_FILE    = "inventory.txt";
const string TEMP_FILE     = "temp_log.txt";
const string BHU_FILE      = "bhus.txt";
const string REQUEST_FILE  = "requests.txt";
const string DISTANCE_FILE = "distances.txt";
const string REJECTED_FILE = "rejected.txt";
const string AUDIT_FILE    = "audit_log.txt";

// general
const int MAX_DIGITS = 9;          // longest number the user may type
const int MAX_VIALS  = 99999;
const int PERCENT    = 100;
const int CENTURY    = 2000;
const int YYMM_SPLIT = 100;        // 2612 / 100 = 26 (year), 2612 % 100 = 12 (month)
const int MONTHS     = 12;
const int ALPHABET   = 26;
const int DIGITS     = 10;

// Module 1 - login
const int MAX_USERS     = 50;
const int LOCK_LIMIT    = 3;
const int MAX_RUN_FAILS = 5;
const int SHIFT         = 3;
const int PASS_MIN      = 8;
const int PASS_MAX      = 14;
const string SYMBOLS    = "@#$%";
const int NAME_MIN      = 3;
const int NAME_MAX      = 12;
const int YEAR_MIN      = 25;
const int YEAR_MAX      = 30;

// Module 2 - batch codes, for example QTA-V03-2702-F2-Q
const int CODE_LENGTH  = 17;
const int HYPHENS      = 4;
const int HYPHEN_POS[HYPHENS] = {3, 7, 12, 15};
const int SUPPLIER_LEN = 3;
const int VACCINE_POS  = 5;
const int YEAR_POS     = 8;
const int MONTH_POS    = 10;
const int FRIDGE_POS   = 14;
const int CHECK_POS    = 16;
const int VACCINES     = 5;
const int FRIDGES      = 6;
const int VAC_SIZE     = VACCINES + 1;      // vaccine numbers are 1..5
const string VACCINE_NAME[VAC_SIZE]  = {"", "BCG", "OPV", "Pentavalent", "Measles", "Tetanus Toxoid (TT)"};
const string VACCINE_SHORT[VAC_SIZE] = {"", "BCG", "OPV", "Penta", "Measles", "TT"};
const int DOSES_PER_VIAL[VAC_SIZE]   = {0, 20, 20, 10, 10, 10};
const string MONTH_NAME[MONTHS + 1]  = {"", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

// Module 3 - inventory
const int MAX_BATCHES = 100;
const int DAY_MAX     = 31;

// Module 5 - fridges
const int READINGS          = 12;
const int HOURS_APART       = 2;
const double FAILED         = -99;
const int SENSOR_FAIL_LIMIT = 4;
const double SAFE_MIN       = 2.0;
const double SAFE_MAX       = 8.0;
const double DANGER_TEMP    = 12.0;
const int BAD_RUN           = 3;
const double ROUND_FIX      = 0.000001;  // so 3.425 prints as 3.43

// Module 6 - expiry
const int NEAR_MONTHS = 2;

// Module 7 - BHUs
const int BHUS         = 5;
const int BHU_SIZE     = BHUS + 1;          // BHU numbers are 1..5, 0 is the depot
const int DEPOT        = 0;
const int POP_DIVISOR  = 1000;
const int DAY_WEIGHT   = 2;
const int MAX_REQUESTS = 50;

// Module 8 - allocation
const int RESERVE_PERCENT = 10;
const int DEFER_DIVISOR   = 5;

// Module 9 - cold boxes (biggest first)
const int BOX_TYPES = 3;
const int BOX_SIZE[BOX_TYPES]    = {50, 30, 5};
const string BOX_NAME[BOX_TYPES] = {"Large", "Medium", "Small"};
const int OPV = 2;

// Module 10 - trips
const int VAN_CAPACITY  = 90;
const double VAN_SPEED  = 50.0;
const double STOP_HOURS = 0.25;
const double MAX_HOURS  = 8.0;

// Module 11 - audit and undo
const int UNDO_SIZE    = 5;
const int LOG_SHOW     = 15;
const int SERIAL_WIDTH = 4;
const int UNDO_FIELDS  = 5;
const int U_ACTION = 0, U_CODE = 1, U_VIALS = 2, U_DAY = 3, U_POS = 4;

// main menu: A = Admin, S = Storekeeper, V = Viewer
const int MENU_SIZE = 21;
const string MENU_TEXT[MENU_SIZE] = {
    "Logout",
    "Decode a batch code        (Module 2)",
    "Show stock table           (Module 3)",
    "Add a batch                (Module 3)",
    "Edit vials of a batch      (Module 3)",
    "Delete a batch             (Module 3)",
    "Search stock               (Module 4)",
    "Fridge temperature check   (Module 5)",
    "Expiry and stock health    (Module 6)",
    "BHUs and demand tables     (Module 7)",
    "Run monthly allocation     (Module 8)",
    "Box calculator             (Module 9)",
    "Cold box plan per BHU      (Module 9)",
    "Plan van trips             (Module 10)",
    "Confirm dispatch           (Module 10)",
    "Undo last stock change     (Module 11)",
    "View audit log             (Module 11)",
    "Monthly report             (Module 12)",
    "Add a user                 (Module 1)",
    "Unlock a user              (Module 1)",
    "List all users             (Module 1)"
};
const string MENU_ROLES[MENU_SIZE] = {
    "ASV", "AS", "AS", "AS", "AS", "AS", "ASV", "AS", "AS", "AS", "AS",
    "AS", "AS", "AS", "AS", "AS", "A", "ASV", "A", "A", "A"
};


// ============================ PROTOTYPES ============================

// helpers
string trim(string text);
string upper(string text);
string readLine(string prompt);
int readInt(string prompt, int low, int high);
bool contains(string text, string part);
int findIndex(string* list, int count, string text);
bool fileExists(string name);
void showFile(string name);

// Module 1
string encode(string plain);
string passwordProblem(string pass, string name);
string roleName(char role);
int loadUsers(string* names, string* pass, char* roles, int* fails);
void saveUsers(string* names, string* pass, char* roles, int* fails, int count);
bool login(string* user, char* role, int* runFails);
void forceNewPassword(int u, string* names, string* pass, char* roles, int* fails, int count);
int askMonth();
void addUser(string admin);
void unlockUser(string admin);
void listUsers();

// Module 2
int twoDigits(string code, int pos);
string decode(string raw, string* supplier, int* vaccine, int* expiry, int* fridge, char* check);
int vaccineOf(string code);
int expiryOf(string code);
int fridgeOf(string code);
void decoderScreen();

// Module 3
void loadStock(string*& codes, int*& vials, int*& days, int& count);
void saveStock(string* codes, int* vials, int* days, int count);
void insertBatch(string*& codes, int*& vials, int*& days, int& count, int pos, string code, int v, int day);
void removeBatch(string* codes, int* vials, int* days, int& count, int pos);
void printHeader();
void printRow(string code, int vials, int day);
void showStock(string* codes, int* vials, int* days, int count);
void changeStock(string action, string user, string*& codes, int*& vials, int*& days, int& count,
                 string undo[][UNDO_FIELDS], int& undoCount);

// Module 4
bool matchPattern(string text, string pattern);
bool hasStatus(string word, string code, int vials, int month, double temp[][READINGS]);
void searchScreen(string* codes, int* vials, int* days, int count, int month, double temp[][READINGS]);

// Module 5
void loadTemps(double temp[][READINGS]);
double reading(double* row, int slot);
string fridgeStatus(int fridge, double temp[][READINGS]);
void fridgeReport(double temp[][READINGS]);

// Module 6
int monthsLeft(int expiry, int month);
string expiryClass(int months);
string quarantineReason(string code, int vials, int month, double temp[][READINGS]);
void vaccineTotals(string* codes, int* vials, int count, int month, double temp[][READINGS],
                   int* usable, int* quarantined);
string vialsAndDoses(int vials, int vaccine);
void healthReport(string* codes, int* vials, int count, int month, double temp[][READINGS]);

// Module 7
void loadBhus(string* names, int* score);
void servingOrder(int* score, int* order);
void loadRequests(int demand[][VAC_SIZE]);
int vialsNeeded(int doses, int vaccine);
void bhuScreen(string* names, int* score, int* order, int demand[][VAC_SIZE]);

// Module 8
bool givesFirst(int a, int b, string* codes, int* days, double temp[][READINGS]);
void takeVials(int bhu, int vaccine, int amount, string* codes, int* days, int count,
               double temp[][READINGS], int* remain, int batchGiven[][MAX_BATCHES]);
bool runAllocation(string user, int month, string* codes, int* vials, int* days, int count,
                   double temp[][READINGS], string* names, int* order, int demand[][VAC_SIZE],
                   int given[][VAC_SIZE], int batchGiven[][MAX_BATCHES], int* reserve);

// Module 9
void tryBoxes(int type, int vialsLeft, int* used, int* best, int* bestBoxes, int* bestEmpty);
void printBoxes(ostream& out, string label, int vials);
void boxPlan(ostream& out, string* names, int* order, int given[][VAC_SIZE]);
void boxCalculator();

// Module 10
void loadDistances(int dist[][BHU_SIZE]);
void searchRoute(int* stops, int n, int* route, int depth, int* best, int* bestKm, int dist[][BHU_SIZE]);
int planTrips(ostream& out, string* names, int* order, int given[][VAC_SIZE], int dist[][BHU_SIZE]);
bool dispatch(string user, int month, string* codes, int* vials, int* days, int count, string* names,
              int* order, int given[][VAC_SIZE], int batchGiven[][MAX_BATCHES], int dist[][BHU_SIZE],
              int* totalKm);

// Module 11
int nextSerial();
void logAction(string user, string action, string details);
void pushUndo(string undo[][UNDO_FIELDS], int& undoCount, string action, string code, int vials, int day, int pos);
void undoLast(string user, string*& codes, int*& vials, int*& days, int& count,
              string undo[][UNDO_FIELDS], int& undoCount);
void showLog();

// Module 12
void rankDown(int* idx, int n, double* value, double* tie);
void reportBhus(ostream& out, string* names, int* score, int demand[][VAC_SIZE], int given[][VAC_SIZE]);
void reportBatches(ostream& out, string* codes, int* vials, int count);
void monthlyReport(string user, int month, string* codes, int* vials, int count, double temp[][READINGS],
                   string* names, int* score, int demand[][VAC_SIZE], int given[][VAC_SIZE],
                   int* reserve, int totalKm);

// main menu
bool canUse(char role, int option);
int menuChoice(char role, string user, int month, bool allocated, bool dispatched);
void runSession(string user, char role, int month);


// ============================ MAIN ============================

int main()
{
    int runFails = 0;
    string user;
    char role;

    cout << "COLD CHAIN - Quetta Divisional Vaccine Cold Store\n";
    while (login(&user, &role, &runFails)) {
        int month = askMonth();
        if (month == 0)
            break;
        runSession(user, role, month);
    }
    cout << "Goodbye.\n";
    return 0;
}


// ============================ HELPERS ============================

// Removes spaces from the start and end of a text. Returns the new text.
string trim(string text)
{
    int start = 0;
    int end = text.length() - 1;
    while (start <= end && isspace(text[start]))
        start++;
    while (end >= start && isspace(text[end]))
        end--;
    return text.substr(start, end - start + 1);
}

// Changes every small letter to a capital. Returns the new text.
string upper(string text)
{
    int len = text.length();
    for (int i = 0; i < len; i++)
        text[i] = toupper(text[i]);
    return text;
}

// Shows a prompt and reads one whole line. Returns the line without outer spaces.
string readLine(string prompt)
{
    cout << prompt;
    string line = "";
    getline(cin, line);
    return trim(line);
}

// Reads a whole number from low to high. Letters or an empty line do not crash.
// Returns the number, or -1 if the input was not valid.
int readInt(string prompt, int low, int high)
{
    string text = readLine(prompt);
    int len = text.length();
    bool ok = len > 0 && len <= MAX_DIGITS;
    for (int i = 0; i < len; i++)
        if (!isdigit(text[i]))
            ok = false;
    if (ok) {
        int number = stoi(text);
        if (number >= low && number <= high)
            return number;
    }
    cout << "Please type a whole number from " << low << " to " << high << ".\n";
    return -1;
}

// Checks if part is inside text, ignoring capitals (written without find()).
// Returns true if found.
bool contains(string text, string part)
{
    text = upper(text);
    part = upper(part);
    int textLen = text.length();
    int partLen = part.length();
    for (int i = 0; i + partLen <= textLen; i++) {
        int j = 0;
        while (j < partLen && text[i + j] == part[j])
            j++;
        if (j == partLen)
            return true;
    }
    return false;
}

// Looks for text in a list of count items. Returns its position, or -1.
int findIndex(string* list, int count, string text)
{
    for (int i = 0; i < count; i++)
        if (list[i] == text)
            return i;
    return -1;
}

// Returns true if the file exists.
bool fileExists(string name)
{
    ifstream file(name);
    return file.is_open();
}

// Prints a whole text file on the screen.
void showFile(string name)
{
    ifstream file(name);
    if (!file) {
        cout << "Cannot open " << name << endl;
        return;
    }
    string line;
    while (getline(file, line))
        cout << line << endl;
}


// ============================ MODULE 1 - LOGIN ============================

// Moves every letter and digit 3 places forward (x -> a, 9 -> 2).
// plain = password as typed. Returns the encoded password.
string encode(string plain)
{
    int len = plain.length();
    for (int i = 0; i < len; i++) {
        char c = plain[i];
        if (islower(c))
            plain[i] = 'a' + (c - 'a' + SHIFT) % ALPHABET;
        else if (isupper(c))
            plain[i] = 'A' + (c - 'A' + SHIFT) % ALPHABET;
        else if (isdigit(c))
            plain[i] = '0' + (c - '0' + SHIFT) % DIGITS;
    }
    return plain;
}

// Checks the password policy. pass = password, name = username.
// Returns "" if the password is fine, otherwise the reason.
string passwordProblem(string pass, string name)
{
    int len = pass.length();
    int symbolCount = SYMBOLS.length();
    if (len < PASS_MIN || len > PASS_MAX)
        return "must be " + to_string(PASS_MIN) + " to " + to_string(PASS_MAX) + " characters";
    bool capital = false, small = false, digit = false, symbol = false;
    for (int i = 0; i < len; i++) {
        if (pass[i] == ' ')
            return "must not contain spaces";
        if (isupper(pass[i]))
            capital = true;
        if (islower(pass[i]))
            small = true;
        if (isdigit(pass[i]))
            digit = true;
        for (int k = 0; k < symbolCount; k++)
            if (pass[i] == SYMBOLS[k])
                symbol = true;
    }
    if (!capital)
        return "needs a capital letter";
    if (!small)
        return "needs a small letter";
    if (!digit)
        return "needs a digit";
    if (!symbol)
        return "needs one of " + SYMBOLS;
    if (contains(pass, name))
        return "must not contain the username";
    return "";
}

// Returns the full name of a role letter (A, S or V).
string roleName(char role)
{
    if (role == 'A')
        return "Admin";
    if (role == 'S')
        return "Storekeeper";
    return "Viewer";
}

// Reads users.txt into four parallel arrays. Returns the number of users.
int loadUsers(string* names, string* pass, char* roles, int* fails)
{
    ifstream file(USERS_FILE);
    int count = 0;
    while (count < MAX_USERS && file >> names[count] >> pass[count] >> roles[count] >> fails[count])
        count++;
    return count;
}

// Writes all count users from the four arrays back to users.txt.
void saveUsers(string* names, string* pass, char* roles, int* fails, int count)
{
    ofstream file(USERS_FILE);
    for (int i = 0; i < count; i++)
        file << names[i] << " " << pass[i] << " " << roles[i] << " " << fails[i] << endl;
}

// Login screen. Sends back the user and role through pointers.
// runFails = failed tries in this run. Returns true if someone logged in,
// false if 5 tries failed and the program must close.
bool login(string* user, char* role, int* runFails)
{
    string names[MAX_USERS], pass[MAX_USERS];
    char roles[MAX_USERS];
    int fails[MAX_USERS];

    while (*runFails < MAX_RUN_FAILS && cin) {
        int count = loadUsers(names, pass, roles, fails);
        cout << "\n=============== LOGIN ===============\n";
        string name = readLine("Username: ");
        if (!cin)
            break;
        int u = findIndex(names, count, name);

        if (u == -1) {
            cout << "Unknown username.\n";
            logAction(name, "LOGIN-FAIL", "unknown username");
        }
        else if (fails[u] >= LOCK_LIMIT) {
            cout << "This account is LOCKED. Ask the Admin to unlock it.\n";
            logAction(name, "LOGIN-FAIL", "account is locked");
        }
        else {
            string typed = readLine("Password: ");
            if (encode(typed) == pass[u]) {
                fails[u] = 0;
                saveUsers(names, pass, roles, fails, count);
                logAction(name, "LOGIN", "logged in as " + roleName(roles[u]));
                cout << "Login successful. Welcome, " << name << " (" << roleName(roles[u]) << ").\n";
                if (passwordProblem(typed, name) != "")
                    forceNewPassword(u, names, pass, roles, fails, count);
                *user = name;
                *role = roles[u];
                return true;
            }
            fails[u]++;
            saveUsers(names, pass, roles, fails, count);
            logAction(name, "LOGIN-FAIL", "wrong password, attempt " + to_string(fails[u]));
            cout << "Wrong password. Attempts left: " << LOCK_LIMIT - fails[u] << endl;
            if (fails[u] >= LOCK_LIMIT) {
                cout << "The account is now LOCKED.\n";
                logAction(name, "LOCKED", "too many wrong passwords");
            }
        }
        (*runFails)++;
        cout << "Failed tries in this run: " << *runFails << " of " << MAX_RUN_FAILS << endl;
    }
    if (*runFails >= MAX_RUN_FAILS)
        cout << "\nToo many failed tries. The program will now close.\n";
    return false;
}

// Makes user number u set a new valid password before the menu appears.
void forceNewPassword(int u, string* names, string* pass, char* roles, int* fails, int count)
{
    cout << "\nYour password breaks the policy. You must set a new one now.\n";
    cout << "Rules: " << PASS_MIN << " to " << PASS_MAX << " characters, a capital letter, a small letter,\n"
         << "a digit, one of " << SYMBOLS << ", no spaces, and not containing your username.\n";
    while (cin) {
        string newPass = readLine("New password: ");
        string problem = passwordProblem(newPass, names[u]);
        if (problem == "") {
            pass[u] = encode(newPass);
            saveUsers(names, pass, roles, fails, count);
            logAction(names[u], "PASSWORD-CHANGE", "forced change after login");
            cout << "Password changed.\n";
            return;
        }
        cout << "Refused: password " << problem << ".\n";
    }
}

// Asks for the current month as YYMM until it is valid.
// Returns the month (for example 2612), or 0 if the input ended.
int askMonth()
{
    while (cin) {
        int month = readInt("Current month as YYMM (for example 2612): ",
                            YEAR_MIN * YYMM_SPLIT + 1, YEAR_MAX * YYMM_SPLIT + MONTHS);
        if (month == -1)
            continue;
        if (month % YYMM_SPLIT >= 1 && month % YYMM_SPLIT <= MONTHS)
            return month;
        cout << "The month must be 01 to 12.\n";
    }
    return 0;
}

// Admin only: adds a new user. admin = who is doing it (for the log).
void addUser(string admin)
{
    string names[MAX_USERS], pass[MAX_USERS];
    char roles[MAX_USERS];
    int fails[MAX_USERS];
    int count = loadUsers(names, pass, roles, fails);

    string name = readLine("New username: ");
    if (name.length() < NAME_MIN || name.length() > NAME_MAX) {
        cout << "Refused: username must be " << NAME_MIN << " to " << NAME_MAX << " characters.\n";
        return;
    }
    if (contains(name, " ") || findIndex(names, count, name) != -1 || count == MAX_USERS) {
        cout << "Refused: username has a space, already exists, or the user list is full.\n";
        return;
    }
    string role = upper(readLine("Role (A = Admin, S = Storekeeper, V = Viewer): "));
    if (role != "A" && role != "S" && role != "V") {
        cout << "Refused: role must be A, S or V.\n";
        return;
    }
    string password = readLine("Password: ");
    string problem = passwordProblem(password, name);
    if (problem != "") {
        cout << "Refused: password " << problem << ".\n";
        return;
    }
    names[count] = name;
    pass[count] = encode(password);
    roles[count] = role[0];
    fails[count] = 0;
    saveUsers(names, pass, roles, fails, count + 1);
    logAction(admin, "USER-ADD", name + " as " + roleName(role[0]));
    cout << "User " << name << " added.\n";
}

// Admin only: unlocks a locked user. admin = who is doing it (for the log).
void unlockUser(string admin)
{
    string names[MAX_USERS], pass[MAX_USERS];
    char roles[MAX_USERS];
    int fails[MAX_USERS];
    int count = loadUsers(names, pass, roles, fails);

    string name = readLine("Username to unlock: ");
    int u = findIndex(names, count, name);
    if (u == -1)
        cout << "No such user.\n";
    else if (fails[u] < LOCK_LIMIT)
        cout << name << " is not locked.\n";
    else {
        fails[u] = 0;
        saveUsers(names, pass, roles, fails, count);
        logAction(admin, "UNLOCK", name);
        cout << name << " is unlocked.\n";
    }
}

// Admin only: lists every user with role and failed attempts (never the password).
void listUsers()
{
    string names[MAX_USERS], pass[MAX_USERS];
    char roles[MAX_USERS];
    int fails[MAX_USERS];
    int count = loadUsers(names, pass, roles, fails);

    cout << "\n" << left << setw(14) << "Username" << setw(14) << "Role" << "Failed attempts\n";
    for (int i = 0; i < count; i++) {
        cout << left << setw(14) << names[i] << setw(14) << roleName(roles[i]) << fails[i];
        if (fails[i] >= LOCK_LIMIT)
            cout << "  (LOCKED)";
        cout << endl;
    }
}


// ============================ MODULE 2 - BATCH CODE DECODER ============================

// Reads the two digits that start at pos. Returns their value, or -1 if not digits.
int twoDigits(string code, int pos)
{
    if (!isdigit(code[pos]) || !isdigit(code[pos + 1]))
        return -1;
    return stoi(code.substr(pos, 2));
}

// Checks a batch code and sends its five parts back through the pointers
// (check = the correct check letter). Returns "VALID" or the first error.
string decode(string raw, string* supplier, int* vaccine, int* expiry, int* fridge, char* check)
{
    string code = upper(trim(raw));

    if (code.length() != CODE_LENGTH)
        return "FORMAT";
    for (int h = 0; h < HYPHENS; h++)
        if (code[HYPHEN_POS[h]] != '-')
            return "FORMAT";

    *supplier = code.substr(0, SUPPLIER_LEN);
    *vaccine = twoDigits(code, VACCINE_POS);
    int year = twoDigits(code, YEAR_POS);
    int month = twoDigits(code, MONTH_POS);
    *expiry = year * YYMM_SPLIT + month;
    *fridge = -1;
    if (isdigit(code[FRIDGE_POS]))
        *fridge = code[FRIDGE_POS] - '0';

    int sum = 0;
    for (int i = 0; i < CHECK_POS; i++)
        if (isdigit(code[i]))
            sum += code[i] - '0';
    *check = 'A' + sum % ALPHABET;

    for (int i = 0; i < SUPPLIER_LEN; i++)
        if (!isalpha(code[i]))
            return "SUPPLIER";
    if (code[VACCINE_POS - 1] != 'V' || *vaccine < 1 || *vaccine > VACCINES)
        return "VACCINE";
    if (year < 0 || month < 1 || month > MONTHS)
        return "MONTH";
    if (code[FRIDGE_POS - 1] != 'F' || *fridge < 1 || *fridge > FRIDGES)
        return "FRIDGE";
    if (code[CHECK_POS] != *check)
        return "CHECK";
    return "VALID";
}

// Returns the vaccine number (1..5) of a valid code.
int vaccineOf(string code)
{
    return twoDigits(code, VACCINE_POS);
}

// Returns the expiry YYMM of a valid code, for example 2702.
int expiryOf(string code)
{
    return twoDigits(code, YEAR_POS) * YYMM_SPLIT + twoDigits(code, MONTH_POS);
}

// Returns the fridge number (1..6) of a valid code.
int fridgeOf(string code)
{
    return code[FRIDGE_POS] - '0';
}

// Menu screen: the user types a code and sees it explained, or its error.
void decoderScreen()
{
    string raw = readLine("Type a batch code: ");
    string supplier;
    int vaccine, expiry, fridge;
    char check;
    string result = decode(raw, &supplier, &vaccine, &expiry, &fridge, &check);

    if (result == "VALID") {
        cout << "Valid: Supplier " << supplier << ", " << VACCINE_NAME[vaccine]
             << ", expires " << MONTH_NAME[expiry % YYMM_SPLIT] << " " << CENTURY + expiry / YYMM_SPLIT
             << ", Fridge " << fridge << endl;
        cout << "Saved as " << upper(raw) << endl;
    }
    else {
        cout << result << " error";
        if (result == "CHECK")
            cout << ", should be " << check;
        cout << endl;
    }
}


// ============================ MODULE 3 - INVENTORY ============================

// Reads inventory.txt into new dynamic arrays. Bad lines go to rejected.txt and
// repeated codes are joined.
void loadStock(string*& codes, int*& vials, int*& days, int& count)
{
    ifstream file(STOCK_FILE);
    int size = 0;
    if (!(file >> size) || size < 0) {
        cout << "  " << STOCK_FILE << " is missing or empty.\n";
        size = 0;
    }
    if (size > MAX_BATCHES)
        size = MAX_BATCHES;
    codes = new string[size];
    vials = new int[size];
    days = new int[size];
    count = 0;

    ofstream bad(REJECTED_FILE);
    int rejected = 0, v, d;
    string raw;
    for (int line = 0; line < size && file >> raw >> v >> d; line++) {
        string supplier;
        int vaccine, expiry, fridge;
        char check;
        string result = decode(raw, &supplier, &vaccine, &expiry, &fridge, &check);
        if (result == "VALID" && (v < 0 || d < 1 || d > DAY_MAX))
            result = "NUMBER";
        if (result != "VALID") {
            bad << raw << " " << v << " " << d << "  ->  " << result << " error";
            if (result == "CHECK")
                bad << ", should be " << check;
            bad << endl;
            rejected++;
            continue;
        }
        string code = upper(raw);
        int pos = findIndex(codes, count, code);
        if (pos == -1) {
            codes[count] = code;
            vials[count] = v;
            days[count] = d;
            count++;
        }
        else {
            vials[pos] += v;
            if (d < days[pos])
                days[pos] = d;
        }
    }
    cout << "  " << count << " batches loaded, " << rejected << " line(s) rejected (see " << REJECTED_FILE << ")\n";
}

// Rewrites the whole inventory.txt, with the count on the first line.
void saveStock(string* codes, int* vials, int* days, int count)
{
    ofstream file(STOCK_FILE);
    file << count << endl;
    for (int i = 0; i < count; i++)
        file << codes[i] << " " << vials[i] << " " << days[i] << endl;
}

// Puts a new batch at position pos. Makes new arrays one larger,
// copies the old ones and frees them.
void insertBatch(string*& codes, int*& vials, int*& days, int& count, int pos, string code, int v, int day)
{
    string* newCodes = new string[count + 1];
    int* newVials = new int[count + 1];
    int* newDays = new int[count + 1];
    int old = 0;
    for (int i = 0; i <= count; i++) {
        if (i == pos) {
            newCodes[i] = code;
            newVials[i] = v;
            newDays[i] = day;
        }
        else {
            newCodes[i] = codes[old];
            newVials[i] = vials[old];
            newDays[i] = days[old];
            old++;
        }
    }
    delete[] codes;
    delete[] vials;
    delete[] days;
    codes = newCodes;
    vials = newVials;
    days = newDays;
    count++;
}

// Removes the batch at position pos by moving the later ones one place up.
void removeBatch(string* codes, int* vials, int* days, int& count, int pos)
{
    for (int i = pos; i < count - 1; i++) {
        codes[i] = codes[i + 1];
        vials[i] = vials[i + 1];
        days[i] = days[i + 1];
    }
    count--;
}

// Prints the heading of the stock table.
void printHeader()
{
    cout << left << setw(19) << "Code" << setw(21) << "Vaccine" << right << setw(7) << "Vials"
         << setw(8) << "Doses" << setw(5) << "Day" << setw(8) << "Fridge" << endl;
    cout << "--------------------------------------------------------------------\n";
}

// Prints one batch as a table row. 0 vials is shown as EMPTY.
void printRow(string code, int vials, int day)
{
    int v = vaccineOf(code);
    cout << left << setw(19) << code << setw(21) << VACCINE_NAME[v] << right << setw(7);
    if (vials == 0)
        cout << "EMPTY";
    else
        cout << vials;
    cout << setw(8) << vials * DOSES_PER_VIAL[v] << setw(5) << day << setw(8) << fridgeOf(code) << endl;
}

// Shows the whole stock as a table.
void showStock(string* codes, int* vials, int* days, int count)
{
    cout << "\nSTOCK TABLE\n";
    printHeader();
    for (int i = 0; i < count; i++)
        printRow(codes[i], vials[i], days[i]);
    cout << "Batches: " << count << endl;
}

// Adds, edits or deletes a batch (action = "ADD", "EDIT" or "DELETE"),
// then saves the file, writes the log and remembers the change for undo.
void changeStock(string action, string user, string*& codes, int*& vials, int*& days, int& count,
                 string undo[][UNDO_FIELDS], int& undoCount)
{
    string code = upper(readLine("Batch code: "));
    int pos = findIndex(codes, count, code);

    if (action == "ADD") {
        string supplier;
        int vaccine, expiry, fridge;
        char check;
        string result = decode(code, &supplier, &vaccine, &expiry, &fridge, &check);
        if (result != "VALID") {
            cout << "Refused: " << result << " error.\n";
            return;
        }
        if (pos != -1 || count >= MAX_BATCHES) {
            cout << "Refused: this batch already exists or the stock is full.\n";
            return;
        }
        int newVials = readInt("Number of vials: ", 0, MAX_VIALS);
        if (newVials == -1)
            return;
        int day = readInt("Day received (1-" + to_string(DAY_MAX) + "): ", 1, DAY_MAX);
        if (day == -1)
            return;
        insertBatch(codes, vials, days, count, count, code, newVials, day);
        pushUndo(undo, undoCount, "ADD", code, 0, 0, count - 1);
        logAction(user, "ADD", code + " vials " + to_string(newVials) + " day " + to_string(day));
    }
    else if (pos == -1) {
        cout << "No batch with that code.\n";
        return;
    }
    else if (action == "EDIT") {
        int newVials = readInt("New number of vials: ", 0, MAX_VIALS);
        if (newVials == -1)
            return;
        pushUndo(undo, undoCount, "EDIT", code, vials[pos], days[pos], pos);
        logAction(user, "EDIT", code + " vials " + to_string(vials[pos]) + " -> " + to_string(newVials));
        vials[pos] = newVials;
    }
    else {
        pushUndo(undo, undoCount, "DELETE", code, vials[pos], days[pos], pos);
        logAction(user, "DELETE", code + " vials " + to_string(vials[pos]));
        removeBatch(codes, vials, days, count, pos);
    }
    saveStock(codes, vials, days, count);
    cout << action << " done. " << STOCK_FILE << " saved.\n";
}


// ============================ MODULE 4 - SEARCH ============================

// Recursive pattern match: ? = one character, * = any number of characters.
// The pattern must match the whole text. Returns true if they match.
bool matchPattern(string text, string pattern)
{
    if (pattern == "")
        return text == "";
    if (pattern[0] == '*')
        return matchPattern(text, pattern.substr(1)) ||
               (text != "" && matchPattern(text.substr(1), pattern));
    if (text == "")
        return false;
    if (pattern[0] == '?' || pattern[0] == text[0])
        return matchPattern(text.substr(1), pattern.substr(1));
    return false;
}

// Returns true if a batch has the status word (expiry, fridge or EMPTY).
bool hasStatus(string word, string code, int vials, int month, double temp[][READINGS])
{
    if (word == "EMPTY")
        return vials == 0;
    if (word == "EXPIRED" || word == "NEAR-EXPIRY" || word == "OK")
        return word == expiryClass(monthsLeft(expiryOf(code), month));
    string fridge = fridgeStatus(fridgeOf(code), temp);
    if (word == "COMPROMISED")
        return fridge == "COMPROMISED" || fridge == "SENSOR-FAIL";
    return word == fridge;
}

// Menu screen: search by part of code, pattern, vaccine name or status.
void searchScreen(string* codes, int* vials, int* days, int count, int month, double temp[][READINGS])
{
    cout << "Search by:  1. Part of code   2. Pattern (? and *)   3. Vaccine name   4. Status\n";
    int type = readInt("Choice: ", 1, 4);
    if (type == -1)
        return;
    string text = upper(readLine("Search for: "));

    int found = 0;
    for (int i = 0; i < count; i++) {
        bool match;
        if (type == 1)
            match = contains(codes[i], text);
        else if (type == 2)
            match = matchPattern(codes[i], text);
        else if (type == 3)
            match = contains(VACCINE_NAME[vaccineOf(codes[i])], text);
        else
            match = hasStatus(text, codes[i], vials[i], month, temp);
        if (match) {
            if (found == 0)
                printHeader();
            printRow(codes[i], vials[i], days[i]);
            found++;
        }
    }
    if (found == 0)
        cout << "No batch matches \"" << text << "\".\n";
    else
        cout << "Matches: " << found << endl;
}


// ============================ MODULE 5 - FRIDGES ============================

// Reads temp_log.txt into the 2D array (6 fridges x 12 readings).
// A missing value is stored as -99 (failed).
void loadTemps(double temp[][READINGS])
{
    ifstream file(TEMP_FILE);
    if (!file)
        cout << "  " << TEMP_FILE << " not found: every reading counts as failed.\n";
    for (int f = 0; f < FRIDGES; f++)
        for (int s = 0; s < READINGS; s++)
            if (!(file >> temp[f][s]))
                temp[f][s] = FAILED;
}

// Returns reading number slot of one fridge row. A -99 is repaired with the
// average of the nearest real readings before and after it.
double reading(double* row, int slot)
{
    if (row[slot] != FAILED)
        return row[slot];
    int before = slot - 1;
    int after = slot + 1;
    while (before >= 0 && row[before] == FAILED)
        before--;
    while (after < READINGS && row[after] == FAILED)
        after++;
    if (before >= 0 && after < READINGS)
        return (row[before] + row[after]) / 2;
    if (before >= 0)
        return row[before];
    if (after < READINGS)
        return row[after];
    return 0;
}

// Returns the status of fridge number 1..6: OK, WARNING, COMPROMISED or SENSOR-FAIL.
string fridgeStatus(int fridge, double temp[][READINGS])
{
    double* row = temp[fridge - 1];
    int failed = 0, run = 0;
    bool outside = false;
    for (int s = 0; s < READINGS; s++)
        if (row[s] == FAILED)
            failed++;
    if (failed >= SENSOR_FAIL_LIMIT)
        return "SENSOR-FAIL";

    for (int s = 0; s < READINGS; s++) {
        double t = reading(row, s);
        if (t > DANGER_TEMP)
            return "COMPROMISED";
        if (t < SAFE_MIN || t > SAFE_MAX) {
            outside = true;
            run++;
            if (run >= BAD_RUN)
                return "COMPROMISED";
        }
        else
            run = 0;
    }
    if (outside)
        return "WARNING";
    return "OK";
}

// Menu screen: min, max, average, failed readings, status and day line of
// every fridge, then the hottest time of day.
void fridgeReport(double temp[][READINGS])
{
    cout << fixed << setprecision(2);
    cout << "\nFridge  Min    Max    Avg    Failed  Status        Day line\n";
    for (int f = 1; f <= FRIDGES; f++) {
        double* row = temp[f - 1];
        double low = reading(row, 0), high = low, sum = 0;
        int failed = 0;
        string line = "";
        for (int s = 0; s < READINGS; s++) {
            double t = reading(row, s);
            if (t < low)
                low = t;
            if (t > high)
                high = t;
            sum += t;
            if (row[s] == FAILED) {
                failed++;
                line += 'r';
            }
            else if (t > DANGER_TEMP)
                line += '!';
            else if (t > SAFE_MAX)
                line += '+';
            else if (t < SAFE_MIN)
                line += '-';
            else
                line += '.';
        }
        cout << left << setw(8) << f << setw(7) << low << setw(7) << high << setw(7) << sum / READINGS + ROUND_FIX
             << setw(8) << failed << setw(14) << fridgeStatus(f, temp) << line << endl;
    }

    int hot = 0;
    double hotAverage = 0;
    for (int s = 0; s < READINGS; s++) {
        double sum = 0;
        for (int f = 0; f < FRIDGES; f++)
            sum += reading(temp[f], s);
        if (s == 0 || sum / FRIDGES > hotAverage) {
            hot = s;
            hotAverage = sum / FRIDGES;
        }
    }
    cout << "Hottest time: ";
    if (hot * HOURS_APART < 10)
        cout << "0";
    cout << hot * HOURS_APART << ":00, average " << hotAverage + ROUND_FIX << ".\n";
}


// ============================ MODULE 6 - EXPIRY AND STOCK HEALTH ============================

// Returns the months left from month to expiry (both YYMM). Can be negative.
int monthsLeft(int expiry, int month)
{
    int expiryMonths = expiry / YYMM_SPLIT * MONTHS + expiry % YYMM_SPLIT;
    int currentMonths = month / YYMM_SPLIT * MONTHS + month % YYMM_SPLIT;
    return expiryMonths - currentMonths;
}

// Returns EXPIRED, NEAR-EXPIRY or OK for the months left.
string expiryClass(int months)
{
    if (months <= 0)
        return "EXPIRED";
    if (months <= NEAR_MONTHS)
        return "NEAR-EXPIRY";
    return "OK";
}

// Returns "" if a batch is usable, otherwise the first reason it is quarantined.
string quarantineReason(string code, int vials, int month, double temp[][READINGS])
{
    if (monthsLeft(expiryOf(code), month) <= 0)
        return "EXPIRED";
    string fridge = fridgeStatus(fridgeOf(code), temp);
    if (fridge == "COMPROMISED")
        return "COMPROMISED FRIDGE";
    if (fridge == "SENSOR-FAIL")
        return "SENSOR-FAIL";
    if (vials < 1)
        return "EMPTY";
    return "";
}

// Adds up usable and quarantined vials of each vaccine and sends both
// arrays back through the pointers usable and quarantined.
void vaccineTotals(string* codes, int* vials, int count, int month, double temp[][READINGS],
                   int* usable, int* quarantined)
{
    for (int v = 0; v <= VACCINES; v++) {
        usable[v] = 0;
        quarantined[v] = 0;
    }
    for (int i = 0; i < count; i++) {
        int v = vaccineOf(codes[i]);
        if (quarantineReason(codes[i], vials[i], month, temp) == "")
            usable[v] += vials[i];
        else
            quarantined[v] += vials[i];
    }
}

// Returns text such as "15 (300)": vials, then the same amount in doses.
string vialsAndDoses(int vials, int vaccine)
{
    return to_string(vials) + " (" + to_string(vials * DOSES_PER_VIAL[vaccine]) + ")";
}

// Menu screen: health of every batch, then a summary per vaccine.
void healthReport(string* codes, int* vials, int count, int month, double temp[][READINGS])
{
    cout << "\n" << left << setw(19) << "Code" << setw(8) << "Months" << setw(13) << "Expiry"
         << setw(13) << "Fridge" << "Result\n";
    for (int i = 0; i < count; i++) {
        int months = monthsLeft(expiryOf(codes[i]), month);
        string reason = quarantineReason(codes[i], vials[i], month, temp);
        cout << left << setw(19) << codes[i] << setw(8) << months << setw(13) << expiryClass(months)
             << setw(13) << fridgeStatus(fridgeOf(codes[i]), temp);
        if (reason == "")
            cout << "USABLE\n";
        else
            cout << "QUARANTINED (" << reason << ")\n";
    }

    int usable[VAC_SIZE], quarantined[VAC_SIZE];
    vaccineTotals(codes, vials, count, month, temp, usable, quarantined);
    cout << "\n" << left << setw(21) << "Vaccine" << setw(23) << "Usable vials (doses)"
         << "Quarantined vials (doses)\n";
    for (int v = 1; v <= VACCINES; v++)
        cout << left << setw(21) << VACCINE_NAME[v] << setw(23) << vialsAndDoses(usable[v], v)
             << vialsAndDoses(quarantined[v], v) << endl;
}


// ============================ MODULE 7 - BHUs AND DEMAND ============================

// Reads bhus.txt into names and works out each BHU's priority score.
void loadBhus(string* names, int* score)
{
    names[DEPOT] = "Depot";
    for (int b = 1; b <= BHUS; b++) {
        names[b] = "BHU-" + to_string(b);
        score[b] = 0;
    }
    ifstream file(BHU_FILE);
    if (!file)
        cout << "  " << BHU_FILE << " not found.\n";
    int index, population, daysSince;
    string name;
    while (file >> index >> name >> population >> daysSince)
        if (index >= 1 && index <= BHUS) {
            names[index] = name;
            score[index] = population / POP_DIVISOR + DAY_WEIGHT * daysSince;
        }
}

// Fills order with BHU numbers: higher score first, smaller number first on a tie.
void servingOrder(int* score, int* order)
{
    for (int k = 0; k < BHUS; k++)
        order[k] = k + 1;
    for (int i = 0; i < BHUS; i++)
        for (int j = i + 1; j < BHUS; j++)
            if (score[order[j]] > score[order[i]] ||
                (score[order[j]] == score[order[i]] && order[j] < order[i])) {
                int keep = order[i];
                order[i] = order[j];
                order[j] = keep;
            }
}

// Reads requests.txt into the 2D demand table (rows = BHUs, columns = vaccines),
// in doses. Requests for the same BHU and vaccine are added together.
void loadRequests(int demand[][VAC_SIZE])
{
    for (int b = 0; b < BHU_SIZE; b++)
        for (int v = 0; v < VAC_SIZE; v++)
            demand[b][v] = 0;
    ifstream file(REQUEST_FILE);
    if (!file)
        cout << "  " << REQUEST_FILE << " not found.\n";
    int bhu, vaccine, doses, lines = 0;
    while (lines < MAX_REQUESTS && file >> bhu >> vaccine >> doses) {
        lines++;
        if (bhu >= 1 && bhu <= BHUS && vaccine >= 1 && vaccine <= VACCINES && doses > 0)
            demand[bhu][vaccine] += doses;
    }
}

// Returns the vials needed for some doses of a vaccine, rounded up.
int vialsNeeded(int doses, int vaccine)
{
    return (doses + DOSES_PER_VIAL[vaccine] - 1) / DOSES_PER_VIAL[vaccine];
}

// Menu screen: serving order with scores, then the demand table in doses
// and in vials, with row and column totals.
void bhuScreen(string* names, int* score, int* order, int demand[][VAC_SIZE])
{
    cout << "\nSERVING ORDER (score = population / " << POP_DIVISOR << " + "
         << DAY_WEIGHT << " x days since last delivery)\n";
    for (int k = 0; k < BHUS; k++)
        cout << "  " << k + 1 << ". " << left << setw(10) << names[order[k]] << " score " << score[order[k]] << endl;

    for (int table = 1; table <= 2; table++) {
        if (table == 1)
            cout << "\nDEMAND IN DOSES\n";
        else
            cout << "\nDEMAND IN VIALS\n";
        cout << left << setw(10) << "BHU" << right;
        for (int v = 1; v <= VACCINES; v++)
            cout << setw(9) << VACCINE_SHORT[v];
        cout << setw(9) << "Total" << endl;

        int columnTotal[VAC_SIZE] = {0}, grandTotal = 0;
        for (int k = 0; k < BHUS; k++) {
            int b = order[k], rowTotal = 0;
            cout << left << setw(10) << names[b] << right;
            for (int v = 1; v <= VACCINES; v++) {
                int amount = demand[b][v];
                if (table == 2)
                    amount = vialsNeeded(demand[b][v], v);
                cout << setw(9) << amount;
                rowTotal += amount;
                columnTotal[v] += amount;
            }
            cout << setw(9) << rowTotal << endl;
            grandTotal += rowTotal;
        }
        cout << left << setw(10) << "Total" << right;
        for (int v = 1; v <= VACCINES; v++)
            cout << setw(9) << columnTotal[v];
        cout << setw(9) << grandTotal << endl;
    }
}


// ============================ MODULE 8 - ALLOCATION ============================

// Returns true if batch a gives vials before batch b: WARNING fridge first,
// then earlier expiry, then earlier received day.
bool givesFirst(int a, int b, string* codes, int* days, double temp[][READINGS])
{
    bool warnA = fridgeStatus(fridgeOf(codes[a]), temp) == "WARNING";
    bool warnB = fridgeStatus(fridgeOf(codes[b]), temp) == "WARNING";
    if (warnA != warnB)
        return warnA;
    if (expiryOf(codes[a]) != expiryOf(codes[b]))
        return expiryOf(codes[a]) < expiryOf(codes[b]);
    return days[a] < days[b];
}

// Takes amount vials of one vaccine for a BHU, best batch first. Only the plan
// (remain and batchGiven) changes, not the real stock.
void takeVials(int bhu, int vaccine, int amount, string* codes, int* days, int count,
               double temp[][READINGS], int* remain, int batchGiven[][MAX_BATCHES])
{
    while (amount > 0) {
        int best = -1;
        for (int i = 0; i < count; i++)
            if (vaccineOf(codes[i]) == vaccine && remain[i] > 0 &&
                (best == -1 || givesFirst(i, best, codes, days, temp)))
                best = i;
        if (best == -1)
            return;
        int take = amount;
        if (remain[best] < amount)
            take = remain[best];
        remain[best] -= take;
        batchGiven[bhu][best] += take;
        amount -= take;
    }
}

// Menu screen: runs the monthly allocation once and writes allocation_YYMM.txt.
// given and batchGiven keep the plan for Modules 9, 10 and 12.
// Returns true if the allocation ran now.
bool runAllocation(string user, int month, string* codes, int* vials, int* days, int count,
                   double temp[][READINGS], string* names, int* order, int demand[][VAC_SIZE],
                   int given[][VAC_SIZE], int batchGiven[][MAX_BATCHES], int* reserve)
{
    string fileName = "allocation_" + to_string(month) + ".txt";
    if (fileExists(fileName)) {
        cout << "Allocation already ran this month. Here is " << fileName << ":\n\n";
        showFile(fileName);
        return false;
    }
    int usable[VAC_SIZE], quarantined[VAC_SIZE], available[VAC_SIZE], remain[MAX_BATCHES];
    vaccineTotals(codes, vials, count, month, temp, usable, quarantined);
    ofstream out(fileName);
    out << "ALLOCATION - MONTH " << month << "\n\nReserve kept back (vials):";
    for (int v = 1; v <= VACCINES; v++) {
        reserve[v] = usable[v] * RESERVE_PERCENT / PERCENT;
        available[v] = usable[v] - reserve[v];
        out << "  " << VACCINE_SHORT[v] << " " << reserve[v];
    }
    for (int i = 0; i < count; i++) {
        remain[i] = 0;
        if (quarantineReason(codes[i], vials[i], month, temp) == "")
            remain[i] = vials[i];
        for (int b = 0; b < BHU_SIZE; b++)
            batchGiven[b][i] = 0;
    }
    out << "\n\n" << left << setw(10) << "BHU" << setw(9) << "Vaccine" << right << setw(7) << "Doses"
        << setw(8) << "Needed" << setw(7) << "Given" << "  " << left << setw(11) << "Status" << "Batches used\n";

    for (int k = 0; k < BHUS; k++) {
        int b = order[k];
        for (int v = 1; v <= VACCINES; v++) {
            int need = vialsNeeded(demand[b][v], v);
            int give = need;
            string status = "FULL";
            given[b][v] = 0;
            if (need == 0)
                continue;
            if (available[v] == 0) {
                give = 0;
                status = "STOCK-OUT";
            }
            else if (available[v] < need / DEFER_DIVISOR) {
                give = 0;
                status = "DEFERRED";
            }
            else if (available[v] < need) {
                give = available[v];
                status = "PARTIAL";
            }
            available[v] -= give;
            given[b][v] = give;
            takeVials(b, v, give, codes, days, count, temp, remain, batchGiven);
            out << left << setw(10) << names[b] << setw(9) << VACCINE_SHORT[v] << right << setw(7) << demand[b][v]
                << setw(8) << need << setw(7) << give << "  " << left << setw(11) << status;
            for (int i = 0; i < count; i++)
                if (batchGiven[b][i] > 0 && vaccineOf(codes[i]) == v)
                    out << codes[i] << " x" << batchGiven[b][i] << "  ";
            out << endl;
        }
    }
    out.close();
    logAction(user, "ALLOCATE", "plan saved in " + fileName);
    showFile(fileName);
    return true;
}


// ============================ MODULE 9 - COLD BOXES ============================

// Recursive: tries every number of boxes of this type, then the next type.
// The last (smallest) type just takes enough. Keeps the fewest boxes, then the
// fewest empty places, and sends the best choice back through the pointers.
void tryBoxes(int type, int vialsLeft, int* used, int* best, int* bestBoxes, int* bestEmpty)
{
    int most = 0;
    if (vialsLeft > 0)
        most = (vialsLeft + BOX_SIZE[type] - 1) / BOX_SIZE[type];

    if (type == BOX_TYPES - 1) {
        used[type] = most;
        int boxes = 0;
        int empty = most * BOX_SIZE[type] - vialsLeft;
        for (int t = 0; t < BOX_TYPES; t++)
            boxes += used[t];
        if (*bestBoxes == -1 || boxes < *bestBoxes || (boxes == *bestBoxes && empty < *bestEmpty)) {
            *bestBoxes = boxes;
            *bestEmpty = empty;
            for (int t = 0; t < BOX_TYPES; t++)
                best[t] = used[t];
        }
        return;
    }
    for (int n = 0; n <= most; n++) {
        used[type] = n;
        tryBoxes(type + 1, vialsLeft - n * BOX_SIZE[type], used, best, bestBoxes, bestEmpty);
    }
}

// Finds the best boxes for some vials and prints them on one line.
// out = cout (screen) or a file.
void printBoxes(ostream& out, string label, int vials)
{
    int used[BOX_TYPES], best[BOX_TYPES] = {0}, bestBoxes = -1, bestEmpty = 0;
    if (vials > 0)
        tryBoxes(0, vials, used, best, &bestBoxes, &bestEmpty);

    out << label << vials << " vials -> ";
    bool first = true;
    for (int t = 0; t < BOX_TYPES; t++)
        if (best[t] > 0) {
            if (!first)
                out << ", ";
            out << best[t] << " " << BOX_NAME[t];
            first = false;
        }
    if (first)
        out << "no boxes";
    out << "   (empty places: " << bestEmpty << ")\n";
}

// Prints the box plan of every BHU that receives vials:
// OPV in its own boxes, all other vaccines together. out = cout or a file.
void boxPlan(ostream& out, string* names, int* order, int given[][VAC_SIZE])
{
    for (int k = 0; k < BHUS; k++) {
        int b = order[k], others = 0;
        for (int v = 1; v <= VACCINES; v++)
            if (v != OPV)
                others += given[b][v];
        if (given[b][OPV] + others == 0)
            continue;
        out << names[b] << endl;
        printBoxes(out, "   OPV:    ", given[b][OPV]);
        printBoxes(out, "   Others: ", others);
    }
}

// Menu screen: reads a number of vials and shows the best boxes for it.
void boxCalculator()
{
    int amount = readInt("Number of vials: ", 0, MAX_VIALS);
    if (amount != -1)
        printBoxes(cout, "Best boxes for ", amount);
}


// ============================ MODULE 10 - TRIPS ============================

// Reads distances.txt into the 6 x 6 table (row and column 0 = depot).
void loadDistances(int dist[][BHU_SIZE])
{
    ifstream file(DISTANCE_FILE);
    if (!file)
        cout << "  " << DISTANCE_FILE << " not found.\n";
    for (int a = 0; a < BHU_SIZE; a++)
        for (int b = 0; b < BHU_SIZE; b++)
            if (!(file >> dist[a][b]))
                dist[a][b] = 0;
}

// Recursive: tries every order of the n stops and keeps the shortest round trip.
// Higher priority orders are tried first, so on a tie the first one found wins.
// best and bestKm send the shortest route back.
void searchRoute(int* stops, int n, int* route, int depth, int* best, int* bestKm, int dist[][BHU_SIZE])
{
    if (depth == n) {
        int km = dist[DEPOT][route[0]] + dist[route[n - 1]][DEPOT];
        for (int i = 1; i < n; i++)
            km += dist[route[i - 1]][route[i]];
        if (*bestKm == -1 || km < *bestKm) {
            *bestKm = km;
            for (int i = 0; i < n; i++)
                best[i] = route[i];
        }
        return;
    }
    for (int i = 0; i < n; i++) {
        bool used = false;
        for (int j = 0; j < depth; j++)
            if (route[j] == stops[i])
                used = true;
        if (!used) {
            route[depth] = stops[i];
            searchRoute(stops, n, route, depth + 1, best, bestKm, dist);
        }
    }
}

// Groups the BHUs into van trips, finds each route and prints the trips.
// out = cout or a file. Returns the total km.
int planTrips(ostream& out, string* names, int* order, int given[][VAC_SIZE], int dist[][BHU_SIZE])
{
    int waiting[BHUS], load[BHU_SIZE], total = 0, totalKm = 0, trip = 0;
    for (int k = 0; k < BHUS; k++) {
        int b = order[k];
        load[b] = 0;
        for (int v = 1; v <= VACCINES; v++)
            load[b] += given[b][v];
        if (load[b] > 0) {
            waiting[total] = b;
            total++;
        }
    }
    out << fixed << setprecision(2);
    int start = 0;
    while (start < total) {
        int stops[BHUS], n = 0, vials = 0;
        while (start + n < total && (n == 0 || vials + load[waiting[start + n]] <= VAN_CAPACITY)) {
            stops[n] = waiting[start + n];
            vials += load[stops[n]];
            n++;
        }
        int route[BHUS], best[BHUS], km;
        double hours;
        while (true) {
            km = -1;
            searchRoute(stops, n, route, 0, best, &km, dist);
            hours = km / VAN_SPEED + STOP_HOURS * n;
            if (n == 1 || hours <= MAX_HOURS)
                break;
            n--;
            vials -= load[stops[n]];
        }
        trip++;
        out << "Trip " << trip << ": Depot";
        for (int i = 0; i < n; i++)
            out << " -> " << names[best[i]];
        out << " -> Depot | " << vials << " vials | " << km << " km | " << hours << " hours";
        if (hours > MAX_HOURS)
            out << " | SPECIAL VAN";
        if (vials > VAN_CAPACITY)
            out << " | OVER CAPACITY";
        out << endl;
        totalKm += km;
        start += n;
    }
    if (total == 0)
        out << "No BHU is receiving vials.\n";
    out << "Total km: " << totalKm << endl;
    return totalKm;
}

// Menu screen: shows the trips and, after the user confirms, takes the vials
// out of the stock, saves inventory.txt and writes dispatch_YYMM.txt.
// totalKm is sent back for the report. Returns true if dispatched now.
bool dispatch(string user, int month, string* codes, int* vials, int* days, int count, string* names,
              int* order, int given[][VAC_SIZE], int batchGiven[][MAX_BATCHES], int dist[][BHU_SIZE],
              int* totalKm)
{
    string fileName = "dispatch_" + to_string(month) + ".txt";
    if (fileExists(fileName)) {
        cout << "Dispatch was already done this month (see " << fileName << ").\n";
        return false;
    }
    cout << "\nTRIPS TO DISPATCH\n";
    *totalKm = planTrips(cout, names, order, given, dist);
    if (upper(readLine("Confirm dispatch? (Y/N): ")) != "Y") {
        cout << "Dispatch cancelled.\n";
        return false;
    }
    for (int b = 1; b <= BHUS; b++)
        for (int i = 0; i < count; i++)
            vials[i] -= batchGiven[b][i];
    saveStock(codes, vials, days, count);

    ofstream out(fileName);
    out << "DISPATCH - MONTH " << month << "\n\nCOLD BOXES\n";
    boxPlan(out, names, order, given);
    out << "\nTRIPS\n";
    planTrips(out, names, order, given, dist);
    out.close();
    logAction(user, "DISPATCH", "stock updated, details in " + fileName);
    cout << "Dispatch confirmed. " << STOCK_FILE << " saved and " << fileName << " written.\n";
    return true;
}


// ============================ MODULE 11 - AUDIT AND UNDO ============================

// Reads the last line of audit_log.txt (like T0021|...) and returns the next
// serial number, so serials continue after a restart. Returns 1 if the log is empty.
int nextSerial()
{
    ifstream file(AUDIT_FILE);
    string line, last = "";
    while (getline(file, line))
        if (trim(line) != "")
            last = line;
    string number = "";
    int len = last.length();
    for (int i = 1; i < len && isdigit(last[i]); i++)
        number += last[i];
    if (number == "")
        return 1;
    return stoi(number) + 1;
}

// Adds one line to the end of audit_log.txt: serial|user|action|details.
void logAction(string user, string action, string details)
{
    string serial = to_string(nextSerial());
    while (serial.length() < SERIAL_WIDTH)
        serial = "0" + serial;
    ofstream file(AUDIT_FILE, ios::app);
    file << "T" << serial << "|" << user << "|" << action << "|" << details << endl;
}

// Remembers one stock change for undo. Only the last 5 are kept.
void pushUndo(string undo[][UNDO_FIELDS], int& undoCount, string action, string code, int vials, int day, int pos)
{
    if (undoCount == UNDO_SIZE) {
        for (int i = 1; i < UNDO_SIZE; i++)
            for (int f = 0; f < UNDO_FIELDS; f++)
                undo[i - 1][f] = undo[i][f];
        undoCount--;
    }
    undo[undoCount][U_ACTION] = action;
    undo[undoCount][U_CODE] = code;
    undo[undoCount][U_VIALS] = to_string(vials);
    undo[undoCount][U_DAY] = to_string(day);
    undo[undoCount][U_POS] = to_string(pos);
    undoCount++;
}

// Menu screen: reverses the newest stock change, saves inventory.txt and logs it.
void undoLast(string user, string*& codes, int*& vials, int*& days, int& count,
              string undo[][UNDO_FIELDS], int& undoCount)
{
    if (undoCount == 0) {
        cout << "Nothing to undo.\n";
        return;
    }
    undoCount--;
    string action = undo[undoCount][U_ACTION];
    string code = undo[undoCount][U_CODE];
    int pos = findIndex(codes, count, code);

    if (action == "ADD" && pos != -1)
        removeBatch(codes, vials, days, count, pos);
    else if (action == "EDIT" && pos != -1)
        vials[pos] = stoi(undo[undoCount][U_VIALS]);
    else if (action == "DELETE")
        insertBatch(codes, vials, days, count, stoi(undo[undoCount][U_POS]), code,
                    stoi(undo[undoCount][U_VIALS]), stoi(undo[undoCount][U_DAY]));
    saveStock(codes, vials, days, count);
    logAction(user, "UNDO", action + " of " + code);
    cout << "Undone: " << action << " of " << code << ". " << STOCK_FILE << " saved.\n";
}

// Admin only: shows the last 15 lines of the log, oldest at the top.
void showLog()
{
    ifstream file(AUDIT_FILE);
    string line;
    int total = 0;
    while (getline(file, line))
        total++;
    ifstream again(AUDIT_FILE);
    int number = 0;
    cout << "\nLAST " << LOG_SHOW << " LOG LINES\n";
    while (getline(again, line)) {
        if (number >= total - LOG_SHOW)
            cout << line << endl;
        number++;
    }
}


// ============================ MODULE 12 - REPORTS ============================

// Sorts the index list idx (n items) so value[idx] goes from highest to lowest.
// On equal values the higher tie goes first. The data arrays never move.
void rankDown(int* idx, int n, double* value, double* tie)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++) {
            int a = idx[j], b = idx[j + 1];
            if (value[b] > value[a] || (value[b] == value[a] && tie[b] > tie[a])) {
                idx[j] = b;
                idx[j + 1] = a;
            }
        }
}

// Report part 3: BHUs ranked by fill rate = vials given / vials needed x 100.
void reportBhus(ostream& out, string* names, int* score, int demand[][VAC_SIZE], int given[][VAC_SIZE])
{
    int idx[BHUS], n = 0;
    double rate[BHU_SIZE], priority[BHU_SIZE];
    for (int b = 1; b <= BHUS; b++) {
        int needed = 0, got = 0;
        for (int v = 1; v <= VACCINES; v++) {
            needed += vialsNeeded(demand[b][v], v);
            got += given[b][v];
        }
        rate[b] = 0;
        priority[b] = score[b];
        if (needed > 0) {
            rate[b] = (double)got * PERCENT / needed;
            idx[n] = b;
            n++;
        }
    }
    rankDown(idx, n, rate, priority);
    out << "\nPART 3: BHUs RANKED BY FILL RATE\n";
    for (int k = 0; k < n; k++)
        out << "  " << k + 1 << ". " << left << setw(10) << names[idx[k]] << right << setw(7)
            << rate[idx[k]] << " %   (priority score " << score[idx[k]] << ")\n";
}

// Report part 5: all batches ranked by doses held, highest first.
void reportBatches(ostream& out, string* codes, int* vials, int count)
{
    int idx[MAX_BATCHES];
    double doses[MAX_BATCHES];
    for (int i = 0; i < count; i++) {
        idx[i] = i;
        doses[i] = vials[i] * DOSES_PER_VIAL[vaccineOf(codes[i])];
    }
    rankDown(idx, count, doses, doses);
    out << "\nPART 5: BATCHES RANKED BY DOSES HELD\n";
    for (int k = 0; k < count; k++)
        out << "  " << k + 1 << ". " << left << setw(19) << codes[idx[k]] << right << setw(7)
            << (int)doses[idx[k]] << " doses\n";
}

// Menu screen: writes report_YYMM.txt and shows the same on the screen.
void monthlyReport(string user, int month, string* codes, int* vials, int count, double temp[][READINGS],
                   string* names, int* score, int demand[][VAC_SIZE], int given[][VAC_SIZE],
                   int* reserve, int totalKm)
{
    string fileName = "report_" + to_string(month) + ".txt";
    ofstream out(fileName);
    out << fixed << setprecision(2) << "MONTHLY REPORT - MONTH " << month << endl;

    int usable[VAC_SIZE], quarantined[VAC_SIZE];
    vaccineTotals(codes, vials, count, month, temp, usable, quarantined);
    out << "\nPART 1: STOCK PER VACCINE - vials (doses)\n" << left << setw(21) << "Vaccine"
        << setw(15) << "Usable" << setw(15) << "Reserved" << "Quarantined\n";
    for (int v = 1; v <= VACCINES; v++)
        out << left << setw(21) << VACCINE_NAME[v] << setw(15) << vialsAndDoses(usable[v], v)
            << setw(15) << vialsAndDoses(reserve[v], v) << vialsAndDoses(quarantined[v], v) << endl;

    out << "\nPART 2: FRIDGE STATUS\n";
    for (int f = 1; f <= FRIDGES; f++)
        out << "  Fridge " << f << ": " << fridgeStatus(f, temp) << endl;

    reportBhus(out, names, score, demand, given);
    out << "\nPART 4: TOTAL KM DRIVEN: " << totalKm << " km\n";
    reportBatches(out, codes, vials, count);
    out.close();

    cout << endl;
    showFile(fileName);
    logAction(user, "REPORT", "saved in " + fileName);
    cout << "\nReport saved in " << fileName << endl;
}


// ============================ MAIN MENU ============================

// Returns true if this role (A, S or V) may use this menu option.
bool canUse(char role, int option)
{
    int len = MENU_ROLES[option].length();
    for (int i = 0; i < len; i++)
        if (MENU_ROLES[option][i] == role)
            return true;
    return false;
}

// Shows only the options the role may use and reads a choice.
// allocated / dispatched = what has been done in this session.
// Returns the option, or -1 if it is not valid or not allowed right now.
int menuChoice(char role, string user, int month, bool allocated, bool dispatched)
{
    cout << "\n========== MAIN MENU  [" << user << " - " << roleName(role) << " - month " << month << "] ==========\n";
    for (int i = 1; i < MENU_SIZE; i++)
        if (canUse(role, i))
            cout << right << setw(4) << i << ". " << MENU_TEXT[i] << endl;
    cout << right << setw(4) << 0 << ". " << MENU_TEXT[0] << endl;

    int choice = readInt("Choose an option: ", 0, MENU_SIZE - 1);
    if (choice > 0 && !canUse(role, choice)) {
        cout << "Your role cannot use that option.\n";
        return -1;
    }
    bool changesStock = (choice >= 3 && choice <= 5) || choice == 15;
    if (changesStock && allocated && !dispatched) {
        cout << "Stock is locked between allocation and dispatch. Dispatch first (option 14).\n";
        return -1;
    }
    if (choice >= 12 && choice <= 14 && !allocated) {
        cout << "Run the monthly allocation first (option 10).\n";
        return -1;
    }
    return choice;
}

// One login session: keeps all the data, loads the files, runs the menu
// until logout and frees the dynamic arrays.
void runSession(string user, char role, int month)
{
    string* codes = nullptr;
    int* vials = nullptr;
    int* days = nullptr;
    int count = 0;
    double temp[FRIDGES][READINGS];
    string names[BHU_SIZE];
    int score[BHU_SIZE], order[BHUS], demand[BHU_SIZE][VAC_SIZE];
    int given[BHU_SIZE][VAC_SIZE] = {}, batchGiven[BHU_SIZE][MAX_BATCHES] = {}, reserve[VAC_SIZE] = {};
    int dist[BHU_SIZE][BHU_SIZE], totalKm = 0, undoCount = 0;
    string undo[UNDO_SIZE][UNDO_FIELDS];
    bool allocated = false, dispatched = false;

    cout << "\nLoading data files...\n";
    loadStock(codes, vials, days, count);
    loadTemps(temp);
    loadBhus(names, score);
    servingOrder(score, order);
    loadRequests(demand);
    loadDistances(dist);

    int choice = -1;
    while (choice != 0 && cin) {
        choice = menuChoice(role, user, month, allocated, dispatched);
        if (choice == 1)       decoderScreen();
        else if (choice == 2)  showStock(codes, vials, days, count);
        else if (choice == 3)  changeStock("ADD", user, codes, vials, days, count, undo, undoCount);
        else if (choice == 4)  changeStock("EDIT", user, codes, vials, days, count, undo, undoCount);
        else if (choice == 5)  changeStock("DELETE", user, codes, vials, days, count, undo, undoCount);
        else if (choice == 6)  searchScreen(codes, vials, days, count, month, temp);
        else if (choice == 7)  fridgeReport(temp);
        else if (choice == 8)  healthReport(codes, vials, count, month, temp);
        else if (choice == 9)  bhuScreen(names, score, order, demand);
        else if (choice == 10) {
            if (runAllocation(user, month, codes, vials, days, count, temp, names, order, demand,
                              given, batchGiven, reserve))
                allocated = true;
        }
        else if (choice == 11) boxCalculator();
        else if (choice == 12) boxPlan(cout, names, order, given);
        else if (choice == 13) totalKm = planTrips(cout, names, order, given, dist);
        else if (choice == 14) {
            if (dispatch(user, month, codes, vials, days, count, names, order, given, batchGiven, dist, &totalKm))
                dispatched = true;
        }
        else if (choice == 15) undoLast(user, codes, vials, days, count, undo, undoCount);
        else if (choice == 16) showLog();
        else if (choice == 17) monthlyReport(user, month, codes, vials, count, temp, names, score,
                                             demand, given, reserve, totalKm);
        else if (choice == 18) addUser(user);
        else if (choice == 19) unlockUser(user);
        else if (choice == 20) listUsers();
    }
    delete[] codes;
    delete[] vials;
    delete[] days;
    cout << "Logged out.\n";
}
