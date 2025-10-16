#include "TComplex.h"
#include "number.h"
#include <iostream>
#include <QtMath>

using namespace std;

TComplex::TComplex() {
	realNumber = 0;
	imaginaryUnit = 0;
}

TComplex::TComplex(double realNum, double imaginaryNum) {
	realNumber = realNum;
	imaginaryUnit = imaginaryNum;
}

TComplex::TComplex(double realNum) {
	realNumber = realNum;
	imaginaryUnit = 0;
}

double TComplex::getRealNumber() const {
	return this->realNumber;
}

double TComplex::getImaginaryUnit() const {
	return this->imaginaryUnit;
}

TComplex TComplex::operator+(TComplex& complexNumber) const {
	return TComplex(realNumber + complexNumber.realNumber, imaginaryUnit + complexNumber.imaginaryUnit);
}

TComplex TComplex::operator-(TComplex& complexNumber) const {
	return TComplex(realNumber - complexNumber.realNumber, imaginaryUnit - complexNumber.imaginaryUnit);
}

TComplex TComplex::operator*(TComplex& complexNumber) const {
	return TComplex(realNumber * complexNumber.realNumber - imaginaryUnit * complexNumber.imaginaryUnit, realNumber * complexNumber.realNumber + imaginaryUnit * complexNumber.imaginaryUnit);
}

TComplex TComplex::operator/(TComplex& complexNumber) const {
	return TComplex((realNumber * complexNumber.realNumber + imaginaryUnit * complexNumber.imaginaryUnit) / (complexNumber.realNumber * complexNumber.realNumber + complexNumber.imaginaryUnit * complexNumber.imaginaryUnit),
		(imaginaryUnit * complexNumber.realNumber - realNumber * complexNumber.imaginaryUnit) / (complexNumber.realNumber * complexNumber.realNumber + complexNumber.imaginaryUnit * complexNumber.imaginaryUnit));
}

TComplex TComplex::operator+=(TComplex complexNumber) {
	realNumber += complexNumber.realNumber;
	imaginaryUnit += complexNumber.imaginaryUnit;
	return TComplex(realNumber, imaginaryUnit);
}

TComplex TComplex::operator-=(TComplex complexNumber) {
	realNumber -= complexNumber.realNumber;
	imaginaryUnit -= complexNumber.imaginaryUnit;
	return TComplex(realNumber, imaginaryUnit);
}

TComplex TComplex::operator/=(TComplex complexNumber) {
	realNumber = (realNumber * complexNumber.realNumber + imaginaryUnit * complexNumber.imaginaryUnit) / (complexNumber.realNumber * complexNumber.realNumber + complexNumber.imaginaryUnit * complexNumber.imaginaryUnit);
	imaginaryUnit = (imaginaryUnit * complexNumber.realNumber - realNumber * complexNumber.imaginaryUnit) / (complexNumber.realNumber * complexNumber.realNumber + complexNumber.imaginaryUnit * complexNumber.imaginaryUnit); complexNumber.imaginaryUnit;
	return TComplex(realNumber, imaginaryUnit);
}

TComplex TComplex::operator*=(TComplex complexNumber) {
	realNumber = realNumber * complexNumber.realNumber - imaginaryUnit * complexNumber.imaginaryUnit;
	imaginaryUnit = realNumber * complexNumber.imaginaryUnit + imaginaryUnit * complexNumber.realNumber;
	return TComplex(realNumber, imaginaryUnit);
}



bool TComplex::operator==(TComplex& complexNumber) const {
	if (realNumber == complexNumber.realNumber && imaginaryUnit == complexNumber.imaginaryUnit) {
		return true;
	}

	else {
		return false;
	}
}

bool TComplex::operator!=(TComplex& complexNumber) const {
	if (realNumber != complexNumber.realNumber or imaginaryUnit != complexNumber.imaginaryUnit) {
		return true;
	}

	else {
		return false;
	}
}

double TComplex::findModule(TComplex* complexNumber) {
	return pow(pow(complexNumber->getRealNumber(), 2) + pow(complexNumber->getImaginaryUnit(), 2), 0.5);
}

bool TComplex::operator>(TComplex& complexNumber) {
	if (findModule(this) > findModule(&complexNumber)) {
		return true;
	}

	else if (findModule(this) == findModule(&complexNumber)) {
		if (atan(this->imaginaryUnit / this->realNumber) > atan(complexNumber.imaginaryUnit / complexNumber.realNumber)) {
			return true;
		}
	}

	else {
		return false;
	}
}

bool TComplex::operator<(TComplex& complexNumber) {
	if (findModule(this) < findModule(&complexNumber)) {
		return true;
	}

	else if (findModule(this) == findModule(&complexNumber)) {
		if (atan(this->imaginaryUnit / this->realNumber) < atan(complexNumber.imaginaryUnit / complexNumber.realNumber)) {
			return true;
		}
	}

	else {
		return false;
	}
}



bool TComplex::operator!=(int complexNumber) const {
	if (realNumber == complexNumber && imaginaryUnit == 0) return false;
	return true;
}

TComplex TComplex::operator+=(double complexNumber) {
	realNumber += complexNumber;
	return TComplex(realNumber, imaginaryUnit);
}


TComplex TComplex::operator/=(double complexNumber) {
	double a = (realNumber * complexNumber) / (complexNumber * complexNumber);
	double b = (complexNumber * imaginaryUnit) / (complexNumber * complexNumber);
	realNumber = a;
	imaginaryUnit = b;
	return TComplex(realNumber, imaginaryUnit);
}


TComplex TComplex::operator=(double& complexNumber) {
	return TComplex(complexNumber, 0);
}


TComplex TComplex::operator*(int complexNumber) const {
	double a;
	double b;
	a = realNumber * complexNumber;
	b = imaginaryUnit * complexNumber;
	return TComplex(a, b);
}

bool TComplex::operator==(int complexNumber) const {
	if (realNumber == complexNumber && imaginaryUnit == 0) return true;
	return false;
}

bool TComplex::operator>(int complexNumber) {
	if (findModule(this) > complexNumber) return true;
	if (findModule(this) == complexNumber) {
		if (atan(this->imaginaryUnit / this->realNumber) > atan(0))return true;
	}
	return false;
}






istream& operator>>(istream& is, TComplex& complexNumber) {
	is >> complexNumber.realNumber >> complexNumber.imaginaryUnit;
	return is;
}

ostream& operator<<(ostream& os, const TComplex& complexNumber) {
	if (complexNumber.realNumber != 0 && complexNumber.imaginaryUnit == 0) {
		os << complexNumber.realNumber;
	}

	else if (complexNumber.realNumber == 0 && complexNumber.imaginaryUnit != 0) {
		os << complexNumber.imaginaryUnit << "i";
	}

	else if (complexNumber.realNumber != 0 && complexNumber.imaginaryUnit > 0) {
		os << complexNumber.realNumber << "+" << complexNumber.imaginaryUnit << "i";
	}

	else if (complexNumber.realNumber != 0 && complexNumber.imaginaryUnit < 0) {

		os << complexNumber.realNumber << "-" << (-complexNumber.imaginaryUnit) << "i";
	}

	else {
		os << "0";
	}

	return os;
}

TComplex pow(TComplex complexNumber, double number) {
	double temp;

	if (complexNumber.realNumber > 0) {
		temp = atan(complexNumber.imaginaryUnit / complexNumber.realNumber);
	}

	else if (complexNumber.realNumber == 0 && complexNumber.imaginaryUnit > 0) {
		temp = 3.14 / 2;
	}

	else if (complexNumber.realNumber < 0 && complexNumber.imaginaryUnit < 0) {
		temp = -3.14 + atan(complexNumber.imaginaryUnit / complexNumber.realNumber);
	}

	else if (complexNumber.realNumber < 0 && complexNumber.imaginaryUnit >= 0) {
		temp = 3.14 - atan(complexNumber.imaginaryUnit / complexNumber.realNumber);
	}

	else {
		temp = 3.14 / 2;
	}

	return TComplex(pow(complexNumber.findModule(&complexNumber), number) * cos(temp * number), pow(complexNumber.findModule(&complexNumber), number) * sin(temp * number));
}
