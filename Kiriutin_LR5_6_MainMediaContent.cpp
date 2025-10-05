#include "Kiriutin_LR5_6_MethodsMediaContent.cpp"

using namespace std;

// Структура для пункта меню
struct MenuItem {
    string title;
    function<void()> action;
};

int main() {
    // Создание меню
    map<int, MenuItem> menu = {
        {1, {"Show Media Library", showMediaLibrary}},
        {2, {"Create new Movie", createNewMovie}},
        {3, {"Create copy of Movie", createCopyMovie}},
        {4, {"Create Movie with ID", createMovieWithID}},
        {5, {"Create new TV Show", createNewTVShow}},
        {6, {"Create copy of TV Show", createCopyTVShow}},
        {7, {"Create TV Show with ID", createTVShowWithID}},
        {8, {"Create new Live Stream", createNewLiveStream}},
        {9, {"Create Live Stream with ID", createLiveStreamWithID}},
        {10, {"Demonstrate Polymorphism", demonstrationPolymorphism}},
        {11, {"Demonstrate Operators", demonstrationOperators}},
        {12, {"Demonstrate Validation", demonstrationValidation}}
    };

    int choice = 0;

    cout << "=== Media Content Management System ===" << endl;
    
    while (true) {
        cout << "\n=== Main Menu ===" << endl;
        
        // Вывод пунктов меню
        for (const auto& item : menu) {
            cout << item.first << ". " << item.second.title << endl;
        }
        cout << "0. Exit" << endl;

        EnterNumber(cin, choice, "Enter your choice");

        if (choice == 0) {
            cout << "Goodbye! 2025 Kiriutin" << endl;
            break;
        }

        cout << endl << "=== Action ===" << endl;

        // Выполнение выбранного действия
        if (menu.find(choice) != menu.end()) {
            try {
                menu[choice].action();
            } catch (const exception& e) {
                cerr << "Error: " << e.what() << endl;
            }
        } else {
            cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}