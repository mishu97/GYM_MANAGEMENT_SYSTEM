#ifndef MEMBERSHIP_MANAGER_H
#define MEMBERSHIP_MANAGER_H

class MembershipManager {
   public:
    void createPlan();
    void viewPlans() const;
    void searchPlan() const;
    void assignMembership();
    void viewMemberMembership() const;
    void renewMembership();
    void checkExpiredMemberships() const;
};

#endif