#ifndef _KIRIUTIN_LR5_6_METHODS_MEDIACONTENT_H
#define _KIRIUTIN_LR5_6_METHODS_MEDIACONTENT_H

#include "Kiriutin_LR5_6_ChildClass1Movie.h"
#include "Kiriutin_LR5_6_ChildClass2TVShow.h"
#include "Kiriutin_LR5_6_MultiClassLiveStream.h"

using namespace std;

// Вектор для хранения медиаконтента
vector<unique_ptr<MediaContent>> mediaLibrary;

// Функция для отображения всей медиатеки
void showMediaLibrary() {
    if (mediaLibrary.size() > 0) {
        cout << "=== Media Library ===" << endl;
        for (size_t i = 0; i < mediaLibrary.size(); ++i) {
            cout << i << ": " << *mediaLibrary[i];
        }
    } else {
        cerr << "Error! Media library is empty!" << endl;
    }
}

// Вспомогательная функция для выбора объекта из библиотеки
MediaContent* selectFromLibrary(const string& type) {
    showMediaLibrary();
    int number = 0;
    EnterNumber(cin, number, "Select " + type + " number");
    
    if (number < 0 || number >= mediaLibrary.size()) {
        cerr << "Error! Invalid index!" << endl;
        return nullptr;
    }
    
    return mediaLibrary[number].get();
}

// Методы для работы с Movie
void createNewMovie() {
    Movie* movie = new Movie();
    cin >> *movie;
    mediaLibrary.emplace_back(movie);
    cout << "Movie created successfully!" << endl;
}

void createCopyMovie() {
    Movie* source = dynamic_cast<Movie*>(selectFromLibrary("Movie"));
    if (!source) {
        cerr << "Error! This is not a Movie!" << endl;
        return;
    }
    Movie* copy = new Movie(*source);
    mediaLibrary.emplace_back(copy);
    cout << "Movie copied successfully!" << endl;
}

void createMovieWithID() {
    string id;
    EnterString(cin, id, "Enter Movie ID");
    mediaLibrary.emplace_back(make_unique<Movie>(id));
    cout << "Movie with ID created successfully!" << endl;
}

// Методы для работы с TVShow
void createNewTVShow() {
    TVShow* tvshow = new TVShow();
    cin >> *tvshow;
    mediaLibrary.emplace_back(tvshow);
    cout << "TV Show created successfully!" << endl;
}

void createCopyTVShow() {
    TVShow* source = dynamic_cast<TVShow*>(selectFromLibrary("TVShow"));
    if (!source) {
        cerr << "Error! This is not a TV Show!" << endl;
        return;
    }
    TVShow* copy = new TVShow(*source);
    mediaLibrary.emplace_back(copy);
    cout << "TV Show copied successfully!" << endl;
}

void createTVShowWithID() {
    string id;
    EnterString(cin, id, "Enter TVShow ID");
    mediaLibrary.emplace_back(make_unique<TVShow>(id));
    cout << "TV Show with ID created successfully!" << endl;
}

// Методы для работы с LiveStream
void createNewLiveStream() {
    LiveStream* livestream = new LiveStream();
    cin >> *livestream;
    mediaLibrary.emplace_back(livestream);
    cout << "Live Stream created successfully!" << endl;
}

void createLiveStreamWithID() {
    string id;
    EnterString(cin, id, "Enter LiveStream ID");
    mediaLibrary.emplace_back(make_unique<LiveStream>(id));
    cout << "Live Stream with ID created successfully!" << endl;
}

// Демонстрация полиморфизма
void demonstrationPolymorphism() {
    if (mediaLibrary.empty()) {
        cerr << "Media library is empty!" << endl;
        return;
    }
    
    cout << "=== Polymorphism Demonstration ===" << endl;
    for (const auto& media : mediaLibrary) {
        cout << "---" << endl;
        cout << *media; // Используется виртуальный метод print
        cout << "Metadata: " << media->getMetadata() << endl; // Виртуальный метод
        media->play(); // Виртуальный метод
        
        // Демонстрация дополнительных методов через dynamic_cast
        if (auto movie = dynamic_cast<Movie*>(media.get())) {
            movie->addSubtitles();
        }
        else if (auto tvshow = dynamic_cast<TVShow*>(media.get())) {
            tvshow->bingeWatch();
        }
        else if (auto livestream = dynamic_cast<LiveStream*>(media.get())) {
            livestream->startRecording();
        }
    }
}

// Демонстрация операторов
void demonstrationOperators() {
    cout << "=== Operators Demonstration ===" << endl;
    
    // Демонстрация для Movie
    Movie* movie = dynamic_cast<Movie*>(selectFromLibrary("Movie"));
    if (movie) {
        cout << "Original duration: " << movie->getDuration() << endl;
        *movie += 30.0; // Использование operator+=
        cout << "After adding 30 minutes: " << movie->getDuration() << endl;
    }
    
    // Демонстрация для TVShow
    TVShow* tvshow = dynamic_cast<TVShow*>(selectFromLibrary("TVShow"));
    if (tvshow) {
        cout << "Original episodes: " << tvshow->getEpisodes() << endl;
        TVShow extended = *tvshow + 5; // Использование operator+
        cout << "After adding 5 episodes: " << extended.getEpisodes() << endl;
    }
}

// Демонстрация валидации
void demonstrationValidation() {
    cout << "=== Validation Demonstration ===" << endl;
    for (size_t i = 0; i < mediaLibrary.size(); ++i) {
        cout << i << ": " << mediaLibrary[i]->getTitle() 
             << " - " << (mediaLibrary[i]->validate() ? "Valid" : "Invalid") << endl;
    }
}

#endif // _KIRIUTIN_LR5_6_METHODS_MEDIACONTENT_H