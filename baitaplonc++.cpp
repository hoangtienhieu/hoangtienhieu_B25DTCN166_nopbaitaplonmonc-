#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Work {
private:
    int id;
    string content;
    float hours;
    string dateCreated;
    string status;

public:
    Work() {
        id = 0;
        content = "";
        hours = 0;
        dateCreated = "";
        status = "Dang lam";
    }

    Work(int _id, string _content, float _hours, string _date) {
        id = _id;
        content = _content;
        hours = _hours;
        dateCreated = _date;
        status = "Dang lam";
    }

    int getId() { return id; }
    string getContent() { return content; }
    void setContent(string c) { content = c; }
    string getStatus() { return status; }
    void setStatus(string s) { status = s; }

    void input(int nextId) {
        id = nextId;
        cout << "Nhap noi dung cong viec: ";
        cin.ignore();
        getline(cin, content);
        cout << "Nhap thoi gian thuc hien (gio): ";
        cin >> hours;
        cout << "Nhap ngay tao (dd/MM/yyyy): ";
        cin >> dateCreated;
        status = "Dang lam";
    }

    void display() {
        cout << left << setw(5) << id << " | " 
             << setw(20) << content << " | " 
             << setw(8) << hours << " | " 
             << setw(12) << dateCreated << " | " 
             << status << endl;
    }
};

class WorkManager {
private:
    vector<Work> listWork;
    int nextId;

public:
    WorkManager() {
        nextId = 1; 
    }

    void addWork() {
        Work w;
        w.input(nextId++);
        listWork.push_back(w);
        cout << "=> Them cong viec thanh cong!\n";
    }

    void showAll() {
        if (listWork.empty()) {
            cout << "Danh sach trong!\n";
            return;
        }
        printHeader();
        for (size_t i = 0; i < listWork.size(); ++i) {
            listWork[i].display();
        }
    }

    void updateWork() {
        int id;
        cout << "Nhap ID cong viec can sua: "; cin >> id;
        for (size_t i = 0; i < listWork.size(); ++i) {
            if (listWork[i].getId() == id) {
                string newContent;
                cout << "Nhap noi dung moi: ";
                cin.ignore();
                getline(cin, newContent);
                listWork[i].setContent(newContent);
                cout << "=> Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay ID!\n";
    }

    void changeStatus() {
        int id;
        cout << "Nhap ID muon chuyen trang thai: "; cin >> id;
        for (size_t i = 0; i < listWork.size(); ++i) {
            if (listWork[i].getId() == id) {
                if (listWork[i].getStatus() == "Dang lam") {
                    int choice;
                    cout << "Chon trang thai (1. Hoan thanh | 2. Ko hoan thanh): ";
                    cin >> choice;
                    listWork[i].setStatus((choice == 1) ? "Hoan thanh" : "Ko hoan thanh");
                    cout << "=> Da cap nhat trang thai!\n";
                } else {
                    cout << "Loi: Chi duoc thay doi cho cong viec 'Dang lam'!\n";
                }
                return;
            }
        }
        cout << "Khong tim thay ID!\n";
    }

    void filterStatus() {
        int choice;
        cout << "Chon trang thai loc (1. Dang lam | 2. Hoan thanh | 3. Ko hoan thanh): ";
        cin >> choice;
        string s = (choice == 1) ? "Dang lam" : (choice == 2 ? "Hoan thanh" : "Ko hoan thanh");
        
        printHeader();
        bool found = false;
        for (size_t i = 0; i < listWork.size(); ++i) {
            if (listWork[i].getStatus() == s) {
                listWork[i].display();
                found = true;
            }
        }
        if (!found) cout << "Khong co cong viec nao o trang thai nay!\n";
    }

    void printHeader() {
        cout << "\n" << setfill('-') << setw(70) << "-" << endl;
        cout << setfill(' ') << left << setw(5) << "ID" << " | " << setw(20) << "Noi dung" 
             << " | " << setw(8) << "So gio" << " | " << setw(12) << "Ngay tao" 
             << " | " << "Trang thai" << endl;
        cout << setfill('-') << setw(70) << "-" << endl;
        cout << setfill(' ');
    }
};

int main() {
    WorkManager manager;
    int choice;

    do {
        cout << "\n-------------------MENU----------------------\n";
        cout << "1. Hien thi danh sach\n";
        cout << "2. Them cong viec\n";
        cout << "3. Cap nhat noi dung CV\n";
        cout << "4. Chuyen trang thai\n";
        cout << "5. Loc cong viec theo trang thai\n";
        cout << "6. Thoat\n";
        cout << "Chon chuc nang: ";
        cin >> choice;

        switch (choice) {
            case 1: manager.showAll(); break;
            case 2: manager.addWork(); break;
            case 3: manager.updateWork(); break;
            case 4: manager.changeStatus(); break;
            case 5: manager.filterStatus(); break;
            case 6: cout << "Tam biet!\n"; break;
            default: cout << "Lua chon sai!\n";
        }
    } while (choice != 6);

    return 0;
}
