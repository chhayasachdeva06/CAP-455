#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
using namespace std;

struct Rec {
    int kind;
    int id;
    int extra;
    char name[30];
    float wpm;
    float accuracy;
};

void typeTest(int level, float &wpm, float &acc, int &sec) {
    string text, typed;
    if (level == 1)
        text = "the quick brown fox jumps over the lazy dog";
    else if (level == 2)
        text = "Practice makes a person perfect, so type a little every day.";
    else
        text = "C++ uses classes, objects & pointers; always close your files after use!";
    int len = text.size(), words = 1, wrong = 0, i;
    for (i = 0; i < len; i++)
        if (text[i] == ' ')
            words++;
    cin.ignore(100, '\n');
    cout << "\nType this sentence exactly:\n\n" << text << "\n\n";
    cout << "Press Enter to start, then type and press Enter again.\n";
    getline(cin, typed);
    time_t start = time(0);
    getline(cin, typed);
    sec = time(0) - start;
    if (sec < 1)
        sec = 1;
    int n = typed.size();
    for (i = 0; i < len && i < n; i++)
        if (typed[i] != text[i])
            wrong++;
    wrong = wrong + (len > n ? len - n : n - len);
    if (wrong > len)
        wrong = len;
    wpm = words * 60.0 / sec;
    acc = (len - wrong) * 100.0 / len;
}

class Practice {
protected:
    int id;
    string name;
    float wpm;
    float accuracy;
public:
    static int total;
    Practice() { id = 0; name = "none"; wpm = 0; accuracy = 0; }
    Practice(int i, string nm, float w, float a) { id = i; name = nm; wpm = w; accuracy = a; }
    Practice(Practice &p) { id = p.id; name = p.name; wpm = p.wpm; accuracy = p.accuracy; }
    virtual ~Practice() { }
    string grade() {
        if (wpm >= 40 && accuracy >= 95)
            return "Good";
        if (wpm >= 25 && accuracy >= 85)
            return "Average";
        return "Slow";
    }
    virtual void display() { cout << id << "\t" << name << "\t" << wpm << "\t" << accuracy << "\t" << grade(); }
    virtual void extra() { }
    virtual void update() { extra(); }
    virtual int kind() { return 0; }
    virtual int getExtra() { return 0; }
    bool operator==(Practice &p) { return id == p.id; }
    bool operator<(Practice &p) { return wpm < p.wpm; }
    Practice& operator++() { wpm++; return *this; }
    operator int() { return id; }
    string getName() { return name; }
    float getWpm() { return wpm; }
    float getAcc() { return accuracy; }
    friend istream& operator>>(istream &in, Practice &p) {
        cout << "ID and Name: ";
        in >> p.id >> p.name;
        return in;
    }
    friend ostream& operator<<(ostream &out, Practice &p) {
        p.display();
        return out;
    }
};
int Practice::total = 0;

class TimedPractice : public Practice {
    int seconds;
public:
    TimedPractice() { seconds = 0; }
    TimedPractice(int i, string nm, float w, float a, int s) : Practice(i, nm, w, a) { seconds = s; }
    void display() { Practice::display(); cout << "\tTimed: " << seconds << " sec"; }
    void extra() { typeTest(2, wpm, accuracy, seconds); }
    void update() { cout << "Retake the timed test\n"; extra(); }
    int kind() { return 1; }
    int getExtra() { return seconds; }
};

class LevelPractice : public Practice {
    int level;
public:
    LevelPractice() { level = 1; }
    LevelPractice(int i, string nm, float w, float a, int l) : Practice(i, nm, w, a) { level = l; }
    void display() { Practice::display(); cout << "\tLevel: " << level; }
    void extra() {
        int s;
        cout << "Level (1 Easy, 2 Medium, 3 Hard): ";
        cin >> level;
        typeTest(level, wpm, accuracy, s);
    }
    void update() { cout << "Retake the level test\n"; extra(); }
    int kind() { return 2; }
    int getExtra() { return level; }
};

Practice *list[20];

Rec makeRec(Practice *p) {
    Rec r = {};
    r.kind = p->kind();
    r.id = *p;
    r.extra = p->getExtra();
    r.wpm = p->getWpm();
    r.accuracy = p->getAcc();
    int len = p->getName().copy(r.name, 29);
    r.name[len] = '\0';
    return r;
}

void appendFile(Practice *p) {
    Rec r = makeRec(p);
    fstream file("./data/ca3.dat", ios::out | ios::binary | ios::app);
    file.write((char *)&r, sizeof(r));
}

void overwrite(int pos, Practice *p) {
    Rec r = makeRec(p);
    fstream file("./data/ca3.dat", ios::in | ios::out | ios::binary);
    file.seekp(pos * sizeof(Rec), ios::beg);
    file.write((char *)&r, sizeof(r));
}

void rewriteAll() {
    fstream file("./data/ca3.dat", ios::out | ios::binary);
    for (int i = 0; i < Practice::total; i++) {
        Rec r = makeRec(list[i]);
        file.write((char *)&r, sizeof(r));
    }
}

void load() {
    Rec r;
    fstream file("./data/ca3.dat", ios::in | ios::binary);
    while (Practice::total < 20 && file.read((char *)&r, sizeof(r))) {
        if (r.kind == 1)
            list[Practice::total++] = new TimedPractice(r.id, r.name, r.wpm, r.accuracy, r.extra);
        else
            list[Practice::total++] = new LevelPractice(r.id, r.name, r.wpm, r.accuracy, r.extra);
    }
}

void searchFile(int pos) {
    Rec r;
    fstream file("./data/ca3.dat", ios::in | ios::binary);
    file.seekg(pos * sizeof(Rec), ios::beg);
    file.read((char *)&r, sizeof(r));
    cout << "Read from file: " << r.id << "\t" << r.name << "\t" << r.wpm << "\t" << r.accuracy << "\n";
}

int findPos() {
    int id;
    cout << "Enter ID: ";
    cin >> id;
    for (int i = 0; i < Practice::total; i++) {
        int x = *list[i];
        if (x == id)
            return i;
    }
    cout << "ID not found\n";
    return -1;
}

int sure(string msg) {
    char ans;
    cout << msg << " this record (y/n)? ";
    cin >> ans;
    if (ans == 'y' || ans == 'Y')
        return 1;
    cout << msg << " cancelled\n";
    return 0;
}

void add(Practice *p) {
    cin >> *p;
    for (int i = 0; i < Practice::total; i++) {
        if (*list[i] == *p) {
            cout << "Duplicate ID, not added\n";
            delete p;
            return;
        }
    }
    if (Practice::total >= 20) {
        cout << "List is full\n";
        delete p;
        return;
    }
    p->extra();
    list[Practice::total++] = p;
    appendFile(p);
    cout << "\nResult saved:\n" << *p << "\n";
}

int main() {
    int ch, pos, i;
    load();
    do {
        cout << "\n--- Typing Speed Practice and Analyser ---\n";
        cout << "Records: " << Practice::total << "\n";
        cout << "1 Add Timed "<<"\n2 Add Level"<<"\n3 Show all"<<"\n4 Search"<<"\n5 Update\n";
        cout << "6 Delete"<<"\n7 Boost wpm (++)"<<"\n8 Best wpm"<<"\n9 Exit\n";
        cout << "Enter choice: ";
        cin >> ch;
        if (ch == 1)
            add(new TimedPractice);
        else if (ch == 2)
            add(new LevelPractice);
        else if (ch == 3) {
            cout << "ID\tName\tWPM\tAcc%\tGrade\n";
            for (i = 0; i < Practice::total; i++)
                cout << *list[i] << "\n";
        } else if (ch == 4) {
            pos = findPos();
            if (pos != -1)
                searchFile(pos);
        } else if (ch == 5) {
            pos = findPos();
            if (pos != -1 && sure("Update")) {
                Practice old = *list[pos];
                list[pos]->update();
                overwrite(pos, list[pos]);
                cout << "Old wpm " << old.getWpm() << ", new wpm " << list[pos]->getWpm() << "\n";
            }
        } else if (ch == 6) {
            pos = findPos();
            if (pos != -1 && sure("Delete")) {
                delete list[pos];
                for (i = pos; i < Practice::total - 1; i++)
                    list[i] = list[i + 1];
                Practice::total--;
                rewriteAll();
                cout << "Record deleted\n";
            }
        } else if (ch == 7) {
            pos = findPos();
            if (pos != -1) {
                cout << ++(*list[pos]) << "\n";
                overwrite(pos, list[pos]);
            }
        } else if (ch == 8 && Practice::total > 0) {
            Practice *best = list[0];
            for (i = 1; i < Practice::total; i++)
                if (*best < *list[i])
                    best = list[i];
            cout << *best << "\n";
        }
    } while (ch != 9);

    for (i = 0; i < Practice::total; i++)
        delete list[i];
    return 0;
}
