#ifndef SEARCH_INFORMATION_H
#define SEARCH_INFORMATION_H

#include <string>
using namespace std;

class SearchInformation {
   private:
    string category;
    string recordID;
    string details;

   public:
    SearchInformation();

    SearchInformation(string category, string recordID, string details);

    string getCategory() const;
    string getRecordID() const;
    string getDetails() const;

    void setCategory(const string& category);
    void setRecordID(const string& recordID);
    void setDetails(const string& details);
};

#endif