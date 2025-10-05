#ifndef _KIRIUTIN_LR5_6_CHILD_CLASS1_MOVIE_H
#define _KIRIUTIN_LR5_6_CHILD_CLASS1_MOVIE_H

#include "Kiriutin_LR5_6_AbstractClassMediaContent.h"

class Movie : public MediaContent {
protected:
    string resolution;
    string genre;

    ostream& print(ostream& myostream) const override;
    istream& input(istream& myistream) override;

public:
    // Конструкторы и деструктор
    Movie();
    Movie(const Movie& other);
    Movie(const string& id);
    Movie(const string& id, const string& genre);
    virtual ~Movie();

    // Геттеры и сеттеры
    string getResolution() const;
    void setResolution(const string& res);
    string getGenre() const;
    void setGenre(const string& g);

    // Переопределение виртуальных методов
    void play() const override;
    string getMetadata() const override;

    // Переопределение методов
    bool validate() const override;

    // Перегрузка операторов
    Movie& operator+=(double additionalDuration);

    // Дополнительный метод
    void addSubtitles() const;
};

// Реализация методов
Movie::Movie() : resolution("HD"), genre("") {
    cout << "Default constructor Movie\n";
}

Movie::Movie(const Movie& other) 
    : MediaContent(other), resolution(other.resolution), genre(other.genre) {
    cout << "Copy constructor Movie\n";
}

Movie::Movie(const string& id) 
    : MediaContent(id), resolution("HD"), genre("") {
    cout << "Transformation constructor Movie\n";
}

Movie::Movie(const string& id, const string& g) 
    : MediaContent(id), resolution("HD"), genre(g) {
    cout << "Transformation constructor Movie with genre\n";
}

Movie::~Movie() {
    cout << "Movie destroyed: " << contentID << endl;
}

string Movie::getResolution() const { return resolution; }
void Movie::setResolution(const string& res) { resolution = res; }
string Movie::getGenre() const { return genre; }
void Movie::setGenre(const string& g) { genre = g; }

void Movie::play() const {
    cout << "Playing movie: " << title << " in " << resolution << " resolution" << endl;
}

string Movie::getMetadata() const {
    return "Movie: " + title + " | Resolution: " + resolution + " | Genre: " + genre + 
           " | Duration: " + to_string(duration) + " min";
}

bool Movie::validate() const {
    if (!MediaContent::validate()) return false;
    
    // Проверка допустимых жанров
    vector<string> validGenres = {"Action", "Drama", "Comedy", "Horror", "Sci-Fi", "Romance"};
    for (const auto& validGenre : validGenres) {
        if (genre == validGenre) return true;
    }
    return false;
}

Movie& Movie::operator+=(double additionalDuration) {
    duration += additionalDuration;
    return *this;
}

void Movie::addSubtitles() const {
    cout << "Subtitles added for movie: " << title << endl;
}

istream& Movie::input(istream& myistream) {
    MediaContent::input(myistream);
    EnterString(myistream, resolution, "Enter resolution (SD/HD/4K)");
    EnterString(myistream, genre, "Enter genre");
    return myistream;
}

ostream& Movie::print(ostream& myostream) const {
    myostream << "Movie [ID: " << contentID << ", Title: " << title 
              << ", Duration: " << duration << " min, Resolution: " << resolution 
              << ", Genre: " << genre << "]" << endl;
    return myostream;
}

#endif // _KIRIUTIN_LR5_6_CHILD_CLASS1_MOVIE_H