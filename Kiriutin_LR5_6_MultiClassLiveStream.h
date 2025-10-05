#ifndef _KIRIUTIN_LR5_6_MULTI_CLASS_LIVESTREAM_H
#define _KIRIUTIN_LR5_6_MULTI_CLASS_LIVESTREAM_H

#include "Kiriutin_LR5_6_AbstractClassMediaContent.h"
#include "Kiriutin_LR5_6_ParentClassDRMProvider.h"

class LiveStream : public MediaContent, public DRMProvider {
protected:
    bool liveChat;
    int viewersCount;

    ostream& print(ostream& myostream) const override;
    istream& input(istream& myistream) override;

public:
    // Конструкторы и деструктор
    LiveStream();
    LiveStream(const LiveStream& other);
    LiveStream(const string& id);
    virtual ~LiveStream();

    // Геттеры и сеттеры
    bool getLiveChat() const;
    void setLiveChat(bool chat);
    int getViewersCount() const;
    void setViewersCount(int count);

    // Переопределение виртуальных методов
    void play() const override;
    string getMetadata() const override;

    // Переопределение методов
    bool validate() const override;

    // Дополнительный метод
    void startRecording() const;
};

// Реализация методов
LiveStream::LiveStream() : liveChat(true), viewersCount(0) {
    cout << "Default constructor LiveStream\n";
}

LiveStream::LiveStream(const LiveStream& other) 
    : MediaContent(other), DRMProvider(other), liveChat(other.liveChat), viewersCount(other.viewersCount) {
    cout << "Copy constructor LiveStream\n";
}

LiveStream::LiveStream(const string& id) 
    : MediaContent(id), DRMProvider("Streaming"), liveChat(true), viewersCount(0) {
    cout << "Transformation constructor LiveStream\n";
}

LiveStream::~LiveStream() {
    cout << "LiveStream destroyed: " << contentID << endl;
}

bool LiveStream::getLiveChat() const { return liveChat; }
void LiveStream::setLiveChat(bool chat) { liveChat = chat; }
int LiveStream::getViewersCount() const { return viewersCount; }
void LiveStream::setViewersCount(int count) { viewersCount = count; }

void LiveStream::play() const {
    if (!checkLicense()) {
        cout << "DRM license invalid! Cannot play live stream." << endl;
        return;
    }
    cout << "Playing Live Stream: " << title << " with " << viewersCount 
         << " viewers" << (liveChat ? " (Live Chat enabled)" : "") << endl;
}

string LiveStream::getMetadata() const {
    return "Live Stream: " + title + " | Viewers: " + to_string(viewersCount) + 
           " | Live Chat: " + (liveChat ? "Yes" : "No") + 
           " | DRM: " + drmType + " | Duration: " + to_string(duration) + " min";
}

bool LiveStream::validate() const {
    if (!MediaContent::validate()) return false;
    if (viewersCount > 10000) return false; // Максимальное количество зрителей
    if (duration > 720) return false; // Максимальная длительность 12 часов
    
    return true;
}

void LiveStream::startRecording() const {
    cout << "Starting recording of live stream: " << title << endl;
}

istream& LiveStream::input(istream& myistream) {
    MediaContent::input(myistream);
    
    string chatInput;
    EnterString(myistream, chatInput, "Enable live chat? (yes/no)");
    liveChat = (chatInput == "yes" || chatInput == "Yes");
    
    EnterNumber(myistream, viewersCount, "Enter viewers count");
    
    string drmInput;
    EnterString(myistream, drmInput, "Enter DRM type");
    setDRMType(drmInput);
    
    return myistream;
}

ostream& LiveStream::print(ostream& myostream) const {
    myostream << "LiveStream [ID: " << contentID << ", Title: " << title 
              << ", Duration: " << duration << " min, Viewers: " << viewersCount 
              << ", Live Chat: " << (liveChat ? "Yes" : "No") 
              << ", DRM: " << drmType << "]" << endl;
    return myostream;
}

#endif // _KIRIUTIN_LR5_6_MULTI_CLASS_LIVESTREAM_H