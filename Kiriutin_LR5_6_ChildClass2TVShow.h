#ifndef _KIRIUTIN_LR5_6_CHILD_CLASS2_TVSHOW_H
#define _KIRIUTIN_LR5_6_CHILD_CLASS2_TVSHOW_H

#include "Kiriutin_LR5_6_AbstractClassMediaContent.h"

class TVShow final : public MediaContent {
protected:
    int season;
    int episodes;

    ostream& print(ostream& myostream) const override;
    istream& input(istream& myistream) override;

public:
    // Конструкторы и деструктор
    TVShow();
    TVShow(const TVShow& other);
    TVShow(const string& id);
    virtual ~TVShow();

    // Геттеры и сеттеры
    int getSeason() const;
    void setSeason(int s);
    int getEpisodes() const;
    void setEpisodes(int e);

    // Переопределение виртуальных методов
    void play() const override;
    string getMetadata() const override;

    // Переопределение методов
    bool validate() const override;

    // Перегрузка операторов
    TVShow operator+(int additionalEpisodes) const;

    // Дополнительный метод
    void bingeWatch() const;
};

// Реализация методов
TVShow::TVShow() : season(1), episodes(1) {
    cout << "Default constructor TVShow\n";
}

TVShow::TVShow(const TVShow& other) 
    : MediaContent(other), season(other.season), episodes(other.episodes) {
    cout << "Copy constructor TVShow\n";
}

TVShow::TVShow(const string& id) 
    : MediaContent(id), season(1), episodes(1) {
    cout << "Transformation constructor TVShow\n";
}

TVShow::~TVShow() {
    cout << "TVShow destroyed: " << contentID << endl;
}

int TVShow::getSeason() const { return season; }
void TVShow::setSeason(int s) { season = s; }
int TVShow::getEpisodes() const { return episodes; }
void TVShow::setEpisodes(int e) { episodes = e; }

void TVShow::play() const {
    cout << "Playing TV Show: " << title << " - Season " << season 
         << ", Episode 1/" << episodes << endl;
}

string TVShow::getMetadata() const {
    return "TV Show: " + title + " | Season: " + to_string(season) + 
           " | Episodes: " + to_string(episodes) + 
           " | Duration: " + to_string(duration) + " min";
}

bool TVShow::validate() const {
    if (!MediaContent::validate()) return false;
    return episodes >= 1;
}

TVShow TVShow::operator+(int additionalEpisodes) const {
    TVShow result = *this;
    result.episodes += additionalEpisodes;
    return result;
}

void TVShow::bingeWatch() const {
    cout << "Binge watching " << episodes << " episodes of " << title << endl;
    cout << "Total watch time: " << (duration * episodes) << " minutes" << endl;
}

istream& TVShow::input(istream& myistream) {
    MediaContent::input(myistream);
    EnterNumber(myistream, season, "Enter season number");
    EnterNumber(myistream, episodes, "Enter number of episodes");
    return myistream;
}

ostream& TVShow::print(ostream& myostream) const {
    myostream << "TVShow [ID: " << contentID << ", Title: " << title 
              << ", Duration: " << duration << " min, Season: " << season 
              << ", Episodes: " << episodes << "]" << endl;
    return myostream;
}

#endif // _KIRIUTIN_LR5_6_CHILD_CLASS2_TVSHOW_H