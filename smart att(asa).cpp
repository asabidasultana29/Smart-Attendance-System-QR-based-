#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
#include <cctype>
#include <cstdlib>
#include <conio.h>
using namespace std;
const string AF = "accounts.txt";
const string RF = "routine.txt";
const string RULE_FILE = "attendance_rules.txt";
const string SESSION_FILE = "session.txt";
const string ATTENDANCE_FILE = "attendance.txt";
const int HIGH_RISK_IDX = 11;
const int MED_RISK_IDX = 12;
const int COL_SESSION = 0;
const int COL_STUDENT = 1;
const int COL_STATUS = 2;
struct Account
{
    string id, name, password, role;
};
struct Routine
{
    string day, time, subject, room;
};
struct Session
{
    string sessionID;
    long long startTime;
    bool active;
};
string inputLine(string message)
{
    string value;
    cout << message;
    getline(cin, value);
    return value;
}
int readChoice(string message)
{
    int choice;
    cout << message;
    while (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input! Try again: ";
    }
    cin.ignore(10000, '\n');
    return choice;
}
vector<string> split(string line, char delimiter = '|')
{
    vector<string> data;
    string part;
    stringstream ss(line);
    while (getline(ss, part, delimiter))
    {
        data.push_back(part);
    }
    return data;
}
bool validField(string value)
{
    return value.find('|') == string::npos;
}
vector<Account> loadAccounts()
{
    vector<Account> users;
    ifstream file(AF);
    string line;
    while (getline(file, line))
    {
        vector<string> d = split(line);
        if (d.size() == 4)
        {
            users.push_back({d[0], d[1], d[2], d[3]});
        }
    }
    return users;
}
bool createAccount(string role)
{
    string id = inputLine("Enter ID: ");
    string name = inputLine("Enter Name: ");
    string password = inputLine("Enter Password: ");

    if (id.empty() || name.empty() || password.empty() ||
            !validField(id) || !validField(name) || !validField(password))
    {
        cout << "Invalid or empty information!\n";
        return false;
    }
    for (Account u : loadAccounts())
    {
        if (u.id == id)
        {
            cout << "This ID already exists!\n";
            return false;
        }
    }
    ofstream file(AF, ios::app);
    file << id << "|" << name << "|" << password << "|" << role << "\n";
    cout << "Account created successfully!\n";
    return true;
}
bool signIn(Account &loggedIn, string role)
{
    string id = inputLine("Enter ID: ");
    string password = inputLine("Enter Password: ");
    for (Account u : loadAccounts())
    {
        if (u.id == id && u.password == password && u.role == role)
        {
            loggedIn = u;
            cout << "\nWelcome, " << u.name << "!\n";
            return true;
        }
    }
    cout << "Invalid ID or Password!\n";
    return false;
}
vector<Routine> loadRoutines()
{
    vector<Routine> routines;
    ifstream file(RF);
    string line;
    while (getline(file, line))
    {
        vector<string> d = split(line);
        if (d.size() == 4)
        {
            routines.push_back({d[0], d[1], d[2], d[3]});
        }
    }
    return routines;
}
void saveRoutines(vector<Routine> routines)
{
    ofstream file(RF);
    for (Routine r : routines)
    {
        file << r.day << "|" << r.time << "|" << r.subject << "|" << r.room << "\n";
    }
}
Routine getRoutineInput()
{
    Routine r;
    r.day = inputLine("Enter Day: ");
    r.time = inputLine("Enter Time: ");
    r.subject = inputLine("Enter Subject: ");
    r.room = inputLine("Enter Room: ");
    return r;
}
void viewRoutine()
{
    vector<Routine> routines = loadRoutines();
    cout << "\n========== CLASS ROUTINE ==========\n";
    if (routines.empty())
    {
        cout << "No routine available.\n";
        return;
    }
    for (int i = 0; i < (int)routines.size(); i++)
    {
        cout << i + 1 << ". " << routines[i].day << " | " << routines[i].time
             << " | " << routines[i].subject << " | " << routines[i].room << "\n";
    }
}
void addRoutine()
{
    Routine r = getRoutineInput();
    if (!validField(r.day) || !validField(r.time) || !validField(r.subject) || !validField(r.room))
    {
        cout << "Invalid character in information!\n";
        return;
    }
    ofstream file(RF, ios::app);
    file << r.day << "|" << r.time << "|" << r.subject << "|" << r.room << "\n";
    cout << "Routine added successfully!\n";
}
void searchRoutine()
{
    string key = inputLine("Enter Day or Subject: ");
    bool found = false;
    for (Routine r : loadRoutines())
    {
        if (r.day == key || r.subject == key)
        {
            cout << r.day << " | " << r.time << " | " << r.subject << " | " << r.room << "\n";
            found = true;
        }
    }
    if (!found) cout << "Routine not found!\n";
}
void editRoutine()
{
    vector<Routine> routines = loadRoutines();
    viewRoutine();
    if (routines.empty()) return;
    int n = readChoice("Enter routine number to edit: ");
    if (n < 1 || n > (int)routines.size())
    {
        cout << "Invalid number!\n";
        return;
    }
    routines[n - 1] = getRoutineInput();
    saveRoutines(routines);
    cout << "Routine updated successfully!\n";
}
void deleteRoutine()
{
    vector<Routine> routines = loadRoutines();
    viewRoutine();
    if (routines.empty()) return;
    int n = readChoice("Enter routine number to delete: ");
    if (n < 1 || n > (int)routines.size())
    {
        cout << "Invalid number!\n";
        return;
    }
    routines.erase(routines.begin() + n - 1);
    saveRoutines(routines);
    cout << "Routine deleted successfully!\n";
}

bool hasAttendance(string sessionID, string studentID)
{
    ifstream file(ATTENDANCE_FILE);
    string line;
    while (getline(file, line))
    {
        vector<string> d = split(line, '|');
        if (d.size() == 3 && d[COL_SESSION] == sessionID && d[COL_STUDENT] == studentID)
        {
            return true;
        }
    }
    return false;
}
void recordAttendance(string sessionID, string studentID, char status)
{
    ofstream file(ATTENDANCE_FILE, ios::app);
    if (!file)
    {
        cout << "Error opening attendance file!\n";
        return;
    }
    file << sessionID << "|" << studentID << "|" << status << "\n";
}

vector<int> loadRules()
{
    vector<int> r(13);
    for (int i = 1; i <= 10; i++) r[i] = 45 + i * 5;
    r[HIGH_RISK_IDX] = 70;
    r[MED_RISK_IDX] = 85;

    ifstream file(RULE_FILE);
    int m, p;
    while (file >> m >> p)
    {
        if (m >= 1 && m <= 12 && p >= 0 && p <= 100) r[m] = p;
    }
    return r;
}
void saveRulesFile(vector<int> r)
{
    ofstream file(RULE_FILE);
    for (int i = 1; i <= 12; i++)
    {
        file << i << " " << r[i] << "\n";
    }
}
void setAttendanceRules()
{
    vector<int> r = loadRules();
    for (int i = 10; i >= 1; i--)
    {
        int val = readChoice("Marks " + to_string(i) + " Percentage: ");
        if (val < 0 || val > 100)
        {
            cout << "Invalid percentage!\n";
            return;
        }
        r[i] = val;
    }
    saveRulesFile(r);
    cout << "Rules saved!\n";
}
void setRiskThresholds()
{
    vector<int> r = loadRules();
    cout << "Current High < " << r[HIGH_RISK_IDX] << "%, Medium < " << r[MED_RISK_IDX] << "%\n";
    int h = readChoice("New High Risk %: ");
    int m = readChoice("New Medium Risk %: ");
    if (h < 0 || h > 100 || m < h || m > 100)
    {
        cout << "Invalid range!\n";
        return;
    }
    r[HIGH_RISK_IDX] = h;
    r[MED_RISK_IDX] = m;
    saveRulesFile(r);
    cout << "Risk cutoffs updated!\n";
}
Session loadSession()
{
    Session s = {"", 0, false};
    ifstream file(SESSION_FILE);
    string line;
    if (getline(file, line))
    {
        vector<string> d = split(line, '|');
        if (d.size() == 3)
        {
            s.sessionID = d[COL_SESSION];
            s.startTime = stoll(d[COL_STUDENT]);
            s.active = (d[COL_STATUS] == "1");
        }
    }
    return s;
}
void saveSession(Session s)
{
    ofstream file(SESSION_FILE);
    file << s.sessionID << "|" << s.startTime << "|" << (s.active ? 1 : 0);
}
string generateToken(string id, long long slot)
{
    string text = id + to_string(slot) + "SmartAttendance2026";
    unsigned long long h = 1469598103934665603ULL;
    for (unsigned char c : text)
    {
        h ^= c;
        h *= 1099511628211ULL;
    }
    ostringstream out;
    out << setw(6) << setfill('0') << h % 1000000ULL;
    return out.str();
}
string currentToken(Session s)
{
    return generateToken(s.sessionID, time(nullptr) / 60);
}

void writeQRBitmap(const string &tok)
{
    const int N = 21, scale = 16, border = 4;
    int mod[N][N] = {0};
    bool func[N][N] = {false};

    auto setF = [&](int r, int c, int v) {
        if (r >= 0 && r < N && c >= 0 && c < N) { mod[r][c] = v; func[r][c] = true; }
    };
    auto finder = [&](int r0, int c0) {
        for (int dr = -1; dr <= 7; dr++)
            for (int dc = -1; dc <= 7; dc++) {
                int v = (dr>=0 && dr<=6 && dc>=0 && dc<=6 &&
                        (dr==0||dr==6||dc==0||dc==6||(dr>=2&&dr<=4&&dc>=2&&dc<=4))) ? 1 : 0;
                setF(r0 + dr, c0 + dc, v);
            }
    };
    finder(0, 0); finder(0, N - 7); finder(N - 7, 0);
    for (int i = 8; i < N - 8; i++) { setF(6, i, i % 2 == 0); setF(i, 6, i % 2 == 0); }

    int fmt = 0x77C4;
    for (int i = 0; i <= 5; i++) setF(8, i, (fmt >> (14 - i)) & 1);
    setF(8, 7, (fmt >> 8) & 1); setF(8, 8, (fmt >> 7) & 1); setF(7, 8, (fmt >> 6) & 1);
    for (int i = 9; i <= 14; i++) setF(14 - i, 8, (fmt >> (14 - i)) & 1);
    for (int i = 0; i < 7; i++) setF(N - 1 - i, 8, (fmt >> (14 - i)) & 1);
    setF(N - 8, 8, 1);
    for (int i = 7; i < 15; i++) setF(8, N - 15 + i, (fmt >> (14 - i)) & 1);

    int bits[208] = {0}, bLen = 0;
    auto pushB = [&](int val, int len) {
        for (int i = len - 1; i >= 0; i--) bits[bLen++] = (val >> i) & 1;
    };
    pushB(4, 4);
    pushB((int)tok.size(), 8);
    for (unsigned char ch : tok) pushB(ch, 8);
    pushB(0, 4);
    while (bLen % 8 != 0) bits[bLen++] = 0;

    unsigned char cw[26] = {0};
    int cwLen = bLen / 8;
    for (int i = 0; i < cwLen; i++)
        for (int j = 0; j < 8; j++) cw[i] = (cw[i] << 1) | bits[i * 8 + j];
    unsigned char pad[2] = {0xEC, 0x11};
    for (int pi = 0; cwLen < 19; pi++) cw[cwLen++] = pad[pi % 2];

    unsigned char gen[8] = {1, 127, 122, 154, 164, 11, 68, 117};
    unsigned char rem[7] = {0};
    for (int i = 0; i < 19; i++) {
        unsigned char factor = cw[i] ^ rem[0];
        for (int j = 0; j < 6; j++) rem[j] = rem[j + 1];
        rem[6] = 0;
        for (int j = 0; j < 7; j++) {
            unsigned char x = gen[j + 1], y = factor, r = 0;
            for (int k = 0; k < 8; k++) {
                if (y & 1) r ^= x;
                bool hi = x & 0x80; x <<= 1; if (hi) x ^= 0x1D; y >>= 1;
            }
            rem[j] ^= r;
        }
    }
    for (int i = 0; i < 7; i++) cw[19 + i] = rem[i];

    int bitIdx = 0;
    bool up = true;
    for (int right = N - 1; right >= 1; right -= 2) {
        if (right == 6) right = 5;
        for (int step = 0; step < N; step++) {
            int r = up ? (N - 1 - step) : step;
            for (int dx = 0; dx < 2; dx++) {
                int c = right - dx;
                if (!func[r][c]) {
                    int bit = (bitIdx < 208) ? ((cw[bitIdx / 8] >> (7 - (bitIdx % 8))) & 1) : 0;
                    bitIdx++;
                    if ((r + c) % 2 == 0) bit ^= 1;
                    mod[r][c] = bit;
                }
            }
        }
        up = !up;
    }

    int imgSize = (N + border * 2) * scale;
    int rowBytes = (imgSize * 3 + 3) & ~3;
    int fileSize = 54 + rowBytes * imgSize;
    ofstream bmp("attendance_qr.bmp", ios::binary);
    unsigned char hdr[54] = {'B','M'};
    *(int*)&hdr[2] = fileSize; hdr[10] = 54; hdr[14] = 40;
    *(int*)&hdr[18] = imgSize; *(int*)&hdr[22] = imgSize;
    hdr[26] = 1; hdr[28] = 24;
    bmp.write((char*)hdr, 54);

    vector<unsigned char> row(rowBytes, 255);
    for (int y = imgSize - 1; y >= 0; y--) {
        fill(row.begin(), row.end(), 255);
        int qy = y / scale - border;
        for (int x = 0; x < imgSize; x++) {
            int qx = x / scale - border;
            if (qx >= 0 && qx < N && qy >= 0 && qy < N && mod[qy][qx])
                row[x * 3] = row[x * 3 + 1] = row[x * 3 + 2] = 0;
        }
        bmp.write((char*)row.data(), rowBytes);
    }
    bmp.close();
}

void showCurrentQR()
{
    Session s = loadSession();
    if (!s.active)
    {
        cout << "No active session!\n";
        return;
    }

    ofstream html("qr_live.html");
    html << "<html><head><meta http-equiv='refresh' content='2'>"
         << "<title>Live Attendance QR</title></head>"
         << "<body style='display:flex;flex-direction:column;align-items:center;justify-content:center;height:100vh;font-family:sans-serif;'>"
         << "<h2>Session: " << s.sessionID << "</h2>"
         << "<img src='attendance_qr.bmp' id='qr' style='width:340px;height:340px;border:2px solid #000;'>"
         << "<p>Scan with QR scanner to get the 60-second attendance token</p>"
         << "<script>document.getElementById('qr').src='attendance_qr.bmp?t='+Date.now();</script>"
         << "</body></html>";
    html.close();

    long long last = -1;
    bool opened = false;
    cout << "Session: " << s.sessionID << " | Live QR active (token hidden inside QR). Press Q or ESC to stop.\n";

    while (true)
    {
        long long slot = time(nullptr) / 60;
        if (slot != last)
        {
            last = slot;
            string tok = generateToken(s.sessionID, slot);
            writeQRBitmap(tok);
            cout << "[QR Updated] Valid for current 60-second window.\n";
            if (!opened)
            {
                system("start qr_live.html");
                opened = true;
            }
        }
        if (_kbhit())
        {
            int ch = _getch();
            if (ch == 27 || ch == 'q' || ch == 'Q') break;
        }
    }
}

void startAttendanceSession()
{
    Session s = loadSession();
    if (s.active)
    {
        cout << "Already active (" << s.sessionID << ")!\n";
        return;
    }
    string raw = inputLine("Enter Course Code (e.g., CSE101): ");
    string code = "";
    for (char ch : raw)
    {
        if (isalnum((unsigned char)ch)) code += (char)toupper((unsigned char)ch);
    }
    if (code.empty()) code = "GENERAL";
    s.startTime = time(nullptr);
    s.sessionID = code + "_" + to_string(s.startTime);
    s.active = true;
    saveSession(s);
    cout << "Session Started: " << s.sessionID << "\n";
}
void closeAttendanceSession()
{
    Session s = loadSession();
    if (!s.active)
    {
        cout << "No active session!\n";
        return;
    }
    int absent = 0;
    for (Account a : loadAccounts())
    {
        if (a.role == "Student" && !hasAttendance(s.sessionID, a.id))
        {
            recordAttendance(s.sessionID, a.id, 'A');
            absent++;
        }
    }
    s.active = false;
    saveSession(s);
    cout << absent << " student(s) marked absent.\n";
}

string scanQRCode()
{
    return inputLine("Enter 6-digit Attendance Token (Camera skipped): ");
}

void scanAttendance(Account student)
{
    Session s = loadSession();
    if (!s.active)
    {
        cout << "No active attendance session.\n";
        return;
    }
    if (hasAttendance(s.sessionID, student.id))
    {
        cout << "Attendance already marked for " << s.sessionID << ".\n";
        return;
    }
    string token = scanQRCode();
    if (token.empty()) return;
    if (token == currentToken(s))
    {
        recordAttendance(s.sessionID, student.id, 'P');
        cout << "SUCCESS: Marked PRESENT for " << s.sessionID << "!\n";
    }
    else
    {
        cout << "INVALID / EXPIRED QR! Scan the latest code.\n";
    }
}
void viewAttendanceReport(Account student)
{
    ifstream f(ATTENDANCE_FILE);
    if (!f)
    {
        cout << "No attendance records found.\n";
        return;
    }
    vector<string> courses;
    vector<int> presentCount;
    vector<int> absentCount;
    int tP = 0;
    int tA = 0;
    string line;
    while (getline(f, line))
    {
        vector<string> d = split(line, '|');
        if (d.size() == 3 && d[COL_STUDENT] == student.id)
        {
            vector<string> sesParts = split(d[COL_SESSION], '_');
            string course = (sesParts.size() >= 2) ? sesParts[COL_SESSION] : "GENERAL";
            int idx = -1;
            for (int i = 0; i < (int)courses.size(); i++)
            {
                if (courses[i] == course)
                {
                    idx = i;
                    break;
                }
            }
            if (idx == -1)
            {
                courses.push_back(course);
                presentCount.push_back(0);
                absentCount.push_back(0);
                idx = (int)courses.size() - 1;
            }
            if (d[COL_STATUS] == "P")
            {
                presentCount[idx]++;
                tP++;
            }
            else if (d[COL_STATUS] == "A")
            {
                absentCount[idx]++;
                tA++;
            }
        }
    }
    vector<int> r = loadRules();
    int hi = r[HIGH_RISK_IDX];
    int med = r[MED_RISK_IDX];
    cout << fixed << setprecision(2);
    cout << "\n=== ATTENDANCE REPORT: " << student.name << " (" << student.id << ") ===\n";
    cout << "Risk Rules: HIGH < " << hi << "% | MEDIUM < " << med << "%\n";
    if (courses.empty())
    {
        cout << "No records for this student.\n";
        return;
    }
    for (int i = 0; i < (int)courses.size(); i++)
    {
        int p = presentCount[i];
        int a = absentCount[i];
        int T = p + a;
        int marks = 0;
        double pct = ( T > 0) ? (100.0 * p / T ) : 0.0;
        for (int m = 10; m >= 1; m--)
        {
            if (pct >= r[m])
            {
                marks = m;
                break;
            }
        }
        string risk = "LOW";
        if ( T == 0) risk = "N/A";
        else if (pct < hi) risk = "HIGH";
        else if (pct < med) risk = "MEDIUM";
        cout << "Course: " << courses[i]
             << " | P: " << p << " | A: " << a
             << " | " << pct << "% | Marks: " << marks << "/10"
             << " | Risk: " << risk << "\n";
    }
    int allT = tP + tA;
    double allPct = (allT > 0) ? (100.0 * tP / allT) : 0.0;
    string allRisk = "LOW";
    if (allT == 0) allRisk = "N/A";
    else if (allPct < hi) allRisk = "HIGH";
    else if (allPct < med) allRisk = "MEDIUM";
    cout << "----------------------------------------\n";
    cout << "OVERALL: P: " << tP << " | A: " << tA
         << " | " << allPct << "% | Risk: " << allRisk << "\n";
    cout << "========================================\n";
}
void teacherDashboard()
{
    while (true)
    {
        cout << "\n========== TEACHER DASHBOARD ==========\n"
             << "1. Add Student Account     7. Set Marks Rules\n"
             << "2. Add Routine             8. Set Risk % Cutoffs\n"
             << "3. View Routine            9. Start Course Session\n"
             << "4. Search Routine         10. Show Live QR\n"
             << "5. Edit Routine           11. Close Session\n"
             << "6. Delete Routine         12. Student Report\n"
             << "0. Sign Out\n";
        int choice = readChoice("Choose option: ");
        switch (choice)
        {
        case 1:
            createAccount("Student");
            break;
        case 2:
            addRoutine();
            break;
        case 3:
            viewRoutine();
            break;
        case 4:
            searchRoutine();
            break;
        case 5:
            editRoutine();
            break;
        case 6:
            deleteRoutine();
            break;
        case 7:
            setAttendanceRules();
            break;
        case 8:
            setRiskThresholds();
            break;
        case 9:
            startAttendanceSession();
            break;
        case 10:
            showCurrentQR();
            break;
        case 11:
            closeAttendanceSession();
            break;
        case 12:
        {
            string id = inputLine("Enter Student ID: ");
            bool found = false;
            for (Account a : loadAccounts())
            {
                if (a.id == id && a.role == "Student")
                {
                    viewAttendanceReport(a);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Student ID not found!\n";
            break;
        }
        case 0:
            return;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
void studentDashboard(Account student)
{
    while (true)
    {
        cout << "\n========== STUDENT DASHBOARD ==========\n"
             << "1. View Class Routine\n"
             << "2. Scan Attendance QR\n"
             << "3. View Course Attendance Report\n"
             << "0. Sign Out\n";
        int choice = readChoice("Choose option: ");
        switch (choice)
        {
        case 1:
            viewRoutine();
            break;
        case 2:
            scanAttendance(student);
            break;
        case 3:
            viewAttendanceReport(student);
            break;
        case 0:
            return;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
int main()
{
     while (true)
    {
        cout << "\n====================================\n"
             << "   SMART ATTENDANCE MANAGEMENT SYSTEM\n"
             << "====================================\n"
             << "1. Teacher Login\n"
             << "2. Student Login\n"
             << "3. Teacher Registration\n"
             << "4. Student Registration\n"
             << "0. Exit\n";
        int choice = readChoice("Choose option: ");
        Account user;
        switch (choice)
        {
        case 1:
            if (signIn(user, "Teacher")) teacherDashboard();
            break;
        case 2:
            if (signIn(user, "Student")) studentDashboard(user);
            break;
        case 3:
            createAccount("Teacher");
            break;
        case 4:
            createAccount("Student");
            break;
        case 0:
            cout << "Thank you for using the system!\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
