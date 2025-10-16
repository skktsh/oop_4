#include <iostream>
using namespace std;

#ifndef TCOMPLEX_H
#define TCOMPLEX_H

class TComplex {
private:
	double realNumber;
	double imaginaryUnit;
public:
	TComplex();
	TComplex(double realNum, double imaginaryUn);
	TComplex(double realNum);

	double getRealNumber() const;
	double getImaginaryUnit() const;
	double findModule(TComplex* complexNumber);

	TComplex operator+(TComplex& complexNumber) const;
	TComplex operator-(TComplex& complexNumber) const;
	TComplex operator*(TComplex& complexNumber) const;
	TComplex operator/(TComplex& complexNumber) const;
	TComplex operator=(double& complexNumber);
	TComplex operator+=(TComplex complexNumber);
	TComplex operator/=(TComplex complexNumber);
	TComplex operator-=(TComplex complexNumber);
	TComplex operator*=(TComplex complexNumber);


	TComplex operator*(int complexNumber) const;
	TComplex operator+=(double complexNumber);
	TComplex operator/=(double complexNumber);
	bool operator>(int complexNUmber);
	bool operator==(int complexNumber) const;
	bool operator!=(int complexNumber) const;

	bool operator==(TComplex& complexNumber) const;
	bool operator!=(TComplex& complexNumber) const;

	bool operator>(TComplex& complexNUmber);
	bool operator<(TComplex& complexNUmber);

	friend istream& operator >> (istream& is, TComplex& complexNumber);
	friend ostream& operator << (ostream& os, const TComplex& complexNumber);
	friend TComplex pow(TComplex complexNumber, double number);
};

#endif // !TCOMPLEX_H
#pragma once
