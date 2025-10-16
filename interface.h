#ifndef INC_4_NEW_INTERFACE_H
#define INC_4_NEW_INTERFACE_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

#include "array.h"
#include "polynom.h"

class TInterface : public QWidget {
    Q_OBJECT

    QLabel *coefficient, *delimeterCoefficient;
    QLineEdit *coefficientRealNumber, *coefficientImaginaryNumber;

    QLabel *coefficientLead;
    QLineEdit *coefficientLeadRealNumber, *coefficientLeadImaginaryNumber;
    QPushButton *newLeadCoefficientButton;

    QPushButton *addRootsButton;

    QPushButton *changeRootButton;
    QLineEdit *changeRoot;

    QLabel *value;
    QLabel *calculateValue;
    QLineEdit *calculateValueAtPoint;
    QPushButton *calculateValueAtPointButton;

    QLabel *output;

    Polynom *polynom;
    number *roots;
    int rootAmount = 0;
    number an = 0;
public:
    TInterface(QWidget *parent = 0);
    ~TInterface();
    number *resize(number *array, number root);

    public slots:
    void addRoots();
    void changeRootFunc();
    void addLeadCoefficient();
    void findValueAtPoint();
    void print();
};

#endif //INC_4_NEW_INTERFACE_H