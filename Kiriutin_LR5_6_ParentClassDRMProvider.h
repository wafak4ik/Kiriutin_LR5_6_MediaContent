#ifndef _KIRIUTIN_LR5_6_PARENT_CLASS_DRMPROVIDER_H
#define _KIRIUTIN_LR5_6_PARENT_CLASS_DRMPROVIDER_H

#include "Kiriutin_LR5_6_defMediaContent.h"

class DRMProvider {
protected:
    string drmType;
    bool isValid;

public:
    // Конструкторы
    DRMProvider();
    DRMProvider(const string& type);
    virtual ~DRMProvider();

    // Геттеры и сеттеры
    string getDRMType() const;
    void setDRMType(const string& type);
    bool getIsValid() const;
    void setIsValid(bool valid);

    // Виртуальные методы
    virtual bool checkLicense() const;
    virtual void validateLicense();
};

// Реализация методов
DRMProvider::DRMProvider() : drmType("Basic"), isValid(true) {
    cout << "Default constructor DRMProvider\n";
}

DRMProvider::DRMProvider(const string& type) : drmType(type), isValid(true) {
    cout << "Transformation constructor DRMProvider\n";
}

DRMProvider::~DRMProvider() {
    cout << "DRMProvider destroyed" << endl;
}

string DRMProvider::getDRMType() const { return drmType; }
void DRMProvider::setDRMType(const string& type) { drmType = type; }
bool DRMProvider::getIsValid() const { return isValid; }
void DRMProvider::setIsValid(bool valid) { isValid = valid; }

bool DRMProvider::checkLicense() const {
    return isValid;
}

void DRMProvider::validateLicense() {
    cout << "Validating DRM license: " << drmType << endl;
    isValid = true;
}

#endif // _KIRIUTIN_LR5_6_PARENT_CLASS_DRMPROVIDER_H