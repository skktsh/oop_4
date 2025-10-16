#include "polynom.h"
using namespace std;


Polynom::Polynom(): coefficients(nullptr), roots(nullptr), degree(0) {}


number Polynom::point(number x) {
    number result = 0;
    if (degree == 0) return *(coefficients);

    for (int index = 0; index < degree; index++) {
        number coeff = *(coefficients + index);
        number power_value = pow(x, degree - index);
        result += coeff * power_value;
    }
    result += *(coefficients + degree);
    return result;
}


Polynom* Polynom::fill(number mainCoefficient, number* roots, int rootsCount) {
    Polynom* polynom = new Polynom();
    polynom->roots = roots;
    polynom->coefficients = new number[rootsCount];
    polynom->coefficients[0] = mainCoefficient;
    if (rootsCount > 1) {
        polynom->degree = rootsCount - 1;
        for (int i = 1; i <= polynom->degree; ++i) {
            polynom->coefficients[i] = 0;
        }
        for (int i = 0; i < polynom->degree; ++i) {
            number root = roots[i];
            for (int j = i; j >= 0; --j) {
                polynom->coefficients[j + 1] += polynom->coefficients[j];
                polynom->coefficients[j] *= root * - 1;
            }
        }
        for (int i = 0; i < rootsCount / 2; i++) {
            swap(polynom->coefficients[i], polynom->coefficients[rootsCount - i - 1]);
        }
    }
    else polynom->degree = 0;
    return polynom;
}


ostream& operator<<(ostream& os, const Polynom& polynom) {
    os << "p(x) = ";
    if (polynom.roots == nullptr) {
        os << "(" << *(polynom.coefficients) << ")";
        return os;
    }


    if (*(polynom.coefficients) != 0) {

        if (*(polynom.coefficients) != 1) {
            os << "(" << *(polynom.coefficients) << ") x^" << polynom.degree;
        }
        else {
            os << "x^" << polynom.degree;
        }
    }


    for (int i = 1; i < polynom.degree - 1; i++) {
        if (*(polynom.coefficients + i) != 0) {
            os << " + (" << *(polynom.coefficients + i) << ") x^" << polynom.degree - i;
        }
    }


    if (*(polynom.coefficients + polynom.degree - 1) != 0) {
        os << " + (" << *(polynom.coefficients + polynom.degree - 1) << ")x";
    }


    if (*(polynom.coefficients + polynom.degree) != 0) {

        os << " + (" << *(polynom.coefficients + polynom.degree) << ")";
    }
    return os;
}

//new

