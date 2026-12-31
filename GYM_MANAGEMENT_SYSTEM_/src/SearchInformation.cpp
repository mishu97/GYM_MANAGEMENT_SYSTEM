#include "SearchInformation.h"

SearchInformation::SearchInformation() {
    category = "";
    recordID = "";
    details = "";
}

SearchInformation::SearchInformation(string category, string recordID, string details) {
    this->category = category;
    this->recordID = recordID;
    this->details = details;
}

string SearchInformation::getCategory() const {
    return category;
}

string SearchInformation::getRecordID() const {
    return recordID;
}

string SearchInformation::getDetails() const {
    return details;
}

void SearchInformation::setCategory(const string& category) {
    this->category = category;
}

void SearchInformation::setRecordID(const string& recordID) {
    this->recordID = recordID;
}

void SearchInformation::setDetails(const string& details) {
    this->details = details;
}