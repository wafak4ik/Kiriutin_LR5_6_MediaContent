#ifndef _KIRIUTIN_LR5_6_ABSTRACT_CLASS_MEDIACONTENT_H
#define _KIRIUTIN_LR5_6_ABSTRACT_CLASS_MEDIACONTENT_H

#include "Kiriutin_LR5_6_defMediaContent.h"

class MediaContent {
protected:
    string contentID;
    string title;
    double duration;

    virtual ostream& print(ostream& myostream) const = 0;
    virtual istream& input(istream& myistream);

public:
    // Конструкторы и деструктор
    MediaContent();
    MediaContent(const MediaContent& other);
    MediaContent(const string& id);
    virtual ~MediaContent();

    // Геттеры и сеттеры
    string getContentID() const;
    void setContentID(const string& id);
    string getTitle() const;
    void setTitle(const string& title);
    double getDuration() const;
    void setDuration(double duration);

    // Чисто виртуальные методы
    virtual void play() const = 0;
    virtual string getMetadata() const = 0;

    // Переопределяемые методы
    virtual bool validate() const;

    // Перегрузка операторов
    virtual bool operator==(const MediaContent& other) const;

    // Дружественные операторы
    friend ostream& operator<<(ostream& myostream, const MediaContent& content);
    friend istream& operator>>(istream& myistream, MediaContent& content);
};

// Реализация методов
MediaContent::MediaContent() : contentID(""), title(""), duration(0) {
    cout << "Default constructor MediaContent\n";
}

MediaContent::MediaContent(const MediaContent& other) 
    : contentID(other.contentID), title(other.title), duration(other.duration) {
    cout << "Copy constructor MediaContent\n";
}

MediaContent::MediaContent(const string& id) 
    : contentID(id), title(""), duration(0) {
    cout << "Transformation constructor MediaContent\n";
}

MediaContent::~MediaContent() {
    cout << "MediaContent destroyed: " << contentID << endl;
}

string MediaContent::getContentID() const { return contentID; }
void MediaContent::setContentID(const string& id) { contentID = id; }
string MediaContent::getTitle() const { return title; }
void MediaContent::setTitle(const string& t) { title = t; }
double MediaContent::getDuration() const { return duration; }
void MediaContent::setDuration(double d) { duration = d; }

bool MediaContent::validate() const {
    return duration > 0;
}

bool MediaContent::operator==(const MediaContent& other) const {
    return contentID == other.contentID;
}

istream& MediaContent::input(istream& myistream) {
    EnterString(myistream, contentID, "Enter content ID");
    EnterString(myistream, title, "Enter title");
    EnterDouble(myistream, duration, "Enter duration (minutes)");
    return myistream;
}

ostream& operator<<(ostream& myostream, const MediaContent& content) {
    return content.print(myostream);
}

istream& operator>>(istream& myistream, MediaContent& content) {
    return content.input(myistream);
}

#endif // _KIRIUTIN_LR5_6_ABSTRACT_CLASS_MEDIACONTENT_H