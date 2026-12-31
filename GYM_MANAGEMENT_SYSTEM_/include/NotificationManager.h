#ifndef NOTIFICATION_MANAGER_H
#define NOTIFICATION_MANAGER_H

#include <string>

#include "Notification.h"

using namespace std;

class NotificationManager {
   public:
    void addNewNotification() const;

    void viewAllNotifications() const;

    void searchNotificationByID() const;

    void searchNotificationByMemberID() const;

    void sendMembershipExpiryNotification() const;

    void sendPaymentDueNotification() const;

    void sendAttendanceReminder() const;

    void sendWorkoutReminder() const;

    void sendDietPlanReminder() const;

    void updateNotificationStatus() const;

    void deleteNotification() const;

    void viewNotificationSummary() const;
};

#endif