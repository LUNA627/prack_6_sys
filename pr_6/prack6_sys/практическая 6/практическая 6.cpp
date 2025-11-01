#include <iostream>
#include <locale>

using namespace std;
struct EventSystem {
    void (*handlers[100])(const string&);
    int count = 0;
};

void registerHandler(EventSystem& system, void(*handler)(const string&)) {
    if (system.count < 100) {
        system.handlers[system.count] = handler;
        system.count++;
    }
    else {
        cout << "Ошибка" << endl;
    }
}

void triggerEvent(const EventSystem& system, const string& message) {
    for (int i = 0; i < system.count; i++) {
        system.handlers[i](message);
    }
}

void onUserLogin(const string& message){
    cout << "Пользователь вошел в систему" << endl;
}

void onUserLogout(const string& message) {
    cout << "Пользователь вышел из системы" << endl;
}

void onError(const string& message) {
    cout << "Произошла ошибка!" << endl;
}


int main()
{
    setlocale(LC_ALL, "RUS");

    EventSystem sys;
    
    registerHandler(sys, onUserLogin);
    registerHandler(sys, onUserLogout);
    registerHandler(sys, onError);

    triggerEvent(sys, "Massage");
    return 0;
}