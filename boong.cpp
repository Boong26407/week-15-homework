/* Khai code
Họ tên: Phạm Hoàng Phú
MSSV: 202514325
Date: 1/1/2026
*/

#include <bits/stdc++.h>
#define tie ios_base::sync_with_stdio(0); cin.tie(NULL); cout.tie(NULL);
#define file freopen(boong".inp", "r", stdin); freopen(boong".out", "w", stdout);
#define maxn 100005
#define boong ""
#define gb(i, j) ((i >> j) & 1)


using namespace std;


class Person {
protected:
    string id;
    string fullName;
    string dob;

public:
    Person(string id, string fullName, string dob){
        this->id = id;
        this->fullName = fullName;
        this->dob = dob;
    }

    string getId() const {
        return id;
    }

    string getFullName() const {
        return fullName;
    }

    string getDob() const {
        return dob;
    }

    void setFullName(const string& name) {
        this->fullName = name;
    }

    void setDob(const string& dob) {
        this->dob = dob;
    }

    virtual void displayInfor() const = 0;
    virtual long calculateReward() const = 0;

    virtual ~Person() {};
};

class Student : public Person {
private:
    float gpa;
    string className;

public:
    Student(string id, string fullName, string dob,
            float gpa, string className)
        : Person(id, fullName, dob) {
            this->gpa = gpa;
            this->className = className;
    }

    float getGpa()  const {
        return gpa;
    }

    string getClassName() const {
        return className;
    }

    void setGpa(float gpa){
        this->gpa = gpa;
    }

    void setClassName(const string& className){
        this->className = className;
    }


    void displayInfor() const override {
        cout << "Student ID: " << id
             << " | Name: " << fullName
             << " | DOB: " << dob
             << " | GPA: " << gpa
             << " | Class: " << className
             << " | Reward: " << calculateReward()
             << '\n';
    }

    long calculateReward() const override {
        if(gpa > 3.6) return 5000000;
        if(gpa > 3.2) return 3000000;
        return 0;
    }

};


class Lecturer : public Person {
private:
    string department;
    int papersCount;

public:
    Lecturer(string id, string fullName, string dob,
             string department, int papersCount)
        : Person(id, fullName, dob){
            this->department = department;
            this->papersCount = papersCount;
    }

    string getDepartment() const {
        return department;
    }

    int getPapersCount() const {
        return papersCount;
    }

    void setPapersCount(int papers) {
        this->papersCount = papers;
    }

    void setDepartment(const string& department) {
        this->department = department;
    }

    void displayInfor() const override {
        cout << "Lecturer id: " << id
             << " | Name: " << fullName
             << " | DOB: " << dob
             << " | Department: " << department
             << " | Papers: " << papersCount
             << " | Reward: " << calculateReward()
             << '\n';
    }

    long calculateReward() const override {
        return papersCount * 2000000;
    }
};

bool ifDuplicatedId(const vector <Person*>& people, const string& id) {
    for (Person* p : people) {
        if(p->getId() == id)
            return true;
    }
    return false;
}

void addPerson(vector<Person*>& people) {
    int choice;
    cout << "1. Add Student\n2.Add Lecturer\nChoose: ";
    cin >> choice;
    cin.ignore();

    string id, name, dob;
    cout << "ID: ";
    getline(cin, id);

    if(ifDuplicatedId(people, id)) {
        cout << "ID already exist\n";
        return;
    }

    cout << "Full name: ";
    getline(cin, name);

    cout << "DOB: ";
    getline(cin, dob);

    if(choice == 1) {
        float gpa;
        string className;
        cout << "GPA: "; cin >> gpa; cin.ignore();
        cout << "Class: "; getline(cin, className);

        people.push_back(new Student(id, name, dob, gpa, className));
    }
    else if(choice == 2) {
        string department;
        int papers;
        cout << "Department: "; getline(cin, department);
        cout << "Papers count: "; cin >> papers; cin.ignore();

        people.push_back(new Lecturer(id, name, dob, department, papers));
    }
    else {
        cout << "Wrong choice!\n";
        return;
    }

    cout << "Added!\n";
}

void deleteAccId(vector<Person*>& people, const string& id) {
    for(auto it = people.begin(); it != people.end(); ++it) {
        if((*it)->getId() == id) {
            delete *it;
            people.erase(it);
            cout << "Deleted!\n";
            return;
        }
    }
    cout << "ID not found!\n";
}

Person* findAccId(const vector<Person*>& people, const string& id) {
    for(Person* p : people) {
        if(p->getId() == id)
            return p;
    }
    return nullptr;
}

void searchAccName(const vector<Person*>& people, const string& name) {
    for(Person* p : people) {
        if(p->getFullName().find(name) != string::npos) {
            p->displayInfor();
        }
    }
}

void editPerson(vector<Person*>& people, const string& id) {
    Person* p = findAccId(people, id);
    if(!p) {
        cout << "Not found!\n";
        return;
    }

    cout << "Editing: " << p->getFullName() << '\n';

    string newName, newDob;

    cout << "New full name (enter to skip): ";
    getline(cin, newName);
    if(!newName.empty()) {
        p->setFullName(newName);
    }

    cout << "New DOB (enter to skip): ";
    getline(cin, newDob);
    if(!newDob.empty()) {
        p->setDob(newDob);
    }

    if(Student* s = dynamic_cast<Student*>(p)) {
        float gpa;
        string className;

        cout << "New GPA: (-1 to skip): ";
        cin >> gpa; cin.ignore();
        if(gpa >= 0)
            s->setGpa(gpa);

        cout << "New class name (enter to skip): ";
        getline(cin, className);
        if(!className.empty())
            s->setClassName(className);
    }
    else if(Lecturer* l = dynamic_cast<Lecturer*>(p)) {
        int papers;
        string department;

        cout << "New papers count: (-1 to skip): ";
        cin >> papers; cin.ignore();
        if(papers >= 0)
            l->setPapersCount(papers);

        cout << "New department (enter to skip): ";
        getline(cin, department);
        if(!department.empty())
            l->setDepartment(department);
    }


    cout << "Updated!\n";
}

void sortByName(vector<Person*>& people) {
    sort(people.begin(), people.end(),
        [](Person* a, Person* b) {
            return a->getFullName() < b->getFullName();
        });
}

void saveToFile(const vector<Person*>& people) {
    ofstream fout("people.txt");

    for(Person* p : people) {
        if(Student* s = dynamic_cast<Student*>(p)) {
            fout << "STUDENT\n";
            fout << s->getId() << '\n';
            fout << s->getFullName() << '\n';
            fout << s->getDob() << '\n';
            fout << s->getGpa() << '\n';
            fout << s->getClassName() << '\n';
        }
        else if(Lecturer* l = dynamic_cast<Lecturer*>(p)) {
            fout << "LECTURER\n";
            fout << l->getId() << '\n';
            fout << l->getFullName() << '\n';
            fout << l->getDob() << '\n';
            fout << l->getDepartment() << '\n';
            fout << l->getPapersCount() << '\n';
        }
    }

    fout.close();
}

void loadFromFile(vector<Person*>& people) {
    ifstream fin("people.txt");
    if(!fin.is_open()) return;

    string type;
    while (getline(fin, type)) {
        if(type == "STUDENT") {
            string id, name, dob, className;
            float gpa;

            getline(fin, id);
            getline(fin, name);
            getline(fin, dob);
            fin >> gpa; fin.ignore();
            getline(fin, className);

            people.push_back(new Student(id, name, dob, gpa, className));
        }
        else if(type == "LECTURER") {
            string id, name, dob, department;
            int papers;

            getline(fin, id);
            getline(fin, name);
            getline(fin, dob);
            getline(fin, department);
            fin >> papers; fin.ignore();

            people.push_back(new Lecturer(id, name, dob, department, papers));
        }
    }

    fin.close();
}

long totalReward(const vector<Person*>& people) {
    long total = 0;
    for(Person* p : people) {
        total += p->calculateReward();
    }

    return total;
}


int main()
{
    vector<Person*> people;
    loadFromFile(people);

    int choice;


    do {
        cout << "\n1. Add\n2. Edit\n3. Delete\n4. Search\n5. Sort\n6. Show\n7. Total Reward\n0. Exit\nChoose: ";
        cin >> choice;
        cin.ignore();

        if(choice == 1) addPerson(people);
        else if(choice == 2) {
            string id;
            cout << "ID: "; getline(cin, id);
            editPerson(people, id);
        }
        else if(choice == 3) {
            string id;
            cout << "ID: "; getline(cin, id);
            deleteAccId(people, id);
        }
        else if(choice == 4) {
            string name;
            cout << "Name: "; getline(cin, name);
            searchAccName(people, name);
        }
        else if(choice == 5) sortByName(people);
        else if(choice == 6) {
            for(Person* p : people) {
                p->displayInfor();
            }
        }
        else if(choice == 7) {
            cout << "Total Reward: " << totalReward(people) << " VND\n";
        }
    } while (choice != 0);

    saveToFile(people);

    for(Person* p : people) {
        delete p;
    }

    people.clear();

    return 0;
}
