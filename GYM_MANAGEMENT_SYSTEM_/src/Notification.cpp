#include "Notification.h"

Notification::Notification()
    : notificationID(""),
      memberID(""),
      title(""),
      message(""),
      notificationDate(""),
      notificationType(""),
      status("Pending") {}

Notification::Notification(string notificationID, string memberID, string title, string message,
                           string notificationDate, string notificationType, string status) {
    this->notificationID = notificationID;
    this->memberID = memberID;
    this->title = title;
    this->message = message;
    this->notificationDate = notificationDate;
    this->notificationType = notificationType;
    this->status = status;
}

string Notification::getNotificationID() const {
    return notificationID;
}

string Notification::getMemberID() const {
    return memberID;
}

string Notification::getTitle() const {
    return title;
}

string Notification::getMessage() const {
    return message;
}

string Notification::getNotificationDate() const {
    return notificationDate;
}

string Notification::getNotificationType() const {
    return notificationType;
}

string Notification::getStatus() const {
    return status;
}

void Notification::setNotificationID(const string& notificationID) {
    this->notificationID = notificationID;
}

void Notification::setMemberID(const string& memberID) {
    this->memberID = memberID;
}

void Notification::setTitle(const string& title) {
    this->title = title;
}

void Notification::setMessage(const string& message) {
    this->message = message;
}

void Notification::setNotificationDate(const string& notificationDate) {
    this->notificationDate = notificationDate;
}

void Notification::setNotificationType(const string& notificationType) {
    this->notificationType = notificationType;
}

void Notification::setStatus(const string& status) {
    this->status = status;
}