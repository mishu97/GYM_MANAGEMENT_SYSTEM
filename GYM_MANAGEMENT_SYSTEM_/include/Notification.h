#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include <string>
using namespace std;

class Notification {
   private:
    string notificationID;
    string memberID;
    string title;
    string message;
    string notificationDate;
    string notificationType;
    string status;

   public:
    Notification();

    Notification(string notificationID, string memberID, string title, string message,
                 string notificationDate, string notificationType, string status);

    string getNotificationID() const;
    string getMemberID() const;
    string getTitle() const;
    string getMessage() const;
    string getNotificationDate() const;
    string getNotificationType() const;
    string getStatus() const;

    void setNotificationID(const string& notificationID);
    void setMemberID(const string& memberID);
    void setTitle(const string& title);
    void setMessage(const string& message);
    void setNotificationDate(const string& notificationDate);
    void setNotificationType(const string& notificationType);
    void setStatus(const string& status);
};

#endif