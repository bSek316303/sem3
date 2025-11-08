#ifdef Zad_1_1

#pragma once
#include "lab1_zad1_liczba_zespolona.h"
#include <iostream>

class Wektor
{
	double m_dx = 0.0, m_dy = 0.0;
public:
	void setDXY(double dx, double dy);
	double getDX() const;
	double getDY() const;
	double dlugosc() const;
	static Wektor to_wektor(const liczba_zespolona& liczba_zesp);
	Wektor(double dx, double dy);
};

#endif