
#ifndef PAYMENT_MANAGER_H
#define PAYMENT_MANAGER_H

class PaymentManager {
   public:
    void recordPayment();
    void viewAllPayments() const;
    void searchPaymentByMemberID() const;
    void viewPaymentHistory() const;
    void checkMemberDue() const;
    void generatePaymentReceipt() const;
    void paymentSummary() const;
};

#endif
