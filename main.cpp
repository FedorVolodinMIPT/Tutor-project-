#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;

class Student {
private:
    int id;
    string name;
    string phone;
    string subject;

public:
    Student(int id, string name, string phone, string subject) {
        this->id = id;
        this->name = name;
        this->phone = phone;
        this->subject = subject;
    }

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    string getPhone() const {
        return phone;
    }

    string getSubject() const {
        return subject;
    }

    void print() const {
        cout << "id: " << id << endl;
        cout << "name: " << name << endl;
        cout << "phone: " << phone << endl;
        cout << "subject: " << subject << endl;
    }
};

class Lesson {
private:
    int id;
    int studentId;
    string date;
    int duration;
    int price;
    string topic;

public:
    Lesson(int id, int studentId, string date, int duration, int price, string topic) {
        this->id = id;
        this->studentId = studentId;
        this->date = date;
        this->duration = duration;
        this->price = price;
        this->topic = topic;
    }

    int getId() const {
        return id;
    }

    int getStudentId() const {
        return studentId;
    }

    string getDate() const {
        return date;
    }

    int getDuration() const {
        return duration;
    }

    int getPrice() const {
        return price;
    }

    string getTopic() const {
        return topic;
    }

    void print() const {
        cout << "lesson id: " << id << endl;
        cout << "student id: " << studentId << endl;
        cout << "date: " << date << endl;
        cout << "duration: " << duration << " min" << endl;
        cout << "price: " << price << endl;
        cout << "topic: " << topic << endl;
    }
};

class Payment {
private:
    int id;
    int studentId;
    string date;
    int amount;
    string comment;

public:
    Payment(int id, int studentId, string date, int amount, string comment) {
        this->id = id;
        this->studentId = studentId;
        this->date = date;
        this->amount = amount;
        this->comment = comment;
    }

    int getId() const {
        return id;
    }

    int getStudentId() const {
        return studentId;
    }

    string getDate() const {
        return date;
    }

    int getAmount() const {
        return amount;
    }

    string getComment() const {
        return comment;
    }

    void print() const {
        cout << "payment id: " << id << endl;
        cout << "student id: " << studentId << endl;
        cout << "date: " << date << endl;
        cout << "amount: " << amount << endl;
        cout << "comment: " << comment << endl;
    }
};

class TutorSystem {
private:
    vector<Student> students;
    vector<Lesson> lessons;
    vector<Payment> payments;

    int studentIdCounter;
    int lessonIdCounter;
    int paymentIdCounter;

    const int pricePerHour = 1500;

public:
    TutorSystem() {
        studentIdCounter = 1;
        lessonIdCounter = 1;
        paymentIdCounter = 1;

        loadStudents();
        loadLessons();
        loadPayments();
    }

    vector<string> split(string line) const {
        vector<string> parts;
        string part;
        stringstream ss(line);

        while (getline(ss, part, '|')) {
            parts.push_back(part);
        }

        return parts;
    }

    void loadStudents() {
        ifstream file("students.txt");
        string line;
        int maxId = 0;

        while (getline(file, line)) {
            vector<string> p = split(line);

            if (p.size() == 4) {
                int id = stoi(p[0]);
                students.push_back(Student(id, p[1], p[2], p[3]));

                if (id > maxId) {
                    maxId = id;
                }
            }
        }

        studentIdCounter = maxId + 1;
    }

    void loadLessons() {
        ifstream file("lessons.txt");
        string line;
        int maxId = 0;

        while (getline(file, line)) {
            vector<string> p = split(line);

            if (p.size() == 6) {
                int id = stoi(p[0]);
                int studentId = stoi(p[1]);
                string date = p[2];
                int duration = stoi(p[3]);
                int price = stoi(p[4]);
                string topic = p[5];

                lessons.push_back(Lesson(id, studentId, date, duration, price, topic));

                if (id > maxId) {
                    maxId = id;
                }
            }
        }

        lessonIdCounter = maxId + 1;
    }

    void loadPayments() {
        ifstream file("payments.txt");
        string line;
        int maxId = 0;

        while (getline(file, line)) {
            vector<string> p = split(line);

            if (p.size() == 5) {
                int id = stoi(p[0]);
                int studentId = stoi(p[1]);
                string date = p[2];
                int amount = stoi(p[3]);
                string comment = p[4];

                payments.push_back(Payment(id, studentId, date, amount, comment));

                if (id > maxId) {
                    maxId = id;
                }
            }
        }

        paymentIdCounter = maxId + 1;
    }

    void saveStudents() const {
        ofstream file("students.txt");

        for (const Student& student : students) {
            file << student.getId() << "|"
                 << student.getName() << "|"
                 << student.getPhone() << "|"
                 << student.getSubject() << endl;
        }
    }

    void saveLessons() const {
        ofstream file("lessons.txt");

        for (const Lesson& lesson : lessons) {
            file << lesson.getId() << "|"
                 << lesson.getStudentId() << "|"
                 << lesson.getDate() << "|"
                 << lesson.getDuration() << "|"
                 << lesson.getPrice() << "|"
                 << lesson.getTopic() << endl;
        }
    }

    void savePayments() const {
        ofstream file("payments.txt");

        for (const Payment& payment : payments) {
            file << payment.getId() << "|"
                 << payment.getStudentId() << "|"
                 << payment.getDate() << "|"
                 << payment.getAmount() << "|"
                 << payment.getComment() << endl;
        }
    }

    void saveAll() const {
        saveStudents();
        saveLessons();
        savePayments();
    }

    const Student* findStudentById(int id) const {
        for (const Student& student : students) {
            if (student.getId() == id) {
                return &student;
            }
        }

        return nullptr;
    }

    int countLessonsByStudent(int studentId) const {
        int count = 0;

        for (const Lesson& lesson : lessons) {
            if (lesson.getStudentId() == studentId) {
                count++;
            }
        }

        return count;
    }

    int countPaymentsByStudent(int studentId) const {
        int count = 0;

        for (const Payment& payment : payments) {
            if (payment.getStudentId() == studentId) {
                count++;
            }
        }

        return count;
    }

    int getLessonSumByStudent(int studentId) const {
        int sum = 0;

        for (const Lesson& lesson : lessons) {
            if (lesson.getStudentId() == studentId) {
                sum += lesson.getPrice();
            }
        }

        return sum;
    }

    int getPaymentSumByStudent(int studentId) const {
        int sum = 0;

        for (const Payment& payment : payments) {
            if (payment.getStudentId() == studentId) {
                sum += payment.getAmount();
            }
        }

        return sum;
    }

    int getTimeByStudent(int studentId) const {
        int sum = 0;

        for (const Lesson& lesson : lessons) {
            if (lesson.getStudentId() == studentId) {
                sum += lesson.getDuration();
            }
        }

        return sum;
    }

    int calculateLessonPrice(int duration) const {
        return duration * pricePerHour / 60;
    }

    void addStudent() {
        string name;
        string phone;
        string subject;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "name: ";
        getline(cin, name);

        cout << "phone: ";
        getline(cin, phone);

        cout << "subject: ";
        getline(cin, subject);

        students.push_back(Student(studentIdCounter, name, phone, subject));

        cout << "student added, id = " << studentIdCounter << endl;

        studentIdCounter++;
        saveStudents();
    }

    void printStudents() const {
        if (students.empty()) {
            cout << "no students" << endl;
            return;
        }

        cout << endl;

        for (const Student& student : students) {
            student.print();
            cout << endl;
        }
    }

    void searchStudentById() const {
        int id;

        cout << "student id: ";
        cin >> id;

        const Student* student = findStudentById(id);

        if (student == nullptr) {
            cout << "student not found" << endl;
        } else {
            student->print();
        }
    }

    void searchStudentByName() const {
        if (students.empty()) {
            cout << "no students" << endl;
            return;
        }

        string name;
        bool found = false;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "name: ";
        getline(cin, name);

        cout << endl;

        for (const Student& student : students) {
            if (student.getName().find(name) != string::npos) {
                student.print();
                cout << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "student not found" << endl;
        }
    }

    void addLesson() {
        if (students.empty()) {
            cout << "add student first" << endl;
            return;
        }

        int studentId;
        string date;
        int duration;
        int price;
        string topic;

        cout << "student id: ";
        cin >> studentId;

        if (findStudentById(studentId) == nullptr) {
            cout << "wrong student id" << endl;
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "date: ";
        getline(cin, date);

        cout << "duration: ";
        cin >> duration;

        price = calculateLessonPrice(duration);

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "topic: ";
        getline(cin, topic);

        lessons.push_back(Lesson(lessonIdCounter, studentId, date, duration, price, topic));

        cout << "lesson added, id = " << lessonIdCounter << endl;
        cout << "price = " << price << endl;

        lessonIdCounter++;
        saveLessons();
    }

    void printLessons() const {
        if (lessons.empty()) {
            cout << "no lessons" << endl;
            return;
        }

        cout << endl;

        for (const Lesson& lesson : lessons) {
            lesson.print();

            const Student* student = findStudentById(lesson.getStudentId());
            if (student != nullptr) {
                cout << "student: " << student->getName() << endl;
            }

            cout << endl;
        }
    }

    void printLessonsByStudent() const {
        int studentId;
        bool found = false;

        cout << "student id: ";
        cin >> studentId;

        const Student* student = findStudentById(studentId);

        if (student == nullptr) {
            cout << "student not found" << endl;
            return;
        }

        cout << endl;
        cout << "lessons for " << student->getName() << ":" << endl;

        for (const Lesson& lesson : lessons) {
            if (lesson.getStudentId() == studentId) {
                lesson.print();
                cout << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "no lessons" << endl;
        }
    }

    void addPayment() {
        if (students.empty()) {
            cout << "add student first" << endl;
            return;
        }

        int studentId;
        string date;
        int amount;
        string comment;

        cout << "student id: ";
        cin >> studentId;

        if (findStudentById(studentId) == nullptr) {
            cout << "wrong student id" << endl;
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "date: ";
        getline(cin, date);

        cout << "amount: ";
        cin >> amount;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "comment: ";
        getline(cin, comment);

        payments.push_back(Payment(paymentIdCounter, studentId, date, amount, comment));

        cout << "payment added, id = " << paymentIdCounter << endl;

        paymentIdCounter++;
        savePayments();
    }

    void printPayments() const {
        if (payments.empty()) {
            cout << "no payments" << endl;
            return;
        }

        cout << endl;

        for (const Payment& payment : payments) {
            payment.print();

            const Student* student = findStudentById(payment.getStudentId());
            if (student != nullptr) {
                cout << "student: " << student->getName() << endl;
            }

            cout << endl;
        }
    }

    void printPaymentsByStudent() const {
        int studentId;
        bool found = false;

        cout << "student id: ";
        cin >> studentId;

        const Student* student = findStudentById(studentId);

        if (student == nullptr) {
            cout << "student not found" << endl;
            return;
        }

        cout << endl;
        cout << "payments for " << student->getName() << ":" << endl;

        for (const Payment& payment : payments) {
            if (payment.getStudentId() == studentId) {
                payment.print();
                cout << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "no payments" << endl;
        }
    }

    void printStats() const {
        int totalPrice = 0;
        int totalPayments = 0;
        int totalTime = 0;

        for (const Lesson& lesson : lessons) {
            totalPrice += lesson.getPrice();
            totalTime += lesson.getDuration();
        }

        for (const Payment& payment : payments) {
            totalPayments += payment.getAmount();
        }

        cout << endl;
        cout << "students: " << students.size() << endl;
        cout << "lessons: " << lessons.size() << endl;
        cout << "payments: " << payments.size() << endl;
        cout << "lessons sum: " << totalPrice << endl;
        cout << "payments sum: " << totalPayments << endl;
        cout << "balance: " << totalPayments - totalPrice << endl;
        cout << "total lesson time: " << totalTime << " min" << endl;
        cout << "price per hour: " << pricePerHour << endl;

        if (!lessons.empty()) {
            double average = (double)totalPrice / lessons.size();
            cout << fixed << setprecision(2);
            cout << "average lesson price: " << average << endl;
        }
    }

    void printStudentBalances() const {
        if (students.empty()) {
            cout << "no students" << endl;
            return;
        }

        cout << endl;

        for (const Student& student : students) {
            int studentId = student.getId();
            int lessonSum = getLessonSumByStudent(studentId);
            int paymentSum = getPaymentSumByStudent(studentId);
            int timeSum = getTimeByStudent(studentId);
            int balance = paymentSum - lessonSum;

            cout << "id: " << studentId << endl;
            cout << "name: " << student.getName() << endl;
            cout << "lessons: " << countLessonsByStudent(studentId) << endl;
            cout << "payments: " << countPaymentsByStudent(studentId) << endl;
            cout << "lesson time: " << timeSum << " min" << endl;
            cout << "lessons sum: " << lessonSum << endl;
            cout << "payments sum: " << paymentSum << endl;
            cout << "balance: " << balance << endl;
            cout << endl;
        }
    }

    void deleteStudent() {
        int id;
        bool deleted = false;

        cout << "student id: ";
        cin >> id;

        for (int i = 0; i < (int)students.size(); i++) {
            if (students[i].getId() == id) {
                students.erase(students.begin() + i);
                deleted = true;
                break;
            }
        }

        if (!deleted) {
            cout << "student not found" << endl;
            return;
        }

        for (int i = 0; i < (int)lessons.size(); ) {
            if (lessons[i].getStudentId() == id) {
                lessons.erase(lessons.begin() + i);
            } else {
                i++;
            }
        }

        for (int i = 0; i < (int)payments.size(); ) {
            if (payments[i].getStudentId() == id) {
                payments.erase(payments.begin() + i);
            } else {
                i++;
            }
        }

        saveAll();

        cout << "student deleted" << endl;
    }

    void deleteLesson() {
        int id;

        cout << "lesson id: ";
        cin >> id;

        for (int i = 0; i < (int)lessons.size(); i++) {
            if (lessons[i].getId() == id) {
                lessons.erase(lessons.begin() + i);
                saveLessons();
                cout << "lesson deleted" << endl;
                return;
            }
        }

        cout << "lesson not found" << endl;
    }

    void deletePayment() {
        int id;

        cout << "payment id: ";
        cin >> id;

        for (int i = 0; i < (int)payments.size(); i++) {
            if (payments[i].getId() == id) {
                payments.erase(payments.begin() + i);
                savePayments();
                cout << "payment deleted" << endl;
                return;
            }
        }

        cout << "payment not found" << endl;
    }

    void printMenu() const {
        cout << endl;
        cout << "1. add student" << endl;
        cout << "2. show students" << endl;
        cout << "3. find student by id" << endl;
        cout << "4. find student by name" << endl;
        cout << "5. add lesson" << endl;
        cout << "6. show lessons" << endl;
        cout << "7. show student lessons" << endl;
        cout << "8. add payment" << endl;
        cout << "9. show payments" << endl;
        cout << "10. show student payments" << endl;
        cout << "11. stats" << endl;
        cout << "12. student balances" << endl;
        cout << "13. delete student" << endl;
        cout << "14. delete lesson" << endl;
        cout << "15. delete payment" << endl;
        cout << "0. exit" << endl;
        cout << "choice: ";
    }

    void run() {
        int choice;

        do {
            printMenu();
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "input error" << endl;
                continue;
            }

            if (choice == 1) {
                addStudent();
            } else if (choice == 2) {
                printStudents();
            } else if (choice == 3) {
                searchStudentById();
            } else if (choice == 4) {
                searchStudentByName();
            } else if (choice == 5) {
                addLesson();
            } else if (choice == 6) {
                printLessons();
            } else if (choice == 7) {
                printLessonsByStudent();
            } else if (choice == 8) {
                addPayment();
            } else if (choice == 9) {
                printPayments();
            } else if (choice == 10) {
                printPaymentsByStudent();
            } else if (choice == 11) {
                printStats();
            } else if (choice == 12) {
                printStudentBalances();
            } else if (choice == 13) {
                deleteStudent();
            } else if (choice == 14) {
                deleteLesson();
            } else if (choice == 15) {
                deletePayment();
            } else if (choice == 0) {
                cout << "exit" << endl;
            } else {
                cout << "wrong choice" << endl;
            }

        } while (choice != 0);
    }
};

int main() {
    TutorSystem system;
    system.run();

    return 0;
}
