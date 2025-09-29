#include <iostream>
#include <string>
#include <iomanip>
#include <clocale>
#include <cmath>
using namespace std;

class JES {
private:
    string district;
    int JesNumb;
    int kolPeople;
    double OplataMes;
    int paidCount;

public:
    JES(const string& distr, int JsN, int People, double Oplata, int paid) :
        district(distr), JesNumb(JsN), kolPeople(People), OplataMes(Oplata), paidCount(paid) {

        if (district.empty()) {
            cerr << "Ошибка: район не может быть пустым" << endl;
            district = "Неизвестный район";
            cout << "Район автоматически установлен в 'Неизвестный район'" << endl;
        }

        if (JesNumb < 1 || JesNumb>9999) {
            cerr << "Ошибка: номер ЖЕС должен быть от 1, до 9999" << endl;
            if (JesNumb < 1) {
                JesNumb = 1;
                cout << "Введенный номер ЖЭС меньше 1, авт. коррекция на минимально возможный" << endl;
            }
            else {
                JesNumb = 9999;
                cout << "Введенный номер ЖЭС больше 9999, авт. коррекция на максимально возможный" << endl;
            }
        }

        if (kolPeople < 0 || kolPeople>50000) {
            cerr << "Ошибка: количество жильцов должно быть от 0,50000" << endl;
            if (kolPeople < 0) {
                kolPeople = 0;
                cout << "Введенное количество жильцов меньше нуля, авт. коррекция на минимально возможное" << endl;
            }

            else {
                kolPeople = 50000;
                cout << "Введенное количество жильцов больше 50000, авт. коррекция на максимально возможное" << endl;
            }

        }

        if (OplataMes < 0 || OplataMes>1000) {
            cerr << "Ошибка: оплата должна быть в размере от 0 до 1000" << endl;
            if (OplataMes < 0) {
                OplataMes = 0;
                cout << "Введенная стоимость меньше 0, авт. коррекция до минимально возможной" << endl;
            }
            else {
                OplataMes = 1000;
                cout << "Введенная стоимость больше 1000, авт. коррекция до максимально возможной" << endl;
            }


        }

        OplataMes = round(OplataMes * 100.0) / 100.0;//чтобы число было типа с 3 знаками после запятой

        if (paidCount<0 || paidCount>kolPeople) {
            cerr << "Ошибка: число оплативших должно быть от 0, до " << kolPeople << " человек" << endl;
            if (paidCount < 0) {
                paidCount = 0;
                cout << "Введенное кол-во оплативших меньше 0, авт. коррекция до минимально возможного" << endl;

            }
            else {
                paidCount = kolPeople;
                cout << "Введенное кол-во оплативших больше количества жильцов, авт. коррекция до количества жильцов" << endl;

            }
        }

    }

    double calculateTotDebt() const {
        int kolDebtors = kolPeople - paidCount;
        return OplataMes * kolDebtors;
    }


    void printInfo() const {
        cout << "--Информация о ЖЭС--" << endl;
        cout << "Район: " << district << endl;
        cout << "Номер: " << JesNumb << endl;
        cout << "Количество жильцов: " << kolPeople << endl;
        cout << "Оплата за месяц: " << fixed<<setprecision(2)<<OplataMes << " руб." << endl;
        cout << "Количество оплативших: " << paidCount << " человека" << endl;
        cout << "Общая задолженность: " << fixed << setprecision(2) << calculateTotDebt() << " рублей(я)" << endl;
        cout << "---------------" << endl;

    }

    //геттеры:
    string getDisctrict() const { return district; }
    int getJesNumb() const { return JesNumb; }
    int getkolPeople()const { return kolPeople; }
    int getpaidCount() const { return paidCount; }
    //геттера по oplataMEs нет, т.к. нужно свойство только для записи

    //сеттер чисто для количества оплативших:
    void setPaidCount(int count) {
        if (count >= 0 && count <= kolPeople) {
            paidCount = count;
            cout << "Количество оплативших обновлено, теперь оно: " << paidCount << " из " << kolPeople << " жильцов." << endl;
        }
        else {
            cerr << "Ошибка: количество оплативших должно быть от 0 до " << kolPeople << " человек(а)" << endl;

        }
    }

    //сеттер для oplataMes, для выполнения услов. только для записи:
    void setOplataMes(double Oplata) {

        double roundedOplata = round(Oplata * 100.0) / 100.0;//тоже для того чтобы было максимум 3 знака после запятой

        if (Oplata < 0 || Oplata >1000) {
            cerr << "Ошибка: оплата должна быть от 0, до 1000" << endl;

        }
        else {
            OplataMes = Oplata;
            cout << "Стоимость оплаты обновлена" << endl;
        }
    }

};

int main() {
    setlocale(LC_ALL, "Rus");

    cout << "Вывод ЖЭС с корректными данными:" << endl;
    JES jes1("Калининский", 123, 5000, 50.0, 4550);
    jes1.printInfo();

    cout << "Вывод ЖЭС с ошибкой в номере и стоимости:" << endl;
    JES jes2("Калининский", -3, 5000, 1001, 4550);
    jes2.printInfo();

    cout << "Проверка работы сеттеров" << endl;

    cout << "Меняем количество оплативших в ЖЭС1(корректно)" << endl;
    jes1.setPaidCount(3000);
    jes1.printInfo();

    cout << "Меняем количество оплативших в ЖЭС1(некорректно)" << endl;
    jes1.setPaidCount(6000);
    jes1.printInfo();

    cout << "Меняем оплату за месяц (свойство толко записи (не будет оповещения о том, насколько поменяли)), на корректное значение" << endl;
    jes1.setOplataMes(500);
    jes1.printInfo();

    
    cout << "Вывод ЖЭС с ошибкой в количестве жильцов и оплативших " << endl;
    JES jes4("Калининский", 123, 50001, 50.0, 50002);
    jes4.printInfo();


    return 0;
}