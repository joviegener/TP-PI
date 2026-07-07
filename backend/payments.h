#ifndef PAYMENTS_H
#define PAYMENTS_H
#ifdef NYC
    typedef enum { PAY_CARD = 0, PAY_CASH, PAY_DISPUTE, PAY_FLEX, PAY_NO_CHARGE, PAYMENT_COUNT } PaymentType;
#elif defined(CHI)
    typedef enum { PAY_CREDIT = 0, PAY_CASH, PAY_DISPUTE, PAY_MOBILE, PAY_NO_CHARGE, PAY_PRCARD, PAYMENT_COUNT } PaymentType;
#endif

#endif /*PAYMENTS_H*/