#include "interface.h"
#include "polynom.h"

TInterface::TInterface(QWidget *parent)
    : QWidget(parent) {
    setWindowTitle("OOP №4");
    setFixedSize(300, 250);

    coefficient = new QLabel("Coefficient = ", this);
    coefficient->setGeometry(50, 20, 30, 25);
    coefficientRealNumber = new QLineEdit("1", this);
    coefficientRealNumber->setGeometry(90, 20, 50, 25);
    delimeterCoefficient = new QLabel("+i", this);
    delimeterCoefficient->setGeometry(150, 20, 30, 25);
    coefficientImaginaryNumber = new QLineEdit("0", this);
    coefficientImaginaryNumber->setGeometry(190, 20, 50, 25);

    coefficientLead = new QLabel("an = ", this);
    coefficientLead->setGeometry(50, 90, 25, 25);
    coefficientLeadRealNumber = new QLineEdit(this);
    coefficientLeadRealNumber->setGeometry(90, 90, 25, 25);
    delimeterCoefficient = new QLabel("+i", this);
    delimeterCoefficient->setGeometry(130, 90, 25, 25);
    coefficientLeadImaginaryNumber = new QLineEdit(this);
    coefficientLeadImaginaryNumber->setGeometry(160, 90, 25, 25);
    newLeadCoefficientButton = new QPushButton("Enter new coefficient an. ", this);
    newLeadCoefficientButton->setGeometry(50, 120, 150, 30);

    addRootsButton = new QPushButton("Enter a new root.", this);
    addRootsButton->setGeometry(50, 50, 150, 30);

    changeRootButton = new QPushButton("Enter the index of the root you want to change.", this);
    changeRootButton->setGeometry(250, 50, 200, 30);
    changeRoot = new QLineEdit(this);
    changeRoot->setGeometry(455, 50, 30, 30);

    value = new QLabel(this);
    value->setGeometry(300, 180, 100, 25);
    calculateValue = new QLabel("Calculate value at point.", this);
    calculateValue->setGeometry(50, 150, 250, 25);
    calculateValueAtPoint = new QLineEdit(this);
    calculateValueAtPoint->setGeometry(255, 150, 25, 25);
    calculateValueAtPointButton = new QPushButton("Calculate value at given point.", this);
    calculateValueAtPointButton->setGeometry(50, 180, 100, 30);

    output = new QLabel("Output: ", this);
    output->setGeometry(50, 300, 300, 25);

    connect(addRootsButton, SIGNAL(clicked()), this, SLOT(addRoots()));
    connect(newLeadCoefficientButton, SIGNAL(clicked()), this, SLOT(changeLead()));
    connect(changeRootButton, SIGNAL(clicked()), this, SLOT(changeRoot()));
    connect(calculateValueAtPointButton, SIGNAL(clicked()), this, SLOT(changeValue()));
}

TInterface::~TInterface() {
    delete coefficient;
    delete coefficientRealNumber;
    delete delimeterCoefficient;
    delete coefficientImaginaryNumber;

    delete coefficientLead;
    delete coefficientLeadRealNumber;
    delete newLeadCoefficientButton;
    delete coefficientLeadImaginaryNumber;

    delete changeRootButton;
    delete changeRoot;

    delete value;
    delete calculateValue;
    delete calculateValueAtPoint;
    delete calculateValueAtPointButton;

    delete output;
}

number *TInterface::resize(number *array, number root) {
    number *resizedArray = new number[rootAmount + 1];
    for (int i = 0; i < rootAmount; i++) {
        *(resizedArray  + 1) = *(array + i);
    }
    rootAmount = rootAmount + 1;

    delete[] array;
    array = resizedArray;
    return array;
}

void TInterface::addRoots() {
    if (coefficientRealNumber->text().isEmpty() || coefficientImaginaryNumber->text().isEmpty()) {
        output->setText("Incorrect input");
    }else {
        double realNumber = coefficientRealNumber->text().toDouble();
        double imaginaryNumber = coefficientImaginaryNumber->text().toDouble();

        number root = TComplex(realNumber, imaginaryNumber);

        if (rootAmount == 0) {
            roots = new number[0];
        }
        roots = resize(roots, root);
        polynom = Polynom().fill(an, roots, rootAmount + 1);
    }
}

void TInterface::changeRootFunc() {
    if (changeRoot->text().isEmpty()) {
        output->setText("Incorrect input");
    }
    else {
        int index = changeRoot->text().toInt();

        if (index >= 0 && index < rootAmount) {
            double realNumber = coefficientRealNumber->text().toDouble();
            double imaginaryNumber = coefficientImaginaryNumber->text().toDouble();

            number root(realNumber, imaginaryNumber);
            roots[index] = root;

            polynom = Polynom().fill(an, roots, rootAmount + 1);
        }
        else {
            output->setText("Incorrect input");
        }
    }
}

void TInterface::addLeadCoefficient() {
    if (coefficientLeadRealNumber->text().isEmpty() || coefficientLeadImaginaryNumber->text().isEmpty()) {
        output->setText("Incorrect input");
    }
    else {
        double realNumber = coefficientLeadRealNumber->text().toDouble();
        double imaginaryNumber = coefficientLeadImaginaryNumber->text().toDouble();

        an = TComplex(realNumber, imaginaryNumber);

        polynom = Polynom().fill(an, roots, rootAmount + 1);
    }
}

void TInterface::findValueAtPoint() {
    if (calculateValueAtPoint->text().isEmpty()) {
        output->setText("Incorrect input");
    }
    else {
        number point = TComplex(calculateValueAtPoint->text().toDouble());

        QString outputPoint;

        if (rootAmount == 0) {
            outputPoint = QString::fromStdString(an.to_str());
        }
        else {
            number valueAtPoint = polynom->point(point);
            outputPoint = QString::fromStdString(valueAtPoint.to_str());
        }
        value->setText(outputPoint);
    }
}
