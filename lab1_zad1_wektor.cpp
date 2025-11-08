#ifdef Zad_1_1

#include "lab1_zad1_wektor.h"

void Wektor::setDXY(double dx, double dy)
{
	m_dx = dx;
	m_dy = dy;
}
double Wektor::getDX() const { return m_dx; }
double Wektor::getDY() const { return m_dy; }
double Wektor::dlugosc() const { return sqrt(m_dx * m_dx + m_dy * m_dy); }
//do zadania
/*
uznalem, ze umieszcze konwersje w klasie wektor w klasie wektor
poniewaz konwersja do klasy wydaje mi sie bardziej intuicyjna
w tej samej klasie do ktorej robimy konwersje
*/
Wektor Wektor::to_wektor(const liczba_zespolona& liczba_zesp) {
	return Wektor(liczba_zesp.get_czesc_rzeczywista(),
		liczba_zesp.get_czesc_urojona());
}
//!do zadania
Wektor::Wektor(double dx, double dy)
	:m_dx(dx), m_dy(dy)
{
}

#endif