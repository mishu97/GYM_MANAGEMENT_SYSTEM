#include "Dashboard.h"

Dashboard::Dashboard()
    : dashboardTitle("GYM MANAGEMENT DASHBOARD"),
      totalMembers(0),
      totalTrainers(0),
      activeMemberships(0),
      expiredMemberships(0),
      todayAttendance(0),
      monthlyIncome(0.0),
      paymentDue(0.0),
      totalEquipment(0),
      availableEquipment(0),
      totalWorkoutSchedules(0),
      totalDietPlans(0),
      totalNotifications(0) {}

void Dashboard::setDashboardTitle(const string& title) {
    dashboardTitle = title;
}

string Dashboard::getDashboardTitle() const {
    return dashboardTitle;
}

void Dashboard::setTotalMembers(int value) {
    totalMembers = value;
}

int Dashboard::getTotalMembers() const {
    return totalMembers;
}

void Dashboard::setTotalTrainers(int value) {
    totalTrainers = value;
}

int Dashboard::getTotalTrainers() const {
    return totalTrainers;
}

void Dashboard::setActiveMemberships(int value) {
    activeMemberships = value;
}

int Dashboard::getActiveMemberships() const {
    return activeMemberships;
}

void Dashboard::setExpiredMemberships(int value) {
    expiredMemberships = value;
}

int Dashboard::getExpiredMemberships() const {
    return expiredMemberships;
}

void Dashboard::setTodayAttendance(int value) {
    todayAttendance = value;
}

int Dashboard::getTodayAttendance() const {
    return todayAttendance;
}

void Dashboard::setMonthlyIncome(double value) {
    monthlyIncome = value;
}

double Dashboard::getMonthlyIncome() const {
    return monthlyIncome;
}

void Dashboard::setPaymentDue(double value) {
    paymentDue = value;
}

double Dashboard::getPaymentDue() const {
    return paymentDue;
}

void Dashboard::setTotalEquipment(int value) {
    totalEquipment = value;
}

int Dashboard::getTotalEquipment() const {
    return totalEquipment;
}

void Dashboard::setAvailableEquipment(int value) {
    availableEquipment = value;
}

int Dashboard::getAvailableEquipment() const {
    return availableEquipment;
}

void Dashboard::setTotalWorkoutSchedules(int value) {
    totalWorkoutSchedules = value;
}

int Dashboard::getTotalWorkoutSchedules() const {
    return totalWorkoutSchedules;
}

void Dashboard::setTotalDietPlans(int value) {
    totalDietPlans = value;
}

int Dashboard::getTotalDietPlans() const {
    return totalDietPlans;
}

void Dashboard::setTotalNotifications(int value) {
    totalNotifications = value;
}

int Dashboard::getTotalNotifications() const {
    return totalNotifications;
}