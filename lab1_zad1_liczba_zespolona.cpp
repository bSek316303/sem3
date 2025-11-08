#include "lab1_zad1_liczba_zespolona.h"

void liczba_zespolona::set_czesc_rzeczywista(double czesc_rzeczywista) {
	m_czesc_rzeczywista = czesc_rzeczywista;
}
void liczba_zespolona::set_czesc_urojona(double czesc_urojona) {
	m_czesc_urojona = czesc_urojona;
}
double liczba_zespolona::get_czesc_rzeczywista() const { return m_czesc_rzeczywista; }
double liczba_zespolona::get_czesc_urojona() const { return m_czesc_urojona; }

liczba_zespolona::operator double() const { return m_czesc_rzeczywista; }
liczba_zespolona::liczba_zespolona()
	: m_czesc_rzeczywista(1), m_czesc_urojona(1)
{
}
liczba_zespolona liczba_zespolona::operator+(const liczba_zespolona & liczba_zesp) {
	return liczba_zespolona(
		  this->get_czesc_rzeczywista() + liczba_zesp.get_czesc_rzeczywista(),
		  this->get_czesc_urojona() + liczba_zesp.get_czesc_urojona());
}

liczba_zespolona liczba_zespolona::operator-(const liczba_zespolona& liczba_zesp) {
	return liczba_zespolona(
		this->get_czesc_rzeczywista() - liczba_zesp.get_czesc_rzeczywista(),
		this->get_czesc_urojona() - liczba_zesp.get_czesc_urojona());
}

liczba_zespolona liczba_zespolona::operator*(const liczba_zespolona& liczba_zesp) {
	double re1 = this->get_czesc_rzeczywista();
	double im1 = this->get_czesc_urojona();
	double re2 = liczba_zesp.get_czesc_rzeczywista();
	double im2 = liczba_zesp.get_czesc_urojona();
	
	return liczba_zespolona(re1 * re2 - im1 * im2, re1 * im2 + im1 * re2 ); // wzor na mnozenie liczb zespolonych
}

liczba_zespolona liczba_zespolona::operator/(const liczba_zespolona& liczba_zesp) {
	double re1 = this->get_czesc_rzeczywista();
	double im1 = this->get_czesc_urojona();
	double re2 = liczba_zesp.get_czesc_rzeczywista();
	double im2 = liczba_zesp.get_czesc_urojona();
	double mianownik = re2 * re2 + im2 * im2;
	return liczba_zespolona((re1 * re2 + im1 * im2)/ mianownik, (im1*re2 - re1*im2)/mianownik); // wzor na dzielenie liczb zespolonych
}

std::ostream& operator<< (std::ostream& str, const liczba_zespolona& liczba_zesp) {
	str << "[ " << liczba_zesp.get_czesc_rzeczywista() << " , " <<
		liczba_zesp.get_czesc_urojona() << " ]";
	return str;
}

liczba_zespolona::liczba_zespolona(double czesc_rzeczywista, double czesc_urojona) { // konwersja niejawna
	set_czesc_rzeczywista(czesc_rzeczywista);
	set_czesc_urojona(czesc_urojona);
}